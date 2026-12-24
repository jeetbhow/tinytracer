#pragma once

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <random>
#include <thread>
#include <utility>

#include "camera.h"
#include "image.h"
#include "scene.h"

struct RenderSettings {
    size_t image_width = 640;
    size_t image_height = 360;
    unsigned short samples = 32;
    unsigned char max_bounces = 10;
    unsigned char num_threads = std::max(1u, std::thread::hardware_concurrency());
};

class Renderer {
public:
    Renderer(Camera camera, Scene scene, RenderSettings settings = {})
        : camera_(std::move(camera)), scene_(std::move(scene)), settings_(settings) {}

    Image render();

private:
    Vec3 trace(Ray ray, std::mt19937& rng);
    void render_rows(Image& image, std::atomic<int>& counter);

    Camera camera_;
    Scene scene_;
    RenderSettings settings_;
};
