// Structured rewrites of functions from 0881E0AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881E0AC {

using namespace gt::game::structured;

// Passes three sums of floats of the object at self+0xC, each converted by 0x08B70F28, to 0x08B96B54 on the output (a1) under
// the keys 0x08C9F858, 0x08C9F868 and 0x08C9F878.
void func_08871614(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    u32 low = 0u;
    u32 high = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame, {{16u, 0u}, {31u, 4u}});
        const u32 source = word(rt, self + 0xCu);
        const float x = float_at(rt, source + 4u) + float_at(rt, source + 0x1Cu);
        const float y = float_at(rt, source + 0x28u) + float_at(rt, source + 0x40u);
        const float z = float_at(rt, source + 0x4Cu) + float_at(rt, source + 0x64u);
        const GuestResult first = call_full(rt, ctx, 0x08B70F28u, {}, {x});
        call(rt, ctx, 0x08B96B54u, {output, 0x08C9F858u, first.v0, first.v1});
        const GuestResult second = call_full(rt, ctx, 0x08B70F28u, {}, {y});
        call(rt, ctx, 0x08B96B54u, {output, 0x08C9F868u, second.v0, second.v1});
        // the third result stays in v0/v1 for the tail call
        call_full(rt, ctx, 0x08B70F28u, {}, {z});
        low = given(ctx);
        high = given_high(ctx);
    }
    tail_call(ctx, 0x08B96B54u, {output, 0x08C9F878u, low, high});
}

} // namespace st_0881E0AC
} // namespace gt::game

GT_DECOMP(0x08871614u, gt::game::st_0881E0AC::func_08871614, gt::ReturnKind::Word);
