#include "scene.h"

#include <limits>
#include <utility>

Scene::Scene(float sky_brightness) : sky_brightness(sky_brightness) {}

void Scene::add(Object object) {
    objs_.push_back(std::move(object));
}

std::optional<HitRecord> Scene::closest_hit(const Ray& ray) const {
    std::optional<HitRecord> closest;
    float t_max = std::numeric_limits<float>::infinity();

    for (const Object& object : objs_) {
        if (const std::optional<HitRecord> record = object.geometry->hit(ray, 0.001f, t_max)) {
            closest = record;
            closest->object = &object;
            t_max = record->t;
        }
    }

    return closest;
}
