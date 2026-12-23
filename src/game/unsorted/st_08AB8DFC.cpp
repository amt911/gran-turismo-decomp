// Structured rewrites of functions from 08AB8DFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB8DFC {

using namespace gt::game::structured;

// Calls 0x08ABA314, then walks the list at 0x08CFFA18 and calls virtual slot +0x14 of each node's object.
void func_08AB9588(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08ABA314u, {});
    give(ctx, 0x08D00000u);
    for (u32 node = word(rt, 0x08CFFA18u); node != 0u; node = word(rt, node + 4u)) {
        const u32 object = word(rt, node);
        call_virtual(rt, ctx, object, 0x14u, {object});
    }
}

// Constructor (a0 = this, a1 = value): vtable 0x08CD5FB8, links the node at +4 in front of the list head at 0x08D77180,
// calls 0x08C3C138(this + 0xC, this, 0x08D70000) and stores value at +0x18; v0 = this + 4.
void func_08AB9F60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CD5FB8u);
    const u32 node = self + 4u;
    give(ctx, node);
    const u32 previous = word(rt, 0x08D77180u);
    put(rt, node + 4u, self);
    put(rt, node, previous);
    put(rt, 0x08D77180u, node);
    const u32 table_page = 0x08D70000u;
    call(rt, ctx, 0x08C3C138u, {self + 0xCu, self, table_page});
    put(rt, self + 0x18u, value);
    give(ctx, node);
}

} // namespace st_08AB8DFC
} // namespace gt::game

GT_DECOMP(0x08AB9588u, gt::game::st_08AB8DFC::func_08AB9588, gt::ReturnKind::Word);
GT_DECOMP(0x08AB9F60u, gt::game::st_08AB8DFC::func_08AB9F60, gt::ReturnKind::Word);
