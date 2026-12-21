#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

#include "image.h"

TEST(Image, StoresPixels) {
    Image image(3, 2);
    EXPECT_EQ(image.width, 3);
    EXPECT_EQ(image.height, 2);

    image.set_pixel(2, 0, Vec3(1, 0, 0));
    image.set_pixel(0, 1, Vec3(0, 1, 0));
    std::ostringstream out;
    image.write_ppm(out);
    EXPECT_EQ(out.str(), "P3\n3 2\n255\n0 0 0\n0 0 0\n255 0 0\n0 255 0\n0 0 0\n0 0 0\n");
}

TEST(Image, WritesPpm) {
    Image image(2, 2);
    image.set_pixel(1, 0, Vec3(-1, 2, 0));
    image.set_pixel(0, 1, Vec3(0, 0, 1));
    image.set_pixel(0, 0, Vec3(1, 0, 0.5f));

    std::ostringstream out;
    image.write_ppm(out);
    EXPECT_EQ(out.str(), "P3\n2 2\n255\n255 0 127\n0 255 0\n0 0 255\n0 0 0\n");
}

TEST(Image, RejectsInvalidDimensionsAndCoordinates) {
    EXPECT_THROW(Image(0, 1), std::invalid_argument);
    EXPECT_THROW(Image(1, -1), std::invalid_argument);

    Image image(2, 2);
    EXPECT_THROW(image.set_pixel(2, 0, Vec3()), std::out_of_range);
    EXPECT_THROW(image.set_pixel(-1, 0, Vec3()), std::out_of_range);
    EXPECT_THROW(image.set_pixel(0, 2, Vec3()), std::out_of_range);
}
