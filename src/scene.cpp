#include "scene.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

Scene::Scene(float sky_brightness) : sky_brightness(sky_brightness) {
    if (!std::isfinite(sky_brightness) || sky_brightness < 0.0f) {
        throw std::invalid_argument("Sky brightness must be finite and non-negative");
    }
}

void Scene::add(const Sphere& sphere) {
    spheres_.push_back(sphere);
}

std::vector<HitRecord> Scene::get_hits(const Ray& ray) const {
    std::vector<HitRecord> hits;
    
    for (const Sphere& sphere : spheres_) {
        if (const auto record = sphere.hit(ray, 0.001f, std::numeric_limits<float>::infinity())) {
            hits.push_back(*record);
        }
    }

    std::ranges::sort(hits, {}, &HitRecord::t);
    return hits;
}
