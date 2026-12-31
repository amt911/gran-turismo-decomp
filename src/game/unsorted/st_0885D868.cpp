// Structured rewrites of functions from 0885D868 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Fills row a1 of the table a0 from a2 (0x08897470 on the 48-byte cell at +0x58), marks its byte at +0x40 and sets its word at +0x44 to -1.
GT_FUNCTION(0x0885D868u, set_row_cell, Void, (Game &game, Ptr<Object_0885D868> table, u32 row, Ptr<Object_0885C1D0_3> source)) {
    GT_FRAME(0x10u);
    assign_from(game, address_of(table->row_data[row]), source);
    table->row_flags[row] = 1u;
    table->row_values[row] = 0xFFFFFFFFu;
}

// Copies (0x08897470) the cell of row a2 of the table a0 into row a1 and gives row a1 the word at +0x118 of column a2, unless that word is -1.
GT_FUNCTION(0x0885D8CCu, apply_column_to_row, Void, (Game &game, Ptr<Object_0885D4CC> table, u32 row, u32 column)) {
    GT_FRAME(0x10u);
    const u32 key = table->column_states[column];
    if (key != 0xFFFFFFFFu) {
        assign_from(game, address_of(table->row_parameters[row]), address_of(table->column_parameters[column]));
        table->row_keys[row] = key;
    }
}

// Counts how many of the two words at a0+0x118 are not -1.
GT_FUNCTION(0x0885D9E4u, count_used_spare_entries, Word, (Game &game, Ptr<Object_0885D9E4> table)) {
    u32 used = 0u;
    for (u32 i = 0u; i < 2u; ++i) {
        if (table->spare_entry_indices[i] != 0xFFFFFFFFu) ++used;
    }
    return used;
}

// Resets the record a0: copies a1 into the parameters at +0x50 and those into +0x120, clears both slots, then loads slot 0 from a2.
GT_FUNCTION(0x0885DB58u, reset_record_with_parameters, Void, (Game &game, Ptr<Object_0885D480> record, Ptr<Object_0881AFA0_1> original, Ptr<Object_0885C1D0_3> source)) {
    const Ptr<Object_0881AFA0_1> parameters = address_of(record->parameters);
    GT_FRAME(0x10u);
    CarParameter_deep_copy(game, parameters, original);
    CarParameter_set_target(game, parameters, 0u);
    CarParameter_deep_copy(game, address_of(record->parameter_copy), parameters);
    record->f15 = 0u;
    for (u32 i = 0u; i < 2u; ++i) {
        record->f40[i] = 0u;
        record->f44[i] = 0xFFFFFFFFu;
    }
    assign_from(game, address_of(record->items[0u]), source);
    record->f40[0u] = 1u;
}

// Passes what 0x088CBFD4 returns for a0 to 0x088CB430 together with a1.
GT_FUNCTION(0x0885E22Cu, get_driving_line_disp_flag, Word, (Game &game, u32 object, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088CB414> found = get_driving_line_disp_flags(game);
    return is_entry_flag_set(game, found, value);
}

// The signed halfword at +0x1E of 80-byte entry index (from +0x4120 of the data self points to), or -1 when the entry's byte +0x18 is set.
GT_FUNCTION(0x0885E570u, get_record_link_index, Word, (Game &game, Ptr<Object_0885E4D0> self, u32 index)) {
    const Ptr<Object_0885E570_entry> entry = address_of(self->entry_table->f4120[index]);
    s32 result = -1;
    if (entry->f18 == 0u) result = entry->record_link_index;
    return static_cast<u32>(result);
}

// Calls 0x0885E170 on the object self points to, the other arguments unchanged.
GT_FUNCTION(0x0885EF5Cu, is_target_busy, Word, (Game &game, Ptr<Object_0885EF5C> self)) {
    GT_FRAME(0x10u);
    return is_busy_3(game, self->target);
}

// When the flag enabled_word is set: asks 0x088DA588 about the handle of a0 and calls virtual +0x1C of the answer with 1;
// then, if the flag refresh_word is set too, goes on to 0x0885F66C(a0, a1).
GT_FUNCTION(0x0885F6ECu, notify_slot_selected_object, Void, (Game &game, Ptr<Object_0885F66C> self, u32 slot, u32 enabled_word, u32 refresh_word)) {
    const u32 enabled = enabled_word & 0xFFu;
    const u32 refresh = refresh_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0885F6EC_data> data = self->f0;
        const Ptr<Object_08865F04_2> handle = data->handle;
        if (enabled == 0u) return;
        const Ptr<Object_0885F6EC_object> object = get_slot_selected_object(game, handle, slot);
        if (object != 0u) {
            const Ptr<Object_0885F6EC_table> table = object->table;
            low_word_before(game, table);
            call_address(game, table->target, {object, 1u});
        }
        if (refresh == 0u) return;
    }
    invoke_selected_object_method(game, self, slot);
}

// When the handle of a0 passes 0x088D9FAC, fails 0x088DA0BC and a1 is set: reports every entry that 0x088DC90C answers 1 for
// to 0x088D4D04 with a1, then goes on to 0x088D6B6C(handle, a1).
GT_FUNCTION(0x0885F844u, sort_next_grid, Void, (Game &game, Ptr<Object_0885E41C> self, Ptr<Object_0885F844_1> value)) {
    Ptr<Object_08865F04_2> handle = 0u;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_0885DDD8> data = self->owner;
        handle = data->race_parameters;
        if (func_088D9FAC(game, handle) == 0u) return;
        if (func_088DA0BC(game, handle) != 0u) return;
        if (value == 0u) return;
        for (s32 index = 0; index < signed_of(func_088D9F80(game, handle)); ++index) {
            const u32 status = get_entry_type(game, handle, static_cast<u32>(index));
            const u32 offset = static_cast<u32>(index) * 80u;
            if (status == 1u) {
                const Ptr<Object_0885F844_entry> entry = offset + self->owner;
                const u32 built =
                    func_0885E41C(game, self, offset, entry->f4158, entry->f415C);
                func_088D4D04(game, value, static_cast<u32>(index), static_cast<u32>(s8_at(game, built + 0x16u)));
            }
        }
          // the failed `index < count` test
    }
    apply_settings_and_sort_grid(game, handle, value);
}

// When a0+4 is set: stores the byte a1 at a0+0x24 and at +0xB of each of the (up to 4) objects 0x088F8EE8 lists for a0+0xC.
GT_FUNCTION(0x08865F7Cu, set_byte_on_accepting_objects, Void, (Game &game, Ptr<Object_08865E54> self, u32 value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08895E74_2> owner = self->owner;
    if (owner == 0u) return;
    self->f24 = value & 0xFFu;
    const u32 key = func_0892BB04(game, owner);
    const s32 count = signed_of(collect_accepting_objects(game, self->fC, key, frame.at(0u), 4u));
    if (count <= 0) return;
    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08865F7C_object> object = word(game, frame.at(static_cast<u32>(i) * 4u));
        object->fB = value & 0xFFu;
    }
}

} // namespace gt::game
