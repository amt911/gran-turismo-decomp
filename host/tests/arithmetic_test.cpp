// What the decompiled code takes for granted of the processor and of the compiler, and another processor does otherwise.
#include "gt/fpu.hpp"

#include <cstdint>
#include <cstdio>
#include <limits>

namespace {

int failures = 0;

void check(bool condition, const char *what) {
    if (condition) return;
    std::fprintf(stderr, "FAIL: %s\n", what);
    ++failures;
}

__attribute__((noinline)) float product_and_sum(float a, float b, float c) { return a * b + c; }
__attribute__((noinline)) bool below_zero(char letter) { return letter < 0; }

}  // namespace

int main() {
    const float a = 1.0f + 0x1p-12f;  // its square is 1 + 2^-11 + 2^-24, and a float has no room for the last part
    check(product_and_sum(a, a, -(1.0f + 0x1p-11f)) == 0.0f, "a product is rounded before something is added to it");
    check(below_zero(static_cast<char>(0xFF)), "char has a sign");
    volatile float large = 3e9f, small = -3e9f, none = std::numeric_limits<float>::quiet_NaN();
    check(gt::trunc_word(large) == 0x7FFFFFFF && gt::trunc_word(small) == std::numeric_limits<std::int32_t>::min() && gt::trunc_word(none) == 0x7FFFFFFF,
          "a number without room in an integer gives the nearest one, and what is not a number the largest");
    if (failures == 0) std::printf("ok\n");
    return failures == 0 ? 0 : 1;
}
