#pragma once
#include <vector>
#include <string>
#include "collision_box.h"

#define collision_manager CollisionManager::get_instance()

class CollisionManager
{
public:
	static CollisionManager* get_instance();

	CollisionBox* creat_collision_box(Collision::Shape shape);
	void destroy_collision_box(CollisionBox* collision_box);

	void process_collision();

	void draw_debug();

private:
	std::vector<CollisionBox*> collision_box_list;

	bool matching(CollisionBox* src, CollisionBox* dst);
	bool Circle_with_Circle(CollisionBox* circle1, CollisionBox* circle2);
	bool Rect_with_Rect(CollisionBox* rect1, CollisionBox* rect2);
	bool Circle_with_Rect(CollisionBox* circle, CollisionBox* rect);
	bool check_collision(CollisionBox* box1, CollisionBox* box2);
private:
	CollisionManager() = default;
	~CollisionManager() = default;

	static CollisionManager* mInstance;
};