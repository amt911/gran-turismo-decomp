// Functions that share the helpers of this file.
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
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    Frame frame(game, 0x60u);
    const u32 int_cell = frame.at(0x4u);     // the Int64 object Ref
    const u32 text = frame.at(0x8u);         // the std::string
    const u32 text_cell = frame.at(0xCu);    // the String object Ref
    const u32 self = frame.at(0x10u);        // `self` cast
    const u32 outer = frame.at(0x14u);       // the outer Array
    const u32 pair_value = frame.at(0x18u);        // the pair_value Array
    const u32 allocator = frame.at(0x1u);    // the std::string allocator argument
    put(game, frame.at(0x20u), result_slot);

    func_08A3D8B0(game, self, self_ref);
    if (word(game, self) == 0u) (void)gt_core_null_object_check(game);
    const u32 table = word(game, word(game, self) + 0x14u);
    gt_core_holder_destroy(game, self);

    const u32 native_table = word(game, table);
    u32 count;
    if (native_table != 0u) count = word(game, native_table + 0xCu);
    else count = swap_bytes(word(game, word(game, table + 4u) + 0xCu));

    func_08A98C1C(game, outer, count);
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            func_08A98C1C(game, pair_value, 2u);
            const u32 first_slot = word(game, word(game, pair_value) + 0x14u);
            const u32 entry_offset = index << 4;
            u32 name;
            if (word(game, table) != 0u) name = word(game, word(game, table) + entry_offset + 0x10u);
            else name = swap_bytes(word(game, word(game, table + 4u) + entry_offset + 0x20u));
            func_08B85EB8(game, text, name, allocator);
            func_08A6D2D4(game, text_cell, text);
            if (first_slot != text_cell) (void)gt_core_holder_reset(game, first_slot, word(game, text_cell));
            gt_core_holder_destroy(game, text_cell);

            const u32 rep = word(game, text) - 0xCu;
            if (rep != kEmptyStringRep) {
                if (static_cast<s32>(func_08B60804(game, word(game, text) - 4u, 0xFFFFFFFFu)) <= 0)
                    func_08B8542C(game, rep);
            }

            const u32 second_slot = word(game, word(game, pair_value) + 0x14u) + 4u;
            u32 number;
            if (word(game, table) != 0u) number = word(game, word(game, table) + entry_offset + 0x18u);
            else number = swap_bytes(word(game, word(game, table + 4u) + entry_offset + 0x28u));
            func_08A83160(game, int_cell, 0u, number, static_cast<u32>(static_cast<s32>(number) >> 31));
            if (second_slot != int_cell) (void)gt_core_holder_reset(game, second_slot, word(game, int_cell));
            gt_core_holder_destroy(game, int_cell);

            const u32 outer_slot = word(game, word(game, outer) + 0x14u) + index * 4u;
            if (outer_slot != pair_value) (void)gt_core_holder_reset(game, outer_slot, word(game, pair_value));
            gt_core_holder_destroy(game, pair_value);
        }
    }
    if (word(game, frame.at(0x20u)) != outer) (void)gt_core_holder_reset(game, word(game, frame.at(0x20u)), word(game, outer));
    return gt_core_holder_destroy(game, outer);
}

} // namespace gt::game
