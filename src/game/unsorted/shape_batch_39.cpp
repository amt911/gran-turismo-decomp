// shape_batch_39: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B5.hpp"
#include "game_exception.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/game/structured.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {

using namespace structured;

// Value of the entry `index` when its kind byte is 4; anything else is fatal.
GT_FUNCTION(0x08B7296Cu, func_08B7296C, Word, (Game &game, u32 self, u32 a1)) {
    const s32 index = static_cast<s32>(a1);
    Frame frame(game, 0x10u);
    u32 first = self;
    if (index < 0x133) {
        first = u8_at(game, table_bytecode_kinds + static_cast<u32>(index));
        const u32 entry = word(game, self + static_cast<u32>(index) * 4u);
        if (first == 4u) {
            return word(game, entry);
        }
    }
    leave_through(game, frame, 0x08B77B04u, 0x08B729BCu, {first, static_cast<u32>(index), self});
    return 0u;
}

} // namespace gt::game
