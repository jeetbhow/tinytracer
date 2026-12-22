#include "camera.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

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
    generator_(std::move(generator)) {
    if (
        !std::isfinite(aspect_ratio) || aspect_ratio <= 0.0f ||
        !std::isfinite(viewport_height) || viewport_height <= 0.0f ||
        !std::isfinite(focal_length) || focal_length <= 0.0f
    ) {
        throw std::invalid_argument("Camera dimensions must be finite and positive");
    }

    if (samples_ <= 0) {
        throw std::invalid_argument("Camera sample count must be positive");
    }
}

Ray Camera::get_ray(float u, float v) const {
    return Ray(origin_, top_left_ + u * horizontal_ + v * vertical_ - origin_);
}

static Vec3 sky_color(const Ray& ray) {
    const float blend = 0.5f * (ray.direction.normalized().y + 1.0f);
    return (1.0f - blend) * Vec3(1, 1, 1) + blend * Vec3(0.5f, 0.7f, 1);
}

// Schlick's approximation of the fraction of light reflected by a dielectric.
static float reflectance(float cosine, float eta_ratio) {
    const float root = (1.0f - eta_ratio) / (1.0f + eta_ratio);
    const float base = root * root;
    return base + (1.0f - base) * std::pow(1.0f - cosine, 5.0f);
}

// Schlick's approximation for metals, where the albedo is the head-on reflectance.
// Reflections brighten toward white at grazing angles.
static Vec3 metal_reflectance(float cosine, const Vec3& albedo) {
    const Vec3 white(1.0f, 1.0f, 1.0f);
    return albedo + (white - albedo) * std::pow(1.0f - cosine, 5.0f);
}

Vec3 Camera::glass_direction(const Vec3& direction, const Vec3& normal, bool entering) {
    constexpr float glass_index = 1.5f;
    const float eta_ratio = entering ? 1.0f / glass_index : glass_index;
    const auto refracted = Vec3::refract(direction, normal, eta_ratio);

    if (!refracted) {
        return Vec3::reflect(direction, normal);
    }

    // Schlick needs the angle on the air side of the surface.
    const float cosine = entering ? -direction.normalized().dot(normal.normalized())
                                  : -refracted->dot(normal.normalized());
                                  
    std::uniform_real_distribution<float> chance(0.0f, 1.0f);

    if (chance(generator_) < reflectance(cosine, eta_ratio)) {
        return Vec3::reflect(direction, normal);
    }

    return *refracted;
}

Vec3 Camera::scatter(const Ray& ray, int max_bounces) {
    Ray current_ray = ray;
    Vec3 attenuation(1.0f, 1.0f, 1.0f);

    while (true) {
        const auto hits = scene_.get_hits(current_ray);
        
        if (hits.empty()) {
            return attenuation * sky_color(current_ray);
        }

        if (max_bounces <= 0) {
            return Vec3();
        }

        const HitRecord& hit = hits.front();
        const bool entering = current_ray.direction.dot(hit.normal) <= 0.0f;
        const Vec3 normal = entering ? hit.normal : -hit.normal;
       
        Vec3 direction;
        Vec3 tint = hit.albedo;
        switch (hit.material) {
            case Metal: {
                const float cosine = -current_ray.direction.normalized().dot(normal.normalized());
                tint = metal_reflectance(std::clamp(cosine, 0.0f, 1.0f), hit.albedo);
                direction = Vec3::reflect(current_ray.direction, normal);
                break;
            }
            case Glass:
                direction = glass_direction(current_ray.direction, normal, entering);
                break;
            case Diffuse:
                direction = Vec3::diffuse(normal, generator_);
                break;
        }

        current_ray = Ray(hit.point, direction);
        attenuation *= tint;
        --max_bounces;
    }
}

void Camera::capture(Image& image) {
    std::uniform_real_distribution<float> offset(-0.5f, 0.5f);
    
    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            Vec3 color;
            
            for (int sample = 0; sample < samples_; ++sample) {
                const float u = (x + 0.5f + offset(generator_)) / image.width;
                const float v = (y + 0.5f + offset(generator_)) / image.height;
                const Ray ray = get_ray(u, v);
                
                color += scatter(ray);
            }

            image.set_pixel(x, y, color / static_cast<float>(samples_));
        }
    }
}
