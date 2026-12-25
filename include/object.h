#pragma once

#include <memory>

#include "geometry.h"
#include "material.h"

class Object {
public:
    std::unique_ptr<Geometry> geometry;
    std::unique_ptr<const Material> material;
};
