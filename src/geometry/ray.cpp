#include "geometry/ray.h"

Ray::Ray(Vec3 origin, Vec3 direction)
    : origin(origin), direction(direction) {}

Vec3 Ray::at(float t) const {
    return origin + t * direction;
}

bool Ray::is_entering(Vec3 outward_normal) const {
    return direction.dot(outward_normal) <= 0.0f;
}
