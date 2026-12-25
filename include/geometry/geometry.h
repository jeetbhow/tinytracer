#pragma once

#include <optional>

#include "geometry/hit_record.h"
#include "geometry/ray.h"
#include "geometry/vec3.h"

class Geometry {
public:
    Vec3 position;

    explicit Geometry(Vec3 position) : position(position) {}
    virtual ~Geometry() = default;
    virtual std::optional<HitRecord> hit(const Ray& ray, float t_min, float t_max) const = 0;
    virtual Vec3 normal_at(Vec3 point) const = 0;
};
