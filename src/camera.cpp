#include "camera.h"

#include <cmath>
#include <numbers>
#include <optional>
#include <utility>

#include "scene.h"

Camera::Camera(
    Vec3 position,
    Vec3 look_at,
    float fov,
    unsigned short samples,
    unsigned char max_bounces,
    std::mt19937 rng
) : position(position),
    look_at(look_at),
    fov(fov),
    samples(samples),
    max_bounces(max_bounces),
    rng_(std::move(rng)) {}

void Camera::capture(const Scene& scene, Image& image) {
    init_viewport(static_cast<float>(image.width) / image.height);

    std::uniform_real_distribution<float> offset(-0.5f, 0.5f);
    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            Vec3 color;
            for (int sample = 0; sample < samples; ++sample) {
                const float u = (x + 0.5f + offset(rng_)) / image.width;
                const float v = (y + 0.5f + offset(rng_)) / image.height;
                color += trace(scene, get_ray(u, v));
            }
            image.set_pixel(x, y, color / static_cast<float>(samples));
        }
    }
}

void Camera::init_viewport(float aspect_ratio) {
    const float radians = fov * std::numbers::pi_v<float> / 180.0f;
    const float viewport_height = 2.0f * FOCAL_LENGTH * std::tan(radians / 2.0f);
    
    // Coordinate frame setup
    forward_ = Vec3::normalize(look_at - position);
    right_ = (aspect_ratio * viewport_height) * Vec3::cross(forward_, WORLD_UP).normalize();
    down_ = -viewport_height * Vec3::cross(right_, forward_).normalize();
    top_left_ = position + FOCAL_LENGTH * forward_ - right_ / 2.0f - down_ / 2.0f;
}

Ray Camera::get_ray(float u, float v) const {
    const Vec3 direction = top_left_ + u * right_ + v * down_ - position;
    return Ray(position, Vec3::normalize(direction));
}

Vec3 Camera::trace(const Scene& scene, Ray ray) {
    Vec3 attenuation(1.0f, 1.0f, 1.0f);
    for (int bounce = 0; bounce <= max_bounces; ++bounce) {
        const std::optional<HitRecord> hit = scene.closest_hit(ray);
        if (!hit) {
            return attenuation * scene.sky_color(ray);
        }
        const Scattering scattering = hit->object->material->scatter(ScatterInput{ray, *hit, rng_});
        attenuation *= scattering.tint;
        if (!scattering.ray) {
            return attenuation;
        }
        ray = *scattering.ray;
    }
    return Vec3{};
}
