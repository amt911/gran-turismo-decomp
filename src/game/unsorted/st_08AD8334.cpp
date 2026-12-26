// Structured rewrites of functions from 08AD8334 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Two-level table lookup in the object 0x08ADB278(a0, 0x08C90E78) gives back: `row` indexes the table at object+0x34 (count
// at +0x38), whose offset leads into the data at object[0x14]; `column` indexes that one (count at +4). v0 = the entry or 0.
GT_FUNCTION(0x08ADBFE0u, func_08ADBFE0, Word, (Game &game, u32 a0, s32 row, s32 column)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08ADB278(game, a0, 0x08C90E78u);
    if (object == 0u) {
        return 0u;
    }
    const u32 table = word(game, object + 0x34u);
    if (table == 0u || row < 0) {
        return 0u;
    }
    if (signed_of(word(game, object + 0x38u) - 1u) < row) {
        return 0u;
    }
    const u32 slot = table + static_cast<u32>(row) * 4u;
    const u32 offset = word(game, slot + 8u);
    if (offset == 0u) {
        return 0u;
    }
    const u32 base = word(game, object + 0x14u);
    const u32 second = base + offset;
    if (column < 0) {
        return 0u;
    }
    if (signed_of(word(game, second + 4u) - 1u) < column) {
        return 0u;
    }
    const u32 inner = word(game, second + 8u + static_cast<u32>(column) * 4u);
    if (inner == 0u) {
        return 0u;
    }
    return base + inner;
}

// Looks up the object 0x08ADB278(a0, 0x08C90E80); answers the word at index a1 of its table (+0x50, count +0x54, slot +8),
// or 0 when there is no object, the table is null, the index is negative or past the count.
GT_FUNCTION(0x08ADC094u, func_08ADC094, Word, (Game &game, u32 a0, s32 index)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08ADB278(game, a0, 0x08C90E80u);
    if (object == 0u) {
        return 0u;
    }
    const u32 table = word(game, object + 0x50u);
    if (table == 0u || index < 0 || signed_of(word(game, object + 0x54u) - 1u) < index) {
        return 0u;
    }
    return word(game, table + static_cast<u32>(index) * 4u + 8u);
}

} // namespace gt::game
