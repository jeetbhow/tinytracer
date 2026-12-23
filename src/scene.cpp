#include "scene.h"

#include <limits>

Scene::Scene(float sky_brightness) : sky_brightness(sky_brightness) {}

void Scene::add(const Sphere& sphere) {
    spheres_.push_back(sphere);
}

std::optional<HitRecord> Scene::closest_hit(const Ray& ray) const {
    std::optional<HitRecord> closest;
    float t_max = std::numeric_limits<float>::infinity();

    for (const Sphere& sphere : spheres_) {
        if (const std::optional<HitRecord> record = sphere.hit(ray, 0.001f, t_max)) {
            closest = record;
            t_max = record->t;
        }
    }

    return closest;
}
