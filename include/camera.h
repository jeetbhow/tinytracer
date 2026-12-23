#pragma once

#include <random>
#include <utility>

#include "image.h"
#include "object.h"
#include "ray.h"

class Scene;

class Camera {
public:
    Vec3 position;
    Vec3 look_at{0, 0, -3};
    float fov = 90.0f;
    unsigned short samples = 32;
    unsigned char max_bounces = 10;
    float aperture_radius = 0.0f;
    float focus_distance = 1.0f;

    explicit Camera(std::mt19937 rng = std::mt19937(std::random_device{}())) : rng_(std::move(rng)) {}

    void capture(const Scene& scene, Image& image);

private:
    static constexpr Vec3 WORLD_UP = Vec3{0, 1, 0};

    void init_viewport(float aspect_ratio);
    Ray get_ray(float u, float v);
    Vec3 trace(const Scene& scene, Ray ray);

    Circle aperture_{Vec3{}, 0.0f, Vec3{}};
    Vec3 forward_;
    Vec3 right_;
    Vec3 down_;
    Vec3 top_left_;
    std::mt19937 rng_;
};
