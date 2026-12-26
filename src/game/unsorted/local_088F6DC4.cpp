// Functions that share the helpers of this file.
#include "gt/functions/088F.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08B4.hpp"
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

float psp_sub(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a - b;
}

float psp_sqrt(float a) {
    return a < 0.0f ? std::bit_cast<float>(0x7FC00000u) : std::sqrt(a);
}

} // namespace

// a0[0x10] * |a1| / a2[0xC].
GT_FUNCTION(0x088F6DC4u, func_088F6DC4, Float, (Game &game, u32 a0, u32 vector, u32 a2)) {
    const float x = float_at(game, vector);
    const float y = float_at(game, vector + 0x4u);
    const float z = float_at(game, vector + 0x8u);
    const float factor = float_at(game, a0 + 0x10u);
    const float divisor = float_at(game, a2 + 0xCu);
    const float length = psp_sqrt(psp_add(psp_add(hot::psp_mul(x, x), hot::psp_mul(y, y)), hot::psp_mul(z, z)));
    return hot::psp_mul(factor, length) / divisor;
}

// Sets the two corners of a rectangle from position and size.
GT_FUNCTION(0x089E0440u, func_089E0440, Word, (Game &game, u32 self, float f0, float f1, float f2, float f3)) {
    const float right = psp_add(f0, f2);
    const float bottom = psp_add(f1, f3);
    const float left = psp_add(f0, 0.0f);
    const float top = psp_add(f1, 0.0f);
    put_float(game, self + 0x1F8u, right);
    put_float(game, self + 0x204u, bottom);
    put_float(game, self + 0x1F4u, top);
    put_float(game, self + 0x200u, left);
    put_float(game, self + 0x1E8u, left);
    put_float(game, self + 0x1ECu, top);
    put_float(game, self + 0x1F0u, right);
    put_float(game, self + 0x1FCu, bottom);
    return func_089E00E4(game, self);
}

// Adds a scalar to the four floats.
GT_FUNCTION(0x08B4A638u, func_08B4A638, Void, (Game &game, u32 self, float scalar)) {
    const float x = float_at(game, self);
    const float y = float_at(game, self + 0x4u);
    const float z = float_at(game, self + 0x8u);
    const float w = float_at(game, self + 0xCu);
    const float new_x = psp_add(x, scalar);
    const float new_y = psp_add(scalar, y);
    const float new_w = psp_add(scalar, w);
    const float new_z = psp_add(scalar, z);
    put_float(game, self, new_x);
    put_float(game, self + 0xCu, new_w);
    put_float(game, self + 0x4u, new_y);
    put_float(game, self + 0x8u, new_z);
}

// Subtracts a scalar from the four floats.
GT_FUNCTION(0x08B4A66Cu, func_08B4A66C, Void, (Game &game, u32 self, float scalar)) {
    const float x = float_at(game, self);
    const float y = float_at(game, self + 0x4u);
    const float z = float_at(game, self + 0x8u);
    const float w = float_at(game, self + 0xCu);
    const float new_x = psp_sub(x, scalar);
    const float new_y = psp_sub(y, scalar);
    const float new_w = psp_sub(w, scalar);
    const float new_z = psp_sub(z, scalar);
    put_float(game, self, new_x);
    put_float(game, self + 0xCu, new_w);
    put_float(game, self + 0x4u, new_y);
    put_float(game, self + 0x8u, new_z);
}

} // namespace gt::game
