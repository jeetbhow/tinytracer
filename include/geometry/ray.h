#pragma once

#include "geometry/vec3.h"

struct Ray {
    Vec3 origin;
    Vec3 direction;

    Ray(Vec3 origin, Vec3 direction);

    Vec3 at(float t) const;
    bool is_entering(Vec3 outward_normal) const;
};
