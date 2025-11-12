#pragma once
#include <functional>
#include "collision_layer.h"
#include "vector2.h"
#include "collision_shape.h"
#include <vector>
#include <unordered_map>

class CollisionManager;

class CollisionBox
{
public:
	friend class CollisionManager;
public:

	void set_collision_shape(Collision::CollisionShape* shape)
	{
		collision_shape = shape;
	}

	void set_position(float _x, float _y)
	{
		position.x = _x;
		position.y = _y;
	}

	void set_radius(float r)
	{
		collision_shape->set_radius(r);
	}

	void set_size(float w, float h)
	{
		collision_shape->set_size(w, h);
	}

	void add_event(CollisionLayer impact_layer, std::function<void()> callback)
	{
		events[impact_layer] = callback;
	}

	std::function<void()> collide(CollisionLayer impact_layer)
	{
		auto it = events.find(impact_layer);
		if (it != events.end())
		{
			return it->second;
		}
		return nullptr;
	}

	void set_src_layer(CollisionLayer layer)
	{
		layer_src = layer;
	}

	void add_dst_layer(CollisionLayer layer)
	{
		layer_dst_list.push_back(layer);
	}

	void set_enable(bool flag)
	{
		enable = flag;
	}

	Vector2 get_size()
	{
		return collision_shape->get_size();
	}

private:
	Vector2 position;

	bool enable = true;

	std::function<void(void)> on_collide;

	std::unordered_map<CollisionLayer, std::function<void()>> events;

	CollisionLayer layer_src = CollisionLayer::None;
	CollisionLayer layer_dst = CollisionLayer::None;

	std::vector<CollisionLayer> layer_dst_list;

	Collision::CollisionShape* collision_shape;
	Collision::Shape shape;

private:
	CollisionBox() = default;
	~CollisionBox() = default;
};