// Structured rewrites of functions from 089A79E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A79E8 {

using namespace gt::game::structured;

// Calls 0x08BFF624(self); when the object it returns has no word at +0x14, tail-calls 0x0897D66C with self + 0x38.
// v0 stays the object the first call answered on both paths.
void func_089BCC58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08BFF624u, {self});
        if (word(rt, given(ctx) + 0x14u) != 0u) return;  // v0 stays the object the call answered
    }
    tail_call(ctx, 0x0897D66Cu, {self + 0x38u});
}

// Calls 0x08BFFCE4(self); when the object it returns has no word at +0x14, tail-calls 0x089E2EE4(self).
// v0 stays the object the first call answered on both paths.
void func_089C063C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08BFFCE4u, {self});
        if (word(rt, given(ctx) + 0x14u) != 0u) return;  // v0 stays the object the call answered
    }
    tail_call(ctx, 0x089E2EE4u, {self});
}

} // namespace st_089A79E8
} // namespace gt::game

GT_DECOMP(0x089BCC58u, gt::game::st_089A79E8::func_089BCC58, gt::ReturnKind::Word);
GT_DECOMP(0x089C063Cu, gt::game::st_089A79E8::func_089C063C, gt::ReturnKind::Word);
