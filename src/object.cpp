#include "object.h"

#include <cmath>

Vec3 HitRecord::facing_normal(const Ray& ray) const {
    return ray.is_entering(outward_normal) ? outward_normal : -outward_normal;
}

Sphere::Sphere(Vec3 center, float radius) : center(center), radius(radius) {}

std::optional<HitRecord> Sphere::hit(const Ray& ray, float t_min, float t_max) const {
    const Vec3 offset = ray.origin - center;
    const float a = ray.direction.dot(ray.direction);
    const float half_b = offset.dot(ray.direction);
    const float c = offset.dot(offset) - radius * radius;
    const float discriminant = half_b * half_b - a * c;
    
    if (discriminant < 0.0f) {
        return std::nullopt;
    }

    const float root = std::sqrt(discriminant);
    float candidate = (-half_b - root) / a;
    
    if (candidate < t_min || candidate > t_max) {
        candidate = (-half_b + root) / a;
        if (candidate < t_min || candidate > t_max) {
            return std::nullopt;
        }
    }

    const Vec3 point = ray.at(candidate);
    return HitRecord{candidate, point, normal_at(point)};
}

Vec3 Sphere::normal_at(Vec3 point) const {
    return (point - center) / radius;
}
