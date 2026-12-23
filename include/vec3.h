#pragma once

#include <cmath>
#include <optional>
#include <random>

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    constexpr Vec3() = default;
    constexpr Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    static constexpr Vec3 cross(Vec3 lhs, Vec3 rhs) {
        return Vec3(lhs.y * rhs.z - lhs.z * rhs.y,
                    lhs.z * rhs.x - lhs.x * rhs.z,
                    lhs.x * rhs.y - lhs.y * rhs.x);
    }

    static Vec3 random_unit(std::mt19937& rng);
    static Vec3 diffuse(Vec3 normal, std::mt19937& rng);
    static Vec3 reflect(Vec3 direction, Vec3 normal);
    static std::optional<Vec3> refract(Vec3 direction, Vec3 normal, float eta_ratio);

    constexpr float dot(Vec3 rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }

    float length() const {
        return std::hypot(std::hypot(x, y), z);
    }

    Vec3 normalized() const {
        Vec3 result = *this;
        return result.normalize();
    }

    Vec3& normalize() {
        return *this /= length();
    }

    constexpr Vec3 operator-() const {
        return Vec3(-x, -y, -z);
    }

    constexpr Vec3& operator+=(Vec3 rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    constexpr Vec3& operator-=(Vec3 rhs) {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }

    constexpr Vec3& operator*=(float scalar) {
        x *= scalar;
        y *= scalar;
        z *= scalar;
        return *this;
    }

    constexpr Vec3& operator/=(float scalar) {
        x /= scalar;
        y /= scalar;
        z /= scalar;
        return *this;
    }

    constexpr Vec3& operator*=(Vec3 rhs) {
        x *= rhs.x;
        y *= rhs.y;
        z *= rhs.z;
        return *this;
    }

    constexpr Vec3& operator/=(Vec3 rhs) {
        x /= rhs.x;
        y /= rhs.y;
        z /= rhs.z;
        return *this;
    }
};

constexpr Vec3 operator+(Vec3 lhs, Vec3 rhs) {
    return lhs += rhs;
}

constexpr Vec3 operator-(Vec3 lhs, Vec3 rhs) {
    return lhs -= rhs;
}

constexpr Vec3 operator*(Vec3 lhs, Vec3 rhs) {
    return lhs *= rhs;
}

constexpr Vec3 operator/(Vec3 lhs, Vec3 rhs) {
    return lhs /= rhs;
}

constexpr Vec3 operator*(Vec3 vector, float scalar) {
    return vector *= scalar;
}

constexpr Vec3 operator*(float scalar, Vec3 vector) {
    return vector *= scalar;
}

constexpr Vec3 operator/(Vec3 vector, float scalar) {
    return vector /= scalar;
}

constexpr bool operator==(Vec3 lhs, Vec3 rhs) {
    return lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z;
}

constexpr bool operator!=(Vec3 lhs, Vec3 rhs) {
    return !(lhs == rhs);
}

inline Vec3 Vec3::reflect(Vec3 direction, Vec3 normal) {
    const Vec3 unit_normal = normal.normalized();
    return direction - 2.0f * direction.dot(unit_normal) * unit_normal;
}
