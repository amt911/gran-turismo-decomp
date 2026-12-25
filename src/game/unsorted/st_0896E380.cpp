// Structured rewrites of functions from 0896E380 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0896E380 {

using namespace gt::game::structured;

// (self, amount): for a positive amount calls 0x0898D8A0(self, amount), for a negative one 0x0898D854(self, -amount);
// v0 is 0 when amount is zero. Both callees receive the amount in a1.
void func_0898D8D4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 amount = argument(ctx, 1);
    if (amount == 0u) {
        give(ctx, 0u);
        return;
    }
    if (signed_of(amount) >= 0) {
        call(rt, ctx, 0x0898D8A0u, {self, amount});
        return;
    }
    call(rt, ctx, 0x0898D854u, {self, 0u - amount});
}

// Tail-calls 0x089A76A4 with the global word at 0x08CF498C.
void func_089A79E8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089A76A4u, {word(rt, 0x08CF498Cu)});
}

} // namespace st_0896E380
} // namespace gt::game

GT_DECOMP(0x0898D8D4u, gt::game::st_0896E380::func_0898D8D4, gt::ReturnKind::Word);
GT_DECOMP(0x089A79E8u, gt::game::st_0896E380::func_089A79E8, gt::ReturnKind::Word);
