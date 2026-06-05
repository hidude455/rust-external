#pragma once
/*
 * Minimal unit-test framework (header-only, zero dependencies).
 *
 * Usage:
 *   #include "test_framework.h"
 *
 *   TEST(SuiteName, test_name) {
 *       ASSERT_EQ(1 + 1, 2);
 *       ASSERT_TRUE(true);
 *   }
 *
 *   int main() { return test::run_all(); }
 */

#include <cmath>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

namespace test {

struct TestCase {
    std::string suite;
    std::string name;
    std::function<void()> fn;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> cases;
    return cases;
}

inline int& fail_count() {
    static int n = 0;
    return n;
}
inline int& pass_count() {
    static int n = 0;
    return n;
}

struct Registrar {
    Registrar(const char* suite, const char* name, std::function<void()> fn) {
        registry().push_back({suite, name, fn});
    }
};

inline int run_all() {
    int passed = 0, failed = 0;
    for (auto& tc : registry()) {
        int before = fail_count();
        tc.fn();
        if (fail_count() == before) {
            std::cout << "  PASS  " << tc.suite << "::" << tc.name << "\n";
            passed++;
        } else {
            std::cout << "  FAIL  " << tc.suite << "::" << tc.name << "\n";
            failed++;
        }
    }
    std::cout << "\n=== " << passed << " passed, " << failed << " failed, "
              << pass_count() << " assertions ===\n";
    return failed ? 1 : 0;
}

} // namespace test

// ---------- macros ----------

#define TEST_CONCAT_(a, b) a##b
#define TEST_CONCAT(a, b) TEST_CONCAT_(a, b)

#define TEST(suite, name)                                                      \
    static void TEST_CONCAT(test_fn_, __LINE__)();                             \
    static test::Registrar TEST_CONCAT(test_reg_, __LINE__)(                   \
        #suite, #name, TEST_CONCAT(test_fn_, __LINE__));                       \
    static void TEST_CONCAT(test_fn_, __LINE__)()

#define ASSERT_TRUE(expr)                                                      \
    do {                                                                        \
        test::pass_count()++;                                                   \
        if (!(expr)) {                                                          \
            test::fail_count()++;                                               \
            std::cerr << "    ASSERT_TRUE(" #expr ") failed at "               \
                      << __FILE__ << ":" << __LINE__ << "\n";                  \
        }                                                                       \
    } while (0)

#define ASSERT_FALSE(expr) ASSERT_TRUE(!(expr))

#define ASSERT_EQ(a, b)                                                        \
    do {                                                                        \
        test::pass_count()++;                                                   \
        if (!((a) == (b))) {                                                    \
            test::fail_count()++;                                               \
            std::cerr << "    ASSERT_EQ(" #a ", " #b ") failed at "            \
                      << __FILE__ << ":" << __LINE__ << "\n";                  \
        }                                                                       \
    } while (0)

#define ASSERT_NE(a, b)                                                        \
    do {                                                                        \
        test::pass_count()++;                                                   \
        if ((a) == (b)) {                                                       \
            test::fail_count()++;                                               \
            std::cerr << "    ASSERT_NE(" #a ", " #b ") failed at "            \
                      << __FILE__ << ":" << __LINE__ << "\n";                  \
        }                                                                       \
    } while (0)

#define ASSERT_FLOAT_EQ(a, b)                                                  \
    do {                                                                        \
        test::pass_count()++;                                                   \
        if (std::fabs(static_cast<double>(a) - static_cast<double>(b)) > 1e-5) {\
            test::fail_count()++;                                               \
            std::cerr << "    ASSERT_FLOAT_EQ(" #a ", " #b ") failed ("        \
                      << (a) << " vs " << (b) << ") at "                       \
                      << __FILE__ << ":" << __LINE__ << "\n";                  \
        }                                                                       \
    } while (0)

#define ASSERT_NEAR(a, b, tol)                                                 \
    do {                                                                        \
        test::pass_count()++;                                                   \
        if (std::fabs(static_cast<double>(a) - static_cast<double>(b)) > (tol)) {\
            test::fail_count()++;                                               \
            std::cerr << "    ASSERT_NEAR(" #a ", " #b ", " #tol ") failed ("  \
                      << (a) << " vs " << (b) << ") at "                       \
                      << __FILE__ << ":" << __LINE__ << "\n";                  \
        }                                                                       \
    } while (0)

#define ASSERT_GT(a, b)                                                        \
    do {                                                                        \
        test::pass_count()++;                                                   \
        if (!((a) > (b))) {                                                     \
            test::fail_count()++;                                               \
            std::cerr << "    ASSERT_GT(" #a ", " #b ") failed at "            \
                      << __FILE__ << ":" << __LINE__ << "\n";                  \
        }                                                                       \
    } while (0)

#define ASSERT_LT(a, b)                                                        \
    do {                                                                        \
        test::pass_count()++;                                                   \
        if (!((a) < (b))) {                                                     \
            test::fail_count()++;                                               \
            std::cerr << "    ASSERT_LT(" #a ", " #b ") failed at "            \
                      << __FILE__ << ":" << __LINE__ << "\n";                  \
        }                                                                       \
    } while (0)

#define ASSERT_GE(a, b)                                                        \
    do {                                                                        \
        test::pass_count()++;                                                   \
        if (!((a) >= (b))) {                                                    \
            test::fail_count()++;                                               \
            std::cerr << "    ASSERT_GE(" #a ", " #b ") failed at "            \
                      << __FILE__ << ":" << __LINE__ << "\n";                  \
        }                                                                       \
    } while (0)

#define ASSERT_LE(a, b)                                                        \
    do {                                                                        \
        test::pass_count()++;                                                   \
        if (!((a) <= (b))) {                                                    \
            test::fail_count()++;                                               \
            std::cerr << "    ASSERT_LE(" #a ", " #b ") failed at "            \
                      << __FILE__ << ":" << __LINE__ << "\n";                  \
        }                                                                       \
    } while (0)

#define ASSERT_THROWS(expr)                                                    \
    do {                                                                        \
        test::pass_count()++;                                                   \
        bool threw = false;                                                     \
        try { expr; } catch (...) { threw = true; }                            \
        if (!threw) {                                                           \
            test::fail_count()++;                                               \
            std::cerr << "    ASSERT_THROWS(" #expr ") failed at "             \
                      << __FILE__ << ":" << __LINE__ << "\n";                  \
        }                                                                       \
    } while (0)
