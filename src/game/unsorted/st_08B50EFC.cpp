// Structured rewrites of functions from 08B50EFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B50EFC {

using namespace gt::game::structured;

// Forwards the call to the object held at a0+0x38: its vtable method at +0x124 (checked with 0x08A5BB7C when null),
// tail call. A null holder only calls the check and then continues with the null pointer, as the asm does.
void func_08B86CA8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = word(rt, argument(ctx, 0) + 0x38u);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C97DC4u});
    const u32 table = word(rt, holder);
    const u32 method = word(rt, table + 0x124u);
    give(ctx, table);
    tail_call(ctx, method, {holder});
}

} // namespace st_08B50EFC
} // namespace gt::game

GT_DECOMP(0x08B86CA8u, gt::game::st_08B50EFC::func_08B86CA8, gt::ReturnKind::Word);
