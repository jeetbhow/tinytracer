#include "camera.h"

#include <cmath>
#include <utility>

namespace {
    constexpr float glass_index = 1.5f;

    Vec3 sky_color(const Ray& ray, float brightness) {
        const float blend = 0.5f * (ray.direction.y + 1.0f);
        return brightness * ((1.0f - blend) * Vec3(1, 1, 1) + blend * Vec3(0.5f, 0.7f, 1));
    }

    float schlick_weight(float cosine) {
        return std::pow(1.0f - cosine, 5.0f);
    }

    float glass_reflectance(float cosine, float eta_ratio) {
        const float root = (1.0f - eta_ratio) / (1.0f + eta_ratio);
        const float base = root * root;
        return base + (1.0f - base) * schlick_weight(cosine);
    }

    Vec3 metal_reflectance(float cosine, const Vec3& albedo) {
        const Vec3 white(1.0f, 1.0f, 1.0f);
        return albedo + (white - albedo) * schlick_weight(cosine);
    }
}

Camera::Camera(
    Scene scene,
    const Vec3& origin,
    float aspect_ratio,
    float viewport_height,
    float focal_length,
    int samples,
    std::mt19937 generator
) : origin_(origin),
    horizontal_(aspect_ratio * viewport_height, 0.0f, 0.0f),
    vertical_(0.0f, -viewport_height, 0.0f),
    top_left_(origin - horizontal_ / 2.0f - vertical_ / 2.0f - Vec3(0.0f, 0.0f, focal_length)),
    samples_(samples),
    scene_(std::move(scene)),
    generator_(std::move(generator)) {}

Ray Camera::get_ray(float u, float v) const {
    const Vec3 direction = top_left_ + u * horizontal_ + v * vertical_ - origin_;
    return Ray(origin_, direction.normalized());
}

Vec3 Camera::glass_direction(const Vec3& direction, const Vec3& normal, bool entering) {
    const float eta_ratio = entering ? 1.0f / glass_index : glass_index;
    const auto refracted = Vec3::refract(direction, normal, eta_ratio);

    if (!refracted) {
        return Vec3::reflect(direction, normal);
    }

    const float air_side_cosine = entering ? -direction.dot(normal)
                                           : -refracted->dot(normal);

    std::uniform_real_distribution<float> chance(0.0f, 1.0f);

    if (chance(generator_) < glass_reflectance(air_side_cosine, eta_ratio)) {
        return Vec3::reflect(direction, normal);
    }

    return *refracted;
}

Ray Camera::scatter(const Ray& ray, const HitRecord& hit, Vec3& attenuation) {
    const bool entering = ray.direction.dot(hit.outward_normal) <= 0.0f;
    const Vec3 normal = entering ? hit.outward_normal : -hit.outward_normal;

    Vec3 direction;
    Vec3 tint = hit.albedo;
    switch (hit.material) {
        case Material::Metal: {
            const float cosine = -ray.direction.dot(normal);
            tint = metal_reflectance(cosine, hit.albedo);
            direction = Vec3::reflect(ray.direction, normal);
            break;
        }
        case Material::Glass: {
            direction = glass_direction(ray.direction, normal, entering);
            break;
        }
        case Material::Diffuse: {
            direction = Vec3::diffuse(normal, generator_);
            break;
        }
        case Material::Emissive: {
            break;
        }
    }

    attenuation *= tint;
    return Ray(hit.point, direction);
}

Vec3 Camera::trace(Ray ray, int max_bounces) {
    Vec3 attenuation(1.0f, 1.0f, 1.0f);
    for (int bounce = 0; bounce <= max_bounces; ++bounce) {
        const auto hits = scene_.get_hits(ray);
        if (hits.empty()) {
            return attenuation * sky_color(ray, scene_.sky_brightness);
        }

        const HitRecord& hit = hits.front();
        if (hit.material == Material::Emissive) {
            return attenuation * hit.albedo;
        }

        ray = scatter(ray, hit, attenuation);
    }

    return Vec3{};
}

void Camera::capture(Image& image) {
    std::uniform_real_distribution<float> offset(-0.5f, 0.5f);
    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            Vec3 color;
            for (int sample = 0; sample < samples_; ++sample) {
                const float u = (x + 0.5f + offset(generator_)) / image.width;
                const float v = (y + 0.5f + offset(generator_)) / image.height;
                color += trace(get_ray(u, v));
            }
            image.set_pixel(x, y, color / static_cast<float>(samples_));
        }
    }
}
