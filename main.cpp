#include <iostream>
#include <memory>
#include <utility>

#include "camera.h"
#include "image.h"
#include "scene.h"
#include "sphere.h"

Scene cornell_box();
Scene outdoor();
Object sphere_object(Vec3 center, float radius, Material material, Vec3 albedo);
Object ball_on_ground(const Sphere& ground, float x, float z, float radius, Material material, Vec3 albedo);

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
    const Material diffuse{Material::Type::Diffuse};
    const Material metal{Material::Type::Metal};
    const Material glass{Material::Type::Glass};
    const Material emissive{Material::Type::Emissive};

    const float fov = 53.13f;
    const unsigned short samples = 32;
    const unsigned char max_bounces = 10;
    const Camera camera(Vec3{}, Vec3{0, 0, -3}, fov, samples, max_bounces);

    const float no_sky = 0.0f;
    Scene scene(camera, no_sky);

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

    Object left_wall = sphere_object(Vec3(-side_offset, 0.0f, room_z), wall_radius, diffuse, red);
    Object right_wall = sphere_object(Vec3(side_offset, 0.0f, room_z), wall_radius, diffuse, green);
    Object floor = sphere_object(Vec3(0.0f, -wall_offset, room_z), wall_radius, diffuse, white);
    Object ceiling = sphere_object(Vec3(0.0f, wall_offset, room_z), wall_radius, diffuse, white);
    Object back_wall = sphere_object(Vec3(0.0f, 0.0f, room_z - wall_offset), wall_radius, diffuse, white);
    Object light = sphere_object(Vec3(0.0f, 0.6f, room_z), 0.25f, emissive, warm_light);
    Object metal_ball = sphere_object(Vec3(-0.45f, -0.6f, -3.4f), 0.4f, metal, silver);
    Object glass_ball = sphere_object(Vec3(0.45f, -0.65f, -2.7f), 0.35f, glass, clear);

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
    const Material diffuse{Material::Type::Diffuse};
    const Material metal{Material::Type::Metal};
    const Material glass{Material::Type::Glass};

    const Vec3 position(4.0f, 3.5f, 6.0f);
    const Vec3 look_at(0.0f, 0.7f, 0.0f);
    const float fov = 60.0f;
    const unsigned short samples = 32;
    const unsigned char max_bounces = 10;
    const Camera camera(position, look_at, fov, samples, max_bounces);

    const float daylight = 1.0f;
    Scene scene(camera, daylight);

    const Vec3 grass(0.3f, 0.5f, 0.15f);
    const Vec3 red(0.7f, 0.1f, 0.08f);
    const Vec3 blue(0.1f, 0.2f, 0.6f);
    const Vec3 yellow(0.85f, 0.6f, 0.1f);
    const Vec3 silver(0.8f, 0.8f, 0.85f);
    const Vec3 clear(1.0f, 1.0f, 1.0f);

    const float ground_radius = 100.0f;
    const Sphere ground(Vec3(0.0f, -ground_radius, 0.0f), ground_radius);

    scene.add(sphere_object(ground.center, ground.radius, diffuse, grass));
    scene.add(ball_on_ground(ground, 0.0f, 0.0f, 1.0f, metal, silver));
    scene.add(ball_on_ground(ground, -2.2f, 0.6f, 0.8f, diffuse, red));
    scene.add(ball_on_ground(ground, 2.0f, -1.2f, 0.9f, diffuse, blue));
    scene.add(ball_on_ground(ground, 1.4f, 1.3f, 0.5f, glass, clear));
    scene.add(ball_on_ground(ground, -0.4f, 1.8f, 0.35f, diffuse, yellow));

    return scene;
}

Object sphere_object(Vec3 center, float radius, Material material, Vec3 albedo) {
    return Object{std::make_unique<Sphere>(center, radius), material, albedo};
}

Object ball_on_ground(const Sphere& ground, float x, float z, float radius, Material material, Vec3 albedo) {
    const Vec3 up = Vec3::normalize(Vec3(x, ground.radius, z));
    return sphere_object(ground.center + (ground.radius + radius) * up, radius, material, albedo);
}
