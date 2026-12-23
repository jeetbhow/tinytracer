#include "scene.h"

#include <limits>
#include <utility>

Scene::Scene(Camera camera, float sky_brightness)
    : camera(std::move(camera)), sky_brightness(sky_brightness) {}

void Scene::add(Object object) {
    objs_.push_back(std::move(object));
}

void Scene::render(Image& image) {
    camera.capture(*this, image);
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

Vec3 Scene::sky_color(const Ray& ray) const {
    const float blend = 0.5f * (ray.direction.y + 1.0f);
    return sky_brightness * ((1.0f - blend) * Vec3(1, 1, 1) + blend * Vec3(0.5f, 0.7f, 1));
}
