#include "camera.h"

#include <cmath>
#include <numbers>
#include <optional>
#include <utility>

#include "scene.h"

namespace {
    constexpr float glass_index = 1.5f;

    Vec3 sky_color(const Ray& ray, float brightness);
    Vec3 metal_reflectance(float cosine, Vec3 albedo);
    float glass_reflectance(float cosine, float eta_ratio);
    float schlick_weight(float cosine);
}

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
            return attenuation * sky_color(ray, scene.sky_brightness);
        }
        if (hit->object->material.type == Material::Type::Emissive) {
            return attenuation * hit->object->albedo;
        }
        ray = scatter(ray, *hit, attenuation);
    }
    return Vec3{};
}

Ray Camera::scatter(const Ray& ray, const HitRecord& hit, Vec3& attenuation) {
    const bool entering = ray.direction.dot(hit.outward_normal) <= 0.0f;
    const Vec3 normal = entering ? hit.outward_normal : -hit.outward_normal;

    Vec3 direction;
    Vec3 tint = hit.object->albedo;
    switch (hit.object->material.type) {
        case Material::Type::Metal: {
            const float cosine = -ray.direction.dot(normal);
            tint = metal_reflectance(cosine, hit.object->albedo);
            direction = Vec3::reflect(ray.direction, normal);
            break;
        }
        case Material::Type::Glass: {
            direction = glass_direction(ray.direction, normal, entering);
            break;
        }
        case Material::Type::Diffuse: {
            direction = Vec3::diffuse(normal, rng_);
            break;
        }
        case Material::Type::Emissive: {
            break;
        }
    }
    
    attenuation *= tint;
    return Ray(hit.point, direction);
}

Vec3 Camera::glass_direction(Vec3 direction, Vec3 normal, bool entering) {
    const float eta_ratio = entering ? 1.0f / glass_index : glass_index;
    const std::optional<Vec3> refracted = Vec3::refract(direction, normal, eta_ratio);

    if (!refracted) {
        return Vec3::reflect(direction, normal);
    }

    const float air_side_cosine = entering ? -direction.dot(normal)
                                           : -refracted->dot(normal);

    std::uniform_real_distribution<float> chance(0.0f, 1.0f);

    if (chance(rng_) < glass_reflectance(air_side_cosine, eta_ratio)) {
        return Vec3::reflect(direction, normal);
    }

    return *refracted;
}

namespace {
    Vec3 sky_color(const Ray& ray, float brightness) {
        const float blend = 0.5f * (ray.direction.y + 1.0f);
        return brightness * ((1.0f - blend) * Vec3(1, 1, 1) + blend * Vec3(0.5f, 0.7f, 1));
    }

    Vec3 metal_reflectance(float cosine, Vec3 albedo) {
        const Vec3 white(1.0f, 1.0f, 1.0f);
        return albedo + (white - albedo) * schlick_weight(cosine);
    }

    float glass_reflectance(float cosine, float eta_ratio) {
        const float root = (1.0f - eta_ratio) / (1.0f + eta_ratio);
        const float base = root * root;
        return base + (1.0f - base) * schlick_weight(cosine);
    }

    float schlick_weight(float cosine) {
        return std::pow(1.0f - cosine, 5.0f);
    }
}
