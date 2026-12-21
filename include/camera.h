#pragma once

#include "ray.h"

class Camera {
public:
    Camera(
        const Vec3& origin = Vec3(), 
        float aspect_ratio = 16.0f / 9.0f,
        float viewport_height = 2.0f, 
        float focal_length = 1.0f
    );

    // u and v range from zero to one, starting at the lower-left corner.
    Ray get_ray(float u, float v) const;

private:
    Vec3 origin_;
    Vec3 horizontal_;
    Vec3 vertical_;
    Vec3 lower_left_;
};
