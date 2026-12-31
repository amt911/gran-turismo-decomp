// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08A3.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 swap_bytes(u32 value) {
    return (value << 24) | ((value & 0xFF00u) << 8) | ((value >> 8) & 0xFF00u) | (value >> 24);
}

} // namespace

GT_FUNCTION(0x08A3E02Cu, MGpb_getKeyList, Word, (Game &game, u32 result_slot, u32 self_ref)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, int_cell, 4u);     // the Int64 object Ref
    GT_LOCAL(u32, text, 8u);         // the std::string
    GT_LOCAL(u32, text_cell, 0xCu);    // the String object Ref
    GT_LOCAL(u32, self, 0x10u);        // `self` cast
    GT_LOCAL(u32, outer, 0x14u);       // the outer Array
    const u32 pair_value = frame.at(0x18u);        // the pair_value Array
    const u32 allocator = frame.at(0x1u);    // the std::string allocator argument
    put(game, frame.at(0x20u), result_slot);

    mGpb_holder_from(game, &self, self_ref);
    if (self == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_08A3E02C_table> table = word(game, self + 0x14u);
    gt_core_holder_destroy(game, &self);

    const Ptr<Object_08A3E02C_native_table> native_table = table->f0;
    u32 count;
    if (native_table != 0u) count = native_table->fC;
    else count = swap_bytes(table->swapped_table->fC);

    ArrayObject_make(game, &outer, count);
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            ArrayObject_make(game, pair_value, 2u);
            const u32 first_slot = word(game, word(game, pair_value) + 0x14u);
            const u32 entry_offset = index << 4;
            u32 name;
            if (table->f0 != 0u) name = word(game, table->f0 + entry_offset + 0x10u);
            else name = swap_bytes(word(game, table->swapped_table + entry_offset + 0x20u));
            String_from_text(game, pointer_cast<Object_08B85EB8>(&text), name, allocator);
            StringObject_make(game, &text_cell, &text);
            if (first_slot != address_of(text_cell)) (void)gt_core_holder_reset(game, first_slot, text_cell);
            gt_core_holder_destroy(game, &text_cell);

            const u32 rep = text - 0xCu;
            if (rep != kEmptyStringRep) {
                if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
                    String_free_block(game, rep);
            }

            const u32 second_slot = word(game, word(game, pair_value) + 0x14u) + 4u;
            u32 number;
            if (table->f0 != 0u) number = word(game, table->f0 + entry_offset + 0x18u);
            else number = swap_bytes(word(game, table->swapped_table + entry_offset + 0x28u));
            new_long_holder_from_words(game, &int_cell, 0u, number, static_cast<u32>(static_cast<s32>(number) >> 31));
            if (second_slot != address_of(int_cell)) (void)gt_core_holder_reset(game, second_slot, int_cell);
            gt_core_holder_destroy(game, &int_cell);

            const u32 outer_slot = word(game, outer + 0x14u) + index * 4u;
            if (outer_slot != pair_value) (void)gt_core_holder_reset(game, outer_slot, word(game, pair_value));
            gt_core_holder_destroy(game, pair_value);
        }
    }
    if (word(game, frame.at(0x20u)) != address_of(outer)) (void)gt_core_holder_reset(game, word(game, frame.at(0x20u)), outer);
    return gt_core_holder_destroy(game, &outer);
}

} // namespace gt::game
