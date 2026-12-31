// Functions that share the helpers of this file.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08C95.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Destroys every 4-byte slot from `first` up to (not including) `last` with the function at `destroy`.
void destroy_range(Game &game, u32 first, u32 last, u32 destroy) {
    GT_FRAME(0x10u);
    for (u32 slot = first; slot != last; slot += 4u) call_address(game, destroy, {slot});
}

// Runs virtual slot `slot` of `self` with (self, argument), leaving the table in v0 as the original tail call does.
u32 tail_virtual_578(Game &game, u32 self, u32 slot, u32 argument) {
    const u32 table = word(game, self);
    low_word_before(game, table);
    return call_address(game, word(game, table + slot), {self, argument}).v0;
}

} // namespace

// Under the lock of `self`: looks up the object for key 0x08C9F650 in the table at self+0x1B0 and, if found, passes `value`
// to set_child_six_enabled.
GT_FUNCTION(0x0886978Cu, set_named_object_enabled, Void, (Game &game, Ptr<Object_0886978C> self, u32 value)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, self);
    const Ptr<Object_0886E008> object = func_0886A020(game, address_of(self->f1B0), text_08C9F650, 0u);
    if (object != 0u) set_child_six_enabled(game, object, value);
    frame.close();
    gt_libc_page_heap_heap_unlock(game, self);
}

// Stores into the float array at base + 0x20, element index, what virtual slot 0x54 of the object in `holder` returns.
GT_FUNCTION(0x08A03C80u, mColorObject_set_element, Word, (Game &game, Ptr<mColorObject> base, u32 index, Ptr<Object_08A03C80_2> holder)) {
    GT_FRAME(0x10u);
    const u32 offset = index * 4u;
    const Ptr<float> element = base + 0x20u + offset;
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult result = call_virtual(game, object, 0x54u, {object, offset});
    *element = result.f0;
    return result.v0;
}

// Runs the virtual +0x1A8 of `self` as a tail call with (self, 0).
GT_FUNCTION(0x08A0F0BCu, mActor_forward, Word, (Game &game, u32 self)) {
    return tail_virtual_578(game, self, 0x1A8u, 0u);
}

// Runs the virtual +0x1A8 of `self` as a tail call with (self, 1).
GT_FUNCTION(0x08A0F15Cu, mActor_backward, Word, (Game &game, u32 self)) {
    return tail_virtual_578(game, self, 0x1A8u, 1u);
}

// (self): reads the kind in bits 20..23 of the word at +0x60; kind 0 returns the jump-table address 0x08C8E090, otherwise
// runs one of three prefix hooks by the kind's group of five, then tail-calls the virtual 0x1B0/0x1B4/0x1B8 (positions
// 1-3 of the group) or mActor_restart / mActor_reset (positions 4 and 5) with (self).
GT_FUNCTION(0x08A0F1B4u, mActor_dispatch_action_by_kind, Word, (Game &game, Ptr<Object_089D83F4> self)) {
    const u32 kind = bit_field(self->flags, 20u, 4u);
    const u32 address = methods_08C8E090 + kind * 4u;
    if (kind == 0u) return address;
    {
        GT_FRAME(0x10u);
        const u32 group = (kind - 1u) / 5u;
        if (group == 0u) mActor_forward(game, self);
        else if (group == 1u) mActor_backward(game, self);
        else mActor_flip(game, self);
    }
    const u32 position = (kind - 1u) % 5u;
    if (position < 3u) return tail_virtual_578(game, self, 0x1B0u + position * 4u, self);
    if (position == 3u) return mActor_restart(game, self);
    return mActor_reset(game, self);
}

// (self): reads the mode in the low nibble of the byte at +0x63; mode 0 returns the jump-table address 0x08C8E0D0,
// otherwise runs one of three prefix hooks by the mode's group of five, then tail-calls the virtual 0x1B0/0x1B4/0x1B8
// (positions 1-3 of the group) or mActor_restart / mActor_reset (positions 4 and 5) with (self).
GT_FUNCTION(0x08A0F344u, mActor_dispatch_action_by_mode, Word, (Game &game, Ptr<Object_08A0F344> self)) {
    const u32 mode = self->mode & 0xFu;
    const u32 address = methods_08C8E0D0 + mode * 4u;
    if (mode == 0u) return address;
    {
        GT_FRAME(0x10u);
        const u32 group = (mode - 1u) / 5u;
        if (group == 0u) mActor_forward(game, self);
        else if (group == 1u) mActor_backward(game, self);
        else mActor_flip(game, pointer_cast<Object_089D83F4>(self));
    }
    const u32 position = (mode - 1u) % 5u;
    if (position < 3u) return tail_virtual_578(game, self, 0x1B0u + position * 4u, self);
    if (position == 3u) return mActor_restart(game, pointer_cast<Object_089D83F4>(self));
    return mActor_reset(game, pointer_cast<Object_089D83F4>(self));
}

// Builds, once, the table of 14 pairs from the (index, a, b) triples; returns the flag byte if already built, else 1.
GT_FUNCTION(0x08B4956Cu, build_language_table, Word, (Game &game)) {
    if (g_language_table_is_ready != 0u) return 0x08D70000u;
    Ptr<Object_08B4956C_triple> triple = &g_language_table_triple;
    for (u32 i = 0u; i != 14u; ++i, ++triple) {
        const u32 index = triple->f0;
        const u32 first = triple->f4;
        const u32 second = triple->f8;
        const Ptr<Object_08B4956C_entry> entry = index * 8u + data_language_table;
        entry->f4 = second;
        entry->f0 = first;
    }
    g_language_table_is_ready = 1u;
    return 1u;
}

// Every 4-byte slot from `first` to `last` goes to assign_reference_2(slot, argument).
GT_FUNCTION(0x08C24F48u, assign_reference_to_range, Void, (Game &game, Ptr<u32> first, u32 last, Ptr<Object_08A6A23C_1> argument)) {
    GT_FRAME(0x10u);
    for (u32 slot = first; slot != last; slot += 4u) assign_reference_2(game, slot, argument);
}

// Calls Symbol_release on every 4-byte slot from `first` up to (not including) `last`.
GT_FUNCTION(0x08C24F98u, release_symbol_range_2, Void, (Game &game, Ptr<u32> first, u32 last)) {
    destroy_range(game, first, last, 0x08A69D68u);
}

// Destroys the holder objects in the 4-byte slots from `first` up to `last` with gt_core_holder_destroy.
GT_FUNCTION(0x08C35154u, destroy_holder_range_via_holder_destroy, Void, (Game &game, u32 first, u32 last, u32)) {
    destroy_range(game, first, last, 0x08A5B9ECu);
}

// Every 0x10-byte slot from `first` to `last` whose first word is not null has that word released by operator_delete_array.
GT_FUNCTION(0x08C50744u, delete_record_arrays, Void, (Game &game, Ptr<Object_08C50744> first, Ptr<Object_08C50744_1> last)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08C50744> slot = first; slot != last; ++slot) {
        const u32 object = slot->f0;
        if (object != 0u) operator_delete_array(game, object);
    }
}

} // namespace gt::game
