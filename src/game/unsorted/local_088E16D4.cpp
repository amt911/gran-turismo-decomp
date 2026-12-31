// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies a pair of words from a constant table into a stack slot and registers an entry with it.
u32 call_with_constant_pair(Game &game, u32 table, u32 copy, u32 object, u32 name) {
    const u32 high = word(game, table + 4u);
    const u32 low = word(game, table);
    put(game, copy, low);
    put(game, copy + 4u, high);
    return set_and_push_node_2(game, object, name, copy);
}

} // namespace

// Looks up entry a1 in the table at self+0xC0 (760-byte records), checks it, and returns a 64-bit difference of a
// product and a callee's 64-bit result, or -1 on every failure exit.
GT_FUNCTION(0x088E16D4u, get_remaining_time, DoubleWord, (Game &game, Ptr<Object_08865F04_2> self, u32 entry_index)) {
    const s32 index = static_cast<s32>(entry_index);
    GT_FRAME(0x20u);
    if (index < 0) return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    const u32 limit = func_088D9F80(game, self);
    if (!(index < static_cast<s32>(limit))) return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    if (func_088DAA84(game, self) == 0u) return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    const Ptr<Object_088E7E94> entry = address_of(self->slot_table->entries[index]);
    if (entry->linked_object == 0u) return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    if (static_cast<s32>(entry->entry_type) != 1) return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    if (is_effective_flag_set(game, entry) == 0u) return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    const u32 scale = func_088D5D34(game, address_of(self->course_codes[0u]));
    if (static_cast<s32>(scale) < 0) return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    const u64 position_pair = get_time_milliseconds(game, self);
    const u32 position = static_cast<u32>(position_pair);
    const u32 position_hi = static_cast<u32>(position_pair >> 32);
    const u64 part = get_elapsed_since_stamp(game, entry, static_cast<u32>(index), position, position_hi);
    const u32 lo_part = static_cast<u32>(part);
    const u32 hi_part = static_cast<u32>(part >> 32);
    if (static_cast<s32>(hi_part) < 0) return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    const u64 product = static_cast<u64>(scale) * 60000u;
    const u32 lo = static_cast<u32>(product);
    const u32 hi = static_cast<u32>(product >> 32);
    const u32 difference_lo = lo - lo_part;
    const u32 borrow = lo < difference_lo ? 1u : 0u;
    const u32 difference_hi = hi - hi_part - borrow;
    if (static_cast<s32>(difference_hi) >= 0) return pair(difference_lo, difference_hi);
    return pair(0u, 0u);
}

// One-time registration, run when a0 is 1 and a1 is 0xFFFF (static initialiser arguments): registers a class and three
// of its entries, each with a pair of words taken from a constant table.
GT_FUNCTION(0x08995188u, mScrollRange_enlist_class, Word, (Game &game, u32 initialize, u32 priority)) {
    GT_FRAME(0x30u);
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    ClassRecord_enlist(game, &g_scroll_range_class_record, text_08CA4210, 0x130u, 0x08994FA4u, 0x08995894u, 0x08994FC8u);
    func_0897D534(game, &g_scroll_range_registry_entry, text_08CA4210, 0x08995A58u, 0x08995A14u);
    call_with_constant_pair(game, method_08C8C1B4, frame.at(0x10u), data_scroll_range_constant_3, text_08CA4220);
    call_with_constant_pair(game, method_08C8C1AC, frame.at(8u), data_scroll_range_constant_2, text_08CA422C);
    return call_with_constant_pair(game, method_08C8C1A4, frame.at(0u), data_scroll_range_constant_1, text_08CA423C);
}

} // namespace gt::game
