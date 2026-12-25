#include "geometry.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <random>

Vec3 Vec3::random_unit(std::mt19937& rng) {
    std::uniform_real_distribution<float> height(-1.0f, 1.0f);
    std::uniform_real_distribution<float> angle(0.0f, 2.0f * std::numbers::pi_v<float>);

    const float z = height(rng);
    const float theta = angle(rng);
    const float radius = std::sqrt(1.0f - z * z);
    return Vec3(radius * std::cos(theta), radius * std::sin(theta), z);
}

Vec3 Vec3::diffuse(Vec3 normal, std::mt19937& rng) {
    const Vec3 unit_normal = Vec3::normalize(normal);
    const Vec3 direction = unit_normal + random_unit(rng);
    
    if (direction.length() < 1e-6f) {
        return unit_normal;
    }

    return Vec3::normalize(direction);
}

std::optional<Vec3> Vec3::refract(Vec3 direction, Vec3 normal, float eta_ratio) {
    const Vec3 unit_direction = Vec3::normalize(direction);
    const Vec3 unit_normal = Vec3::normalize(normal);
    const float cos_theta = std::min(1.0f, -unit_direction.dot(unit_normal));
    const Vec3 perpendicular = eta_ratio * (unit_direction + cos_theta * unit_normal);
    const float parallel_squared = 1.0f - perpendicular.dot(perpendicular);

    if (parallel_squared < 0.0f) {
        return std::nullopt;
    }

    return perpendicular - std::sqrt(parallel_squared) * unit_normal;
}

Ray::Ray(Vec3 origin, Vec3 direction)
    : origin(origin), direction(direction) {}

Vec3 Ray::at(float t) const {
    return origin + t * direction;
}

bool Ray::is_entering(Vec3 outward_normal) const {
    return direction.dot(outward_normal) <= 0.0f;
}

Vec3 HitRecord::facing_normal(const Ray& ray) const {
    return ray.is_entering(outward_normal) ? outward_normal : -outward_normal;
}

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

Vec3 Circle::random_point(std::mt19937& rng) const {
    std::uniform_real_distribution<float> area_fraction(0.0f, 1.0f);
    std::uniform_real_distribution<float> angle(0.0f, 2.0f * std::numbers::pi_v<float>);

    const Vec3 unit_normal = Vec3::normalize(normal);
    const Vec3 non_parallel_axis = std::abs(unit_normal.x) < 0.9f ? Vec3(1, 0, 0) : Vec3(0, 1, 0);
    const Vec3 tangent = Vec3::cross(unit_normal, non_parallel_axis).normalize();
    const Vec3 bitangent = Vec3::cross(unit_normal, tangent);

    const float distance = radius * std::sqrt(area_fraction(rng));
    const float theta = angle(rng);
    return position + distance * (std::cos(theta) * tangent + std::sin(theta) * bitangent);
}

std::optional<HitRecord> Circle::hit(const Ray& ray, float t_min, float t_max) const {
    auto hit = Plane::hit(ray, t_min, t_max);
    if (!hit) {
        return std::nullopt;
    }

    if (Vec3::distance(hit->point, position) <= radius) {
        return hit;
    } else {
        return std::nullopt;
    }
}

std::optional<HitRecord> Sphere::hit(const Ray& ray, float t_min, float t_max) const {
    const Vec3 offset = ray.origin - position;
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
    return (point - position) / radius;
}
