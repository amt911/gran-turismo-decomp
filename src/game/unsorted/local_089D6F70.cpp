// Functions that share the helpers of this file.
#include "gt/functions/089D.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a + b;
}

} // namespace

// Polynomial term: x^3 * scale + offset.
GT_FUNCTION(0x089D6F70u, func_089D6F70, Float, (Game &, float x, float next_f1, float scaled)) {
    float power = hot::psp_mul(scaled, x);
    power = hot::psp_mul(x, power);
    power = hot::psp_mul(x, power);
    return psp_add(hot::psp_mul(x, power), next_f1);
}

// Polynomial term: x^4 * scale + offset.
GT_FUNCTION(0x089D7060u, func_089D7060, Float, (Game &, float x, float next_f1, float scaled)) {
    float power = hot::psp_mul(scaled, x);
    power = hot::psp_mul(x, power);
    power = hot::psp_mul(x, power);
    power = hot::psp_mul(x, power);
    return psp_add(hot::psp_mul(x, power), next_f1);
}

} // namespace gt::game
