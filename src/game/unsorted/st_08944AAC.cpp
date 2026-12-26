// Structured rewrites of functions from 08944AAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08944AAC {

using namespace gt::game::structured;

namespace {

// Float operations in the asm's operand order: with two NaN operands the first one's payload (quieted) is the result,
// which a plain a + b, a - b, a * b or a / b does not promise (the compiler may swap the operands).
static bool nan_result_r3218(float a, float b, float &result) {
    if (!std::isnan(a) && !std::isnan(b)) return false;
    result = float_of(bits_of(std::isnan(a) ? a : b) | 0x00400000u);
    return true;
}
static float add_r3218(float a, float b) {
    float result;
    return nan_result_r3218(a, b, result) ? result : a + b;
}
static float subtract_r3218(float a, float b) {
    float result;
    return nan_result_r3218(a, b, result) ? result : a - b;
}
static float multiply_r3218(float a, float b) {
    float result;
    return nan_result_r3218(a, b, result) ? result : psp_mul(a, b);
}
static float divide_r3218(float a, float b) {
    float result;
    return nan_result_r3218(a, b, result) ? result : a / b;
}

// Limits a value to [0, 1]; a NaN passes through.
static float clamp_unit_r3218(float value) {
    if (1.0f < value) return 1.0f;
    if (value < 0.0f) return 0.0f;
    return value;
}

// neg.s flips the sign bit, NaN included; kept out of line so the compiler cannot fold the negation into a multiply.
[[gnu::noinline]] static float negate_float_r3218(float value) {
    return float_of(bits_of(value) ^ 0x80000000u);
}

} // namespace

} // namespace st_08944AAC
} // namespace gt::game

