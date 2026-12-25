// Structured rewrites of functions from 08B5C7D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5C7D0 {

using namespace gt::game::structured;

// Forwards a0 and t1 to 0x08C7464C and returns a0.
void func_08B608A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08C7464Cu, {value, argument(ctx, 5)});
    give(ctx, value);
}

// Stores the vtable 0x08CDB800 at [self], calls virtual slot +4 of the object at self+8 when set, calls 0x08B5C280(self)
// and tail-calls 0x08B64654(self).
void func_08B60AF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 inner = word(rt, self + 8u);
        put(rt, self, 0x08CDB800u);
        if (inner != 0u) call_virtual(rt, ctx, inner, 4u, {inner});
        call(rt, ctx, 0x08B5C280u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Same as 08B60AF8 with the vtable 0x08CDB838.
void func_08B60C2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 inner = word(rt, self + 8u);
        put(rt, self, 0x08CDB838u);
        if (inner != 0u) call_virtual(rt, ctx, inner, 4u, {inner});
        call(rt, ctx, 0x08B5C280u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Same as 08B60AF8 with the vtable 0x08CDB798.
void func_08B60FA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 inner = word(rt, self + 8u);
        put(rt, self, 0x08CDB798u);
        if (inner != 0u) call_virtual(rt, ctx, inner, 4u, {inner});
        call(rt, ctx, 0x08B5C280u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

} // namespace st_08B5C7D0
} // namespace gt::game

GT_DECOMP(0x08B608A0u, gt::game::st_08B5C7D0::func_08B608A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B60AF8u, gt::game::st_08B5C7D0::func_08B60AF8, gt::ReturnKind::Word);
GT_DECOMP(0x08B60C2Cu, gt::game::st_08B5C7D0::func_08B60C2C, gt::ReturnKind::Word);
GT_DECOMP(0x08B60FA4u, gt::game::st_08B5C7D0::func_08B60FA4, gt::ReturnKind::Word);
