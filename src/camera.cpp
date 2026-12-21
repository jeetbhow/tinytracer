#include "camera.h"

#include <cmath>
#include <stdexcept>

Camera::Camera(
    const Vec3& origin, 
    float aspect_ratio, 
    float viewport_height,
    float focal_length,
    int samples
) : origin_(origin),
    horizontal_(aspect_ratio * viewport_height, 0.0f, 0.0f),
    vertical_(0.0f, -viewport_height, 0.0f),
    top_left_(origin - horizontal_ / 2.0f - vertical_ / 2.0f - Vec3(0.0f, 0.0f, focal_length)),
    samples_(samples) {
        if (!std::isfinite(aspect_ratio) || aspect_ratio <= 0.0f ||
        !std::isfinite(viewport_height) || viewport_height <= 0.0f ||
        !std::isfinite(focal_length) || focal_length <= 0.0f) {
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

Vec3 Camera::scatter(const Ray& ray, const Scene& scene, std::mt19937& generator, int max_bounces) const {
    Ray current_ray = ray;
    float attenuation = 1.0f;

    while (true) {
        const auto hits = scene.get_hits(current_ray);
        
        if (hits.empty()) {
            return attenuation * sky_color(current_ray);
        }

        if (max_bounces <= 0) {
            return Vec3();
        }

        const HitRecord& hit = hits.front();
        const Vec3 normal = current_ray.direction.dot(hit.normal) > 0.0f ? -hit.normal : hit.normal;
        current_ray = Ray(hit.point, Vec3::diffuse(normal, generator));
        
        attenuation *= 0.5f;
        --max_bounces;
    }
}

void Camera::capture(Image& image, const Scene& scene) const {
    std::mt19937 generator(std::random_device{}());
    std::uniform_real_distribution<float> offset(-0.5f, 0.5f);
    
    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            Vec3 color;
            
            for (int sample = 0; sample < samples_; ++sample) {
                const float u = (x + 0.5f + offset(generator)) / image.width;
                const float v = (y + 0.5f + offset(generator)) / image.height;
                const Ray ray = get_ray(u, v);
                
                color += scatter(ray, scene, generator);
            }

            image.set_pixel(x, y, color / static_cast<float>(samples_));
        }
    }
}
