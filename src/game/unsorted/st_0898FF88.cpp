// Structured rewrites of functions from 0898FF88 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0898FF88 {

using namespace gt::game::structured;

// Calls 0x08BF08A8() (which ignores the argument and answers an object) and reads its field +0x14 into v1.
// If that field is non-zero the function returns it with v0 left as the object; otherwise it tail-calls 0x089959D4(self).
void func_0898FF88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call(rt, ctx, 0x08BF08A8u, {self});
        const u32 field_14 = word(rt, given(ctx) + 0x14u);
        if (field_14 != 0u) return;  // v0 stays the object the call answered
    }
    tail_call(ctx, 0x089959D4u, {self});
}

// Calls 0x08BF09B0() (which ignores the argument and answers an object) and reads its field +0x14 into v1.
// If that field is non-zero the function returns it with v0 left as the object; otherwise it tail-calls 0x08A0E050(self).
void func_089941F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call(rt, ctx, 0x08BF09B0u, {self});
        const u32 field_14 = word(rt, given(ctx) + 0x14u);
        if (field_14 != 0u) return;  // v0 stays the object the call answered
    }
    tail_call(ctx, 0x08A0E050u, {self});
}

} // namespace st_0898FF88
} // namespace gt::game

GT_DECOMP(0x0898FF88u, gt::game::st_0898FF88::func_0898FF88, gt::ReturnKind::Word);
GT_DECOMP(0x089941F0u, gt::game::st_0898FF88::func_089941F0, gt::ReturnKind::Word);
