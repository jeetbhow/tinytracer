#include <gtest/gtest.h>

#include "camera.h"
#include "scene.h"
#include "sphere.h"

TEST(Ray, PointAtParameter) {
    const Ray ray(Vec3(1, 2, 3), Vec3(2, 0, -1));
    EXPECT_EQ(ray.at(2), Vec3(5, 2, 1));
}

TEST(Sphere, NearestIntersection) {
    const Sphere sphere(Vec3(0, 0, -5), 1, Diffuse, Vec3(0.5f, 0.5f, 0.5f));
    const Ray ray(Vec3(), Vec3(0, 0, -2));
    const auto near_hit = sphere.hit(ray, 0, 10);
    ASSERT_TRUE(near_hit.has_value());
    EXPECT_FLOAT_EQ(near_hit->t, 2);
    EXPECT_EQ(near_hit->point, Vec3(0, 0, -4));
    EXPECT_EQ(near_hit->normal, Vec3(0, 0, 1));

    const auto far_hit = sphere.hit(ray, 2.5f, 10);
    ASSERT_TRUE(far_hit.has_value());
    EXPECT_FLOAT_EQ(far_hit->t, 3);
    EXPECT_EQ(far_hit->point, Vec3(0, 0, -6));
    EXPECT_EQ(far_hit->normal, Vec3(0, 0, -1));
    EXPECT_FALSE(sphere.hit(ray, 0, 1).has_value());
    EXPECT_FALSE(sphere.hit(Ray(Vec3(), Vec3(1, 0, 0)), 0, 10).has_value());
    EXPECT_FALSE(sphere.hit(Ray(Vec3(), Vec3()), 0, 10).has_value());
}

TEST(Scene, CollectsHitsFromAllSpheres) {
    Scene scene;
    const Ray ray(Vec3(), Vec3(0, 0, -1));
    EXPECT_TRUE(scene.get_hits(ray).empty());

    scene.add(Sphere(Vec3(0, 0, -6), 1, Diffuse, Vec3(0.5f, 0.5f, 0.5f)));
    scene.add(Sphere(Vec3(3, 0, -3), 1, Diffuse, Vec3(0.5f, 0.5f, 0.5f)));
    scene.add(Sphere(Vec3(0, 0, -3), 1, Diffuse, Vec3(0.5f, 0.5f, 0.5f)));
    scene.add(Sphere(Vec3(0, 0, 3), 1, Diffuse, Vec3(0.5f, 0.5f, 0.5f)));

    const auto hits = scene.get_hits(ray);
    ASSERT_EQ(hits.size(), 2u);
    EXPECT_FLOAT_EQ(hits[0].t, 2);
    EXPECT_FLOAT_EQ(hits[1].t, 5);
    EXPECT_EQ(hits[1].point, Vec3(0, 0, -5));
    EXPECT_EQ(hits[1].normal, Vec3(0, 0, 1));
}

TEST(Camera, ViewportRays) {
    const Camera camera(Scene(), Vec3(1, 2, 3), 2, 2, 1);
    const Ray center = camera.get_ray(0.5f, 0.5f);

    EXPECT_EQ(center.origin, Vec3(1, 2, 3));
    EXPECT_EQ(center.direction, Vec3(0, 0, -1));
    EXPECT_EQ(camera.get_ray(0, 0).direction, Vec3(-2, 1, -1));
    EXPECT_EQ(camera.get_ray(1, 1).direction, Vec3(2, -1, -1));
}

TEST(Camera, ScatterAttenuatesSkyAfterBounce) {
    Camera empty_camera;
    const Ray ray(Vec3(), Vec3(0, 0, -1));
    EXPECT_EQ(empty_camera.scatter(ray, 0), Vec3(0.75f, 0.85f, 1.0f));

    Scene scene;
    scene.add(Sphere(Vec3(0, 0, -3), 1, Diffuse, Vec3(0.5f, 0.5f, 0.5f)));
    Camera camera(scene, Vec3(), 1, 2, 1, 32, std::mt19937(42));
    EXPECT_EQ(camera.scatter(ray, 0), Vec3());

    std::mt19937 expected_generator(42);
    const Ray bounced_ray(Vec3(0, 0, -2), Vec3::diffuse(Vec3(0, 0, 1), expected_generator));
    const Vec3 expected = 0.5f * empty_camera.scatter(bounced_ray, 0);
    EXPECT_EQ(camera.scatter(ray, 1), expected);
}
