#pragma once

#include <random>

#include "geometry/circle.h"
#include "geometry/ray.h"

class Camera {
public:
    Vec3 position;
    Vec3 look_at{0, 0, -3};
    float fov = 90.0f;
    float aperture_radius = 0.0f;
    float focus_distance = 1.0f;

    void update_viewport(float aspect_ratio);
    Ray get_ray(float u, float v, std::mt19937& rng) const;

private:
    static constexpr Vec3 WORLD_UP = Vec3{0, 1, 0};

    Circle aperture_{Vec3{}, 0.0f, Vec3{}};
    Vec3 right_;
    Vec3 down_;
    Vec3 top_left_;
};
