#include <iostream>

#include "camera.h"
#include "image.h"
#include "scene.h"
#include "sphere.h"

const float ASPECT_RATIO = 16.0 / 9.0;

int main() {
    const int height = 640;
    const int width = height * ASPECT_RATIO;
    Image image(width, height);

    // Dim sky so that the emissive sphere stands out.
    Scene scene(0.15f);
    const Vec3 silver(0.8f, 0.8f, 0.85f);
    const Vec3 clear(1.0f, 1.0f, 1.0f);
    const Vec3 red(0.7f, 0.15f, 0.15f);
    const Vec3 blue(0.15f, 0.3f, 0.7f);
    const Vec3 yellow(0.8f, 0.7f, 0.3f);
    const Vec3 warm_light(6.0f, 3.0f, 1.0f); // Emitted color, so it may exceed one.

    scene.add(Sphere(Vec3(0.0f, 0.0f, -2.5f), 0.75f, Material::Metal, silver));
    scene.add(Sphere(Vec3(-1.45f, -0.215f, -2.0f), 0.55f, Material::Glass, clear));
    scene.add(Sphere(Vec3(1.45f, -0.115f, -2.0f), 0.65f, Material::Diffuse, blue));
    // Sits behind the glass sphere so that refraction is visible.
    scene.add(Sphere(Vec3(-2.6f, -0.24f, -4.0f), 0.55f, Material::Diffuse, red));
    scene.add(Sphere(Vec3(0.55f, -0.513f, -1.5f), 0.25f, Material::Emissive, warm_light));
    scene.add(Sphere(Vec3(0.0f, -100.75f, -3.0f), 100.0f, Material::Diffuse, yellow));

    Camera camera(scene, Vec3(), static_cast<float>(width) / height);
    camera.capture(image);

    if (!image.write_ppm("render.ppm")) {
        std::cerr << "Failed to write render.ppm\n";
        return 1;
    }

    std::cout << "Wrote render.ppm\n";
    return 0;
}
