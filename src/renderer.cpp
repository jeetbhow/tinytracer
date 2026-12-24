#include "renderer.h"

#include <optional>

Vec3 Renderer::trace(Ray ray) {
    Vec3 attenuation(1.0f, 1.0f, 1.0f);
    
    for (int bounce = 0; bounce <= max_bounces; ++bounce) {
        const std::optional<HitRecord> hit = scene_.closest_hit(ray);
        
        if (!hit) {
            return attenuation * sky_color(ray);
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

void Renderer::render(Image& image) {
    camera_.update_viewport(image.aspect_ratio());

    std::uniform_real_distribution<float> offset(-0.5f, 0.5f);
    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            Vec3 color;
            for (unsigned short sample = 0; sample < samples; ++sample) {
                const float u = (x + 0.5f + offset(rng_)) / image.width;
                const float v = (y + 0.5f + offset(rng_)) / image.height;
                color += trace(camera_.get_ray(u, v, rng_));
            }
            image.set_pixel(x, y, color / static_cast<float>(samples));
        }
    }
}

Vec3 Renderer::sky_color(const Ray& ray) const {
    const float blend = 0.5f * (ray.direction.y + 1.0f);
    return sky_brightness * ((1.0f - blend) * Vec3(1, 1, 1) + blend * Vec3(0.5f, 0.7f, 1));
}
