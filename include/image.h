#pragma once

#include <cstddef>
#include <filesystem>
#include <vector>

#include "vec3.h"

class Image {
public:
    const int width;
    const int height;

    Image(int width, int height);

    float aspect_ratio();
    void set_pixel(int x, int y, Vec3 color);
    bool write_ppm(const std::filesystem::path& path) const;

private:
    std::size_t index(int x, int y) const;
    std::vector<Vec3> pixels_;
};
