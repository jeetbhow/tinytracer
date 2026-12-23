#pragma once

#include <random>

#include "image.h"
#include "ray.h"
#include "scene.h"

class Camera {
public:
    Vec3 position;
    float aspect_ratio;
    float fov;
    unsigned short samples;
    unsigned char max_bounces;

    Camera(
        Scene scene = Scene(),
        const Vec3& position = Vec3(), 
        float aspect_ratio = 16.0f / 9.0f,
        float fov = 90.0f,
        unsigned short samples = 32,
        unsigned char max_bounces = 10,
        std::mt19937 rng = std::mt19937(std::random_device{}())
    );

    void capture(Image& image);

private:
    static constexpr float FOCAL_LENGTH = 1.0f;

    void init_viewport();
    Ray get_ray(float u, float v) const;
    Vec3 trace(Ray ray);
    Ray scatter(const Ray& ray, const HitRecord& hit, Vec3& attenuation);
    Vec3 glass_direction(const Vec3& direction, const Vec3& normal, bool entering);

    Vec3 horizontal_;
    Vec3 vertical_;
    Vec3 top_left_;
    Scene scene_;
    std::mt19937 rng_;
};
