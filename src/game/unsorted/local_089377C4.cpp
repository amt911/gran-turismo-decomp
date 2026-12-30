// Functions that share the helpers of this file.
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Builds the display text of self into self+0xC and sums every appended part into self+4.
// self is the object, name the optional name string (default when null).
GT_FUNCTION(0x089377C4u, build_display_text, Void, (Game &game, Ptr<Object_089364AC> self, u32 name)) {
    GT_FRAME(0x10u);
    const u32 text = self + 0xCu;
    auto add = [&](u32 part) {
        const u32 previous = self->previous_value;
        self->previous_value = part + previous;
    };
    append_c_string_at_end(game, text, name != 0u ? name : text_08CA21A8.address);
    append_c_string_at_end(game, text, data_display_text_suffix);
    self->previous_value = 0u;
    for (u32 index = 0u; index != 0x2Cu; ++index) add(load_indexed_database(game, self, index));
    u32 cursor = data_page_items;
    s32 byte = *Ptr<s8>{cursor};
    while (byte != ',') {
        add(register_indexed_object_2(game, self, static_cast<u32>(byte)));
        byte = s8_at(game, ++cursor);
    }
    add(load_string_table_files(game, self));
    add(copy_first_built_text(game, self));
    add(copy_second_built_text(game, self));
}

// Moves the held object of self+0x68 through the holder: swaps in the new holder under the lock,
// releases the old reference and updates the cached kind at self+0x6C.
GT_FUNCTION(0x089ABDCCu, set_transition_held_object, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_089ABDCC_1> holder)) {
    constexpr u32 kHeldLock = data_state_lock;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A5BAD8, previous, 4u);
    const u32 slot = self + 0x68u;
    func_089A6A7C(game, &previous.core);
    gt_libc_page_heap_heap_lock(game, kHeldLock);
    if (address_of(previous) != slot) gt_core_holder_reset(game, &previous, bits(self->navigation_state.f50));
    const u32 held = previous.core;
    if (held != 0u) put8(game, self + 0x6Cu, is_active(game, held));
    mRootTransition_new_object_for_2(game, &local_0, 0u);
    if (slot != address_of(local_0)) gt_core_holder_reset(game, slot, local_0);
    gt_core_holder_destroy(game, &local_0);
    gt_libc_page_heap_heap_unlock(game, kHeldLock);
    func_08B1C47C(game);
    Ptr<mRootTransition> old = previous.core;
    if (old != 0u) {
        finish_and_reset(game, old, self);
        old = previous.core;
    }
    u32 next = holder->held_object;
    if (next != 0u) {
        if (old == 0u) {
            gt_core_null_object_check(game);
            next = holder->held_object;
        }
        if (next == 0u) gt_core_null_object_check(game);
        const u32 value = get_root_transition_held_value(game, next);
        set_root_transition_held_value(game, old, value);
    } else {
        if (old == 0u) gt_core_null_object_check(game);
        set_root_transition_held_value(game, old, 0u);
    }
    const Ptr<mRootTransition> current = previous.core;
    if (current != 0u) log_and_release_members(game, current, self);
    gt_libc_page_heap_heap_lock(game, kHeldLock);
    if (slot != address_of(previous)) gt_core_holder_reset(game, slot, previous.core);
    gt_libc_page_heap_heap_unlock(game, kHeldLock);
    gt_core_holder_destroy(game, &previous.core);
}

} // namespace gt::game
