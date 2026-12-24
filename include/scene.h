#pragma once

#include <optional>
#include <vector>

#include "object.h"

class Scene {
public:
    void add(Object object);
    std::optional<HitRecord> closest_hit(const Ray& ray) const;

private:
    std::vector<Object> objs_;
};
