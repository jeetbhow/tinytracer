#pragma once

#include <optional>
#include <vector>

#include "object.h"

class Scene {
public:
    float sky_brightness;

    explicit Scene(float sky_brightness = 1.0f) : sky_brightness(sky_brightness) {}

    void add(Object object);
    std::optional<HitRecord> closest_hit(const Ray& ray) const;
    Vec3 sky_color(const Ray& ray) const;

private:
    std::vector<Object> objects_;
};
