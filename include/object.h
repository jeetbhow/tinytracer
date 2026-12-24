#pragma once

#include <memory>
#include <optional>
#include <random>

#include "material.h"
#include "ray.h"

class Object;

struct HitRecord {
    float t = 0.0f;
    Vec3 point;
    Vec3 outward_normal;
    const Object* object = nullptr;

    Vec3 facing_normal(const Ray& ray) const;
};

class Geometry {
public:
    Vec3 position;

    explicit Geometry(Vec3 position) : position(position) {}
    virtual ~Geometry() = default;
    virtual std::optional<HitRecord> hit(const Ray& ray, float t_min, float t_max) const = 0;
    virtual Vec3 normal_at(Vec3 point) const = 0;
};

class Sphere : public Geometry {
public:
    float radius;

    Sphere(Vec3 position, float radius) : Geometry(position), radius(radius) {}

    std::optional<HitRecord> hit(const Ray& ray, float t_min, float t_max) const override;
    Vec3 normal_at(Vec3 point) const override;
};

class Circle : public Geometry {
public:
    float radius;
    Vec3 normal;

    Circle(Vec3 position, float radius, Vec3 normal) 
        : Geometry(position), radius(radius), normal(normal) {}

    Vec3 random_point(std::mt19937& rng) const;

    std::optional<HitRecord> hit(const Ray& ray, float t_min, float t_max) const override;
    Vec3 normal_at(Vec3 point) const override;
};

class Object {
public:
    std::unique_ptr<Geometry> geometry;
    std::unique_ptr<const Material> material;
};