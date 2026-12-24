// Structured rewrites of functions from 08996CBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08996CBC_r2034 {

using namespace gt::game::structured;

// Length of the curve 0x08996A18 evaluates for `self`, summed over 8 chords at t = 0.125 .. 1.0.
// The total is stored at self + 0x20 and returned in f0.
void func_08996CBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const u32 end_point = frame.at(0u);
    const u32 end_delta = frame.at(8u);
    const u32 delta = frame.at(0x10u);
    const u32 previous = frame.at(0x18u);
    const u32 point = frame.at(0x20u);
    put_float(rt, self + 0x20u, 0.0f);
    call(rt, ctx, 0x08996A18u, {previous, self}, {0.0f});
    float t = 0.0f;
    float total = 0.0f;
    for (u32 segment = 0u; segment < 7u; ++segment) {
        t += 0.125f;
        call(rt, ctx, 0x08996A18u, {point, self}, {t});
        const u32 y = word(rt, point + 4u);
        const u32 x = word(rt, point);
        put(rt, delta + 4u, y);
        put(rt, delta, x);
        const float accumulated = float_at(rt, self + 0x20u);
        call(rt, ctx, 0x08B4AC30u, {delta, delta, previous});
        const float squared = call_float(rt, ctx, 0x08B4A708u, {delta});
        const float length = std::sqrt(squared);
        const u32 next_x = word(rt, point);
        const u32 next_y = word(rt, point + 4u);
        put(rt, previous, next_x);
        put(rt, previous + 4u, next_y);
        total = accumulated + length;
        put_float(rt, self + 0x20u, total);
    }
    call(rt, ctx, 0x08996A18u, {end_point, self}, {1.0f});
    const u32 end_x = word(rt, end_point);
    const u32 end_y = word(rt, end_point + 4u);
    put(rt, end_delta, end_x);
    put(rt, end_delta + 4u, end_y);
    call(rt, ctx, 0x08B4AC30u, {end_delta, end_delta, previous});
    const float squared = call_float(rt, ctx, 0x08B4A708u, {end_delta});
    const float length = total + std::sqrt(squared);
    put_float(rt, self + 0x20u, length);
    give_float(ctx, length);
}

} // namespace st_08996CBC_r2034
} // namespace gt::game

GT_DECOMP(0x08996CBCu, gt::game::st_08996CBC_r2034::func_08996CBC, gt::ReturnKind::Float);
