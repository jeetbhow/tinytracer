#pragma once

#include <random>
#include <utility>

#include "camera.h"
#include "image.h"
#include "scene.h"

class Renderer {
public:
    float sky_brightness = 1.0f;
    unsigned short samples = 32;
    unsigned char max_bounces = 10;

    Renderer(Camera camera, Scene scene) : camera_(std::move(camera)), scene_(std::move(scene)) {}

    void render(Image& image);

private:
    Vec3 trace(Ray ray);
    Vec3 sky_color(const Ray& ray) const;

    std::mt19937 rng_{std::random_device{}()};
    Camera camera_;
    Scene scene_;
};
