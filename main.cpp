#include <iostream>
#include <memory>
#include <utility>

#include "camera.h"
#include "image.h"
#include "object.h"
#include "scene.h"

Scene cornell_box();
Scene outdoor();
Object sphere_object(Vec3 position, float radius, std::shared_ptr<const Material> material);
Object ball_on_ground(const Sphere& ground, float x, float z, float radius, std::shared_ptr<const Material> material);

int main() {
    const float aspect_ratio = 16.0f / 9.0f;
    const int height = 640;
    const int width = height * aspect_ratio;
    Image image(width, height);

    Scene scene = outdoor();
    scene.render(image);

    if (!image.write_ppm("render.ppm")) {
        std::cerr << "Failed to write render.ppm\n";
        return 1;
    }

    std::cout << "Wrote render.ppm\n";
    return 0;
}

Scene cornell_box() {
    const float fov = 53.13f;
    const unsigned short samples = 32;
    const unsigned char max_bounces = 10;
    const Camera camera(Vec3{}, Vec3{0, 0, -3}, fov, samples, max_bounces);

    const float no_sky = 0.0f;
    Scene scene(camera, no_sky);

    const std::shared_ptr<const Material> white = std::make_shared<Diffuse>(Vec3(0.73f, 0.73f, 0.73f));
    const std::shared_ptr<const Material> red = std::make_shared<Diffuse>(Vec3(0.65f, 0.05f, 0.05f));
    const std::shared_ptr<const Material> green = std::make_shared<Diffuse>(Vec3(0.12f, 0.45f, 0.15f));
    const std::shared_ptr<const Material> silver = std::make_shared<Metal>(Vec3(0.8f, 0.8f, 0.85f));
    const std::shared_ptr<const Material> clear = std::make_shared<Glass>(Vec3(1.0f, 1.0f, 1.0f));
    const std::shared_ptr<const Material> warm_light = std::make_shared<Emissive>(Vec3(12.0f, 10.0f, 7.0f));

    const float room_half_width = 1.4f;
    const float room_half_height = 1.0f;
    const float room_z = -3.0f;
    const float wall_radius = 100.0f;
    const float side_offset = room_half_width + wall_radius;
    const float wall_offset = room_half_height + wall_radius;

    Object left_wall = sphere_object(Vec3(-side_offset, 0.0f, room_z), wall_radius, red);
    Object right_wall = sphere_object(Vec3(side_offset, 0.0f, room_z), wall_radius, green);
    Object floor = sphere_object(Vec3(0.0f, -wall_offset, room_z), wall_radius, white);
    Object ceiling = sphere_object(Vec3(0.0f, wall_offset, room_z), wall_radius, white);
    Object back_wall = sphere_object(Vec3(0.0f, 0.0f, room_z - wall_offset), wall_radius, white);
    Object light = sphere_object(Vec3(0.0f, 0.6f, room_z), 0.25f, warm_light);
    Object metal_ball = sphere_object(Vec3(-0.45f, -0.6f, -3.4f), 0.4f, silver);
    Object glass_ball = sphere_object(Vec3(0.45f, -0.65f, -2.7f), 0.35f, clear);

    scene.add(std::move(left_wall));
    scene.add(std::move(right_wall));
    scene.add(std::move(floor));
    scene.add(std::move(ceiling));
    scene.add(std::move(back_wall));
    scene.add(std::move(light));
    scene.add(std::move(metal_ball));
    scene.add(std::move(glass_ball));

    return scene;
}

Scene outdoor() {
    const Vec3 position(4.0f, 3.5f, 6.0f);
    const Vec3 look_at(0.0f, 0.7f, 0.0f);
    const float fov = 60.0f;
    const unsigned short samples = 32;
    const unsigned char max_bounces = 10;
    const Camera camera(position, look_at, fov, samples, max_bounces);

    const float daylight = 1.0f;
    Scene scene(camera, daylight);

    const std::shared_ptr<const Material> grass = std::make_shared<Diffuse>(Vec3(0.3f, 0.5f, 0.15f));
    const std::shared_ptr<const Material> red = std::make_shared<Diffuse>(Vec3(0.7f, 0.1f, 0.08f));
    const std::shared_ptr<const Material> blue = std::make_shared<Diffuse>(Vec3(0.1f, 0.2f, 0.6f));
    const std::shared_ptr<const Material> yellow = std::make_shared<Diffuse>(Vec3(0.85f, 0.6f, 0.1f));
    const std::shared_ptr<const Material> silver = std::make_shared<Metal>(Vec3(0.8f, 0.8f, 0.85f));
    const std::shared_ptr<const Material> clear = std::make_shared<Glass>(Vec3(1.0f, 1.0f, 1.0f));

    const float ground_radius = 100.0f;
    const Sphere ground(Vec3(0.0f, -ground_radius, 0.0f), ground_radius);

    scene.add(sphere_object(ground.position, ground.radius, grass));
    scene.add(ball_on_ground(ground, 0.0f, 0.0f, 1.0f, silver));
    scene.add(ball_on_ground(ground, -2.2f, 0.6f, 0.8f, red));
    scene.add(ball_on_ground(ground, 2.0f, -1.2f, 0.9f, blue));
    scene.add(ball_on_ground(ground, 1.4f, 1.3f, 0.5f, clear));
    scene.add(ball_on_ground(ground, -0.4f, 1.8f, 0.35f, yellow));

    return scene;
}

Object sphere_object(Vec3 position, float radius, std::shared_ptr<const Material> material) {
    return Object{std::make_unique<Sphere>(position, radius), std::move(material)};
}

Object ball_on_ground(const Sphere& ground, float x, float z, float radius, std::shared_ptr<const Material> material) {
    const Vec3 up = Vec3::normalize(Vec3(x, ground.radius, z));
    return sphere_object(ground.position + (ground.radius + radius) * up, radius, std::move(material));
}
