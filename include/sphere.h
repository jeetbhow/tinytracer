#pragma once

#include <optional>

#include "ray.h"

enum class Material {
    Diffuse,
    Metal,
    Glass,
    Emissive,
};

struct HitRecord {
    float t = 0.0f;
    Vec3 point;
    Vec3 normal; // Always unit length, pointing outward.
    Material material = Material::Diffuse;
    Vec3 albedo;
};

struct Sphere {
    Vec3 center;
    float radius;
    Material material;
    Vec3 albedo;

    Sphere(const Vec3& center, float radius, Material material, Vec3 albedo);

    std::optional<HitRecord> hit(const Ray& ray, float t_min, float t_max) const;
    Vec3 normal_at(const Vec3& point) const;
};
