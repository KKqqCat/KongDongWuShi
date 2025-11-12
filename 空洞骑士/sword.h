#pragma once

#include "animation.h"
#include "collision_box.h"

class Sword
{
private:
	const float SPEED_MOVE = 1250.0f;

private:
	Vector2 position;
	Vector2 velocity;
	Animation animation;
	bool is_valid = true;
	CollisionBox* collision_box = nullptr;

public:
	Sword(const Vector2& position, bool move_left);
	~Sword();

	void on_update(float delta);
	void on_render();

	bool check_valid() const
	{
		return is_valid;
	}


};