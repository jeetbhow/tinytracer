#include <iostream>
#include <memory>
#include <utility>

#include "camera.h"
#include "geometry/circle.h"
#include "geometry/sphere.h"
#include "image.h"
#include "object.h"
#include "renderer.h"
#include "scene.h"

Renderer cornell_box();
Renderer outdoor();
Object sphere_object(Vec3 position, float radius, std::unique_ptr<const Material> material);
Object ball_on_ground(const Sphere& ground, float x, float z, float radius, std::unique_ptr<const Material> material);

int main() {
    Renderer renderer = cornell_box();
    const Image image = renderer.render();

    if (!image.write_ppm("render.ppm")) {
        std::cerr << "Failed to write render.ppm\n";
        return 1;
    }

    std::cout << "Wrote render.ppm\n";
    return 0;
}

Renderer cornell_box() {
    Camera camera;
    camera.fov = 53.13f;

    const float no_sky = 0.0f;
    Scene scene(no_sky);

    const Vec3 white(0.73f, 0.73f, 0.73f);

    const float room_half_width = 1.4f;
    const float room_half_height = 1.0f;
    const float room_z = -3.0f;
    const float wall_radius = 100.0f;
    const float side_offset = room_half_width + wall_radius;
    const float wall_offset = room_half_height + wall_radius;

    Object left_wall = sphere_object(
        Vec3(-side_offset, 0.0f, room_z),
        wall_radius,
        std::make_unique<Diffuse>(Vec3(0.65f, 0.05f, 0.05f))
    );
    Object right_wall = sphere_object(
        Vec3(side_offset, 0.0f, room_z),
        wall_radius,
        std::make_unique<Diffuse>(Vec3(0.12f, 0.45f, 0.15f))
    );
    Object floor = sphere_object(
        Vec3(0.0f, -wall_offset, room_z),
        wall_radius,
        std::make_unique<Diffuse>(white)
    );
    Object ceiling = sphere_object(
        Vec3(0.0f, wall_offset, room_z),
        wall_radius,
        std::make_unique<Diffuse>(white)
    );
    Object back_wall = sphere_object(
        Vec3(0.0f, 0.0f, room_z - wall_offset),
        wall_radius,
        std::make_unique<Diffuse>(white)
    );
    Object light{
        std::make_unique<Circle>(Vec3(0.0f, room_half_height - 0.01f, room_z), 0.25f, Vec3(0.0f, -1.0f, 0.0f)),
        std::make_unique<Emissive>(Vec3(12.0f, 10.0f, 7.0f))
    };
    Object metal_ball = sphere_object(
        Vec3(-0.45f, -0.6f, -3.4f),
        0.4f,
        std::make_unique<Metal>(Vec3(0.8f, 0.8f, 0.85f))
    );
    Object glass_ball = sphere_object(
        Vec3(0.45f, -0.65f, -2.7f),
        0.35f,
        std::make_unique<Glass>(Vec3(1.0f, 1.0f, 1.0f))
    );

    scene.add(std::move(left_wall));
    scene.add(std::move(right_wall));
    scene.add(std::move(floor));
    scene.add(std::move(ceiling));
    scene.add(std::move(back_wall));
    scene.add(std::move(light));
    scene.add(std::move(metal_ball));
    scene.add(std::move(glass_ball));

    const RenderSettings settings{.samples = 512};
    return Renderer(std::move(camera), std::move(scene), settings);
}

Renderer outdoor() {
    Camera camera;
    camera.position = Vec3(4.0f, 3.5f, 6.0f);
    camera.look_at = Vec3(0.0f, 0.7f, 0.0f);
    camera.fov = 60.0f;
    camera.aperture_radius = 0.15f;
    camera.focus_distance = (camera.look_at - camera.position).length();

    const float daylight = 1.0f;
    Scene scene(daylight);

    const float ground_radius = 100.0f;
    const Sphere ground(Vec3(0.0f, -ground_radius, 0.0f), ground_radius);

    scene.add(sphere_object(
        ground.position,
        ground.radius,
        std::make_unique<Diffuse>(Vec3(0.3f, 0.5f, 0.15f))
    ));
    scene.add(ball_on_ground(
        ground,
        0.0f,
        0.0f,
        1.0f,
        std::make_unique<Metal>(Vec3(0.8f, 0.8f, 0.85f))
    ));
    scene.add(ball_on_ground(
        ground,
        -2.2f,
        0.6f,
        0.8f,
        std::make_unique<Diffuse>(Vec3(0.7f, 0.1f, 0.08f))
    ));
    scene.add(ball_on_ground(
        ground,
        2.0f,
        -1.2f,
        0.9f,
        std::make_unique<Diffuse>(Vec3(0.1f, 0.2f, 0.6f))
    ));
    scene.add(ball_on_ground(
        ground,
        1.4f,
        1.3f,
        0.5f,
        std::make_unique<Glass>(Vec3(1.0f, 1.0f, 1.0f))
    ));
    scene.add(ball_on_ground(
        ground,
        -0.4f,
        1.8f,
        0.35f,
        std::make_unique<Diffuse>(Vec3(0.85f, 0.6f, 0.1f))
    ));

    const RenderSettings settings{.samples = 128};
    return Renderer(std::move(camera), std::move(scene), settings);
}

Object sphere_object(Vec3 position, float radius, std::unique_ptr<const Material> material) {
    return Object{std::make_unique<Sphere>(position, radius), std::move(material)};
}

Object ball_on_ground(const Sphere& ground, float x, float z, float radius, std::unique_ptr<const Material> material) {
    const Vec3 up = Vec3::normalize(Vec3(x, ground.radius, z));
    return sphere_object(ground.position + (ground.radius + radius) * up, radius, std::move(material));
}
