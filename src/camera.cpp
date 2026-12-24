#include "camera.h"

#include <cmath>
#include <numbers>

void Camera::update_viewport(float aspect_ratio) {
    const float radians = fov * std::numbers::pi_v<float> / 180.0f;
    const float viewport_height = 2.0f * focus_distance * std::tan(radians / 2.0f);
    const Vec3 forward = Vec3::normalize(look_at - position);

    right_ = (aspect_ratio * viewport_height) * Vec3::cross(forward, WORLD_UP).normalize();
    down_ = -viewport_height * Vec3::cross(right_, forward).normalize();
    top_left_ = position + focus_distance * forward - right_ / 2.0f - down_ / 2.0f;
    aperture_ = Circle(position, aperture_radius, forward);
}

Ray Camera::get_ray(float u, float v, std::mt19937& rng) const {
    const Vec3 origin = aperture_.random_point(rng);
    const Vec3 target = top_left_ + u * right_ + v * down_;
    return Ray(origin, Vec3::normalize(target - origin));
}
