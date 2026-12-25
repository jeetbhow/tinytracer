#pragma once

#include <optional>

#include "geometry/geometry.h"

class Sphere : public Geometry {
public:
    float radius;

    Sphere(Vec3 position, float radius) : Geometry(position), radius(radius) {}

    std::optional<HitRecord> hit(const Ray& ray, float t_min, float t_max) const override;
    Vec3 normal_at(Vec3 point) const override;
};
