#pragma once

#include <tuple>
#include <vector>

#include "object.h"

class Scene {
public:
    float sky_brightness;

    explicit Scene(float sky_brightness = 1.0f) : sky_brightness(sky_brightness) {}

    void add(Object object);
    // The object is null if the ray hits nothing.
    std::tuple<const Object*, HitRecord> get_closest_hit(const Ray& ray) const;
    Vec3 sky_color(const Ray& ray) const;

private:
    std::vector<Object> objects_;
};
