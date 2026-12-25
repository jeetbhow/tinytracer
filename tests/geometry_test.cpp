#include <gtest/gtest.h>
#include <limits>
#include <memory>
#include <optional>

#include "geometry/circle.h"
#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "object.h"
#include "scene.h"

TEST(Ray, PointAtParameter) {
    const Ray ray(Vec3(1, 2, 3), Vec3(2, 0, -1));
    EXPECT_EQ(ray.at(2), Vec3(5, 2, 1));
}

TEST(Ray, IsEntering) {
    const Ray ray(Vec3(), Vec3(0, 0, -1));
    EXPECT_TRUE(ray.is_entering(Vec3(0, 0, 1)));
    EXPECT_FALSE(ray.is_entering(Vec3(0, 0, -1)));
}

TEST(HitRecord, FacingNormalOpposesRay) {
    const Ray ray(Vec3(), Vec3(0, 0, -1));
    const HitRecord front{1, Vec3(0, 0, -1), Vec3(0, 0, 1)};
    const HitRecord back{1, Vec3(0, 0, -1), Vec3(0, 0, -1)};
    EXPECT_EQ(front.facing_normal(ray), Vec3(0, 0, 1));
    EXPECT_EQ(back.facing_normal(ray), Vec3(0, 0, 1));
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

TEST(Plane, Intersection) {
    const Plane plane(Vec3(0, 0, -5), Vec3(0, 0, 1));
    const Ray ray(Vec3(), Vec3(0, 0, -1));
    const std::optional<HitRecord> hit = plane.hit(ray, 0, 10);
    ASSERT_TRUE(hit.has_value());
    EXPECT_FLOAT_EQ(hit->t, 5);
    EXPECT_EQ(hit->point, Vec3(0, 0, -5));
    EXPECT_EQ(hit->outward_normal, Vec3(0, 0, 1));
    EXPECT_FALSE(plane.hit(ray, 0, 4).has_value());
    EXPECT_FALSE(plane.hit(Ray(Vec3(0, 0, -10), Vec3(1, 0, 0)), 0, std::numeric_limits<float>::infinity()).has_value());
}

TEST(Circle, Intersection) {
    const Circle circle(Vec3(0, 0, -5), 1, Vec3(0, 0, 1));
    const std::optional<HitRecord> hit = circle.hit(Ray(Vec3(0.5f, 0, 0), Vec3(0, 0, -1)), 0, 10);
    ASSERT_TRUE(hit.has_value());
    EXPECT_FLOAT_EQ(hit->t, 5);
    EXPECT_EQ(hit->point, Vec3(0.5f, 0, -5));
    EXPECT_EQ(hit->outward_normal, Vec3(0, 0, 1));
    EXPECT_FALSE(circle.hit(Ray(Vec3(2, 0, 0), Vec3(0, 0, -1)), 0, 10).has_value());
    EXPECT_FALSE(circle.hit(Ray(Vec3(), Vec3(1, 0, 0)), 0, std::numeric_limits<float>::infinity()).has_value());
}

TEST(Scene, ReturnsClosestHit) {
    const Vec3 gray(0.5f, 0.5f, 0.5f);
    Scene scene;
    const Ray ray(Vec3(), Vec3(0, 0, -1));
    EXPECT_FALSE(scene.closest_hit(ray).has_value());

    scene.add(Object{std::make_unique<Sphere>(Vec3(0, 0, -6), 1), std::make_unique<Diffuse>(gray)});
    scene.add(Object{std::make_unique<Sphere>(Vec3(3, 0, -3), 1), std::make_unique<Diffuse>(gray)});
    scene.add(Object{std::make_unique<Sphere>(Vec3(0, 0, -3), 1), std::make_unique<Diffuse>(gray)});
    scene.add(Object{std::make_unique<Sphere>(Vec3(0, 0, 3), 1), std::make_unique<Diffuse>(gray)});

    const std::optional<HitRecord> hit = scene.closest_hit(ray);
    ASSERT_TRUE(hit.has_value());
    EXPECT_FLOAT_EQ(hit->t, 2);
    EXPECT_EQ(hit->point, Vec3(0, 0, -2));
    EXPECT_EQ(hit->outward_normal, Vec3(0, 0, 1));
}
