#include <cmath>
#include <gtest/gtest.h>
#include <optional>
#include "geometry/vec3.h"

TEST(Vec3, Arithmetic) {
    const Vec3 a(2, 4, 8);
    const Vec3 b(1, 2, 4);

    EXPECT_EQ(Vec3(), Vec3(0, 0, 0));
    EXPECT_EQ(a + b, Vec3(3, 6, 12));
    EXPECT_EQ(a - b, b);
    EXPECT_EQ(-a, Vec3(-2, -4, -8));
    EXPECT_EQ(a * b, Vec3(2, 8, 32));
    EXPECT_EQ(a / b, Vec3(2, 2, 2));
    EXPECT_EQ(b * 2, a);
    EXPECT_EQ(2 * b, a);
    EXPECT_EQ(a / 2, b);
    EXPECT_NE(a, b);
}

TEST(Vec3, CompoundAssignment) {
    Vec3 a(2, 4, 8);
    const Vec3 b(1, 2, 4);

    EXPECT_EQ(a += b, Vec3(3, 6, 12));
    EXPECT_EQ(a -= b, Vec3(2, 4, 8));
    EXPECT_EQ(a *= b, Vec3(2, 8, 32));
    EXPECT_EQ(a /= b, Vec3(2, 4, 8));
    EXPECT_EQ(a *= 2, Vec3(4, 8, 16));
    EXPECT_EQ(a /= 2, Vec3(2, 4, 8));
}

TEST(Vec3, DotProduct) {
    const Vec3 a(1, 2, 3);
    const Vec3 b(4, -5, 6);

    EXPECT_FLOAT_EQ(a.dot(b), 12.0f);
    EXPECT_FLOAT_EQ(b.dot(a), 12.0f);
    EXPECT_FLOAT_EQ(Vec3(1, 0, 0).dot(Vec3(0, 1, 0)), 0.0f);
}

TEST(Vec3, CrossProduct) {
    const Vec3 a(1, 2, 3);
    const Vec3 b(4, -5, 6);

    EXPECT_EQ(Vec3::cross(a, b), Vec3(27, 6, -13));
    EXPECT_EQ(Vec3::cross(b, a), Vec3(-27, -6, 13));
    EXPECT_EQ(Vec3::cross(Vec3(1, 0, 0), Vec3(0, 1, 0)), Vec3(0, 0, 1));
    EXPECT_EQ(Vec3::cross(a, a), Vec3());
}

TEST(Vec3, Length) {
    EXPECT_FLOAT_EQ(Vec3(2, -3, 6).length(), 7.0f);
    EXPECT_FLOAT_EQ(Vec3().length(), 0.0f);
}

TEST(Vec3, Distance) {
    const Vec3 a(1, 2, 3);
    const Vec3 b(3, -1, 9);

    EXPECT_FLOAT_EQ(Vec3::distance(a, b), 7.0f);
    EXPECT_FLOAT_EQ(Vec3::distance(b, a), 7.0f);
    EXPECT_FLOAT_EQ(Vec3::distance(a, a), 0.0f);
}

TEST(Vec3, Normalization) {
    Vec3 vector(3, 4, 0);
    const Vec3 unit = Vec3::normalize(vector);

    EXPECT_FLOAT_EQ(unit.x, 0.6f);
    EXPECT_FLOAT_EQ(unit.y, 0.8f);
    EXPECT_FLOAT_EQ(unit.z, 0.0f);
    EXPECT_FLOAT_EQ(unit.length(), 1.0f);
    EXPECT_EQ(vector, Vec3(3, 4, 0));
    EXPECT_EQ(vector.normalize(), unit);
    EXPECT_EQ(vector, unit);
}

TEST(Vec3, Reflection) {
    EXPECT_EQ(Vec3::reflect(Vec3(1, -1, 0), Vec3(0, 1, 0)), Vec3(1, 1, 0));
    EXPECT_EQ(Vec3::reflect(Vec3(0, 0, -2), Vec3(0, 0, 4)), Vec3(0, 0, 2));
}

TEST(Vec3, Refraction) {
    EXPECT_EQ(Vec3::refract(Vec3(0, 0, -2), Vec3(0, 0, 1), 1.5f), Vec3(0, 0, -1));

    const std::optional<Vec3> bent = Vec3::refract(Vec3(1, -1, 0), Vec3(0, 1, 0), 1.0f / 1.5f);
    ASSERT_TRUE(bent.has_value());
    EXPECT_NEAR(bent->x, std::sqrt(0.5f) / 1.5f, 1e-6f);
    EXPECT_NEAR(bent->length(), 1.0f, 1e-6f);

    EXPECT_FALSE(Vec3::refract(Vec3(1, -0.5f, 0), Vec3(0, 1, 0), 1.5f).has_value());
}
