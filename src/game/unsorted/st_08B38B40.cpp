// Structured rewrites of functions from 08B38B40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B38B40 {

using namespace gt::game::structured;

// Initialises the object at a0: vtable 0x08CDA928, table 0x08CDA908, zero fields; +0x10 takes the word at a1+4
// (retained when non-null), then vtable 0x08CDA8E8. Returns 0x08CDA8E8.
void func_08B39424(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 table = 0x08CDA908u;
    put(rt, self, 0x08CDA928u);
    put(rt, self + 4u, 0u);
    put16(rt, self + 8u, 0u);
    const u32 member = word(rt, source + 4u);
    put(rt, self + 0xCu, 0x08CDA8F8u);
    put(rt, self + 0x10u, member);
    if (member != 0u) retain_block(rt, ctx, member);
    const u32 vtable = 0x08CDA8E8u;
    put(rt, self + 0x1Cu, table);
    put(rt, self + 0xCu, vtable);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x14u, table);
    put(rt, self + 0x20u, 0u);
    give(ctx, vtable);
}

// Same initialisation as 0x08B39424 for the object at a0: vtables 0x08CDA928 then 0x08CDA8E8, table 0x08CDA908, zero
// fields; +0x10 takes the word at a1+4 (retained when non-null). Returns 0x08CDA8E8.
void func_08B39484(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 table = 0x08CDA908u;
    put(rt, self, 0x08CDA928u);
    put(rt, self + 4u, 0u);
    put16(rt, self + 8u, 0u);
    const u32 member = word(rt, source + 4u);
    put(rt, self + 0xCu, 0x08CDA8F8u);
    put(rt, self + 0x10u, member);
    if (member != 0u) retain_block(rt, ctx, member);
    const u32 vtable = 0x08CDA8E8u;
    put(rt, self + 0x1Cu, table);
    put(rt, self + 0xCu, vtable);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x14u, table);
    put(rt, self + 0x20u, 0u);
    give(ctx, vtable);
}

} // namespace st_08B38B40
} // namespace gt::game

GT_DECOMP(0x08B39424u, gt::game::st_08B38B40::func_08B39424, gt::ReturnKind::Word);
GT_DECOMP(0x08B39484u, gt::game::st_08B38B40::func_08B39484, gt::ReturnKind::Word);
