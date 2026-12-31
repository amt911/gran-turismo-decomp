// Structured rewrites of functions from 089E7F74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089E.hpp"
#include "gt/functions/089E.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Like 0x089E7F74 but walking the indices downwards (wrapping to the count at +0x154 when flag 2 of +0x150 is set). Returns 1
// when an entry was handed to 0x089E7C4C, 0 when the walk ran out.
GT_FUNCTION(0x089E80A4u, move_selection_left, Word, (Game &game, Ptr<mIconBox> self, s32 remaining)) {
    GT_FRAME(0x20u);
    s32 index = signed_of(compute_horizontal_cursor_position(game, pointer_cast<Object_089E4EA0>(self)));
    const u32 span = compute_vertical_cursor_position(game, pointer_cast<Object_089E4EC8>(self));
    while (remaining > 0) {
        if (index < 0) {
            return 0u;
        }
        --index;
        if (index < 0) {
            if ((self->flags & 2u) == 0u) {
                index = -1;
                continue;
            }
            index = signed_of(self->column_count - 1u);
            if (index < 0) continue;
        }
        const u32 entry = get_cell_index(game, self, static_cast<u32>(index), span);
        if (has_item_flag_bit20(game, pointer_cast<Object_089699D8>(self), entry) != 0u) continue;
        if (has_item_flag_bit17(game, pointer_cast<Object_089699D8>(self), entry) == 0u) continue;
        --remaining;
        if (compute_horizontal_cursor_position(game, pointer_cast<Object_089E4EA0>(self)) == static_cast<u32>(index)) index = -1;
    }
    if (index < 0) {
        return 0u;
    }
    const u32 entry = get_cell_index(game, self, static_cast<u32>(index), span);
    mIconBox_set_focus_index(game, pointer_cast<Object_089699D8>(self), entry);
    return 1u;
}

// Writes the floats f12 and f13 at +0x18 and +0x1C of the record of `self` that 0x089E4DE0 picks, when its index is in range.
GT_FUNCTION(0x089E8238u, set_cell_gap, Void, (Game &game, Ptr<Object_089699D8> self, u32 index_word, u32 row, float first, float second)) {
    GT_FRAME(0x20u);
    const s32 index = signed_of(get_cell_index(game, pointer_cast<mIconBox>(self), index_word, row));
    if (index < 0) return;
    if (index >= signed_of(get_item_count(game, self))) {
        return;
    }
    u32 record = get_current_array_element(game, self, static_cast<u32>(index));
    Ptr<Object_089E8238_record>(record)->f18 = first;
    record = get_current_array_element(game, self, static_cast<u32>(index));
    Ptr<Object_089E8238_record_v2>(record)->f1C = second;
}

// Writes the floats f12 and f13 at +0x10 and +0x14 of the record of `self` that 0x089E4DE0 picks, when its index is in range.
GT_FUNCTION(0x089E82BCu, set_cell_position, Void, (Game &game, Ptr<Object_089699D8> self, u32 index_word, u32 row, float first, float second)) {
    GT_FRAME(0x20u);
    const s32 index = signed_of(get_cell_index(game, pointer_cast<mIconBox>(self), index_word, row));
    if (index < 0) return;
    if (index >= signed_of(get_item_count(game, self))) {
        return;
    }
    u32 record = get_current_array_element(game, self, static_cast<u32>(index));
    Ptr<Object_089E82BC_record>(record)->f10 = first;
    record = get_current_array_element(game, self, static_cast<u32>(index));
    Ptr<Object_089E82BC_record_v2>(record)->f14 = second;
}

} // namespace gt::game
