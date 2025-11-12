#include "collision_manager.h"
#include "collision_box.h"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <graphics.h>

CollisionManager* CollisionManager::mInstance = nullptr;


CollisionManager* CollisionManager::get_instance()
{
	if (!mInstance)
		mInstance = new CollisionManager();
	return mInstance;
}

CollisionBox* CollisionManager::creat_collision_box(Collision::Shape shape)
{
	CollisionBox* collision_box = new CollisionBox();
	collision_box->shape = shape;
	switch (shape)
	{
	case Collision::Shape::Circle:
		collision_box->set_collision_shape(new Collision::Circle());
		break;
	case Collision::Shape::Rect:
		collision_box->set_collision_shape(new Collision::Rect());
		break;
	}


	collision_box_list.push_back(collision_box);
	return collision_box;
}

void CollisionManager::destroy_collision_box(CollisionBox* collision_box)
{
	if (!collision_box)
		return;
	collision_box_list.erase(std::remove(collision_box_list.begin(), collision_box_list.end(), collision_box),
		collision_box_list.end());
	delete collision_box;
}

void CollisionManager::process_collision()
{
	for (CollisionBox* collision_box_src : collision_box_list)
	{
		if (!collision_box_src->enable
			|| collision_box_src->layer_dst_list.empty())
			continue;
		for (CollisionBox* collision_box_dst : collision_box_list)
		{
			if (!collision_box_dst->enable || collision_box_src == collision_box_dst
				|| !matching(collision_box_src, collision_box_dst))
				continue;

			if (check_collision(collision_box_src, collision_box_dst))
			{

				if (collision_box_src->collide(collision_box_dst->layer_src))
					collision_box_src->collide(collision_box_dst->layer_src)();
				if (collision_box_dst->collide(collision_box_src->layer_src))
					collision_box_dst->collide(collision_box_src->layer_src)();
			}
		}
	}
}

void CollisionManager::draw_debug()
{
	for (auto cbox : collision_box_list)
	{
		Vector2 pos = cbox->position;
		Vector2 size = cbox->get_size();
		setlinecolor(RGB(255, 255, 0));
		if (!cbox->enable) setlinecolor(RGB(255, 0, 0));
		rectangle(pos.x - size.x / 2, pos.y - size.y / 2, pos.x + size.x / 2, pos.y + size.y / 2);
	}
}


bool CollisionManager::matching(CollisionBox* src, CollisionBox* dst)
{
	for (const CollisionLayer& layer_dst : src->layer_dst_list)
	{
		if (layer_dst == dst->layer_src)
			return true;
	}
	return false;
}

bool CollisionManager::Circle_with_Circle(CollisionBox* circle1, CollisionBox* circle2)
{
	using namespace Collision;
	float distance = (circle1->position - circle2->position).length();
	Circle* c1 = (Circle*)circle1->collision_shape;
	Circle* c2 = (Circle*)circle2->collision_shape;

	return distance <= c1->radius + c2->radius;
}

bool CollisionManager::Rect_with_Rect(CollisionBox* rect1, CollisionBox* rect2)
{
	using namespace Collision;
	float w1 = rect1->get_size().x;
	float h1 = rect1->get_size().y;
	float w2 = rect2->get_size().x;
	float h2 = rect2->get_size().y;

	float x = abs(rect1->position.x - rect2->position.x) + (w1 + w2) / 2;
	float y = abs(rect1->position.y - rect2->position.y) + (h1 + h2) / 2;

	return (x <= w1 + w2) && (y <= h1 + h2);

}

bool CollisionManager::Circle_with_Rect(CollisionBox* circle, CollisionBox* rect)
{
	using namespace Collision;
	float x = (circle->position - rect->position).x;
	float y = (circle->position - rect->position).y;
	Circle* circle_shape = (Circle*)circle->collision_shape;
	Rect* rect_shape = (Rect*)rect->collision_shape;
	float r = circle_shape->radius;
	float w = rect_shape->w;
	float h = rect_shape->h;

	return ((abs(x + w / 2.0f) <= r || abs(x - w / 2.0f) <= r) && abs(y) <= h / 2.0f + r)
		|| ((abs(y + h / 2.0f) <= r || abs(y - h / 2.0f) <= r) && abs(x) <= w / 2.0f + r);

}

bool CollisionManager::check_collision(CollisionBox* box1, CollisionBox* box2)
{
	using namespace Collision;

	if (box1->shape == Shape::Rect && box2->shape == Shape::Rect)
	{
		return Rect_with_Rect(box1, box2);
	}
	
	if (box1->shape == Shape::Circle && box2->shape == Shape::Circle)
	{
		return Circle_with_Circle(box1, box2);
	}

	if (box1->shape == Shape::Circle && box2->shape == Shape::Rect)
	{
		return Circle_with_Rect(box1, box2);
	}

	if (box1->shape == Shape::Rect && box2->shape == Shape::Circle)
	{
		return Circle_with_Rect(box2, box1);
	}

	return false;
}
