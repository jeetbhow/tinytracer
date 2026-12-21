#pragma once

#include <optional>

#include "ray.h"

struct HitRecord {
    float t = 0.0f;
    Vec3 point;
    Vec3 normal;
};

struct Sphere {
    Vec3 center;
    float radius;

    Sphere(const Vec3& center, float radius);

    std::optional<HitRecord> hit(const Ray& ray, float t_min, float t_max) const;
    Vec3 normal_at(const Vec3& point) const;
};
