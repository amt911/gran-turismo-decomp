// Structured rewrites of functions from 088C98E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088C98E4 {

using namespace gt::game::structured;

namespace {

// Sets one bit of the flag word at `address` to the low bit of `value`.
static void set_flag_732(Game &game, u32 address, unsigned position, u32 value) {
    put(game, address, with_bit_field(word(game, address), value, position, 1u));
}

} // namespace

} // namespace st_088C98E4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088C98E4;

// Passes on to 0x088C97DC with the arguments (1, 0xFFFF).
GT_FUNCTION(0x088C98E4u, func_088C98E4, Word, (Game &game)) {
    return init_or_destroy_global_mutex(game, 1u, 0xFFFFu);
}

// Under the mutex at object+0x38, when the object is ready and marked dirty (+8) and the code of its +0x10 object is
// below 10: stores the code at +0x28, refreshes and clears the mark.
GT_FUNCTION(0x088CB26Cu, refresh_mesh_if_dirty, Word, (Game &game, Ptr<Object_088C969C> self)) {
    const u32 mutex = self + 0x38u;
    {
        GT_FRAME(0x10u);
        if (self->world == 0u || self->tagged_float_table == 0u || self->target == 0u ||
            self->is_dirty == 0u) {
            return 0u;
        }
        gt_libc_page_heap_heap_lock(game, mutex);
        const Ptr<Object_088FD9AC> source = self->tagged_float_table;
        if (source != 0u) {
            if (signed_of(get_current_entry_first_word(game, source)) < 10) {
                self->count = get_current_entry_first_word(game, self->tagged_float_table);
                apply_tagged_floats_to_tables(game, self);
                fill_all_mesh_points(game, self);
                self->is_dirty = 0u;
            }
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, mutex));
}

// Passes on to 0x088CBC70 with the arguments (0, 0xFFFF).
GT_FUNCTION(0x088CBE54u, func_088CBE54, Word, (Game &game)) {
    return init_or_destroy_static_blocks(game, 0u, 0xFFFFu);
}

// Passes on to 0x088CBC70 with the arguments (1, 0xFFFF).
GT_FUNCTION(0x088CBE60u, func_088CBE60, Word, (Game &game)) {
    return init_or_destroy_static_blocks(game, 1u, 0xFFFFu);
}

// Passes on to 0x088CD208 with the third argument as the second.
GT_FUNCTION(0x088CD2F4u, func_088CD2F4, Void, (Game &game, Ptr<Object_088CB414> self, u32, Ptr<Object_088CB668_1> a2)) {
    assign_passing_entries_to_windows(game, self, a2);
}

// Copies what the virtual getters of the source (a1) answer into the record (a0): flags, numbers, a float and, for each
// of a2 entries, two words.
GT_FUNCTION(0x088CD9C8u, copy_source_values_to_record, Void, (Game &game, Ptr<Object_088CD9C8> record, Ptr<Object_088CD9C8_1> source, s32 count)) {
    GT_FRAME(0x20u);
    const auto get = [&](u32 slot) { return call_virtual(game, source, slot, {source}).v0; };
    // These calls also carry the source's table in a1.
    const auto get_with_table = [&](u32 slot) {
        return call_virtual(game, source, slot, {source, source->f0}).v0;
    };

    record->f1 = get(0x08u);
    set_flag_732(game, record, 0u, get(0x0Cu));
    set_flag_732(game, record, 1u, get_with_table(0x10u));
    set_flag_732(game, record, 2u, get_with_table(0x14u));
    set_flag_732(game, record, 3u, get_with_table(0x3Cu));
    set_flag_732(game, record, 4u, get_with_table(0x40u));
    set_flag_732(game, record, 5u, get_with_table(0x44u));
    set_flag_732(game, record, 6u, get_with_table(0x48u));
    set_flag_732(game, record, 7u, get_with_table(0x4Cu));
    record->f2 = get_with_table(0x18u);
    record->f4 = get(0x1Cu);
    record->f8 = get(0x20u);
    record->fC = get(0x24u);
    record->f10 = get(0x28u);
    record->f14 = get(0x2Cu);
    record->f18 = get(0x30u);
    const u32 float_getter = source->f0->f50;
    record->f9C = call_address(game, float_getter, {source}).f0;
    set_flag_732(game, record + 0xA0u, 0u, get(0x54u));
    record->fA1 = get_with_table(0x58u);
    set_flag_732(game, record + 0xA0u, 16u, get(0x5Cu));
    set_flag_732(game, record + 0xA0u, 17u, get_with_table(0x60u));

    for (s32 index = 0; index < count; ++index) {
        const u32 entry = record + static_cast<u32>(index) * 4u;
        put(game, entry + 0x1Cu, call_virtual(game, source, 0x34u, {source, static_cast<u32>(index)}).v0);
        put(game, entry + 0x5Cu, call_virtual(game, source, 0x38u, {source, static_cast<u32>(index)}).v0);
    }
}

// The 64-bit field at +8 of the object at self+4, 0 without one.
GT_FUNCTION(0x088CE3CCu, get_record_second_doubleword, DoubleWord, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    if (object == 0u) {
        return pair(0u, 0u);
    }
    return pair(object->second_value_low, object->second_value_high);
}

// The 64-bit field at +0x10 of the object at self+4, 0 without one.
GT_FUNCTION(0x088CE50Cu, get_record_third_doubleword, DoubleWord, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    if (object == 0u) {
        return pair(0u, 0u);
    }
    return pair(object->third_value_low, object->third_value_high);
}

// The 64-bit field at +0x6C0 of the object at self+4.
GT_FUNCTION(0x088CE810u, func_088CE810, DoubleWord, (Game &game, Ptr<Object_08867D0C_1> self)) {
    const Ptr<Object_08865F04_2> object = self->owner;
    return pair(word(game, object + 0x6C0u), word(game, object + 0x6C4u));
}

} // namespace gt::game

