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
    vertical_(0.0f, viewport_height, 0.0f),
    lower_left_(origin - horizontal_ / 2.0f - vertical_ / 2.0f - Vec3(0.0f, 0.0f, focal_length)) {
        if (!std::isfinite(aspect_ratio) || aspect_ratio <= 0.0f ||
        !std::isfinite(viewport_height) || viewport_height <= 0.0f ||
        !std::isfinite(focal_length) || focal_length <= 0.0f) {
        throw std::invalid_argument("Camera dimensions must be finite and positive");
    }
}

Ray Camera::get_ray(float u, float v) const {
    return Ray(origin_, lower_left_ + u * horizontal_ + v * vertical_ - origin_);
}
