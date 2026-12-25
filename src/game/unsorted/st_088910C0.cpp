// Structured rewrites of functions from 088910C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088910C0 {

using namespace gt::game::structured;

// Calls 0x08890288(a0+8, word at a0, word at a0+4) inside a 0x10-byte frame and returns its result.
void func_088910C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 low = word(rt, self);
    const u32 high = word(rt, self + 4u);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08890288u, {self + 8u, low, high});
}

// When 0x08891568 accepts (a0, a1), configures the sub-object at (*a0)+0x14: 0x08891D60(sub, 1),
// 0x08891D28(sub, a1 & 0xFF), then tail-calls 0x08891984(sub) after closing the frame.
void func_08891E08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x08891568u, {self, argument(ctx, 1)}) == 0u) return;
        const u32 object = word(rt, self);
        call(rt, ctx, 0x08891D60u, {object + 0x14u, 1u});
        call(rt, ctx, 0x08891D28u, {word(rt, self) + 0x14u, flag});
        give(ctx, word(rt, self) + 0x14u);
    }
    tail_call(ctx, 0x08891984u, {given(ctx)});
}

// Destructor: stores vtable 0x08CC20A8, releases the objects at +0x38 and +0x30 through their slot +4 and clears both slots,
// calls 0x088F897C(self) and tail-calls 0x08B64654(self).
void func_0889844C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC20A8u);
        const u32 first = word(rt, self + 0x38u);
        if (first != 0u) call_virtual(rt, ctx, first, 4u, {first});
        put(rt, self + 0x38u, 0u);
        const u32 second = word(rt, self + 0x30u);
        if (second != 0u) call_virtual(rt, ctx, second, 4u, {second});
        put(rt, self + 0x30u, 0u);
        call(rt, ctx, 0x088F897Cu, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

} // namespace st_088910C0
} // namespace gt::game

GT_DECOMP(0x088910C0u, gt::game::st_088910C0::func_088910C0, gt::ReturnKind::Word);
GT_DECOMP(0x08891E08u, gt::game::st_088910C0::func_08891E08, gt::ReturnKind::Word);
GT_DECOMP(0x0889844Cu, gt::game::st_088910C0::func_0889844C, gt::ReturnKind::Word);
