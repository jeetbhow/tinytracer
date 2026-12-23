#pragma once

#include <vector>

#include "sphere.h"

class Scene {
public:
    float sky_brightness;

    explicit Scene(float sky_brightness = 1.0f);

    void add(const Sphere& sphere);
    std::vector<HitRecord> get_hits(const Ray& ray) const;

private:
    std::vector<Sphere> spheres_;
};
