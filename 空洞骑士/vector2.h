#pragma once
#include <cmath>


class Vector2 {
public:
    float x = 0;
    float y = 0;
public:
    Vector2() = default;
    ~Vector2() = default;

    Vector2(float x, float y)
        : x(x), y(y) {
    }

public:
    Vector2 operator+(const Vector2& vec) const {
        return { x + vec.x, y + vec.y };
    }

    Vector2 operator-(const Vector2& vec) const {
        return { x - vec.x, y - vec.y };
    }

    void operator+=(const Vector2& vec) {
        x += vec.x, y += vec.y;
    }

    void operator-=(const Vector2& vec) {
        x -= vec.x, y -= vec.y;
    }

    float operator*(const Vector2& vec) const {
        return x * vec.x + y * vec.y;
    }

    Vector2 operator*(float val) const {
        return { val * x, val * y };
    }

    void operator*=(float val) {
        x *= val, y *= val;
    }


    float length() {
        return sqrtf(x * x + y * y);
    }

    Vector2 normalize() {
        float len = length();

        if (len == 0)
            return Vector2(0, 0);

        return { x / len, y / len };
    }

    Vector2 transform(float w, float h) const
    {
        return Vector2(x * w, y * h);
    }

    static float cross(const Vector2& a, const Vector2& b)
    {
        return a.x * b.y - b.x * a.y;
    }
};
