#pragma once

#include <memory>
#include <optional>

#include "geometry.h"
#include "material.h"

class Object {
public:
    std::unique_ptr<Geometry> geometry;
    // Null if the object does not scatter light.
    std::unique_ptr<const Material> material;
    std::optional<Vec3> emission = std::nullopt;
};
