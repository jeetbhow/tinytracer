#include <gtest/gtest.h>

#include "scene.h"
#include "sphere.h"

TEST(Ray, PointAtParameter) {
    const Ray ray(Vec3(1, 2, 3), Vec3(2, 0, -1));
    EXPECT_EQ(ray.at(2), Vec3(5, 2, 1));
}

TEST(Sphere, NearestIntersection) {
    const Sphere sphere(Vec3(0, 0, -5), 1, Material::Diffuse, Vec3(0.5f, 0.5f, 0.5f));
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

    scene.add(Sphere(Vec3(0, 0, -6), 1, Material::Diffuse, Vec3(0.5f, 0.5f, 0.5f)));
    scene.add(Sphere(Vec3(3, 0, -3), 1, Material::Diffuse, Vec3(0.5f, 0.5f, 0.5f)));
    scene.add(Sphere(Vec3(0, 0, -3), 1, Material::Diffuse, Vec3(0.5f, 0.5f, 0.5f)));
    scene.add(Sphere(Vec3(0, 0, 3), 1, Material::Diffuse, Vec3(0.5f, 0.5f, 0.5f)));

    const auto hits = scene.get_hits(ray);
    ASSERT_EQ(hits.size(), 2u);
    EXPECT_FLOAT_EQ(hits[0].t, 2);
    EXPECT_FLOAT_EQ(hits[1].t, 5);
    EXPECT_EQ(hits[1].point, Vec3(0, 0, -5));
    EXPECT_EQ(hits[1].normal, Vec3(0, 0, 1));
}
