#include "geometry/plane.h"

#include <optional>

std::optional<HitRecord> Plane::hit(const Ray &ray, float t_min, float t_max) const {
    Vec3 oc = ray.origin - position;
    float numerator = oc.dot(normal);
    float denominator = normal.dot(ray.direction);

    if (denominator == 0.0f) {
        return std::nullopt;
    }

    float t = -(numerator / denominator);
    
    if (t >= t_min && t <= t_max) {
        return HitRecord{ t, ray.at(t), normal  };
    }

    return std::nullopt;
}

// A plane has a constant normal.
Vec3 Plane::normal_at(Vec3) const {
    return normal;
}