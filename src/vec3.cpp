#include "vec3.h"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <random>

Vec3::Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

Vec3 Vec3::random_unit(std::mt19937& generator) {
    std::uniform_real_distribution<float> height(-1.0f, 1.0f);
    std::uniform_real_distribution<float> angle(0.0f, 2.0f * std::numbers::pi_v<float>);

    const float z = height(generator);
    const float theta = angle(generator);
    const float radius = std::sqrt(1.0f - z * z);
    return Vec3(radius * std::cos(theta), radius * std::sin(theta), z);
}

Vec3 Vec3::diffuse(const Vec3& normal, std::mt19937& generator) {
    const Vec3 unit_normal = normal.normalized();
    const Vec3 direction = unit_normal + random_unit(generator);
    
    if (direction.length() < 1e-6f) {
        return unit_normal;
    }

    return direction.normalized();
}

Vec3 Vec3::reflect(const Vec3& direction, const Vec3& normal) {
    const Vec3 unit_normal = normal.normalized();
    return direction - 2.0f * direction.dot(unit_normal) * unit_normal;
}

std::optional<Vec3> Vec3::refract(const Vec3& direction, const Vec3& normal, float eta_ratio) {
    const Vec3 unit_direction = direction.normalized();
    const Vec3 unit_normal = normal.normalized();
    const float cos_theta = std::min(1.0f, -unit_direction.dot(unit_normal));
    const Vec3 perpendicular = eta_ratio * (unit_direction + cos_theta * unit_normal);
    const float parallel_squared = 1.0f - perpendicular.dot(perpendicular);

    if (parallel_squared < 0.0f) {
        return std::nullopt;
    }

    return perpendicular - std::sqrt(parallel_squared) * unit_normal;
}

float Vec3::dot(const Vec3& rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
}

float Vec3::length() const {
    return std::hypot(std::hypot(x, y), z);
}

Vec3 Vec3::normalized() const {
    Vec3 result = *this;
    return result.normalize();
}

Vec3& Vec3::normalize() {
    const float magnitude = length();
    if (magnitude != 0.0f) {
        *this /= magnitude;
    }
    return *this;
}

Vec3 Vec3::operator-() const {
    return Vec3(-x, -y, -z);
}

Vec3& Vec3::operator+=(const Vec3& rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
}

Vec3& Vec3::operator-=(const Vec3& rhs) {
    x -= rhs.x;
    y -= rhs.y;
    z -= rhs.z;
    return *this;
}

Vec3& Vec3::operator*=(float scalar) {
    x *= scalar;
    y *= scalar;
    z *= scalar;
    return *this;
}

Vec3& Vec3::operator/=(float scalar) {
    x /= scalar;
    y /= scalar;
    z /= scalar;
    return *this;
}

Vec3& Vec3::operator*=(const Vec3& rhs) {
    x *= rhs.x;
    y *= rhs.y;
    z *= rhs.z;
    return *this;
}

Vec3& Vec3::operator/=(const Vec3& rhs) {
    x /= rhs.x;
    y /= rhs.y;
    z /= rhs.z;
    return *this;
}

Vec3 operator+(Vec3 lhs, const Vec3& rhs) {
    return lhs += rhs;
}

Vec3 operator-(Vec3 lhs, const Vec3& rhs) {
    return lhs -= rhs;
}

Vec3 operator*(Vec3 lhs, const Vec3& rhs) {
    return lhs *= rhs;
}

Vec3 operator/(Vec3 lhs, const Vec3& rhs) {
    return lhs /= rhs;
}

Vec3 operator*(Vec3 vector, float scalar) {
    return vector *= scalar;
}

Vec3 operator*(float scalar, Vec3 vector) {
    return vector *= scalar;
}

Vec3 operator/(Vec3 vector, float scalar) {
    return vector /= scalar;
}

bool operator==(const Vec3& lhs, const Vec3& rhs) {
    return lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z;
}

bool operator!=(const Vec3& lhs, const Vec3& rhs) {
    return !(lhs == rhs);
}
