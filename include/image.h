#pragma once

#include <cstddef>
#include <iosfwd>
#include <vector>

#include "vec3.h"

class Image {
public:
    const int width;
    const int height;

    Image(int width, int height);

    void set_pixel(int x, int y, const Vec3& color);
    void write_ppm(std::ostream& out) const;

private:
    std::size_t index(int x, int y) const;

    std::vector<Vec3> pixels_;
};
