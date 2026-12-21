#include <gtest/gtest.h>

#include "sphere.h"

TEST(Ray, PointAtParameter) {
    const Ray ray(Vec3(1, 2, 3), Vec3(2, 0, -1));
    EXPECT_EQ(ray.at(2), Vec3(5, 2, 1));
}

TEST(Sphere, NearestIntersection) {
    const Sphere sphere(Vec3(0, 0, -5), 1);
    const Ray ray(Vec3(), Vec3(0, 0, -2));
    float t = 0;

    ASSERT_TRUE(sphere.hit(ray, 0, 10, t));
    EXPECT_FLOAT_EQ(t, 2);
    EXPECT_EQ(sphere.normal_at(ray.at(t)), Vec3(0, 0, 1));
    ASSERT_TRUE(sphere.hit(ray, 2.5f, 10, t));
    EXPECT_FLOAT_EQ(t, 3);
    EXPECT_FALSE(sphere.hit(ray, 0, 1, t));
    EXPECT_FALSE(sphere.hit(Ray(Vec3(), Vec3(1, 0, 0)), 0, 10, t));
    EXPECT_FALSE(sphere.hit(Ray(Vec3(), Vec3()), 0, 10, t));
}

