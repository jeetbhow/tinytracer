#pragma once

#include <memory>
#include <optional>

#include "ray.h"

class Object;

struct Material {
    enum class Type { Diffuse, Metal, Glass, Emissive };
    Type type;
};

struct HitRecord {
    float t = 0.0f;
    Vec3 point;
    Vec3 outward_normal;
    const Object* object = nullptr;
};

class Geometry {
public:
    virtual ~Geometry() = default;
    virtual std::optional<HitRecord> hit(const Ray& ray, float t_min, float t_max) const = 0;
    virtual Vec3 normal_at(Vec3 point) const = 0;
};

class Sphere : public Geometry {
public:
    Vec3 center;
    float radius;

    Sphere(Vec3 center, float radius);

    std::optional<HitRecord> hit(const Ray& ray, float t_min, float t_max) const override;
    Vec3 normal_at(Vec3 point) const override;
};

class Object {
public:
    std::unique_ptr<Geometry> geometry;
    Material material;
    Vec3 albedo;
};