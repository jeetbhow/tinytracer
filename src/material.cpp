#include "material.h"

#include <cmath>

#include "object.h"

float Material::schlick_weight(float cosine) {
    return std::pow(1.0f - cosine, 5.0f);
}

Scattering Diffuse::scatter(const ScatterInput& input) const {
    const Vec3 direction = Vec3::diffuse(input.hit.facing_normal(input.ray), input.rng);
    return Scattering{albedo, Ray(input.hit.point, direction)};
}

Scattering Metal::scatter(const ScatterInput& input) const {
    const Vec3 normal = input.hit.facing_normal(input.ray);
    const float cosine = -input.ray.direction.dot(normal);
    const Vec3 white(1.0f, 1.0f, 1.0f);
    const Vec3 tint = albedo + (white - albedo) * schlick_weight(cosine);
    return Scattering{tint, Ray(input.hit.point, Vec3::reflect(input.ray.direction, normal))};
}

Scattering Glass::scatter(const ScatterInput& input) const {
    const Vec3 incoming = input.ray.direction;
    const Vec3 normal = input.hit.facing_normal(input.ray);
    const bool entering = input.ray.is_entering(input.hit.outward_normal);
    const float eta_ratio = entering ? 1.0f / refractive_index : refractive_index;

    const Vec3 reflected = Vec3::reflect(incoming, normal);
    const std::optional<Vec3> refracted = Vec3::refract(incoming, normal, eta_ratio);
    if (!refracted) {
        return Scattering{albedo, Ray(input.hit.point, reflected)};
    }

    const float air_side_cosine = entering ? -incoming.dot(normal) : -refracted->dot(normal);
    const float root = (1.0f - eta_ratio) / (1.0f + eta_ratio);
    const float base_reflectance = root * root;
    const float reflectance = base_reflectance + (1.0f - base_reflectance) * schlick_weight(air_side_cosine);

    std::uniform_real_distribution<float> chance(0.0f, 1.0f);
    const Vec3 direction = chance(input.rng) < reflectance ? reflected : *refracted;
    return Scattering{albedo, Ray(input.hit.point, direction)};
}

Scattering Emissive::scatter(const ScatterInput&) const {
    return Scattering{radiance, std::nullopt};
}
