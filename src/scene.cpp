#include "scene.h"

#include <utility>

void Scene::add(Object object) {
    objects_.push_back(std::move(object));
}

std::optional<HitRecord> Scene::closest_hit(const Ray& ray) const {
    std::optional<HitRecord> closest;

    for (const Object& object : objects_) {
        const auto  hit = object.geometry->hit(ray);
        if (hit && (!closest || hit->t <= closest->t)) {
            closest = hit;
            closest->object = &object;
        }
    }

    return closest;
}

Vec3 Scene::sky_color(const Ray& ray) const {
    const float blend = 0.5f * (ray.direction.y + 1.0f);
    return sky_brightness * ((1.0f - blend) * Vec3(1, 1, 1) + blend * Vec3(0.5f, 0.7f, 1));
}
