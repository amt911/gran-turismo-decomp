// Structured rewrites of functions from 08C73B34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Loads the table word at +0 of a1 and the offset word 12 bytes before it, then tail-calls 0x08C73A98 with a1 = table, a3 = offset.
GT_FUNCTION(0x08C73B34u, func_08C73B34, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 table = word(game, a1);
    const u32 offset = word(game, table - 0xCu);
    return func_08C73A98(game, a0, table, a2, offset);
}

// Loads the table word at +0 of a1 and the offset word 12 bytes before it, then tail-calls 0x08C73B40 with a1 = table, a3 = offset.
GT_FUNCTION(0x08C73BF4u, func_08C73BF4, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 table = word(game, a1);
    const u32 offset = word(game, table - 0xCu);
    return func_08C73B40(game, a0, table, a2, offset);
}

// Loads the table word at +0 of a1 and the offset word 12 bytes before it, then tail-calls 0x08C73C00 with a1 = table, a3 = offset.
GT_FUNCTION(0x08C73C98u, func_08C73C98, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 table = word(game, a1);
    const u32 offset = word(game, table - 0xCu);
    return func_08C73C00(game, a0, table, a2, offset);
}

// Writes to *out (a0) the table pointer of a1 moved by the offset word 12 bytes before that table; returns out in v0 and the address in v1.
GT_FUNCTION(0x08C73F4Cu, func_08C73F4C, Word, (Game &game, u32 out, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 offset = word(game, table - 0xCu);
    const u32 moved = table + offset;
    put(game, out, moved);
    return out;
}

// a0 = object: constructor — sets the vtable words at +0 and +0xAC, runs 0x08C786B4 on +8, installs the base table and its
// offset slot, zeroes +4, sets +0xAC to 0x08CDB088 and tail-calls 0x08B6543C on +0xAC.
GT_FUNCTION(0x08C79828u, func_08C79828, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CDC314u);
        put(game, self + 0xACu, 0x08CDC328u);
        func_08C786B4(game, self + 8u);
        const u32 word_table = 0x08CDC2F8u;
        const u32 base = word(game, word_table + 4u);
        const u32 second = word(game, word_table + 8u);
        const u32 offset = word(game, base - 0xCu);
        put(game, self, base);
        const u32 second_slot = self + offset;
        put(game, second_slot, second);
        put(game, self + 4u, 0u);
        put(game, self + 0xACu, 0x08CDB088u);
    }
    func_08B6543C(game, self + 0xACu);
}

} // namespace gt::game
