#pragma once

#include <random>

#include "image.h"
#include "ray.h"

class Scene;
struct HitRecord;

class Camera {
public:
    Vec3 position;
    Vec3 look_at;
    float fov;
    unsigned short samples;
    unsigned char max_bounces;

    explicit Camera(
        Vec3 position = Vec3{},
        Vec3 look_at = Vec3{0, 0, -3},
        float fov = 90.0f,
        unsigned short samples = 32,
        unsigned char max_bounces = 10,
        std::mt19937 rng = std::mt19937(std::random_device{}())
    );

    void capture(const Scene& scene, Image& image);

private:
    static constexpr float FOCAL_LENGTH = 1.0f;
    static constexpr Vec3 WORLD_UP = Vec3{0, 1, 0};

    void init_viewport(float aspect_ratio);
    Ray get_ray(float u, float v) const;
    Vec3 trace(const Scene& scene, Ray ray);
    Ray scatter(const Ray& ray, const HitRecord& hit, Vec3& attenuation);
    Vec3 glass_direction(Vec3 direction, Vec3 normal, bool entering);

    Vec3 forward_;
    Vec3 right_;
    Vec3 down_;
    Vec3 top_left_;
    std::mt19937 rng_;
};
