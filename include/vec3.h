#pragma once

#include <optional>
#include <random>

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    Vec3() = default;
    Vec3(float x, float y, float z);

    static Vec3 random_unit(std::mt19937& generator);
    static Vec3 diffuse(const Vec3& normal, std::mt19937& generator);
    static Vec3 reflect(const Vec3& direction, const Vec3& normal);
    // Bends a direction through a surface using Snell's law. The normal must face
    // the incoming side, and eta_ratio is the incoming refractive index divided by
    // the outgoing one. Returns nothing on total internal reflection.
    static std::optional<Vec3> refract(const Vec3& direction, const Vec3& normal, float eta_ratio);

    float dot(const Vec3& rhs) const;
    float length() const;
    Vec3 normalized() const;
    Vec3& normalize();

    Vec3 operator-() const;
    Vec3& operator+=(const Vec3& rhs);
    Vec3& operator-=(const Vec3& rhs);
    Vec3& operator*=(float scalar);
    Vec3& operator/=(float scalar);
    Vec3& operator*=(const Vec3& rhs);
    Vec3& operator/=(const Vec3& rhs);
};

Vec3 operator+(Vec3 lhs, const Vec3& rhs);
Vec3 operator-(Vec3 lhs, const Vec3& rhs);
Vec3 operator*(Vec3 lhs, const Vec3& rhs);
Vec3 operator/(Vec3 lhs, const Vec3& rhs);
Vec3 operator*(Vec3 vector, float scalar);
Vec3 operator*(float scalar, Vec3 vector);
Vec3 operator/(Vec3 vector, float scalar);
bool operator==(const Vec3& lhs, const Vec3& rhs);
bool operator!=(const Vec3& lhs, const Vec3& rhs);

