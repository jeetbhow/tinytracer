#include <gtest/gtest.h>
#include <memory>
#include <optional>

#include "scene.h"
#include "sphere.h"

TEST(Ray, PointAtParameter) {
    const Ray ray(Vec3(1, 2, 3), Vec3(2, 0, -1));
    EXPECT_EQ(ray.at(2), Vec3(5, 2, 1));
}

TEST(Sphere, NearestIntersection) {
    const Sphere sphere(Vec3(0, 0, -5), 1);
    const Ray ray(Vec3(), Vec3(0, 0, -2));
    const std::optional<HitRecord> near_hit = sphere.hit(ray, 0, 10);
    ASSERT_TRUE(near_hit.has_value());
    EXPECT_FLOAT_EQ(near_hit->t, 2);
    EXPECT_EQ(near_hit->point, Vec3(0, 0, -4));
    EXPECT_EQ(near_hit->outward_normal, Vec3(0, 0, 1));

    const std::optional<HitRecord> far_hit = sphere.hit(ray, 2.5f, 10);
    ASSERT_TRUE(far_hit.has_value());
    EXPECT_FLOAT_EQ(far_hit->t, 3);
    EXPECT_EQ(far_hit->point, Vec3(0, 0, -6));
    EXPECT_EQ(far_hit->outward_normal, Vec3(0, 0, -1));
    EXPECT_FALSE(sphere.hit(ray, 0, 1).has_value());
    EXPECT_FALSE(sphere.hit(Ray(Vec3(), Vec3(1, 0, 0)), 0, 10).has_value());
}

TEST(Scene, ReturnsClosestHit) {
    const Material diffuse{Material::Type::Diffuse};
    const Vec3 gray(0.5f, 0.5f, 0.5f);
    Scene scene;
    const Ray ray(Vec3(), Vec3(0, 0, -1));
    EXPECT_FALSE(scene.closest_hit(ray).has_value());

    scene.add(Object{std::make_unique<Sphere>(Vec3(0, 0, -6), 1), diffuse, gray});
    scene.add(Object{std::make_unique<Sphere>(Vec3(3, 0, -3), 1), diffuse, gray});
    scene.add(Object{std::make_unique<Sphere>(Vec3(0, 0, -3), 1), diffuse, gray});
    scene.add(Object{std::make_unique<Sphere>(Vec3(0, 0, 3), 1), diffuse, gray});

    const std::optional<HitRecord> hit = scene.closest_hit(ray);
    ASSERT_TRUE(hit.has_value());
    EXPECT_FLOAT_EQ(hit->t, 2);
    EXPECT_EQ(hit->point, Vec3(0, 0, -2));
    EXPECT_EQ(hit->outward_normal, Vec3(0, 0, 1));
}
