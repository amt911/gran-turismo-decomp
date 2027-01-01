// Functions that share the helpers of this file.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08C90.hpp"
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 chained_lookup(Game &game, u32 self, u32 a1, u32 a2, u32 a3, u32 spill) {
    u32 result = data_08C8B264;
    GT_FRAME(0x20u);
    const u32 first = SpecDB_instance(game);
    const u64 second = func_08932558(game, self);
    const u32 third = func_08936578(game, first, a1, static_cast<u32>(second), static_cast<u32>(second >> 32));
    const u32 fourth = SpecDB_instance(game);
    const u32 fifth = load_resource_from_indexed_table(game, fourth, third, 0x27u, frame.at(0));
    if (fifth != 0u) {
        const u32 sixth = SpecDB_instance(game);
        result = get_string_by_index(game, word(game, sixth + 0x1F0u), word(game, frame.at(spill)));
    }
    return result;
}

u32 indexed_store(Game &game, u32 owner, u32 index, u32 value, u32 lookup_extra, u32 lookup, u32 name, u32 limit, u32 flagged_table, u32 flagged_b, u32 flagged_c, u32 flagged_zero_result, bool halfword_store, u32 store_offset) {
    GT_FRAME(0x10u);
    const u32 base = call_address(game, lookup, {owner, name, value, lookup_extra}).v0;
    if (base == 0u) return 0u;
    if (index < limit) {
        const u32 slot = halfword_store ? base + (index << 1) : base + (index << 2);
        if (halfword_store) {
            put16(game, slot + store_offset, value);
        } else {
            put(game, slot + store_offset, value);
        }
        return slot;
    }
    if ((g_log_flags->flags & 1u) != 0u) {
        // owner = the global's pointer; t0 = index (the fifth argument).
        return log_formatted_message(game, g_logger->log_handle, flagged_table, flagged_b, flagged_c, index);
    }
    return flagged_zero_result;
}

// 08A94630 / 08A946C4 (the same code): fills the object's header from a source record, one call, and a tail call to 08B79A88
// when the source's +0x14 is set; else data_size is 0.
u32 fill_from_record(Game &game, u32 self, u32 src) {
    u32 result = 0u;
    bool tail = false;
    u32 copy_destination = 0u;
    u32 copy_source = 0u;
    u32 copy_size = 0u;
    {
        GT_FRAME(0x10u);
        hObject_construct_2(game, self, src);
        const u32 data_size = word(game, src + 0x1Cu);
        const u32 x = word(game, src + 0x20u);
        put(game, self, methods_of_hByteData);
        put(game, self + 0x14u, 0u);
        put(game, self + 0x18u, data_size);
        put(game, self + 0x1Cu, data_size);
        put(game, self + 0x20u, x);
        if (data_size != 0u) {
            const u32 buffer = static_cast<u32>(gt_libc_memalign(game, x, data_size));
            put(game, self + 0x14u, buffer);
            const u32 next = word(game, src + 0x14u);
            if (next != 0u) {
                tail = true;
                copy_destination = buffer;
                copy_source = next;
                copy_size = word(game, src + 0x1Cu);
            }
        }
    }
    if (tail) {
        return gt_libc_memcpy(game, copy_destination, copy_source, copy_size);
    }
    return result;
}

} // namespace

GT_FUNCTION(0x0893431Cu, func_0893431C, Word, (Game &game, u32 self)) {
    return chained_lookup(game, self, 0u, 0u, 0u, 8u);
}

// func_0893431C with other constants:
GT_FUNCTION(0x0893603Cu, func_0893603C, Word, (Game &game, u32 self)) {
    return chained_lookup(game, self, 0u, 0u, 0u, 0u);
}

GT_FUNCTION(0x089360C8u, func_089360C8, Word, (Game &game, u32 self)) {
    return chained_lookup(game, self, 0u, 0u, 0u, 4u);
}

GT_FUNCTION(0x08A94630u, fill_from_record_2, Word, (Game &game, Ptr<hByteData> self, Ptr<Object_08A5D7F0_1> src)) {
    return fill_from_record(game, self, src);
}

GT_FUNCTION(0x08A946C4u, fill_from_source_record, Word, (Game &game, Ptr<hByteData> self, Ptr<Object_08A5D7F0_1> src)) {
    return fill_from_record(game, self, src);
}

// stores the halfword `value` at `index` of the list that the lookup gives for `owner`
GT_FUNCTION(0x08ADBBD4u, set_list_half_by_name, Word, (Game &game, u32 owner, u32 index, u32 value, u32 lookup_extra, u32, u32, u32, u32)) {
    return indexed_store(game, owner, index, value, lookup_extra, 0x08ADB278u, text_08C90E18, 4u,
                         text_08C90D44, 0x255u, text_08C90E20, 0x08CE0000u, true, 0x19Cu);
}

// stores the word `value` at `index` of the list that the lookup gives for `owner`
GT_FUNCTION(0x08AE0994u, set_list_word_by_name, Word, (Game &game, u32 owner, u32 index, u32 value, u32 lookup_extra, u32, u32, u32, u32)) {
    return indexed_store(game, owner, index, value, lookup_extra, 0x08ADDCD4u, text_08C911B4, 8u,
                         text_08C90FE4, 0x86Fu, text_08C911BC, 0x08CE0000u, false, 0xB0u);
}

// set_list_half_by_name with other constants:
GT_FUNCTION(0x08AE1930u, set_list_half_by_name_2, Word, (Game &game, u32 owner, u32 index, u32 value, u32 lookup_extra, u32, u32, u32, u32)) {
    return indexed_store(game, owner, index, value, lookup_extra, 0x08ADDCD4u, text_08C91318, 4u,
                         text_08C90FE4, 0xA2Bu, text_08C911BC, 0x08CE0000u, true, 0xA8u);
}

} // namespace gt::game
