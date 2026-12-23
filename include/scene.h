#pragma once

#include <optional>
#include <vector>

#include "sphere.h"

class Scene {
public:
    float sky_brightness;

    explicit Scene(float sky_brightness = 1.0f);

    void add(const Sphere& sphere);
    std::optional<HitRecord> closest_hit(const Ray& ray) const;

private:
    std::vector<Sphere> spheres_;
};
