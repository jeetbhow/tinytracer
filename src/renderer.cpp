#include "renderer.h"

#include <functional>
#include <optional>
#include <vector>

Vec3 Renderer::trace(Ray ray, std::mt19937& rng) {
    Vec3 radiance{};
    Vec3 attenuation(1.0f, 1.0f, 1.0f);
    
    for (int bounce = 0; bounce <= settings_.max_bounces; ++bounce) {
        const auto [object, hit] = scene_.get_closest_hit(ray);

        // The ray hit nothing, so the path ends at the sky and picks up its light.
        if (!object) {
            return radiance + attenuation * scene_.sky_color(ray);
        }

        // The object is a light, so add its emission. This does not end the path.
        if (object->emission) {
            radiance += attenuation * (*object->emission);
        }

        // The object does not scatter light, so the path ends here.
        if (!object->material) {
            return radiance;
        }

        const Scattering scattering = object->material->scatter(ScatterInput{ray, hit, rng});
        attenuation *= scattering.tint;
        ray = scattering.ray;
    }

    // The path ran out of bounces, so keep only the light collected so far.
    return radiance;
}

void Renderer::render_rows(Image& image, std::atomic<int>& counter) {
    std::mt19937 rng{std::random_device{}()};
    std::uniform_real_distribution<float> offset(-0.5f, 0.5f);
    
    while (true) {
        size_t y = counter.fetch_add(1, std::memory_order_relaxed);
        if (y >= image.height()) 
            break;

        for (std::size_t x = 0; x < image.width(); ++x) {
            Vec3 color;
            for (unsigned short sample = 0; sample < settings_.samples; ++sample) {
                const float u = (x + 0.5f + offset(rng)) / image.width();
                const float v = (y + 0.5f + offset(rng)) / image.height();
                color += trace(camera_.get_ray(u, v, rng), rng);
            }
            image.set_pixel(x, y, color / static_cast<float>(settings_.samples));
        }
    }
}

Image Renderer::render() {
    Image image(settings_.image_width, settings_.image_height);
    camera_.update_viewport(image.aspect_ratio());

    std::atomic<int> counter{0};
    std::vector<std::jthread> threads;
    for (unsigned int i = 0; i < settings_.num_threads; ++i) {
        threads.emplace_back(&Renderer::render_rows, this, std::ref(image), std::ref(counter));
    }
    threads.clear();

    return image;
}
