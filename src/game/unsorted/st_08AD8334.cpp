// Structured rewrites of functions from 08AD8334 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Two-level table lookup in the object 0x08ADB278(value, 0x08C90E78) gives back: `row` indexes the table at object+0x34 (count
// at +0x38), whose offset leads into the data at object[0x14]; `column` indexes that one (count at +4). v0 = the entry or 0.
GT_FUNCTION(0x08ADBFE0u, get_nested_table_entry, Word, (Game &game, u32 value, s32 row, s32 column)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADBFE0_object> object = get_live_record(game, value, text_08C90E78);
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_08ADBFE0_table> table = object->table;
    if (table == 0u || row < 0) {
        return 0u;
    }
    if (signed_of(object->entry_count - 1u) < row) {
        return 0u;
    }
    const u32 offset = table->offsets[row];
    if (offset == 0u) {
        return 0u;
    }
    const u32 base = object->base_offset;
    const Ptr<Object_08ADBFE0_second> second = base + offset;
    if (column < 0) {
        return 0u;
    }
    if (signed_of(second->count - 1u) < column) {
        return 0u;
    }
    const u32 inner = second->f8[column];
    if (inner == 0u) {
        return 0u;
    }
    return base + inner;
}

// Looks up the object 0x08ADB278(value, 0x08C90E80); answers the word at index a1 of its table (+0x50, count +0x54, slot +8),
// or 0 when there is no object, the table is null, the index is negative or past the count.
GT_FUNCTION(0x08ADC094u, get_table_word_2, Word, (Game &game, u32 value, s32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADC094_object> object = get_live_record(game, value, text_08C90E80);
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_08ADC094_table> table = object->f50;
    if (table == 0u || index < 0 || signed_of(object->count - 1u) < index) {
        return 0u;
    }
    return table->f8[index];
}

} // namespace gt::game
