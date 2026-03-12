#pragma once

#include <cmath>

class Vector2
{
public:
    float x = 0;
    float y = 0;

public:
    Vector2() = default;
    ~Vector2() = default;
    Vector2(float x, float y) : x(x), y(y) {}

    Vector2 operator+(const Vector2& vec) const {
        return Vector2(x + vec.x, y + vec.y);
    }

    void operator+=(const Vector2& vec) {
        x += vec.x;
        y += vec.y;
    }

    void operator*=(float scalar) {
        x *= scalar;
        y *= scalar;
    }

    Vector2 operator*(float scalar) const {
        return Vector2(x * scalar, y * scalar);
    }

    void operator/=(float scalar) {
        if (scalar != 0) {
            x /= scalar;
            y /= scalar;
        }
    }

    Vector2 operator/(float scalar) const {
        if (scalar != 0) {
            return Vector2(x / scalar, y / scalar);
        }
        return Vector2(0, 0); // 避免除以零
    }

    void operator-=(const Vector2& vec) {
        x -= vec.x;
        y -= vec.y;
    }

    Vector2 operator-(const Vector2& vec) const {
        return Vector2(x - vec.x, y - vec.y);
    }

    float length() const {
        return sqrt(x * x + y * y);
    }

    Vector2 normalized() const {
        float len = length();
        if (len != 0) {
            return Vector2(x / len, y / len);
        }
        return Vector2(0, 0); // 避免除以零
    }
};