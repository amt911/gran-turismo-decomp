// Structured rewrites of functions from 08B38B40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the object at a0: vtable 0x08CDA928, table 0x08CDA908, zero fields; +0x10 takes the word at a1+4
// (retained when non-null), then vtable 0x08CDA8E8. Returns 0x08CDA8E8.
GT_FUNCTION(0x08B39424u, func_08B39424, Word, (Game &game, u32 self, u32 source)) {
    const u32 table = 0x08CDA908u;
    put(game, self, 0x08CDA928u);
    put(game, self + 4u, 0u);
    put16(game, self + 8u, 0u);
    const u32 member = word(game, source + 4u);
    put(game, self + 0xCu, 0x08CDA8F8u);
    put(game, self + 0x10u, member);
    if (member != 0u) retain_block(game, member);
    const u32 vtable = 0x08CDA8E8u;
    put(game, self + 0x1Cu, table);
    put(game, self + 0xCu, vtable);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x14u, table);
    put(game, self + 0x20u, 0u);
    return vtable;
}

// Same initialisation as 0x08B39424 for the object at a0: vtables 0x08CDA928 then 0x08CDA8E8, table 0x08CDA908, zero
// fields; +0x10 takes the word at a1+4 (retained when non-null). Returns 0x08CDA8E8.
GT_FUNCTION(0x08B39484u, func_08B39484, Void, (Game &game, u32 self, u32 source)) {
    const u32 table = 0x08CDA908u;
    put(game, self, 0x08CDA928u);
    put(game, self + 4u, 0u);
    put16(game, self + 8u, 0u);
    const u32 member = word(game, source + 4u);
    put(game, self + 0xCu, 0x08CDA8F8u);
    put(game, self + 0x10u, member);
    if (member != 0u) retain_block(game, member);
    const u32 vtable = 0x08CDA8E8u;
    put(game, self + 0x1Cu, table);
    put(game, self + 0xCu, vtable);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x14u, table);
    put(game, self + 0x20u, 0u);
}

} // namespace gt::game
