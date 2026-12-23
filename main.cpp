#include <iostream>

#include "camera.h"
#include "image.h"
#include "scene.h"
#include "sphere.h"

Camera cornell_box();
Camera outdoor();
Sphere ball_on_ground(const Sphere& ground, float x, float z, float radius, Material material, Vec3 albedo);

int main() {
    const float aspect_ratio = 16.0f / 9.0f;
    const int height = 640;
    const int width = height * aspect_ratio;
    Image image(width, height);

    Camera camera = outdoor();
    camera.capture(image);

    if (!image.write_ppm("render.ppm")) {
        std::cerr << "Failed to write render.ppm\n";
        return 1;
    }

    std::cout << "Wrote render.ppm\n";
    return 0;
}

Camera cornell_box() {
    const float no_sky = 0.0f;
    Scene scene(no_sky);
    const Vec3 white(0.73f, 0.73f, 0.73f);
    const Vec3 red(0.65f, 0.05f, 0.05f);
    const Vec3 green(0.12f, 0.45f, 0.15f);
    const Vec3 silver(0.8f, 0.8f, 0.85f);
    const Vec3 clear(1.0f, 1.0f, 1.0f);
    const Vec3 warm_light(12.0f, 10.0f, 7.0f);

    const float room_half_width = 1.4f;
    const float room_half_height = 1.0f;
    const float room_z = -3.0f;
    const float wall_radius = 100.0f;
    const float side_offset = room_half_width + wall_radius;
    const float wall_offset = room_half_height + wall_radius;

    const Sphere left_wall(Vec3(-side_offset, 0.0f, room_z), wall_radius, Material::Diffuse, red);
    const Sphere right_wall(Vec3(side_offset, 0.0f, room_z), wall_radius, Material::Diffuse, green);
    const Sphere floor(Vec3(0.0f, -wall_offset, room_z), wall_radius, Material::Diffuse, white);
    const Sphere ceiling(Vec3(0.0f, wall_offset, room_z), wall_radius, Material::Diffuse, white);
    const Sphere back_wall(Vec3(0.0f, 0.0f, room_z - wall_offset), wall_radius, Material::Diffuse, white);
    const Sphere light(Vec3(0.0f, 0.6f, room_z), 0.25f, Material::Emissive, warm_light);
    const Sphere metal_ball(Vec3(-0.45f, -0.6f, -3.4f), 0.4f, Material::Metal, silver);
    const Sphere glass_ball(Vec3(0.45f, -0.65f, -2.7f), 0.35f, Material::Glass, clear);

    scene.add(left_wall);
    scene.add(right_wall);
    scene.add(floor);
    scene.add(ceiling);
    scene.add(back_wall);
    scene.add(light);
    scene.add(metal_ball);
    scene.add(glass_ball);

    const float fov = 53.13f;
    const unsigned short samples = 32;
    const unsigned char max_bounces = 10;
    return Camera(scene, Vec3{}, Vec3{0, 0, -3}, fov, samples, max_bounces);
}

Camera outdoor() {
    const float daylight = 1.0f;
    Scene scene(daylight);
    const Vec3 grass(0.3f, 0.5f, 0.15f);
    const Vec3 red(0.7f, 0.1f, 0.08f);
    const Vec3 blue(0.1f, 0.2f, 0.6f);
    const Vec3 yellow(0.85f, 0.6f, 0.1f);
    const Vec3 silver(0.8f, 0.8f, 0.85f);
    const Vec3 clear(1.0f, 1.0f, 1.0f);

    const float ground_radius = 100.0f;
    const Sphere ground(Vec3(0.0f, -ground_radius, 0.0f), ground_radius, Material::Diffuse, grass);

    scene.add(ground);
    scene.add(ball_on_ground(ground, 0.0f, 0.0f, 1.0f, Material::Metal, silver));
    scene.add(ball_on_ground(ground, -2.2f, 0.6f, 0.8f, Material::Diffuse, red));
    scene.add(ball_on_ground(ground, 2.0f, -1.2f, 0.9f, Material::Diffuse, blue));
    scene.add(ball_on_ground(ground, 1.4f, 1.3f, 0.5f, Material::Glass, clear));
    scene.add(ball_on_ground(ground, -0.4f, 1.8f, 0.35f, Material::Diffuse, yellow));

    const Vec3 position(4.0f, 3.5f, 6.0f);
    const Vec3 look_at(0.0f, 0.7f, 0.0f);
    const float fov = 60.0f;
    const unsigned short samples = 32;
    const unsigned char max_bounces = 10;
    return Camera(scene, position, look_at, fov, samples, max_bounces);
}

Sphere ball_on_ground(const Sphere& ground, float x, float z, float radius, Material material, Vec3 albedo) {
    const Vec3 up = Vec3::normalize(Vec3(x, ground.radius, z));
    return Sphere(ground.center + (ground.radius + radius) * up, radius, material, albedo);
}
