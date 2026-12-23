#pragma once

#include <optional>
#include <vector>

#include "camera.h"
#include "image.h"
#include "object.h"

class Scene {
public:
    Camera camera;
    float sky_brightness;

    explicit Scene(Camera camera = Camera{}, float sky_brightness = 1.0f);

    void add(Object object);
    void render(Image& image);
    std::optional<HitRecord> closest_hit(const Ray& ray) const;
    Vec3 sky_color(const Ray& ray) const;

private:
    std::vector<Object> objs_;
};
