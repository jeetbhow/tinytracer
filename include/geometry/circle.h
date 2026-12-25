#pragma once

#include <optional>
#include <random>

#include "geometry/geometry.h"

class Circle : public Geometry {
public:
    float radius;
    Vec3 normal;

    Circle(Vec3 position, float radius, Vec3 normal) 
        : Geometry(position), radius(radius), normal(normal) {}

    Vec3 random_point(std::mt19937& rng) const;

    std::optional<HitRecord> hit(const Ray& ray, float t_min, float t_max) const override;
    Vec3 normal_at(Vec3 point) const override;
};
