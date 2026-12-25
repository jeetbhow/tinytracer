#include "geometry/hit_record.h"

Vec3 HitRecord::facing_normal(const Ray& ray) const {
    return ray.is_entering(outward_normal) ? outward_normal : -outward_normal;
}
