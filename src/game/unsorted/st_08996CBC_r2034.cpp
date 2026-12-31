// Structured rewrites of functions from 08996CBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0899.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Length of the curve 0x08996A18 evaluates for `self`, summed over 8 chords at t = 0.125 .. 1.0.
// The total is stored at self + 0x20 and returned in f0.
GT_FUNCTION(0x08996CBCu, compute_curve_length, Void, (Game &game, Ptr<Object_08995CB0> self)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32[2], end_point, 0u);
    const u32 end_delta = frame.at(8u);
    const u32 delta = frame.at(0x10u);
    const u32 previous = frame.at(0x18u);
    const u32 point = frame.at(0x20u);
    self->curve_length = 0.0f;
    evaluate_cubic_bezier(game, previous, self, 0.0f);
    float t = 0.0f;
    float total = 0.0f;
    for (u32 segment = 0u; segment < 7u; ++segment) {
        t += 0.125f;
        evaluate_cubic_bezier(game, point, self, t);
        const u32 y = word(game, point + 4u);
        const u32 x = word(game, point);
        put(game, delta + 4u, y);
        put(game, delta, x);
        const float accumulated = self->curve_length;
        subtract_vector2(game, delta, delta, previous);
        const float squared = func_08B4A708(game, delta);
        const float length = std::sqrt(squared);
        const u32 next_x = word(game, point);
        const u32 next_y = word(game, point + 4u);
        put(game, previous, next_x);
        put(game, previous + 4u, next_y);
        total = accumulated + length;
        self->curve_length = total;
    }
    evaluate_cubic_bezier(game, address_of(end_point[0]), self, 1.0f);
    const u32 end_x = end_point[0];
    const u32 end_y = end_point[1];
    put(game, end_delta, end_x);
    put(game, end_delta + 4u, end_y);
    subtract_vector2(game, end_delta, end_delta, previous);
    const float squared = func_08B4A708(game, end_delta);
    const float length = total + std::sqrt(squared);
    self->curve_length = length;
}

} // namespace gt::game
