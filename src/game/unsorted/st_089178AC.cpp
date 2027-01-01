// Structured rewrites of functions from 089178AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets the word at +0x18 of the object pointed to by the global at 0x08CFFAAC to 1.
GT_FUNCTION(0x089178ACu, func_089178AC, Void, (Game &game)) {
    const Ptr<Object_089178AC_object> object = g_global_manager;
    object->f18 = 1u;
      // the upper half of the global's address
}

// Passes element `index` of the word array at owner + 8 on to 0x08927B04.
GT_FUNCTION(0x08917A58u, func_08917A58, Word, (Game &game, Ptr<Object_08917A58> owner, u32 index, float amount)) {
    return forward_nonnegligible_amount(game, owner->f8[index], amount);
}

// Passes element `index` (the third argument) of the word array at owner + 8 on to 0x089281E4.
GT_FUNCTION(0x08917E70u, func_08917E70, Void, (Game &game, Ptr<Object_08917E70> owner, u32 mode, u32 index)) {
    set_mode_and_apply(game, owner->f8[index], mode);
}

// Forwards the object at owner + 8 to 0x089281E4 when the third argument is negative, else to 0x08927550.
GT_FUNCTION(0x08917ECCu, func_08917ECC, Void, (Game &game, Ptr<Object_0888E77C_2> owner, u32 mode, s32 selector)) {
    const Ptr<Object_0891FC34_3> object = owner->element_refs[0u];
    if (selector < 0) {
        set_mode_and_apply(game, object, mode);
    } else {
        select_item_unless_locked(game, object, mode, static_cast<u32>(selector));
    }
}

// Clears the byte at +0x2180 of the object at owner + 8, then passes that object to 0x08927278.
GT_FUNCTION(0x08917F44u, func_08917F44, Void, (Game &game, Ptr<Object_08917E54> owner)) {
    const Ptr<Object_08927278> object = owner->f8;
    object->f2180 = 0u;
    reset_entries_select_first(game, owner->f8);
}

// Returns 0x10 past what 0x089277B4 gives for element `index` of the word array at owner + 8.
GT_FUNCTION(0x08918040u, get_indexed_entry_data, Word, (Game &game, Ptr<Object_08917938> owner, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08918040_result_v2> result = func_089277B4(game, owner->entries[index]);
    return result + 0x10u;
}

// Whether the byte at +0xC0 of what 0x089277A4 gives for (owner's word +0xC, 3) is set.
GT_FUNCTION(0x08918148u, is_entry_flag_set_2, Word, (Game &game, Ptr<Object_0888E77C_2> owner)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08918148_entry> entry = func_089277A4(game, owner->element_refs[1u], 3u);
    return entry->entry_flag != 0u ? 1u : 0u;
}

// With the byte +0x2180 of the object at self + 8 set and index <= 0: whether virtual +0x24 (self, 0, index)
// returns `expected`. Otherwise 0.
GT_FUNCTION(0x08918438u, is_value_matching, Word, (Game &game, Ptr<Object_0888E77C_2> self, u32 expected, s32 index)) {
    GT_FRAME(0x10u);
    bool matches = false;
    if (u8_at(game, self->element_refs[0u] + 0x2180u) != 0u && index <= 0) {
        matches = call_virtual(game, self, 0x24u, {self, 0u, static_cast<u32>(index), self}).v0 == expected;
    }
    return matches ? 1u : 0u;
}

// Stores (first, second) at object +0x1F8 / +0x1FC, resets its state, then searches the table `first` (count at +0x20,
// 0x7C-byte entries at +0x24, three word pointers at +0x34) for a word equal to 0x64; sets byte 0x08CF212C if none.
GT_FUNCTION(0x089191DCu, set_tables_and_reset_state, Word, (Game &game, Ptr<Object_08918B40> object, Ptr<Object_08907AA0> first, Ptr<Object_08907AA0> second)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0891A698> block = object->block;
    object->first_table = first;
    object->second_table = second;
    object->previous = 0u;
    call_method_along_chain(game, pointer_cast<Object_089262EC>(block));
    object->timer = 0.0f;
    g_interpolation_flag = 0u;
    const Ptr<Object_08907AA0> table = object->first_table;
    const s32 count = table->count;
    Ptr<Object_08907AA0> result = table;
    s32 index = 0;
    if (count > 0) {
        const Ptr<Object_08918D88_2> entries = table->entries;
        for (; index < count; ++index) {
            const Ptr<Object_08918D88_2> entry = entries + static_cast<u32>(index) * 0x7Cu;
            const Ptr<u32> pointer_34 = entry->f34;
            if (*pointer_34 == 0x64u) {
                return 0x64u;
            }
            const Ptr<u32> pointer_38 = entry->f38;
            if (*pointer_38 == 0x64u) {
                return pointer_38;
            }
            const Ptr<u32> pointer_3c = entry->f3C;
            if (*pointer_3c == 0x64u) {
                // The first entry's third test leaves the word in v0, the later entries the pointer.
                return index == 0 ? 0x64u : pointer_3c.address;
            }
        }
    }
    if (index == count) {
        result = 1u;
        g_interpolation_flag = 1u;
    }
    return result;
}

} // namespace gt::game
