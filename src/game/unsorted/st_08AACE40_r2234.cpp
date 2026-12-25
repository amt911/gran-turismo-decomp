// Structured rewrites of functions from 08AACE40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AACE40_r2234 {

using namespace gt::game::structured;

// Constructor (self = this, value = a1): writes vtable 0x08CD5FB8, links the node at self+4 in front of the list head at
// 0x08D77180, calls 0x08C3C138(self+0xC, self, 0x08D70000) and stores value at +0x18; returns what 0x08C3C138 returns.
void func_08AB9F60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CD5FB8u);
    const u32 node = self + 4u;
    const u32 previous = word(rt, 0x08D77180u);
    put(rt, node + 4u, self);
    put(rt, node, previous);
    give(ctx, node);  // v0 holds the node address when the call starts; the callee may hand it back
    put(rt, 0x08D77180u, node);
    call(rt, ctx, 0x08C3C138u, {self + 0xCu, self, 0x08D70000u});
    put(rt, self + 0x18u, value);
}

} // namespace st_08AACE40_r2234
} // namespace gt::game

GT_DECOMP(0x08AB9F60u, gt::game::st_08AACE40_r2234::func_08AB9F60, gt::ReturnKind::Word);
