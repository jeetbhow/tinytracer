#pragma once

#include <random>
#include <utility>

#include "camera.h"
#include "image.h"
#include "scene.h"

class Renderer {
public:
    unsigned short samples = 32;
    unsigned char max_bounces = 10;

    Renderer(Camera camera, Scene scene) : camera_(std::move(camera)), scene_(std::move(scene)) {}

    void render(Image& image);

private:
    Vec3 trace(Ray ray);

    std::mt19937 rng_{std::random_device{}()};
    Camera camera_;
    Scene scene_;
};
