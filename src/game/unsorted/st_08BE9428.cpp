// Structured rewrites of functions from 08BE9428 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE9428 {

using namespace gt::game::structured;

// Calls 0x0896A35C with the second argument (a1) as its first argument and self (a0), self+4 and two zeros after it, then returns self.
void func_08BE9428(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0896A35Cu, {value, self, self + 4u, 0u, 0u});
    give(ctx, self);
}

// Evaluates two floats (0x08AA2898 on t0 and t0+4), calls the member at self+0x14/+0x18 on holder[0] + (adjust >> 1), then
// tail-calls the member at self+0x1C/+0x20 on its answer + (adjust >> 1) with (that pointer, object, float1, float2).
// a0 = self, a1 = ? (unused), a2 = holder, t0 = source.
void func_08BFC0C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    const u32 source = argument(ctx, 4);
    float first_value;
    float second_value;
    u32 target;
    u32 second;
    u32 object;
    {
        GuestFrame frame(ctx, 0x20u);
        first_value = call_float(rt, ctx, 0x08AA2898u, {source});
        second_value = call_float(rt, ctx, 0x08AA2898u, {source + 4u});
        const u32 adjust = word(rt, self + 0x18u);
        const u32 base = word(rt, holder);
        const u32 function = word(rt, self + 0x14u);
        const u32 receiver = base + static_cast<u32>(signed_of(adjust) >> 1);
        u32 callee = function;
        if ((adjust & 1u) != 0u) callee = word(rt, word(rt, receiver) + function);
        object = call_pointer(rt, ctx, callee, {receiver, adjust, function});
        const u32 second_adjust = word(rt, self + 0x20u);
        const u32 second_function = word(rt, self + 0x1Cu);
        second = object + static_cast<u32>(signed_of(second_adjust) >> 1);
        target = second_function;
        if ((second_adjust & 1u) != 0u) target = word(rt, word(rt, second) + second_function);
        give(ctx, target);
    }
    tail_call(ctx, target, {second, object, bits_of(first_value), bits_of(second_value)});
}

} // namespace st_08BE9428
} // namespace gt::game

GT_DECOMP(0x08BE9428u, gt::game::st_08BE9428::func_08BE9428, gt::ReturnKind::Word);
GT_DECOMP(0x08BFC0C4u, gt::game::st_08BE9428::func_08BFC0C4, gt::ReturnKind::Word);
