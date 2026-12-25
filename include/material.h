#pragma once

#include <optional>
#include <random>

#include "geometry/ray.h"

struct HitRecord;

struct ScatterInput {
    const Ray& ray;
    const HitRecord& hit;
    std::mt19937& rng;
};

struct Scattering {
    Vec3 tint;
    std::optional<Ray> ray;
};

class Material {
public:
    virtual ~Material() = default;
    virtual Scattering scatter(const ScatterInput& input) const = 0;

protected:
    static float schlick_weight(float cosine);
};

class Diffuse : public Material {
public:
    Vec3 albedo;

    explicit Diffuse(Vec3 albedo) : albedo(albedo) {}

    Scattering scatter(const ScatterInput& input) const override;
};

class Metal : public Material {
public:
    Vec3 albedo;

    explicit Metal(Vec3 albedo) : albedo(albedo) {}

    Scattering scatter(const ScatterInput& input) const override;
};

class Glass : public Material {
public:
    Vec3 albedo;
    float refractive_index;

    explicit Glass(Vec3 albedo, float refractive_index = 1.5f) : albedo(albedo), refractive_index(refractive_index) {}

    Scattering scatter(const ScatterInput& input) const override;
};

class Emissive : public Material {
public:
    Vec3 radiance;

    explicit Emissive(Vec3 radiance) : radiance(radiance) {}

    Scattering scatter(const ScatterInput& input) const override;
};
