// Structured rewrites of functions from 08A56630 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A56630 {

using namespace gt::game::structured;

// (out, holder, value): asks holder's handler (holder+0x14) through vtable slot +0x140 with (out, handler, holder, value) and returns out.
void func_08A56630(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 handler = word(rt, holder + 0x14u);
    if (handler == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF798u});
    call_virtual(rt, ctx, handler, 0x140u, {out, handler, holder, value});
    give(ctx, out);
}

} // namespace st_08A56630
} // namespace gt::game

GT_DECOMP(0x08A56630u, gt::game::st_08A56630::func_08A56630, gt::ReturnKind::Word);
