#pragma once

#include <random>

#include "image.h"
#include "ray.h"
#include "scene.h"

class Camera {
public:
    Camera(
        Scene scene = Scene(),
        const Vec3& origin = Vec3(), 
        float aspect_ratio = 16.0f / 9.0f,
        float viewport_height = 2.0f, 
        float focal_length = 1.0f,
        int samples = 32,
        std::mt19937 generator = std::mt19937(std::random_device{}())
    );

    // u and v range from zero to one, starting at the top-left corner.
    Ray get_ray(float u, float v) const;
    // Follows a ray onward from its first hit, scattering at most max_bounces times.
    Vec3 scatter(Ray ray, HitRecord hit, int max_bounces = 10);
    void capture(Image& image);

private:
    Vec3 glass_direction(const Vec3& direction, const Vec3& normal, bool entering);

    Vec3 origin_;
    Vec3 horizontal_;
    Vec3 vertical_;
    Vec3 top_left_;
    int samples_;
    Scene scene_;
    std::mt19937 generator_;
};
