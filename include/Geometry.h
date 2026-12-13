#pragma once

#include <cmath>
#include <cstddef>

struct Vec3
{
    float x, y, z;

    Vec3 operator+(const Vec3& other) const {
        return Vec3{x + other.x, y + other.y, z + other.z };
    }

    Vec3 operator-(const Vec3& other) const {
        return Vec3{x - other.x, y - other.y, z - other.z };
    }

    Vec3 operator-() const {
        return Vec3(-x, -y, -z);
    }

    float operator*(const Vec3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }

    Vec3 operator*(float scalar) const {
        return Vec3{x * scalar, y * scalar, z * scalar};
    }

    Vec3 operator/(float scalar) const {
        return Vec3{x / scalar, y / scalar, z / scalar};
    }

    float mod() const
    {
        return std::sqrt(x * x + y * y + z * z);
    }
    Vec3 norm() const
    {
        return *this / this->mod();
    }

    Vec3 cross(const Vec3& o) const {
        return Vec3{y * o.z - z * o.y,
                    z * o.x - x * o.z,
                    x * o.y - y * o.x};
    }

    Vec3 rot(float pitch, float yaw, float roll) const
    {
        // Pitch
        float cosP = std::cos(pitch), sinP = std::sin(pitch);
        float y1 = y * cosP - z * sinP;
        float z1 = y * sinP + z * cosP;
        float x1 = x;

        // Yaw
        float cosY = std::cos(yaw), sinY = std::sin(yaw);
        float x2 = x1 * cosY + z1 * sinY;
        float z2 = -x1 * sinY + z1 * cosY;
        float y2 = y1;

        // Roll
        float cosR = std::cos(roll), sinR = std::sin(roll);
        float x3 = x2 * cosR - y2 * sinR;
        float y3 = x2 * sinR + y2 * cosR;
        float z3 = z2;

        return Vec3(x3, y3, z3);
    }
};

struct Ray
{
    Vec3 start, end, D;
    std::size_t x, y; // Позиция в фреймбуфере
    std::size_t bounce = 0;
    Ray(const Vec3& start, const Vec3& end, 
        std::size_t x, std::size_t y, std::size_t bounce = 0)
        : start(start), end(end), x(x), y(y), 
        D((end - start).norm()),
        bounce(bounce) { }
};