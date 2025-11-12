#pragma once
#include "vector2.h"

class CollisionManager;

namespace Collision
{
	struct rect
	{
		Vector2 begin;							// 左上顶点
		Vector2 end;							// 右下顶点
	};

	enum class Shape
	{
		Circle,
		Rect
	};


	class CollisionShape
	{
	public:
		virtual void set_radius(float r)
		{
			throw "error!";
		}
		virtual void set_size(float width, float height)
		{
			throw "error!";
		}
		virtual Vector2 get_size() = 0;
	};


	class Circle : public CollisionShape
	{
	public:
		friend class CollisionManager;
		void set_radius(float r)
		{
			radius = r;
		}

		Vector2 get_size()
		{
			return { radius, 0 };
		}
	private:
		float radius;
	};

	class Rect : public CollisionShape
	{
	public:
		friend class CollisionManager;
		void set_size(float width, float height)
		{
			w = width;
			h = height;
		}

		Vector2 get_size()
		{
			return { w,h };
		}
	private:
		float w;
		float h;
	};
}