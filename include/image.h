#pragma once

#include <cstddef>
#include <filesystem>
#include <vector>

#include "geometry/vec3.h"

class Image {
public:
    Image(std::size_t width, std::size_t height) 
        : width_(width), height_(height), pixels_(width * height) {}

    constexpr float aspect_ratio() const { return (float) width_ / height_; }
    constexpr size_t width() const { return width_;  }
    constexpr size_t height() const { return height_; }
    
    void set_pixel(int x, int y, Vec3 color);
    bool write_ppm(const std::filesystem::path& path) const;

private:
    std::size_t index(int x, int y) const;
    
    size_t width_; 
    size_t height_;
    std::vector<Vec3> pixels_;
};
