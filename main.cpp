#include <iostream>

#include "camera.h"
#include "image.h"
#include "scene.h"
#include "sphere.h"

int main() {
    const float aspect_ratio = 16.0f / 9.0f;
    const int height = 640;
    const int width = height * aspect_ratio;
    Image image(width, height);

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

    const float viewport_height = 2.0f;
    const float focal_length = 2.0f;
    const int samples = 32;
    Camera camera(scene, Vec3(), aspect_ratio, viewport_height, focal_length, samples);
    camera.capture(image);

    if (!image.write_ppm("render.ppm")) {
        std::cerr << "Failed to write render.ppm\n";
        return 1;
    }

    std::cout << "Wrote render.ppm\n";
    return 0;
}
