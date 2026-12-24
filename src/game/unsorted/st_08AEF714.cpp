// Structured rewrites of functions from 08AEF714 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEF714 {

using namespace gt::game::structured;

// Copies the 4-float vector at a1 to a0, then runs the transform selected by mode (a3, 0..5) on a0 with the vector at a2
// (mode 0 calls 0x08B4C030 with vector.z, 0x08B4BF18 with vector.y, then tail calls 0x08B4BE00 with vector.x; modes
// 1..5 jump (with the frame closed) to 0x08B4CB74, 0x08B4CCBC, 0x08B4C8E4, 0x08B4CA2C, 0x08B4CE04 with f12=x, f13=y, f14=z).
// Returns 1 when mode is in range, else 0 (v0 from the range test).
void func_08AF56D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 vector = argument(ctx, 2);
    const u32 mode = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {31u, 8u}});
    const float x = float_at(rt, source);
    const float y = float_at(rt, source + 4u);
    const float z = float_at(rt, source + 8u);
    const float w = float_at(rt, source + 0xCu);
    const u32 in_range = mode < 6u ? 1u : 0u;
    put_float(rt, self, x);
    put_float(rt, self + 4u, y);
    put_float(rt, self + 8u, z);
    put_float(rt, self + 0xCu, w);
    give(ctx, in_range);
    if (in_range == 0u) return;
    // Tail calls, but with float arguments: make them calls (v0 keeps the range test's 1).
    switch (mode) {
    case 0u:
        call(rt, ctx, 0x08B4C030u, {self}, {float_at(rt, vector + 8u)});
        call(rt, ctx, 0x08B4BF18u, {self}, {float_at(rt, vector + 4u)});
        call(rt, ctx, 0x08B4BE00u, {self}, {float_at(rt, vector)});
        break;
    case 1u:
        call(rt, ctx, 0x08B4CB74u, {self}, {float_at(rt, vector), float_at(rt, vector + 4u), float_at(rt, vector + 8u)});
        break;
    case 2u:
        call(rt, ctx, 0x08B4CCBCu, {self}, {float_at(rt, vector), float_at(rt, vector + 4u), float_at(rt, vector + 8u)});
        break;
    case 3u:
        call(rt, ctx, 0x08B4C8E4u, {self}, {float_at(rt, vector), float_at(rt, vector + 4u), float_at(rt, vector + 8u)});
        break;
    case 4u:
        call(rt, ctx, 0x08B4CA2Cu, {self}, {float_at(rt, vector), float_at(rt, vector + 4u), float_at(rt, vector + 8u)});
        break;
    default:
        call(rt, ctx, 0x08B4CE04u, {self}, {float_at(rt, vector), float_at(rt, vector + 4u), float_at(rt, vector + 8u)});
        break;
    }
}

} // namespace st_08AEF714
} // namespace gt::game

GT_DECOMP(0x08AF56D8u, gt::game::st_08AEF714::func_08AF56D8, gt::ReturnKind::Word);
