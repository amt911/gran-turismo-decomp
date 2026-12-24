// Structured rewrites of functions from 08926D84 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08926D84 {

using namespace gt::game::structured;

// (a0 = object, f12 = float; returns f0 = a scaled float): polls 0x08B1ED60 / 0x08B1EFF8 to get a level; when the byte at
// 0x08CF28AC is set the result is the object's +4 float times 0.00390625. Otherwise the word at +0x2C counts to 2 (then
// resets); on the reset with a level above 0.836 the poll runs again and the +8 float becomes its answer times 256.0, and
// f12 above 1.0 sets +8 to 256.0. Then 0x08926564(object) runs with f12 = (+8) - (+4), +4 grows by (+0xC times the
// constant at 0x08CDDD68), and the result is the new +4 times 0.00390625.
void func_08926D84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float requested = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    put_float(rt, frame.at(0x10u), float_argument(ctx, 4));  // the prologue spills f20 here
    call(rt, ctx, 0x08B1ED60u, {0x08CF28A8u});
    const GuestResult polled = call_full(rt, ctx, 0x08B1EFF8u, {given(ctx)});
    const float level = polled.f0;
    give(ctx, 0x08CF0000u);
    if (u8_at(rt, 0x08CF28ACu) != 0u) {
        give_float(ctx, float_at(rt, self + 4u) * float_of(0x3B800000u));
        return;
    }
    const u32 counter = word(rt, self + 0x2Cu);
    const bool loud = float_of(0x3F55F92Du) < level;
    if (signed_of(counter) < 2) {
        put(rt, self + 0x2Cu, counter + 1u);
    } else {
        put(rt, self + 0x2Cu, 0u);
        if (loud) {
            call(rt, ctx, 0x08B1ED60u, {0x08CF28A8u});
            const float fresh = call_float(rt, ctx, 0x08B1EFF8u, {given(ctx)});
            put_float(rt, self + 8u, psp_mul(fresh, float_of(0x43800000u)));
        }
    }
    if (1.0f < requested) put_float(rt, self + 8u, float_of(0x43800000u));
    const float top = float_at(rt, self + 8u);
    const float base = float_at(rt, self + 4u);
    call_full(rt, ctx, 0x08926564u, {self}, {top - base});
    const float increment = float_at(rt, self + 0xCu) * float_at(rt, 0x08CDDD68u);
    const float total = float_at(rt, self + 4u) + increment;
    put_float(rt, self + 4u, total);
    give(ctx, 0x08CE0000u);
    give_float(ctx, psp_mul(total, float_of(0x3B800000u)));
}

} // namespace st_08926D84
} // namespace gt::game

GT_DECOMP(0x08926D84u, gt::game::st_08926D84::func_08926D84, gt::ReturnKind::Float);
