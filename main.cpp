#include <fstream>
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

    const Camera camera(Vec3(), static_cast<float>(width) / height);

    Scene scene;
    scene.add(Sphere(Vec3(0.0f, 0.0f, -2.5f), 0.75f));
    scene.add(Sphere(Vec3(-1.3f, -0.2f, -3.0f), 0.55f));
    scene.add(Sphere(Vec3(1.3f, 0.1f, -3.0f), 0.65f));
    scene.add(Sphere(Vec3(0.0f, -100.75f, -3.0f), 100.0f));

    camera.capture(image, scene);

    std::ofstream out("render.ppm");
    image.write_ppm(out);
    out.close();
    
    if (!out) {
        std::cerr << "Failed to write render.ppm\n";
        return 1;
    }

    std::cout << "Wrote render.ppm\n";
    return 0;
}
