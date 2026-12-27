// Functions that share the helpers of this file.
#include "gt/functions/088A.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// A NaN in the first operand is the result (made quiet), as in the original's arithmetic, whichever way the compiler orders the two.
float quiet(float value) { return float_of(bits_of(value) | 0x00400000u); }
float left_first_mul(float a, float b) { return std::isnan(a) ? quiet(a) : psp_mul(a, b); }
float left_first_add(float a, float b) { return std::isnan(a) ? quiet(a) : a + b; }
float left_first_sub(float a, float b) { return std::isnan(a) ? quiet(a) : a - b; }

} // namespace

// Updates the box of `self`: scales the direction at +0x3C by the time passed since +4, moves the point at +8 along it
// and stores the two corners (+0x4C, +0x54), widened by the margin at +0x3C4, and their size (+0x5C).
GT_FUNCTION(0x088AC8F0u, func_088AC8F0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const Saved saved(game, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    save_floats(game, frame, 0x20u, 1u);
    const u32 direction = self + 0x2Cu;
    const u32 position = self + 0x1Cu;
    float step = left_first_sub(float_at(game, self + 0x18u), float_at(game, self + 4u));
    const float scale = float_at(game, self + 0x434u);
    const float first = float_at(game, self + 0x3Cu);
    const float second = float_at(game, self + 0x40u);
    step = left_first_mul(step, scale);
    put_float(game, direction, first);
    put_float(game, direction + 4u, second);
    func_08B4A560(game, direction, step);
    const float scaled_y = left_first_mul(step, float_at(game, self + 0x48u));
    const float scaled_x = left_first_mul(step, float_at(game, self + 0x44u));
    put_float(game, position, float_at(game, self + 8u));
    put_float(game, self + 0x34u, scaled_x);
    put_float(game, self + 0x38u, scaled_y);
    put_float(game, position + 4u, float_at(game, self + 0xCu));
    func_08B4AC0C(game, position, position, direction);
    put_float(game, self + 0x24u, left_first_add(float_at(game, self + 0x10u), float_at(game, self + 0x34u)));
    put_float(game, self + 0x28u, left_first_add(float_at(game, self + 0x14u), float_at(game, self + 0x38u)));
    const float sign_x = float_at(game, self + 0x2Cu);
    const float low_x = float_at(game, self + 8u);
    const float high_y = float_at(game, self + 0xCu);
    const float low_y = float_at(game, self + 0x20u);
    const float high_x = float_at(game, self + 0x1Cu);
    const float margin = float_at(game, self + 0x3C4u);
    float corner_a;
    float corner_b;
    if (sign_x < 0.0f) {
        corner_a = left_first_sub(high_x, margin);
        corner_b = left_first_add(margin, low_x);
    } else {
        corner_a = left_first_sub(low_x, margin);
        corner_b = left_first_add(margin, high_x);
    }
    float corner_c;
    float corner_d;
    if (float_at(game, self + 0x30u) < 0.0f) {
        corner_c = left_first_add(high_y, margin);
        corner_d = left_first_sub(low_y, margin);
    } else {
        corner_c = left_first_add(low_y, margin);
        corner_d = left_first_sub(high_y, margin);
    }
    put_float(game, self + 0x4Cu, corner_a);
    put_float(game, self + 0x50u, corner_d);
    put_float(game, self + 0x54u, corner_b);
    put_float(game, self + 0x58u, corner_c);
    put_float(game, self + 0x5Cu, left_first_sub(float_at(game, self + 0x54u), float_at(game, self + 0x4Cu)));
    put_float(game, self + 0x60u, left_first_sub(float_at(game, self + 0x58u), float_at(game, self + 0x50u)));
    high_word_before(game, self + 0x4Cu);
    func_088AB798(game, self, self + 0x18u, 0u);
    put8(game, self + 0x43Bu, 0u);
    put8(game, self + 0x439u, 0u);
    put8(game, self + 0x43Au, 0u);
}

} // namespace gt::game
