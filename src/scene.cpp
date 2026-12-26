#include "scene.h"

#include <utility>

void Scene::add(Object object) {
    objects_.push_back(std::move(object));
}

std::tuple<const Object*, HitRecord> Scene::get_closest_hit(const Ray& ray) const {
    const Object* closest_object = nullptr;
    HitRecord closest_hit;

    for (const Object& object : objects_) {
        const auto hit = object.geometry->hit(ray);
        if (hit && (!closest_object || hit->t <= closest_hit.t)) {
            closest_hit = *hit;
            closest_object = &object;
        }
    }

    return {closest_object, closest_hit};
}

Vec3 Scene::sky_color(const Ray& ray) const {
    const float blend = 0.5f * (ray.direction.y + 1.0f);
    return sky_brightness * ((1.0f - blend) * Vec3(1, 1, 1) + blend * Vec3(0.5f, 0.7f, 1));
}
