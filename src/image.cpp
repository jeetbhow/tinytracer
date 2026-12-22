#include "image.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>

static int to_channel(float value) {
    if (std::isnan(value)) {
        return 0;
    }
    
    // Colors are linear; apply gamma 2 encoding for display.
    const float linear = std::min(1.0f, std::max(0.0f, value));
    return static_cast<int>(std::sqrt(linear) * 255.0f);
}

Image::Image(int width, int height) : width(width), height(height) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Image dimensions must be positive");
    }

    if (static_cast<std::size_t>(width) > pixels_.max_size() / height) {
        throw std::length_error("Image dimensions are too large");
    }

    pixels_.resize(static_cast<std::size_t>(width) * height);
}

std::size_t Image::index(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw std::out_of_range("Pixel coordinates outside image");
    }

    return static_cast<std::size_t>(y) * width + x;
}

void Image::set_pixel(int x, int y, const Vec3& color) {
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
