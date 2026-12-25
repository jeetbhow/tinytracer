#pragma once

#include "geometry/geometry.h"
#include "geometry/hit_record.h"

struct Plane : public Geometry {
    Vec3 normal;

    // Note: It's assumed that a unit vector is passed into the constructor.
    Plane(Vec3 position, Vec3 normal) : Geometry(position), normal(normal) {}

    std::optional<HitRecord> hit(const Ray& ray, float t_min, float t_max) const override;
    Vec3 normal_at(Vec3 point) const override;
};