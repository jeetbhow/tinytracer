#pragma once

#include "ray.h"

struct Sphere {
    Vec3 center;
    float radius;

    Sphere(const Vec3& center, float radius);

    bool hit(const Ray& ray, float t_min, float t_max, float& t) const;
    Vec3 normal_at(const Vec3& point) const;
};
