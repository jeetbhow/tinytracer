#include "sphere.h"

#include <cmath>
#include <stdexcept>

Sphere::Sphere(const Vec3& center, float radius, Material material, Vec3 albedo)
    : center(center), radius(radius), material(material), albedo(albedo) {
    if (!std::isfinite(radius) || radius <= 0.0f) {
        throw std::invalid_argument("Sphere radius must be finite and positive");
    }
}

std::optional<HitRecord> Sphere::hit(const Ray& ray, float t_min, float t_max) const {
    const Vec3 offset = ray.origin - center;
    const float a = ray.direction.dot(ray.direction);
    
    if (a == 0.0f) {
        return std::nullopt;
    }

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
    return HitRecord{candidate, point, normal_at(point), material, albedo};
}

Vec3 Sphere::normal_at(const Vec3& point) const {
    return (point - center) / radius;
}
