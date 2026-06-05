/*
 * Unit tests for Vector3 (Common.h) and Vec3 (Core.h) math operations.
 *
 * Both structs provide basic 3-D arithmetic (+, -, scalar *) and a distance
 * helper.  These tests exercise the operators, boundary values, and distance
 * calculations without relying on any platform-specific headers.
 */
#include "test_framework.h"
#include <cmath>

// ---- Extracted from SourcePath/Common.h ----
namespace MIT {
struct Vector3 {
    float x, y, z;
    Vector3() : x(0), y(0), z(0) {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    Vector3 operator+(const Vector3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vector3 operator-(const Vector3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vector3 operator*(float s) const { return {x * s, y * s, z * s}; }
    float Distance(const Vector3& o) const {
        return std::sqrt((x - o.x) * (x - o.x) +
                         (y - o.y) * (y - o.y) +
                         (z - o.z) * (z - o.z));
    }
};
} // namespace MIT

// ---- Extracted from SourcePath/Core.h ----
namespace GameEnhance {
struct Vec3 {
    float x, y, z;
    Vec3() : x(0), y(0), z(0) {}
    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vec3 operator*(float s) const { return {x * s, y * s, z * s}; }
    float GetDistance(const Vec3& o) const {
        float dx = x - o.x, dy = y - o.y, dz = z - o.z;
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }
};
} // namespace GameEnhance

// ==================================================================
// MIT::Vector3 tests
// ==================================================================

TEST(Vector3, default_constructor_zeroes) {
    MIT::Vector3 v;
    ASSERT_FLOAT_EQ(v.x, 0.0f);
    ASSERT_FLOAT_EQ(v.y, 0.0f);
    ASSERT_FLOAT_EQ(v.z, 0.0f);
}

TEST(Vector3, parameterized_constructor) {
    MIT::Vector3 v(1.0f, 2.0f, 3.0f);
    ASSERT_FLOAT_EQ(v.x, 1.0f);
    ASSERT_FLOAT_EQ(v.y, 2.0f);
    ASSERT_FLOAT_EQ(v.z, 3.0f);
}

TEST(Vector3, addition) {
    MIT::Vector3 a(1, 2, 3), b(4, 5, 6);
    auto c = a + b;
    ASSERT_FLOAT_EQ(c.x, 5.0f);
    ASSERT_FLOAT_EQ(c.y, 7.0f);
    ASSERT_FLOAT_EQ(c.z, 9.0f);
}

TEST(Vector3, subtraction) {
    MIT::Vector3 a(5, 7, 9), b(1, 2, 3);
    auto c = a - b;
    ASSERT_FLOAT_EQ(c.x, 4.0f);
    ASSERT_FLOAT_EQ(c.y, 5.0f);
    ASSERT_FLOAT_EQ(c.z, 6.0f);
}

TEST(Vector3, scalar_multiplication) {
    MIT::Vector3 v(2, 3, 4);
    auto r = v * 3.0f;
    ASSERT_FLOAT_EQ(r.x, 6.0f);
    ASSERT_FLOAT_EQ(r.y, 9.0f);
    ASSERT_FLOAT_EQ(r.z, 12.0f);
}

TEST(Vector3, scalar_multiply_by_zero) {
    MIT::Vector3 v(5, 10, 15);
    auto r = v * 0.0f;
    ASSERT_FLOAT_EQ(r.x, 0.0f);
    ASSERT_FLOAT_EQ(r.y, 0.0f);
    ASSERT_FLOAT_EQ(r.z, 0.0f);
}

TEST(Vector3, scalar_multiply_negative) {
    MIT::Vector3 v(1, 2, 3);
    auto r = v * -2.0f;
    ASSERT_FLOAT_EQ(r.x, -2.0f);
    ASSERT_FLOAT_EQ(r.y, -4.0f);
    ASSERT_FLOAT_EQ(r.z, -6.0f);
}

TEST(Vector3, distance_same_point) {
    MIT::Vector3 a(3, 4, 5);
    ASSERT_FLOAT_EQ(a.Distance(a), 0.0f);
}

TEST(Vector3, distance_along_x_axis) {
    MIT::Vector3 a(0, 0, 0), b(3, 0, 0);
    ASSERT_FLOAT_EQ(a.Distance(b), 3.0f);
}

TEST(Vector3, distance_3d) {
    MIT::Vector3 a(1, 2, 3), b(4, 6, 3);
    // sqrt(9 + 16 + 0) = 5
    ASSERT_FLOAT_EQ(a.Distance(b), 5.0f);
}

TEST(Vector3, distance_is_symmetric) {
    MIT::Vector3 a(1, 2, 3), b(7, 8, 9);
    ASSERT_FLOAT_EQ(a.Distance(b), b.Distance(a));
}

TEST(Vector3, addition_with_negatives) {
    MIT::Vector3 a(-1, -2, -3), b(1, 2, 3);
    auto c = a + b;
    ASSERT_FLOAT_EQ(c.x, 0.0f);
    ASSERT_FLOAT_EQ(c.y, 0.0f);
    ASSERT_FLOAT_EQ(c.z, 0.0f);
}

TEST(Vector3, subtraction_gives_zero_for_same_vector) {
    MIT::Vector3 v(5, 10, 15);
    auto r = v - v;
    ASSERT_FLOAT_EQ(r.x, 0.0f);
    ASSERT_FLOAT_EQ(r.y, 0.0f);
    ASSERT_FLOAT_EQ(r.z, 0.0f);
}

TEST(Vector3, distance_from_origin) {
    MIT::Vector3 origin;
    MIT::Vector3 p(3, 4, 0);
    ASSERT_FLOAT_EQ(origin.Distance(p), 5.0f);
}

// ==================================================================
// GameEnhance::Vec3 tests
// ==================================================================

TEST(Vec3, default_constructor_zeroes) {
    GameEnhance::Vec3 v;
    ASSERT_FLOAT_EQ(v.x, 0.0f);
    ASSERT_FLOAT_EQ(v.y, 0.0f);
    ASSERT_FLOAT_EQ(v.z, 0.0f);
}

TEST(Vec3, parameterized_constructor) {
    GameEnhance::Vec3 v(10, 20, 30);
    ASSERT_FLOAT_EQ(v.x, 10.0f);
    ASSERT_FLOAT_EQ(v.y, 20.0f);
    ASSERT_FLOAT_EQ(v.z, 30.0f);
}

TEST(Vec3, addition) {
    GameEnhance::Vec3 a(1, 2, 3), b(4, 5, 6);
    auto c = a + b;
    ASSERT_FLOAT_EQ(c.x, 5.0f);
    ASSERT_FLOAT_EQ(c.y, 7.0f);
    ASSERT_FLOAT_EQ(c.z, 9.0f);
}

TEST(Vec3, subtraction) {
    GameEnhance::Vec3 a(10, 20, 30), b(1, 2, 3);
    auto c = a - b;
    ASSERT_FLOAT_EQ(c.x, 9.0f);
    ASSERT_FLOAT_EQ(c.y, 18.0f);
    ASSERT_FLOAT_EQ(c.z, 27.0f);
}

TEST(Vec3, scalar_multiplication) {
    GameEnhance::Vec3 v(2, 3, 4);
    auto r = v * 0.5f;
    ASSERT_FLOAT_EQ(r.x, 1.0f);
    ASSERT_FLOAT_EQ(r.y, 1.5f);
    ASSERT_FLOAT_EQ(r.z, 2.0f);
}

TEST(Vec3, distance_same_point) {
    GameEnhance::Vec3 a(7, 8, 9);
    ASSERT_FLOAT_EQ(a.GetDistance(a), 0.0f);
}

TEST(Vec3, distance_3d) {
    GameEnhance::Vec3 a(0, 0, 0), b(1, 2, 2);
    // sqrt(1 + 4 + 4) = 3
    ASSERT_FLOAT_EQ(a.GetDistance(b), 3.0f);
}

TEST(Vec3, distance_is_symmetric) {
    GameEnhance::Vec3 a(1, 2, 3), b(10, 20, 30);
    ASSERT_FLOAT_EQ(a.GetDistance(b), b.GetDistance(a));
}

TEST(Vec3, chained_operations) {
    GameEnhance::Vec3 a(1, 0, 0), b(0, 1, 0);
    auto c = (a + b) * 3.0f;
    ASSERT_FLOAT_EQ(c.x, 3.0f);
    ASSERT_FLOAT_EQ(c.y, 3.0f);
    ASSERT_FLOAT_EQ(c.z, 0.0f);
}

int main() { return test::run_all(); }
