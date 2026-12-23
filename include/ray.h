#pragma once

#include "vec3.h"

struct Ray {
    Vec3 origin;
    Vec3 direction;

    Ray(Vec3 origin, Vec3 direction);

    Vec3 at(float t) const;
};
