// Structured rewrites of functions from 08899E28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08899E28 {

using namespace gt::game::structured;

// Tail-calls 0x08899DDC with a0 = 1, a1 = 0xFFFF (v0 still holds 1 when the callee starts).
void func_08899E28(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 1u);
    tail_call(ctx, 0x08899DDCu, {1u, 0xFFFFu});
}

// Reads the float from virtual slot 0x9C of the object at +0xB04 of a1 (called with a1 = 0) and stores it at *a0.
void func_08899FA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, argument(ctx, 1) + 0xB04u);
    const float value = call_float(rt, ctx, word(rt, word(rt, object) + 0x9Cu), {object, 0u});
    put_float(rt, out, value);
}

// When the virtual 0x20 of self returns nonzero, tail-calls 0x0889AB24(self + 0x28, b, a's byte +0x25) with f12 = a's
// float +0x1C.
void func_0889DB3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 a = argument(ctx, 1);
    const u32 b = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, self, 0x20u, {self});
    }
    if (given(ctx) == 0u) return;
    tail_call(ctx, 0x0889AB24u, {self + 0x28u, b, u8_at(rt, a + 0x25u)});
}

} // namespace st_08899E28
} // namespace gt::game

GT_DECOMP(0x08899E28u, gt::game::st_08899E28::func_08899E28, gt::ReturnKind::Word);
GT_DECOMP(0x08899FA8u, gt::game::st_08899E28::func_08899FA8, gt::ReturnKind::Void);
GT_DECOMP(0x0889DB3Cu, gt::game::st_08899E28::func_0889DB3C, gt::ReturnKind::Word);
