/*
 * Unit tests for utility functions in Core.h: Lerp, Clamp, RandomGen.
 */
#include "test_framework.h"
#include <random>

// ---- Extracted from SourcePath/Core.h ----
namespace GameEnhance {

inline float Lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

inline float Clamp(float value, float min, float max) {
    return (value < min) ? min : (value > max) ? max : value;
}

class RandomGen {
private:
    static std::random_device rd;
    static std::mt19937 gen;
public:
    static int GetRandomInt(int min = 0, int max = 1000) {
        std::uniform_int_distribution<> range(min, max);
        return range(gen);
    }
    static float GetRandomFloat(float min = 0.0f, float max = 1.0f) {
        std::uniform_real_distribution<float> range(min, max);
        return range(gen);
    }
};

std::random_device RandomGen::rd;
std::mt19937 RandomGen::gen(RandomGen::rd());

} // namespace GameEnhance

// ==================================================================
// Lerp tests
// ==================================================================

TEST(Lerp, t_zero_returns_a) {
    ASSERT_FLOAT_EQ(GameEnhance::Lerp(0.0f, 10.0f, 0.0f), 0.0f);
}

TEST(Lerp, t_one_returns_b) {
    ASSERT_FLOAT_EQ(GameEnhance::Lerp(0.0f, 10.0f, 1.0f), 10.0f);
}

TEST(Lerp, t_half_returns_midpoint) {
    ASSERT_FLOAT_EQ(GameEnhance::Lerp(0.0f, 10.0f, 0.5f), 5.0f);
}

TEST(Lerp, negative_values) {
    ASSERT_FLOAT_EQ(GameEnhance::Lerp(-10.0f, 10.0f, 0.5f), 0.0f);
}

TEST(Lerp, same_endpoints) {
    ASSERT_FLOAT_EQ(GameEnhance::Lerp(5.0f, 5.0f, 0.7f), 5.0f);
}

TEST(Lerp, t_beyond_one_extrapolates) {
    ASSERT_FLOAT_EQ(GameEnhance::Lerp(0.0f, 10.0f, 2.0f), 20.0f);
}

TEST(Lerp, t_negative_extrapolates) {
    ASSERT_FLOAT_EQ(GameEnhance::Lerp(0.0f, 10.0f, -1.0f), -10.0f);
}

TEST(Lerp, quarter) {
    ASSERT_FLOAT_EQ(GameEnhance::Lerp(0.0f, 100.0f, 0.25f), 25.0f);
}

// ==================================================================
// Clamp tests
// ==================================================================

TEST(Clamp, value_within_range) {
    ASSERT_FLOAT_EQ(GameEnhance::Clamp(5.0f, 0.0f, 10.0f), 5.0f);
}

TEST(Clamp, value_below_min) {
    ASSERT_FLOAT_EQ(GameEnhance::Clamp(-5.0f, 0.0f, 10.0f), 0.0f);
}

TEST(Clamp, value_above_max) {
    ASSERT_FLOAT_EQ(GameEnhance::Clamp(15.0f, 0.0f, 10.0f), 10.0f);
}

TEST(Clamp, value_equals_min) {
    ASSERT_FLOAT_EQ(GameEnhance::Clamp(0.0f, 0.0f, 10.0f), 0.0f);
}

TEST(Clamp, value_equals_max) {
    ASSERT_FLOAT_EQ(GameEnhance::Clamp(10.0f, 0.0f, 10.0f), 10.0f);
}

TEST(Clamp, negative_range) {
    ASSERT_FLOAT_EQ(GameEnhance::Clamp(-3.0f, -5.0f, -1.0f), -3.0f);
}

TEST(Clamp, negative_range_below) {
    ASSERT_FLOAT_EQ(GameEnhance::Clamp(-10.0f, -5.0f, -1.0f), -5.0f);
}

TEST(Clamp, negative_range_above) {
    ASSERT_FLOAT_EQ(GameEnhance::Clamp(0.0f, -5.0f, -1.0f), -1.0f);
}

TEST(Clamp, zero_width_range) {
    ASSERT_FLOAT_EQ(GameEnhance::Clamp(5.0f, 3.0f, 3.0f), 3.0f);
}

// ==================================================================
// RandomGen tests
// ==================================================================

TEST(RandomGen, int_within_range) {
    for (int i = 0; i < 100; ++i) {
        int v = GameEnhance::RandomGen::GetRandomInt(5, 10);
        ASSERT_GE(v, 5);
        ASSERT_LE(v, 10);
    }
}

TEST(RandomGen, float_within_range) {
    for (int i = 0; i < 100; ++i) {
        float v = GameEnhance::RandomGen::GetRandomFloat(0.0f, 1.0f);
        ASSERT_GE(v, 0.0f);
        ASSERT_LE(v, 1.0f);
    }
}

TEST(RandomGen, int_single_value_range) {
    int v = GameEnhance::RandomGen::GetRandomInt(7, 7);
    ASSERT_EQ(v, 7);
}

TEST(RandomGen, negative_range) {
    for (int i = 0; i < 50; ++i) {
        int v = GameEnhance::RandomGen::GetRandomInt(-10, -5);
        ASSERT_GE(v, -10);
        ASSERT_LE(v, -5);
    }
}

int main() { return test::run_all(); }
