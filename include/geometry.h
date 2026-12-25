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

    static float distance(Vec3 from, Vec3 to) {
        Vec3 offset = to;
        offset -= from;
        return offset.length();
    }

    static Vec3 normalize(Vec3 vector) {
        return vector.normalize();
    }

    static Vec3 random_unit(std::mt19937& rng);
    static Vec3 diffuse(Vec3 normal, std::mt19937& rng);
    static Vec3 reflect(Vec3 direction, Vec3 normal);
    static std::optional<Vec3> refract(Vec3 direction, Vec3 normal, float eta_ratio);

    constexpr float dot(Vec3 rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }

    float length() const {
        return std::sqrt(dot(*this));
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
    const Vec3 unit_normal = Vec3::normalize(normal);
    return direction - 2.0f * direction.dot(unit_normal) * unit_normal;
}

struct Ray {
    Vec3 origin;
    Vec3 direction;

    Ray(Vec3 origin, Vec3 direction);

    Vec3 at(float t) const;
    bool is_entering(Vec3 outward_normal) const;
};

class Object;

struct HitRecord {
    float t = 0.0f;
    Vec3 point;
    Vec3 outward_normal;
    const Object* object = nullptr;

    Vec3 facing_normal(const Ray& ray) const;
};

class Geometry {
public:
    Vec3 position;

    explicit Geometry(Vec3 position) : position(position) {}
    virtual ~Geometry() = default;
    // Returns the nearest hit in front of the ray, ignoring any closer than `MIN_HIT_T`.
    virtual std::optional<HitRecord> hit(const Ray& ray) const = 0;
    virtual Vec3 normal_at(Vec3 point) const = 0;

protected:
    // Keeps a scattered ray from hitting the surface it just left.
    static constexpr float MIN_HIT_T = 0.001f;
};

struct Plane : public Geometry {
    Vec3 normal;

    // Note: It's assumed that a unit vector is passed into the constructor.
    Plane(Vec3 position, Vec3 normal) : Geometry(position), normal(normal) {}

    std::optional<HitRecord> hit(const Ray& ray) const override;
    Vec3 normal_at(Vec3 point) const override;
};

/**
 * A `Circle` is a `Plane` that is bounded by a radius. It has all of the same functionality
 * that a `Plane` does, including its `hit` function. Unlike a `Plane`, it checks if the hit
 * was within the bounds of the `Circle` before returning a successful result. If this check
 * fails, then the hit is treated as if it had failed.
 */
struct Circle : public Plane {
    float radius;

    Circle(Vec3 position, float radius, Vec3 normal) : Plane(position, normal), radius(radius) {}

    Vec3 random_point(std::mt19937& rng) const;

    std::optional<HitRecord> hit(const Ray& ray) const override;
};

class Sphere : public Geometry {
public:
    float radius;

    Sphere(Vec3 position, float radius) : Geometry(position), radius(radius) {}

    std::optional<HitRecord> hit(const Ray& ray) const override;
    Vec3 normal_at(Vec3 point) const override;
};
