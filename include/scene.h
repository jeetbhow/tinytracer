#pragma once

#include <vector>

#include "sphere.h"

class Scene {
public:
    void add(const Sphere& sphere);
    // Returns hits in ascending order of t.
    std::vector<HitRecord> get_hits(const Ray& ray) const;

private:
    std::vector<Sphere> spheres_;
};
