#include "image.h"

#include <algorithm>
#include <cmath>
#include <fstream>

static int to_channel(float value) {
    const float linear = std::min(1.0f, std::max(0.0f, value));
    const float gamma_encoded = std::sqrt(linear);
    return static_cast<int>(gamma_encoded * 255.0f);
}

float Image::aspect_ratio() {
    return (float) width / height;
}

Image::Image(int width, int height)
    : width(width), height(height), pixels_(static_cast<std::size_t>(width) * height) {}

std::size_t Image::index(int x, int y) const {
    return static_cast<std::size_t>(y) * width + x;
}

void Image::set_pixel(int x, int y, Vec3 color) {
    pixels_[index(x, y)] = color;
}

bool Image::write_ppm(const std::filesystem::path& path) const {
    std::ofstream out(path);
    if (!out) {
        return false;
    }

    out << "P3\n" << width << ' ' << height << "\n255\n";
    for (const Vec3& color : pixels_) {
        out << to_channel(color.x) << ' '
            << to_channel(color.y) << ' '
            << to_channel(color.z) << '\n';
    }

    out.close();
    return static_cast<bool>(out);
}
