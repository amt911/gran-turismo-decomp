// Functions that share the helpers of this file.
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Resolves the smart pointer at `holder` from `source`, checks its object, converts it and destroys the holder.
u32 resolve_016(Game &game, u32 holder, u32 source) {
    mCarParameter_holder_from(game, holder, source);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08854678(game, object);
    gt_core_holder_destroy(game, holder);
    return converted;
}

// Registers `block` under the global list, copies its handle to `output` when different, destroys it and returns the new count.
u32 register_block_016(Game &game, u32 output, u32 handle, u32 list_address, u32 block) {
    make_record_object(game, handle, word(game, list_address), block, 0xFFFFFFFFu, 0x0884F734u, 0u);
    if (output != handle) gt_core_holder_reset(game, output, word(game, handle));
    gt_core_holder_destroy(game, handle);
    const u32 count = g_setting_info_count + 1u;
    g_setting_info_count = count;
    return count;
}

} // namespace

// If the byte at +0x300 of the looked-up data is set, registers a copy of the six words there and gives its handle to *a0.
// Returns the new count, or 0 when nothing is registered.
GT_FUNCTION(0x0885046Cu, adhoc_init_04B808_getSettingInfoWing, Word, (Game &game, u32 output, Ptr<Object_0881BF5C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_088A5D0C> converted = resolve_016(game, address_of(local_4), source);
    const Ptr<Object_0885046C_data> data = func_088A5D0C(game, converted);
    if (u8_at(game, data + 0x300u) == 0u) return 0u;
    const Ptr<Object_0885046C_block> block = allocate_with_retry(game, 0x18u);
    const Ptr<Object_0885046C_address> address = address_of(data->wing_settings);
    // All six words are read before the first store.
    const u32 word_0 = address->f0;
    const u32 word_8 = address->f8;
    const u32 word_c = address->fC;
    const u32 word_14 = address->f14;
    const u32 word_4 = address->f4;
    const u32 word_10 = address->f10;
    block->f0 = word_0;
    block->fC = word_c;
    block->f4 = word_4;
    block->f8 = word_8;
    block->f10 = word_10;
    block->f14 = word_14;
    return register_block_016(game, output, address_of(local_0), table_wing_setting_descriptor, block);
}

// update_node_tree(this, x): inherits the low flag bits from its owner (func_08965CE0) when bit 12 of +0xE0
// says so, clears bit 15 of +0xE0 and bits 6-7 of +0xE4; with x, a visible (mWidget_get_visible) or flagged
// (bit 19) node updates its children (+0x84 list, call_virtual_if_allowed under enter_nested_lock / leave_nested_lock) and
// its attachment +0xD0 (tick_timer_and_post_event); a visible or flagged node then gets its virtual +0x224(x).
GT_FUNCTION(0x0896D850u, update_node_tree, Word, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08809BB0_1> value)) {
    u32 visible;
    {
        GT_FRAME(0x20u);
        u32 flags = self->state_flags;
        if ((flags & 0x1000u) != 0u) {
            const Ptr<Object_0896D850_owner> owner = func_08965CE0(game, self);
            flags = (flags & ~0xFu) | (owner->flags & 0xFu);
            self->state_flags = flags;
        }
        const Ptr<Object_0896B0E4_result> more = self->layout_flags;
        flags &= ~0x8000u;
        self->state_flags = flags;
        self->layout_flags = more & ~0xC0u;
        visible = mWidget_get_visible(game, pointer_cast<mWidget>(self));
        if (value != 0u) {
            const Ptr<Object_0896D850_children> children = address_of(self->children);
            if ((visible != 0u || (flags & 0x80000u) != 0u) && children->f8 != 0u) {
                enter_nested_lock(game);
                for (Ptr<Object_08808D54> child = children->first_child; child != 0u; child = child->next_sibling) {
                    call_virtual_if_allowed(game, child, value);
                }
                leave_nested_lock(game);
            }
            const Ptr<Object_08965B24> attachment = self->transform;
            if (attachment != 0u) tick_timer_and_post_event(game, attachment, value, self);
        }
        if (visible == 0u && (self->state_flags & 0x80000u) == 0u) return 0u;
    }
    return call_slot(game, self, 548u, {self, value}).v0;
}

// Writes a 12-byte output record through a0 (filled by 0x08AA27A4) and returns the result of an indirect call
// (a1[0x18] selects a slot in the object at *a2, a1[0x14] is the adjustment), then resets the smart pointer at a1.
// a2 is the object; a3/t0 are passed on to 0x08AA27A4.
GT_FUNCTION(0x08C2CC88u, Class_08CD44A8_invoke_member_with_string, Void, (Game &game, Ptr<Object_08C2C8EC> holder, u32 output, Ptr<Object_08C2CC88_2> object, u32, u32 extra)) {
    auto &[runtime, context] = game;
    VisibleRegisters registers(context);
    Frame frame(game, 0x30u);
    const Saved callers(runtime, context, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    const u32 output_pointer = frame.at(0xCu);
    registers.set(3u, output_pointer);
    registers.set(2u, output);
    registers.set(1u, holder);
    registers.set(0u, object);
    get_held_string(game, output_pointer, extra);
    const u32 block = object->block;
    const u32 first_step = holder->first_step;
    const u32 first_adjust = holder->first_adjust;
    const Ptr<Object_08C2CC88_first_index> first_index = block + static_cast<u32>(static_cast<s32>(first_step) >> 1);
    u32 first_target;
    if ((first_step & 1u) != 0u) {
        first_target = word(game, first_index->f0 + first_adjust);
    } else {
        first_target = first_adjust;
    }
    const u32 answer = call_pointer(game, first_target, {first_index, first_adjust}).v0;
    const u32 second_step = holder->second_step;
    const u32 second_adjust = holder->second_adjust;
    const Ptr<Object_08C2CC88_second_index> second_index = answer + static_cast<u32>(static_cast<s32>(second_step) >> 1);
    u32 second_target;
    if ((second_step & 1u) != 0u) {
        second_target = word(game, second_index->f0 + second_adjust);
    } else {
        second_target = second_adjust;
    }
    const u32 second_result = frame.at(4u);
    const u32 third_result = frame.at(8u);
    registers.set(1u, second_result);
    registers.set(0u, third_result);
    call_pointer(game, second_target, {second_result, second_index, output_pointer});
    assign_converted_holder(game, third_result, second_result);
    if (output != third_result) gt_core_holder_reset(game, output, word(game, third_result));
    gt_core_holder_destroy(game, third_result);
    gt_core_holder_destroy(game, second_result);
    const u32 text = word(game, output_pointer);
    registers.set(0u, text - 0xCu);
    if (text - 0xCu != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, text - 0xCu);
        }
    }
}

} // namespace gt::game
