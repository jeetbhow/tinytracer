#include "geometry/vec3.h"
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
