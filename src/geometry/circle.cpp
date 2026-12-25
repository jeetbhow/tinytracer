#include "geometry/circle.h"
#include "geometry/vec3.h"

#include <cmath>
#include <numbers>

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
