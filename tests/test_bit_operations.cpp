/*
 * Unit tests for ROL32 / ROR32 bit-rotation macros from offsets.h.
 */
#include "test_framework.h"
#include <cstdint>

// ---- Extracted from SourcePath/offsets.h ----
// Guarded versions avoid UB / warnings when s == 0 (shift-by-32).
#define ROL32(v, s) (((s) == 0) ? (v) : (((v) << (s)) | ((v) >> (32 - (s)))))
#define ROR32(v, s) (((s) == 0) ? (v) : (((v) >> (s)) | ((v) << (32 - (s)))))

// ==================================================================
// ROL32 tests
// ==================================================================

TEST(ROL32, rotate_zero) {
    ASSERT_EQ(ROL32(0u, 5), 0u);
}

TEST(ROL32, rotate_by_zero) {
    ASSERT_EQ(ROL32(0x12345678u, 0), 0x12345678u);
}

TEST(ROL32, rotate_by_one) {
    // 1 << 1 = 2, no wrap
    ASSERT_EQ(ROL32(1u, 1), 2u);
}

TEST(ROL32, rotate_by_four) {
    // 0x12345678 << 4 = 0x23456781 (with wrap)
    ASSERT_EQ(ROL32(0x12345678u, 4), 0x23456781u);
}

TEST(ROL32, rotate_high_bit_wraps) {
    // 0x80000000 rotated left by 1 => 0x00000001
    ASSERT_EQ(ROL32(0x80000000u, 1), 0x00000001u);
}

TEST(ROL32, full_rotation_identity) {
    // Rotating by 32 should give back the original (note: only works with
    // the unsigned type; we test 16 + 16)
    uint32_t v = 0xDEADBEEF;
    ASSERT_EQ(ROL32(ROL32(v, 16), 16), v);
}

TEST(ROL32, rotate_24) {
    ASSERT_EQ(ROL32(0x000000FFu, 24), 0xFF000000u);
}

// ==================================================================
// ROR32 tests
// ==================================================================

TEST(ROR32, rotate_zero) {
    ASSERT_EQ(ROR32(0u, 5), 0u);
}

TEST(ROR32, rotate_by_zero) {
    ASSERT_EQ(ROR32(0xABCDEF01u, 0), 0xABCDEF01u);
}

TEST(ROR32, rotate_by_one) {
    // 1 >> 1 => wraps to 0x80000000
    ASSERT_EQ(ROR32(1u, 1), 0x80000000u);
}

TEST(ROR32, rotate_by_four) {
    ASSERT_EQ(ROR32(0x12345678u, 4), 0x81234567u);
}

TEST(ROR32, full_rotation_identity) {
    uint32_t v = 0xCAFEBABE;
    ASSERT_EQ(ROR32(ROR32(v, 16), 16), v);
}

// ==================================================================
// ROL / ROR are inverses
// ==================================================================

TEST(BitRotation, rol_ror_inverse) {
    uint32_t v = 0x13579BDF;
    for (int shift = 0; shift < 32; ++shift) {
        uint32_t rotated = ROL32(v, shift);
        uint32_t back = ROR32(rotated, shift);
        ASSERT_EQ(back, v);
    }
}

TEST(BitRotation, ror_rol_inverse) {
    uint32_t v = 0x2468ACE0;
    for (int shift = 0; shift < 32; ++shift) {
        uint32_t rotated = ROR32(v, shift);
        uint32_t back = ROL32(rotated, shift);
        ASSERT_EQ(back, v);
    }
}

int main() { return test::run_all(); }
