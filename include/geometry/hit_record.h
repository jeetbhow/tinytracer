#pragma once

#include "geometry/ray.h"
#include "geometry/vec3.h"

class Object;

struct HitRecord {
    float t = 0.0f;
    Vec3 point;
    Vec3 outward_normal;
    const Object* object = nullptr;

    Vec3 facing_normal(const Ray& ray) const;
};
