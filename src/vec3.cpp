#include "vec3.h"
#include <cmath>

Vec3::Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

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
