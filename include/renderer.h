#pragma once

#include <random>
#include <utility>

#include "camera.h"
#include "image.h"
#include "scene.h"

struct RenderSettings {
    unsigned short samples = 32;
    unsigned char max_bounces = 10;
};

class Renderer {
public:
    Renderer(Camera camera, Scene scene, RenderSettings settings = {})
        : camera_(std::move(camera)), scene_(std::move(scene)), settings_(settings) {}

    void render(Image& image);

private:
    Vec3 trace(Ray ray);

    std::mt19937 rng_{std::random_device{}()};
    Camera camera_;
    Scene scene_;
    RenderSettings settings_;
};
