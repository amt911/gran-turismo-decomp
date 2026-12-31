// Functions that share the helpers of this file.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds the static record at `object` once, under the one-time `guard`. Returns the object, with v1 as the high word.
u64 static_object_record(Game &game, u32 guard, u32 object, u32 pointer, u32 class_pointer) {
    GT_FRAME(0x10u);
    if (s8_at(game, guard) != 0) return pair(object, 0x08D70000u);
    const u64 acquired = cxa_guard_acquire(game, guard);
    if (static_cast<u32>(acquired) == 0u) return pair(object, static_cast<u32>(acquired >> 32));
    put(game, object + 8u, pointer);
    put(game, object + 4u, 0u);
    put(game, object + 12u, 0u);
    put(game, object + 20u, 0u);
    put(game, object + 36u, 0u);
    put(game, object + 16u, 0u);
    put(game, object + 32u, 0u);
    put(game, object + 28u, 0u);
    put(game, object + 44u, 0u);
    put(game, object, class_pointer);
    put(game, object + 48u, 0u);
    (void)cxa_guard_release(game, guard);
    return pair(object, object + 0x1Cu);  // v1 still holds the second list of the object
}

// The current entry of a table: the index is the byte at +0x25, the entries are 8 bytes from +0x14.
u32 current_entry_024(Game &game, u32 table) {
    return word(game, table + u8_at(game, table + 0x25u) * 8u + 0x14u);
}

} // namespace

// If the object or its current entry at +0x14 is busy, calls 0x08AF7CB8. Otherwise passes to 0x08AF7C8C up to four square
// slices of the buffer (the object's, or the one of the entry at +0xC), or four empty ones when there is nothing to show.
GT_FUNCTION(0x088738FCu, update_sprite_slices, Word, (Game &game, Ptr<Object_088738FC> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    u32 busy = self->busy;
    if (busy == 0u) {
        const Ptr<Object_088738FC_entry> entry = current_entry_024(game, self->entry_table);
        if (entry != 0u) busy = entry->f8;
    }
    if (busy != 0u) return func_08AF7CB8(game, busy);

    u32 size = 0u;
    const Ptr<Object_088738FC_sized> sized = current_entry_024(game, self->sized_table);
    if (sized != 0u && sized->has_size != 0u) size = sized->size_source->f10;

    const Ptr<Object_088738FC_table> table = self->sized_table;
    u32 extent = 0u;
    const Ptr<Object_088738FC_entry_v2> entry = current_entry_024(game, table);
    if (entry != 0u && entry->f2C != 0u) extent = entry->f8->fC;

    u32 buffer = self->buffer;
    if (buffer == 0u) {
        const Ptr<Object_088738FC_source> source = current_entry_024(game, table);
        if (source != 0u && source->has_buffer != 0u) buffer = source->buffer;
    }

    if (buffer != 0u && signed_of(size) > 0 && signed_of(extent) > 0) {
        const s32 slices = signed_of(extent) / signed_of(size);
        const s32 count = slices < 4 ? slices : 4;
        u32 row = 0u;
        for (s32 index = 0;; ++index) {
            // The minimum is picked in the frame on every test.
            local_4 = 4u;
            local_0 = static_cast<u32>(slices);
            if (index >= count) break;
            const s32 area = signed_of(size * row);
            row += size;
            set_sprite_entry(game, static_cast<u32>(index), buffer + static_cast<u32>(area / 2), size, size, 8u);
        }
        return 0u;
    }
    u32 last = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        last = set_sprite_entry(game, index, 0u, 0u, 0u, 8u);
    }
    return last;
}

// Static record at 0x08D75884, built once.
GT_FUNCTION(0x08B9BCB8u, get_global_list_record, DoubleWord, (Game &game)) {
    return static_object_record(game, data_global_list_record, data_08D75884, data_record_type_descriptor, methods_08CBFF28);
}

// Static record at 0x08D758F4, built once.
GT_FUNCTION(0x08B9CEBCu, get_current_thread_record, DoubleWord, (Game &game)) {
    return static_object_record(game, data_08D757A0, data_08D758F4, data_record_type_descriptor, methods_08CC0E88);
}

// Static record at 0x08D75A78, built once.
GT_FUNCTION(0x08B9DDB0u, get_holding_thread_record, DoubleWord, (Game &game)) {
    return static_object_record(game, data_08D757A8, data_08D75A78, data_record_type_descriptor, methods_08CC0290);
}

// Static record at 0x08D75B58, built once.
GT_FUNCTION(0x08B9E8D4u, func_08B9E8D4, DoubleWord, (Game &game)) {
    return static_object_record(game, data_08D757B0, data_08D75B58, data_record_type_descriptor, methods_08CBFFE0);
}

} // namespace gt::game
