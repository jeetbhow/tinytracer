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

    Scene scene;
    const Vec3 silver(0.8f, 0.8f, 0.85f);
    const Vec3 green(0.15f, 0.6f, 0.2f);
    const Vec3 blue(0.15f, 0.3f, 0.7f);
    const Vec3 yellow(0.8f, 0.7f, 0.3f);

    scene.add(Sphere(Vec3(0.0f, 0.0f, -2.5f), 0.75f, Metal, silver));
    scene.add(Sphere(Vec3(-1.45f, -0.215f, -2.0f), 0.55f, Diffuse, green));
    scene.add(Sphere(Vec3(1.45f, -0.115f, -2.0f), 0.65f, Diffuse, blue));
    scene.add(Sphere(Vec3(0.0f, -100.75f, -3.0f), 100.0f, Diffuse, yellow));

    Camera camera(scene, Vec3(), static_cast<float>(width) / height);
    camera.capture(image);

    if (!image.write_ppm("render.ppm")) {
        std::cerr << "Failed to write render.ppm\n";
        return 1;
    }

    std::cout << "Wrote render.ppm\n";
    return 0;
}
