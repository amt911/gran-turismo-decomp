// Functions from 08A60000 on, in address order.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08A97A6C(slot, word(self + 0x14) == 0) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A603F4u, test_word_field_is_zero, Word, (Game &game, Ptr<Object_08A603F4> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 value = self->f14;
    adhoc_new_bool_object(game, address_of(slot), value < 1u ? 1u : 0u);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

// 0x08A5FA8C(slot, -word(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A6043Cu, negate_word_value, Word, (Game &game, Ptr<Object_08A6043C> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 value = self->f14;
    hUInt_new_object_for_2(game, &slot, 0u - value);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

// 0x08A5FA8C(slot, word(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A60484u, box_value, Word, (Game &game, Ptr<Object_08A60484> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 value = self->f14;
    hUInt_new_object_for_2(game, &slot, value);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08A604CCu, pre_increment_word_field, Word, (Game &game, Ptr<Object_08A604CC> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 old = 4u == 4u ? self->f14
                  : 4u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 1u;
    if (4u == 4u) self->f14 = stepped;
    else if (4u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    hUInt_new_object_for_2(game, &slot, true ? stepped : old);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A60520u, pre_decrement_word_field, Word, (Game &game, Ptr<Object_08A60520> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 old = 4u == 4u ? self->f14
                  : 4u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 0xFFFFFFFFu;
    if (4u == 4u) self->f14 = stepped;
    else if (4u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    hUInt_new_object_for_2(game, &slot, true ? stepped : old);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A60574u, post_increment_word_field, Word, (Game &game, Ptr<Object_08A60574> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 old = 4u == 4u ? self->f14
                  : 4u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 1u;
    if (4u == 4u) self->f14 = stepped;
    else if (4u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    hUInt_new_object_for_2(game, &slot, false ? stepped : old);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A605C8u, post_decrement_word_field, Word, (Game &game, Ptr<Object_08A605C8> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 old = 4u == 4u ? self->f14
                  : 4u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 0xFFFFFFFFu;
    if (4u == 4u) self->f14 = stepped;
    else if (4u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    hUInt_new_object_for_2(game, &slot, false ? stepped : old);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

// 0x08A5FA8C(slot, ~word(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A6089Cu, bitwise_not_word_field, Word, (Game &game, Ptr<Object_08A6089C> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 value = self->f14;
    hUInt_new_object_for_2(game, &slot, ~value);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08A60A90u, hUInt_to_string, Word, (Game &game, Ptr<hUInt> out, Ptr<Object_08A60A90_1> source)) {
    // Returns in a0 a string built from a1's field, releasing the temporary.
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    func_08AAB5DC(game, &local_4);
    append_unsigned_int(game, address_of(local_4), source->f14);
    const Ptr<u32> text = func_08AAB540(game, &local_4);
    String_copy(game, pointer_cast<Object_08B88F44>(out), text);
    const u32 data = local_4;
    const u32 rep = data - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const u32 left = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(left) <= 0) String_free_block(game, rep);
    }
    return out;
}

GT_FUNCTION(0x08A60BB0u, hThreadGroup_the_class, Word, (Game &game)) {
    return g_hthreadgroup_class;
}

GT_FUNCTION(0x08A60BBCu, hThreadGroup_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_hthreadgroup_class = result;
    return result;
}

GT_FUNCTION(0x08A60BE0u, hThreadGroup_forget_class, Word, (Game &game)) {
    g_hthreadgroup_class = 0u;
    return ((data_thread_group_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A60BECu, hThreadGroup_holder_class, Word, (Game &game)) {
    return hThreadGroup_the_class(game);
}

GT_FUNCTION(0x08A60BF4u, func_08A60BF4, Word, (Game &, Ptr<Object_08A60BF4> self)) {
    return self + 20u;
}

GT_FUNCTION(0x08A60BFCu, hThreadGroup_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_h_thread_group_class_record, text_08CB017C, 0x20u, 0x08A60BBCu, 0x08A61438u, 0x08A60BE0u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A60C58u, hThreadGroup_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A60C58_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hThreadGroup_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A60CC4u, func_08A60CC4, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A60CCCu, func_08A60CCC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A60CD4u, func_08A60CD4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A60CDCu, func_08A60CDC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A60CE4u, hThreadGroup_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A60CE4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hThreadGroup_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A60D90u, hThreadGroup_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hThreadGroup_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A60DD0u, hThreadGroup_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return hThreadGroup_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A60ED0u, hThreadGroup_new_object, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<hThreadGroup> block = allocate_memory(game, 0x20u, 4u);
    hThreadGroup_construct(game, block);
    put(game, frame.at(0u), block);
    const u32 result = Holder_copy(game, self, frame.at(0u));
    return result;
}

GT_FUNCTION(0x08A60F20u, hThreadGroup_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<hThreadGroup> object = allocate_memory(game, 0x20u, 0x4u);
    hThreadGroup_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A60F70u, hThreadGroup_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    hThreadGroup_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// ---- 0x08A61240 ----
// vtable 0x08CD2468 at +0; 0x08C1F510(this + 0x18), 0x08A5B9EC(this + 0x14), then 0x08A780B0(this).
GT_FUNCTION(0x08A61240u, hThreadGroup_destroy_2, Word, (Game &game, Ptr<hThreadGroup> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_of_hThreadGroup;
    clear_thread_group_holder_list(game, self + 0x18u);
    gt_core_holder_destroy(game, address_of(self->holder));
    frame.close();
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// 0x08A612C0 (a0 = this): the vtable at +0, 0x08C1F510(this + 0x18), 0x08A5B9EC(this + 0x14), 0x08A780B0(this), then
// the release of the whole object in a tail call.
GT_FUNCTION(0x08A612C0u, hThreadGroup_destroy_and_free, Void, (Game &game, Ptr<hThreadGroup> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_of_hThreadGroup;
    clear_thread_group_holder_list(game, self + 0x18u);
    gt_core_holder_destroy(game, address_of(self->holder));
    SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    frame.close();
    free_memory(game, self);
}

// 0x08A6152C (76 B): base init, a list head at +0x18 that points to itself; v0 = a0 + 0x18.
GT_FUNCTION(0x08A6152Cu, hThreadGroup_construct_2, Word, (Game &game, Ptr<hThreadGroup> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hThreadGroup;
    func_08A61BC0(game, address_of(self->holder), &g_empty_holder);
    const Ptr<Object_08C1F510> head = self + 0x18u;
    self->list_head = head;
    head->next = head;
    return head;
}

GT_FUNCTION(0x08A61578u, hThread_the_class, Word, (Game &game)) {
    return g_hthread_class;
}

GT_FUNCTION(0x08A61584u, func_08A61584, Word, (Game &game, Ptr<Object_08A61584> self, Ptr<Object_08A61584_1> value)) {
    return push_value_3(game, self->value_stack, value);
}

GT_FUNCTION(0x08A6158Cu, func_08A6158C, Word, (Game &game, Ptr<Object_08A61584> self)) {
    return pop_item(game, self->value_stack);
}

GT_FUNCTION(0x08A61594u, func_08A61594, Word, (Game &game, Ptr<Object_08A61584> self)) {
    return func_08A72724(game, self->value_stack);
}

GT_FUNCTION(0x08A6159Cu, func_08A6159C, Word, (Game &game, Ptr<Object_08A61584> self, u32 count)) {
    if (static_cast<s32>(count) <= 0) {
        return 0u;
    }
    return pop_items(game, self->value_stack, count);
}

GT_FUNCTION(0x08A615B4u, func_08A615B4, Void, (Game &game, Ptr<Object_08A615B4> self, u32 a1)) {
    pop_values_to_frame(game, self->frame, a1);
}

GT_FUNCTION(0x08A615BCu, func_08A615BC, Void, (Game &game, Ptr<Object_08A615B4> self, u32 a1)) {
    release_items_to_frame(game, self->frame, a1);
}

GT_FUNCTION(0x08A615C4u, func_08A615C4, Word, (Game &, Ptr<Object_08A615C4> self)) {
    return self + 76u;
}

GT_FUNCTION(0x08A615CCu, func_08A615CC, Word, (Game &game, Ptr<Object_08A615CC> self)) {
    return self->f50;
}

GT_FUNCTION(0x08A615D4u, func_08A615D4, Void, (Game &game, Ptr<Object_08A61584> self, Ptr<Object_08A61584> value)) {
    self->state = value;
}

GT_FUNCTION(0x08A615DCu, hThread_holder_class, Word, (Game &game)) {
    return hThread_the_class(game);
}

GT_FUNCTION(0x08A615E4u, hThread_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_hthread_class = result;
    return result;
}

GT_FUNCTION(0x08A61608u, hThread_forget_class, Word, (Game &game)) {
    g_hthread_class = 0u;
    return ((data_h_thread_class_id) & 0xFFFF0000u);
}

// func_08B1A8D4 with other constants:
GT_FUNCTION(0x08A61614u, func_08A61614, Word, (Game &game)) {
    g_stack_depth_flag = 1u;
    return ((data_08D0720C) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A61624u, func_08A61624, Word, (Game &game, Ptr<Object_08A61584> self)) {
    return self->f30;
}

GT_FUNCTION(0x08A6162Cu, func_08A6162C, Word, (Game &game, Ptr<Object_08A6162C> self, u32 a1)) {
    return func_08AA6404(game, a1, address_of(self->f8));
}

GT_FUNCTION(0x08A6163Cu, func_08A6163C, Void, (Game &)) {
}

GT_FUNCTION(0x08A61644u, func_08A61644, Word, (Game &game, Ptr<Object_08A61644> self, u32 a1)) {
    return func_08AA6404(game, a1, address_of(self->f8));
}

GT_FUNCTION(0x08A61654u, func_08A61654, Void, (Game &)) {
}

GT_FUNCTION(0x08A6165Cu, func_08A6165C, Word, (Game &game, Ptr<Object_08A6165C> self, u32 a1)) {
    return func_08AA6394(game, a1, address_of(self->f8));
}

// func_08908EF0 with other constants:
GT_FUNCTION(0x08A6166Cu, func_08A6166C, Word, (Game &game, Ptr<Object_08A6166C> self, u32 a1)) {
    return func_08AA6404(game, a1, address_of(self->integer_value));
}

GT_FUNCTION(0x08A6167Cu, func_08A6167C, Word, (Game &game, Ptr<Object_08A6167C> self, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(self->f8));
}

GT_FUNCTION(0x08A6168Cu, func_08A6168C, Word, (Game &game, Ptr<Object_08A6168C> self, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(self->f8));
}

GT_FUNCTION(0x08A6169Cu, func_08A6169C, Word, (Game &game, Ptr<Object_08A6169C> self, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(self->target_index));
}

GT_FUNCTION(0x08A616ACu, func_08A616AC, Word, (Game &game, Ptr<Object_08A616AC> self, u32 a1)) {
    return func_08AA6404(game, a1, address_of(self->f8));
}

GT_FUNCTION(0x08A616BCu, func_08A616BC, Word, (Game &game, Ptr<Object_08A616BC> self, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(self->f8));
}

GT_FUNCTION(0x08A616CCu, func_08A616CC, Word, (Game &game, Ptr<Object_08A616CC> self, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(self->f8));
}

GT_FUNCTION(0x08A616DCu, func_08A616DC, Void, (Game &game, Ptr<Object_08A616DC> self, Ptr<Object_08A616DC_1> stream)) {
    read_symbol_vector(game, address_of(self->symbol), stream);
}

GT_FUNCTION(0x08A616E4u, func_08A616E4, Void, (Game &)) {
}

GT_FUNCTION(0x08A616ECu, func_08A616EC, Void, (Game &)) {
}

GT_FUNCTION(0x08A616F4u, func_08A616F4, Void, (Game &)) {
}

GT_FUNCTION(0x08A616FCu, func_08A616FC, Word, (Game &game, Ptr<Object_08A616FC> self, u32 a1)) {
    return func_08AA6404(game, a1, address_of(self->count));
}

GT_FUNCTION(0x08A6170Cu, func_08A6170C, Void, (Game &)) {
}

// 0x08A17E90: a tail call (a1, a2, a3) or (a1, a3, a2) depending on whether the word under *a0 is non-zero.
// 0x08A61714: stores func_08AA64DC(a1) at +8.
GT_FUNCTION(0x08A61714u, Class_08CD2CC8_read_uint8_value, Word, (Game &game, Ptr<Object_08A61714> self, u32 a1)) {
    GT_FRAME(0x10u);
    const u32 value = func_08AA64DC(game, a1);
    self->f8 = value;
    return value;
}

GT_FUNCTION(0x08A61740u, func_08A61740, Word, (Game &game, Ptr<Object_08A61740> self, Ptr<Object_08A616DC_1> a1)) {
    return read_versioned_string(game, a1, address_of(self->string));
}

GT_FUNCTION(0x08A61750u, func_08A61750, Word, (Game &game, Ptr<Object_08A61750> self, u32 a1)) {
    return func_08AA6404(game, a1, address_of(self->count));
}

GT_FUNCTION(0x08A61760u, func_08A61760, Void, (Game &)) {
}

GT_FUNCTION(0x08A61768u, func_08A61768, Word, (Game &game, Ptr<Object_08A61768> self, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(self->f8));
}

GT_FUNCTION(0x08A61778u, func_08A61778, Void, (Game &game, Ptr<Object_08A61778> self, Ptr<Object_08A616DC_1> stream)) {
    read_symbol_vector(game, address_of(self->symbol_vector), stream);
}

GT_FUNCTION(0x08A617BCu, func_08A617BC, Void, (Game &game, Ptr<Object_08A617BC> self, Ptr<Object_08A616DC_1> stream)) {
    read_symbol_vector(game, address_of(self->symbol), stream);
}

GT_FUNCTION(0x08A61800u, func_08A61800, Word, (Game &game, Ptr<Object_08A61800> self, Ptr<Object_08A616DC_1> a1)) {
    return read_versioned_string(game, a1, address_of(self->string));
}

GT_FUNCTION(0x08A61810u, func_08A61810, Word, (Game &game, Ptr<Object_08A61810> self, u32 a1)) {
    return func_08AA6404(game, a1, address_of(self->f8));
}

GT_FUNCTION(0x08A61820u, func_08A61820, Word, (Game &game, Ptr<Object_08A61820> self, u32 a1)) {
    return read_uint64_3(game, a1, address_of(self->f8));
}

GT_FUNCTION(0x08A61830u, func_08A61830, Void, (Game &)) {
}

// Class_08CD2F98_read_word_and_versioned_flag(this, x): func_08AA6404(x, this + 0x8); from x's level 12 (+0x28) on, the byte +0xC =
// whether func_08AA64DC(x) is 1.
GT_FUNCTION(0x08A61838u, Class_08CD2F98_read_word_and_versioned_flag, Void, (Game &game, Ptr<Object_08A61838> self, Ptr<Object_08A61838_1> x)) {
    GT_FRAME(0x10u);
    (void)func_08AA6404(game, x, address_of(self->target_index));
    const u32 answer = static_cast<s32>(x->version) < 12 ? 1u : 0u;
    if (answer != 0u) return;
    const u32 answer_2 = func_08AA64DC(game, x) == 1u ? 1u : 0u;
    self->versioned_flag = static_cast<u8>(answer_2);
}

GT_FUNCTION(0x08A61894u, func_08A61894, Word, (Game &game, Ptr<Object_08A61894> self, u32 a1)) {
    return func_08AA6404(game, a1, address_of(self->f8));
}

GT_FUNCTION(0x08A618A4u, func_08A618A4, Void, (Game &)) {
}

GT_FUNCTION(0x08A618ACu, Class_08CD3038_read_two_words, Word, (Game &game, Ptr<Object_08A618AC> self, u32 x)) {
    {
        GT_FRAME(0x10u);
        (void)func_08AA6404(game, x, address_of(self->kept_count));
    }
    return func_08AA6404(game, x, address_of(self->fC));
}

GT_FUNCTION(0x08A618ECu, func_08A618EC, Word, (Game &game, Ptr<Object_08A618EC> self, u32 a1)) {
    return func_08AA6404(game, a1, address_of(self->capacity));
}

GT_FUNCTION(0x08A618FCu, func_08A618FC, Void, (Game &)) {
}

GT_FUNCTION(0x08A61904u, func_08A61904, Void, (Game &)) {
}

GT_FUNCTION(0x08A6190Cu, func_08A6190C, Void, (Game &)) {
}

GT_FUNCTION(0x08A61914u, func_08A61914, Void, (Game &)) {
}

// Class_08CD3128_read_uint8_value(this, x): the word at +0x8 = func_08AA64DC(x).
GT_FUNCTION(0x08A6191Cu, Class_08CD3128_read_uint8_value, Word, (Game &game, Ptr<Object_08A6191C> self, u32 a1)) {
    GT_FRAME(0x10u);
    const u32 value = func_08AA64DC(game, a1);
    self->kind = value;
    return value;
}

GT_FUNCTION(0x08A61948u, func_08A61948, Void, (Game &)) {
}

GT_FUNCTION(0x08A61950u, func_08A61950, Void, (Game &)) {
}

GT_FUNCTION(0x08A61958u, func_08A61958, Word, (Game &game, Ptr<Object_08A61958> self, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(self->unsigned_value));
}

GT_FUNCTION(0x08A61968u, func_08A61968, Word, (Game &game, Ptr<Object_08A61968> self, u32 a1)) {
    return read_doubleword_into(game, a1, address_of(self->long_value));
}

GT_FUNCTION(0x08A61978u, func_08A61978, Word, (Game &game, Ptr<Object_08A61978> self, u32 a1)) {
    return read_uint64_2(game, a1, address_of(self->double_value));
}

GT_FUNCTION(0x08A61988u, func_08A61988, Void, (Game &)) {
}

GT_FUNCTION(0x08A61990u, func_08A61990, Void, (Game &)) {
}

GT_FUNCTION(0x08A61998u, func_08A61998, Word, (Game &game, Ptr<Object_08A61998> self, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(self->target_index));
}

GT_FUNCTION(0x08A619A8u, func_08A619A8, Word, (Game &game, Ptr<Object_08A619A8> self, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(self->target_index));
}

GT_FUNCTION(0x08A619B8u, func_08A619B8, Word, (Game &game, Ptr<Object_08A619B8> self, u32 a1)) {
    return read_bool_3(game, a1, address_of(self->bool_value));
}

// Sets the vtable and continues with size 8.
GT_FUNCTION(0x08A619C8u, func_08A619C8, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A619DCu, func_08A619DC, Void, (Game &)) {
}

GT_FUNCTION(0x08A619E4u, func_08A619E4, Word, (Game &game, Ptr<Object_08A619E4> self)) {
    return self->f30;
}

GT_FUNCTION(0x08A619ECu, func_08A619EC, Void, (Game &)) {
}

GT_FUNCTION(0x08A619F4u, func_08A619F4, Void, (Game &)) {
}

// Copies three fields into the output record.
GT_FUNCTION(0x08A61A84u, copy_three_fields, Word, (Game &game, Ptr<Object_08A61A84> self, Ptr<Object_08A61A84_1> out)) {
    const u32 third = self->f3C;
    const u32 first = self->f18;
    const u32 second = self->f34;
    out->f8 = third;
    out->f0 = first;
    out->f4 = second;
    return first;
}

GT_FUNCTION(0x08A61AA0u, hThread_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A61AA0_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->record;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = hThread_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->record);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A61B0Cu, hThread_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A61B0C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = hThread_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A61BB8u, func_08A61BB8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A61BC0u, func_08A61BC0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A61BC8u, func_08A61BC8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A61BD0u, func_08A61BD0, Void, (Game &game, u32 target, u32 source)) {
    Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A61BD8u, hThread_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hThread_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A61C18u, hThread_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hThread_take_or_empty(game, out, source);
}

// set_cursor_to_index(this, i): +0x38 = &slot i of the table at +0x1C of the object behind +0x34's +0x30 (0
// without +0x34).
GT_FUNCTION(0x08A61DD4u, set_cursor_to_index, Word, (Game &game, Ptr<Object_08A61584> self, u32 i)) {
    Ptr<Object_08A61DD4_result> slot = 0u;
    if (const Ptr<Object_08A905B4> holder = self->holder; holder != 0u) {
        const Ptr<Object_08A61DD4_object> object = holder->code_object;
        if (object == 0u) {
            GT_FRAME(0x10u);
            (void)gt_core_null_object_check(game);
        }
        slot = object->slots + (i << 2);
    }
    const Ptr<Object_08A61DD4_result> result = slot;
    self->cursor = slot;
    return result;
}

// assign_member_holder_from_argument(this, const holder *h): the holder at +0x4C = *h (unless it is that holder).
GT_FUNCTION(0x08A61E3Cu, assign_member_holder_from_argument, Word, (Game &game, Ptr<Object_08A61584> self, Ptr<Object_08A61E3C_1> object)) {
    const Ptr<Object_08A61E3C_mine> mine = address_of(self->pending_result);
      // v0 holds the address when it returns, and at the tail call
    if (mine != object) return gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(mine), object->f0);
    return mine;
}

// 0x08A61E58 (a0 = the caller's holder): builds a temporary at sp, and when the object its word 0 points to has a
// non-zero word at +0x50, emits a true bool into sp + 4; then resets a0 and destroys both holders.
GT_FUNCTION(0x08A61E58u, hThread_is_alive, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20u);
    const u32 temp = frame.at(0u) + 4u;
    hThread_holder_from_2(game, frame.at(0u), source);
    const Ptr<Object_08A61E58_object> object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    adhoc_new_bool_object(game, temp, object->is_alive != 0u ? 1u : 0u);
    if (out != temp) gt_core_holder_reset(game, out, word(game, temp));
    gt_core_holder_destroy(game, temp);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08A62908 (a0 = the object, a1 = the destination): walks the object's list from its end back to its begin (the words at +0x28 and +0x24).
// Each entry's slot 0x14 is called with the stack vector at sp+8; when it returns nonzero, 0x08A93500 and 0x08A767EC (with the destination and
// the text 0x08CB0360) take the vector's text, and the text is released by 0x08B60804 and 0x08B8542C unless it is the empty sentinel 0x08D74FD0.
GT_FUNCTION(0x08A62908u, print_entries_in_reverse, Void, (Game &game, Ptr<Object_08A62908> object, Ptr<Object_08A62908_1> destination)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 begin = object->begin;
    const Ptr<u32> end = object->end;
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    if (end == begin) return;
    const u32 vector = frame.at(8u);
    constexpr u32 empty_header = &g_empty_string_sentinel;
    u32 position = end;
    do {
        position -= 4u;
        const Ptr<Object_08A62908_element> element = *Ptr<u32>{position};
        const Ptr<Object_08A62908_vtable> vtable = element->method_table;
        const u32 method = vtable->method;
        if (call_pointer(game, method, {element, vector}).v0 != 0u) {
            get_string_or_default_2(game, &local_4, vector);
            print_indented_format(game, destination, text_08CB0360, static_cast<u32>(local_4), word(game, frame.at(8u)));
            const u32 text = local_4;
            const u32 header = text - 0xCu;
            if (header != empty_header) {
                if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
                    String_free_block(game, header);
                }
            }
        }
    } while (begin != position);
}

GT_FUNCTION(0x08A62AB8u, hThread_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<hThread> object = allocate_memory(game, 0x5Cu, 0x4u);
    hThread_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A62B08u, hThread_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    hThread_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A62B48u, hThread_new_object_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<hThread> block = allocate_memory(game, 0x5Cu, 4u);
    hThread_construct(game, block);
    put(game, frame.at(0u), block);
    const u32 result = Holder_copy(game, self, frame.at(0u));
    return result;
}

// push_scope_and_run(this, x) -> the index of a new 8-byte scope {0x08CD36A0, the previous +0x30} pushed on the
// vector at +0x24 (insert_word_vector_element grows it); +0x30 = x, then func_08A615D4(this, 3).
GT_FUNCTION(0x08A62C54u, push_scope_and_run, Void, (Game &game, Ptr<Object_08A61584> self, u32 x)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C22ED8_2, local_0, 0u);
    const Ptr<Object_08C1F65C> scope = allocate_memory(game, 8u, 4u);
    scope->method_table = methods_08CD36A0;
    scope->f4 = self->f30;
    self->f30 = x;
    const Ptr<Object_08A62C54_end> end = pointer_cast<Object_08A62C54_end>(self->stack.end);
    const auto index = static_cast<u32>(static_cast<s32>(end - self->stack.begin) >> 2);
    local_0.f0 = scope;
    if (end == self->stack.capacity) {
        (void)insert_word_vector_element(game, address_of(self->stack), pointer_cast<Object_08C22ED8_1>(end), &local_0);
    } else {
        if (end != 0u) end->f0 = scope;
        self->stack.end = end + 4u;
    }
    (void)func_08A615D4(game, self, 3u);
}

// call_script_function(vm, holder, self_value, argc, argv): the script VM calls the function in `holder` (its first word).
// A 0x24-byte call frame (vtable D_08CD36C0, allocate_memory) keeps the VM's state: +0x30 code, +0x34 function, +0x38,
// +0x3C locals, +0x48 stack mark, +0x18, and two empty strings. The VM then takes the function (+0x30 = its code
// object +0x14 when that has a +4, else 0; +0x34 = the function, gt_core_object_retain), set_cursor_to_index(vm, 0), new locals
// create_with_groups(code+0x18, captures, code+0x14, code+0x10) at +0x3C, depth +0x40 + 1, stack mark +0x48 and an empty
// result at +0x4C (Holder_make_empty). Each parameter (12-byte entries at function+0x18: +4 the local's index, +8 the
// default) gets its argument (func_08A84910(value, parameter, &argument, &scratch), set_frame_item(locals, index,
// value)), or its default when the call is short; with the code's varargs flag (+0x39) the last one gets an array of
// the remaining arguments (ArrayObject_make / hArray_new_object). `self_value` goes to the local code+0xC and each capture
// (function+0x24) its value; +0x14 = the code's entry (+0x28). The frame is pushed on the vector vm+0x24
// (insert_word_vector_element when full) and func_08A615D4(vm, 3) runs it. Answers the frame's index.
GT_FUNCTION(0x08A62DC8u, call_script_function, Word, (Game &game, Ptr<Object_08A61584> vm, Ptr<u32> holder, u32 self_value, s32 argc, u32 argv)) {
    GT_FRAME(0xB0u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    const auto checked = [&](u32 object, u32 message) {
        if (object == 0u) (void)gt_core_null_object_check(game);
        return object;
    };
    constexpr u32 kFunctionMessage = text_08CB02F0;
    constexpr u32 kCodeMessage = text_08CB02A4;
    const auto function = [&] { return checked(*holder, kFunctionMessage); };
    const auto code_of = [&](Ptr<Object_08A905B4> object) { return checked(object->code_object, kCodeMessage); };
    const Ptr<Object_08C1F654> saved = allocate_memory(game, 0x24u, 4u);
    put(game, sp(0x5Cu), saved);
    saved->method_table = methods_08CD36C0;
    saved->f4 = vm->f30;
    saved->owner = vm->holder;
    saved->fC = vm->cursor;
    saved->output = vm->value_stack;
    saved->f1C = &g_empty_string_table;
    saved->f14 = vm->f48;
    saved->string_data = &g_empty_string_table;
    saved->last = vm->tag;
    {
        const Ptr<Object_08A62DC8_entry> entry = word(game, function() + 0x14u);
        vm->f30 = entry != 0u && entry->is_valid != 0u ? entry.address : 0u;
    }
    {
        const Ptr<Object_08A905B4> taken = function();
        vm->holder = taken;
        gt_core_object_retain(game, taken);
    }
    set_cursor_to_index(game, vm, 0u);
    const Ptr<Object_08A62DC8_captures> captures = function() + 0x24u;  // a vector of 12-byte entries
    put(game, sp(0x58u), captures);
    {
        const Ptr<Object_08A62DC8_code_a> code_a = code_of(vm->holder);
        const u32 count = static_cast<u32>(signed_of(captures->end - captures->begin) >> 2) * 0xAAAAAAABu;
        const Ptr<Object_08A62DC8_code_b> code_b = code_of(vm->holder);
        const Ptr<Object_08A62DC8_code_c> code_c = code_of(vm->holder);
        vm->value_stack = create_with_groups(game, code_a->f18, count, code_b->f14, code_c->f10);
    }
    vm->call_count += 1u;
    const Ptr<Object_08C22ED8> stack = address_of(vm->stack);
    put(game, sp(0x60u), stack);
    vm->f48 = static_cast<u32>(signed_of(stack->end - vm->stack.begin) >> 2) + 1u;
    Holder_make_empty(game, sp(0x44u));
    if (vm + 0x4Cu != sp(0x44u)) (void)gt_core_holder_reset(game, vm + 0x4Cu, word(game, sp(0x44u)));
    gt_core_holder_destroy(game, sp(0x44u));
    // local `index` of the locals = func_08A84910(parameter, source, scratch): the value built in `value`
    const auto bind = [&](Ptr<Object_08A84910_1> parameter, u32 source, u32 value, u32 scratch) {
        const Ptr<Object_08A726B0> locals = vm->value_stack;
        const u32 index = parameter->f4;
        Holder_make_empty(game, scratch);
        func_08A84910(game, value, parameter, source, scratch);
        set_frame_item(game, locals, index, value);
    };
    const auto release = [&](std::initializer_list<u32> slots) {
        for (const u32 slot : slots) (void)gt_core_holder_destroy(game, slot);
    };
    const Ptr<Object_08A62DC8_parameters> parameters = address_of(vm->holder->f18);
    put(game, sp(0x54u), parameters);
    if (parameters->begin != parameters->end) {
        const s32 count = signed_of(static_cast<u32>(signed_of(parameters->end - parameters->begin) >> 2) * 0xAAAAAAABu);
        const s32 last = count - 1;
        put(game, sp(0x50u), static_cast<u32>(last));
        const auto parameter = [&](s32 i) { return parameters->begin + static_cast<u32>(i) * 12u; };
        const auto varargs = [&] {
            (void)function();
            return u8_at(game, code_of(*holder) + 0x39u) != 0u;
        };
        if (argc >= count) {
            for (s32 i = 0; i < last; ++i) {
                bind(parameter(i), argv + static_cast<u32>(i) * 4u, sp(0x40u), sp(0x3Cu));
                release({sp(0x40u), sp(0x3Cu)});
            }
            if (varargs()) {
                const u32 extra = static_cast<u32>(argc - last);
                ArrayObject_make(game, sp(0x48u), extra);
                for (u32 k = 0u; signed_of(extra) > 0 && k != extra; ++k) {
                    const Ptr<u32> slot = word(game, word(game, sp(0x48u)) + 0x14u) + k * 4u;
                    const Ptr<Object_08A62DC8_source> source = argv + static_cast<u32>(last) * 4u + k * 4u;
                    if (source != slot) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), source->f0);
                }
                bind(parameter(last), sp(0x48u), sp(0x30u), sp(0x2Cu));
                release({sp(0x30u), sp(0x2Cu), sp(0x48u)});
            } else {
                bind(parameter(last), argv + static_cast<u32>(last) * 4u, sp(0x38u), sp(0x34u));
                release({sp(0x38u), sp(0x34u)});
            }
        } else {
            for (s32 i = 0; i < argc; ++i) {
                bind(parameter(i), argv + static_cast<u32>(i) * 4u, sp(0x28u), sp(0x24u));
                release({sp(0x28u), sp(0x24u)});
            }
            for (s32 i = argc; i < last; ++i) {
                bind(parameter(i), parameter(i) + 8u, sp(0x20u), sp(0x1Cu));
                release({sp(0x20u), sp(0x1Cu)});
            }
            if (varargs()) {
                hArray_new_object(game, sp(0xCu));
                bind(parameter(last), sp(0xCu), sp(0x10u), sp(8u));
                release({sp(0x10u), sp(8u), sp(0xCu)});
            } else {
                bind(parameter(last), parameter(last) + 8u, sp(0x18u), sp(0x14u));
                release({sp(0x18u), sp(0x14u)});
            }
        }
    }
    {
        const Ptr<Object_08A726B0> locals = vm->value_stack;
        set_frame_item(game, locals, word(game, code_of(vm->holder) + 0xCu), self_value);
    }
    if (captures->begin != captures->end) {
        const s32 count = signed_of(static_cast<u32>(signed_of(captures->end - captures->begin) >> 2) * 0xAAAAAAABu);
        for (s32 k = 0; k < count; ++k) {
            const Ptr<Object_08A84910_1> capture = captures->begin + static_cast<u32>(k) * 12u;
            bind(capture, capture + 8u, sp(4u), sp(0u));
            release({sp(4u), sp(0u)});
        }
    }
    vm->text = word(game, code_of(vm->holder) + 0x28u);
    put(game, sp(0x4Cu), saved);
    const Ptr<Object_08C1FC00_1> end = stack->end;
    const u32 index = static_cast<u32>(signed_of(end - stack->begin) >> 2);
    if (end == stack->capacity) {
        insert_word_vector_element(game, stack, pointer_cast<Object_08C22ED8_1>(end), sp(0x4Cu));
    } else {
        if (end != 0u) end->f0 = saved;
        stack->end = stack->end + 4u;
    }
    func_08A615D4(game, vm, 3u);
    return index;
}

} // namespace gt::game
