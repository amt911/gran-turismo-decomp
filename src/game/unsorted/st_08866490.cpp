// Structured rewrites of functions from 08866490 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08866490 {

using namespace gt::game::structured;

// When index (a1) is non-negative and below 64, stores -1 at self + index * 4 + 4; v0 = index * 4.
void func_08866490(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    if (signed_of(index) < 0) return;
    const u32 offset = index * 4u;
    if (index >= 0x40u) {
        give(ctx, offset);
        return;
    }
    put(rt, self + offset + 4u, 0xFFFFFFFFu);
    give(ctx, 0xFFFFFFFFu);
}

// Initialises the object at a0: sets its vtable to 0x08CBFE58, clears +0x14 and fills the four floats at +4 with 1.0; v0 = a0 + 0x10.
void func_0887BE64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self, 0x08CBFE58u);
    put(rt, self + 0x14u, 0u);
    give_float(ctx, 1.0f);
    u32 cursor = self;
    for (u32 i = 0u; i != 4u; ++i) {
        put_float(rt, cursor + 4u, 1.0f);
        cursor += 4u;
    }
    give(ctx, cursor);
}

} // namespace st_08866490
} // namespace gt::game

GT_DECOMP(0x08866490u, gt::game::st_08866490::func_08866490, gt::ReturnKind::Word);
GT_DECOMP(0x0887BE64u, gt::game::st_08866490::func_0887BE64, gt::ReturnKind::Word);
