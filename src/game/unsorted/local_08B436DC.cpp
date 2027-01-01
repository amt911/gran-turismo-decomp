// Functions that share the helpers of this file.
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Binary search over the 8-byte records [begin, end), ordered by the string their first word points to; `key_at` points to the key.
// With key_first it returns the first record past the key (upper bound), otherwise the first one not before it (lower bound).
static u32 search_records(Game &game, u32 begin, u32 end, u32 key_at, bool key_first) {
    u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    u32 first = begin;
    if (static_cast<s32>(count) <= 0) return first;
    const u32 key = word(game, key_at);
    do {
        const u32 half = static_cast<u32>(static_cast<s32>(count) >> 1);
        const u32 middle = (half << 3) + first;
        const u32 order = key_first ? gt_libc_strcmp(game, key, word(game, middle)) : gt_libc_strcmp(game, word(game, middle), key);
        const u32 rest = count - half;
        count = half;
        const bool advance = key_first ? static_cast<s32>(order) >= 0 : static_cast<s32>(order) < 0;
        if (advance) {
            first = middle + 8u;
            count = rest - 1u;
        }
    } while (static_cast<s32>(count) > 0);
    return first;
}

} // namespace

// For a record of kind 0xC with its flag set: finds the used slot keyed by the record's id in the table at self+0x454, stores what
// the object's method 0x90 gives in that slot's entry and hands both to send_id_pair_command.
GT_FUNCTION(0x08B436DCu, handle_kind_c_flagged_record, Void, (Game &game, Ptr<Object_08B08450> self, u32, u32, Ptr<Object_08B436DC_3> record, u32 kind, u32, u32, u32)) {
    GT_FRAME(0x10u);
    if (kind != 0xCu || record->fA == 0u) return;
    const Ptr<Object_08B4173C_table> table = address_of(self->table);
    const u32 count = table->slot_count;
    if (count == 0u) return;
    const u32 wanted = static_cast<u32>(record->wanted);
    u32 index = 0u;
    while (table->used_flags[index] == 0u || table->wanted_values[index] != wanted) {
        index += 1u;
        if (count == index) return;
    }
    if (static_cast<s32>(index) < 0) return;
    const Ptr<Object_08B436DC_slot> slot = table->entries[index];
    if (slot == 0u) return;
    const Ptr<Object_08B436DC_entry> entry = slot->entry;
    if (entry == 0u) return;
    const u32 produced = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(call_virtual(game, self, 0x90u, {self}).v0)));
    const u32 id = static_cast<u32>(entry->id);
    entry->produced = produced;
    frame.close();
    send_id_pair_command(game, self, id, produced);
}

// Lower bound of the string key at `key_at` in the records [begin, end).
GT_FUNCTION(0x08C3FDC4u, lower_bound_by_string_key, Word, (Game &game, u32 begin, u32 end, u32 key_at, u32 comparator)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    local_0 = comparator;
    return search_records(game, begin, end, key_at, false);
}

// Lower bound of the string key at `key_at` in the records [begin, end).
GT_FUNCTION(0x08C40CF8u, find_string_key_lower_bound, Word, (Game &game, u32 begin, u32 end, u32 key_at, u32 comparator)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    local_0 = comparator;
    return search_records(game, begin, end, key_at, false);
}

// Upper bound of the string key at `key_at` in the records [begin, end).
GT_FUNCTION(0x08C4230Cu, find_upper_bound_by_string_3, Word, (Game &game, u32 begin, Ptr<Object_08C4230C_1> end, Ptr<Object_08C4230C_2> key_at, u32 comparator)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    local_0 = comparator;
    return search_records(game, begin, end, key_at, true);
}

// Lower bound of the string key at `key_at` in the records [begin, end).
GT_FUNCTION(0x08C42398u, find_lower_bound_of_string_records, Word, (Game &game, Ptr<Object_08C42398> begin, Ptr<Object_08C4230C_1> end, Ptr<Object_08C4230C_2> key_at, Ptr<u8> comparator)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    local_0 = comparator;
    return search_records(game, begin, end, key_at, false);
}

} // namespace gt::game
