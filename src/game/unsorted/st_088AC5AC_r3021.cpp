// Structured rewrites of functions from 088AC5AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088AC5AC_r3021 {

using namespace gt::game::structured;

// Moves the object `self` to the position `value` (f12): scales its velocity (+0x34/+0x38) by the fraction of the old
// position (+4) to end (+0x18) span covered, advances the point at +0x10 and ends in 0x088AB798(self, self+4, 1).
void func_088AC5AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved callers(rt, ctx, frame, {{17u, 4u}, {16u, 0u}, {31u, 8u}});
        put_float(rt, frame.at(0x10u), float_argument(ctx, 8));  // the caller's f20
        const u32 member = self + 0x2Cu;
        const float start = float_at(rt, self + 4u);
        const float span = float_at(rt, self + 0x18u) - start;
        float fraction = 0.0f;
        if (span != 0.0f) fraction = (value - start) / span;
        put_float(rt, self + 4u, value);
        call(rt, ctx, 0x08B4A560u, {member}, {fraction});
        const float x = psp_mul(fraction, float_at(rt, self + 0x34u));
        const float y = psp_mul(fraction, float_at(rt, self + 0x38u));
        put_float(rt, self + 0x34u, x);
        put_float(rt, self + 0x38u, y);
        call(rt, ctx, 0x08B4AC0Cu, {self + 8u, self + 8u, member});
        const float moved_x = float_at(rt, self + 0x10u) + float_at(rt, self + 0x34u);
        const float moved_y = float_at(rt, self + 0x14u) + float_at(rt, self + 0x38u);
        put_float(rt, self + 0x10u, moved_x);
        put_float(rt, self + 0x14u, moved_y);
    }
    tail_call(ctx, 0x088AB798u, {self, self + 4u, 1u});
}

} // namespace st_088AC5AC_r3021
} // namespace gt::game

GT_DECOMP(0x088AC5ACu, gt::game::st_088AC5AC_r3021::func_088AC5AC, gt::ReturnKind::Word);
