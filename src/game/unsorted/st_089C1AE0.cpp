// Structured rewrites of functions from 089C1AE0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C1AE0 {

using namespace gt::game::structured;

namespace {

// Float arguments for a tail call (f12, f13) of a function of this batch.
static void set_float_argument_12(AllegrexContext &ctx, float value) { ctx.fpr[12] = value; }
static void set_float_argument_13(AllegrexContext &ctx, float value) { ctx.fpr[13] = value; }

} // namespace

// When the object at self+0x78 exists: fills two floats at sp/sp+4 from it (0x0896A35C), builds the transform
// (0x089C172C), stacks self+0x90/0x94 with those two floats and applies them (0x089C19E8, f12 = float(self+0xA0)),
// then 0x089C1AD4(self). Leaves v0 as loaded from self+0x78 (0 when absent).
void func_089C1AE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(0u);
    const u32 second = frame.at(4u);
    const u32 object = word(rt, self + 0x78u);
    give(ctx, object);
    if (object != 0u) {
        call(rt, ctx, 0x0896A35Cu, {object, 0u, 0u, first, second});
        call(rt, ctx, 0x089C172Cu, {self, word(rt, self + 0x78u)});
        put_float(rt, frame.at(0x14u), float_at(rt, self + 0x94u));
        put_float(rt, frame.at(0x10u), float_at(rt, self + 0x90u));
        put_float(rt, frame.at(0x1Cu), float_at(rt, second));
        put_float(rt, frame.at(0x18u), float_at(rt, first));
        call_full(rt, ctx, 0x089C19E8u, {self, frame.at(0x10u)}, {float_at(rt, self + 0xA0u)});
        call(rt, ctx, 0x089C1AD4u, {self});
    }
}

// Blends two four-float vectors element by element with the per-element factors at a2 and strength f12: returns untouched
// when all four floats of a0 already equal a1's, else calls 0x089C1FDC(first + i, second + i) with f12 = factor,
// f13 = strength for the first three and tail-calls it for the fourth.
void func_089C2024(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 factors = argument(ctx, 2);
    const float strength = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (float_at(rt, first) == float_at(rt, second)
        && float_at(rt, first + 4u) == float_at(rt, second + 4u)
        && float_at(rt, first + 8u) == float_at(rt, second + 8u)
        && float_at(rt, first + 0xCu) == float_at(rt, second + 0xCu)) {
        return;
    }
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) {
        call_full(rt, ctx, 0x089C1FDCu, {first + offset, second + offset}, {float_at(rt, factors + offset), strength});
    }
    set_float_argument_12(ctx, float_at(rt, factors + 0xCu));
    set_float_argument_13(ctx, strength);
    tail_call(ctx, 0x089C1FDCu, {first + 0xCu, second + 0xCu});
}

} // namespace st_089C1AE0
} // namespace gt::game

GT_DECOMP(0x089C1AE0u, gt::game::st_089C1AE0::func_089C1AE0, gt::ReturnKind::Word);
GT_DECOMP(0x089C2024u, gt::game::st_089C1AE0::func_089C2024, gt::ReturnKind::Word);
