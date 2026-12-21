#include "camera.h"

#include <cmath>
#include <stdexcept>

Camera::Camera(
    const Vec3& origin, 
    float aspect_ratio, 
    float viewport_height,
    float focal_length
) : origin_(origin),
    horizontal_(aspect_ratio * viewport_height, 0.0f, 0.0f),
    vertical_(0.0f, -viewport_height, 0.0f),
    top_left_(origin - horizontal_ / 2.0f - vertical_ / 2.0f - Vec3(0.0f, 0.0f, focal_length)) {
        if (!std::isfinite(aspect_ratio) || aspect_ratio <= 0.0f ||
        !std::isfinite(viewport_height) || viewport_height <= 0.0f ||
        !std::isfinite(focal_length) || focal_length <= 0.0f) {
        throw std::invalid_argument("Camera dimensions must be finite and positive");
    }
}

Ray Camera::get_ray(float u, float v) const {
    return Ray(origin_, top_left_ + u * horizontal_ + v * vertical_ - origin_);
}

static Vec3 surface_normal_color(const Vec3& normal) {
    return 0.5f * (normal + Vec3(1, 1, 1));
}

static Vec3 sky_color(const Ray& ray) {
    const float blend = 0.5f * (ray.direction.normalized().y + 1.0f);
    return (1.0f - blend) * Vec3(1, 1, 1) + blend * Vec3(0.5f, 0.7f, 1);
}

void Camera::capture(Image& image, const Scene& scene) const {
    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            const float u = (x + 0.5f) / image.width;
            const float v = (y + 0.5f) / image.height;
            const Ray ray = get_ray(u, v);

            const auto hits = scene.get_hits(ray);
            const Vec3 color = hits.empty() ? sky_color(ray) : surface_normal_color(hits.front().normal);

            image.set_pixel(x, y, color);
        }
    }
}
