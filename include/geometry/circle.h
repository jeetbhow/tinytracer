#pragma once

#include <optional>
#include <random>

#include "geometry/plane.h"

/**
 * A `Circle` is a `Plane` that is bounded by a radius. It has all of the same functionality
 * that a `Plane` does, including its `hit` function. Unlike a `Plane`, it checks if the hit
 * was within the bounds of the `Circle` before returning a successful result. If this check
 * fails, then the hit is treated as if it had failed.
 */
class Circle : public Plane {
public:
    float radius;

    Circle(Vec3 position, float radius, Vec3 normal) : Plane(position, normal), radius(radius) {}

    Vec3 random_point(std::mt19937& rng) const;

    std::optional<HitRecord> hit(const Ray& ray, float t_min, float t_max) const override;
};
