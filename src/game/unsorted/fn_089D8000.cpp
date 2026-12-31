// Functions from 089D8000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089D8374u, mInterpolator_the_class, Word, (Game &game)) {
    return g_m_interpolator_class;
}

GT_FUNCTION(0x089D8380u, mInterpolator_holder_class, Word, (Game &game)) {
    return mInterpolator_the_class(game);
}

GT_FUNCTION(0x089D8388u, mInterpolator_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_interpolator_class = result;
    return result;
}

GT_FUNCTION(0x089D83ACu, mInterpolator_forget_class, Word, (Game &game)) {
    g_m_interpolator_class = 0u;
    return ((data_interpolator_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089D83B8u, mInterpolator_call_member, Word, (Game &game, Ptr<mInterpolator> self, Ptr<Object_089D83B8_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089D83B8_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089D83B8_slot> slot = object->f0 + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089D83F4u, mInterpolator_get_start_delay, Float, (Game &game, Ptr<Object_089D83F4> self)) {
    const u32 answer = self->delay_flag;
    return float_at(game, self + (answer == 0u ? 0x84u : 0x88u));
}

GT_FUNCTION(0x089D8410u, mInterpolator_get_end_delay, Float, (Game &game, Ptr<Object_089D83F4> self)) {
    const u32 answer = self->delay_flag;
    return float_at(game, self + (answer == 0u ? 0x88u : 0x84u));
}

GT_FUNCTION(0x089D846Cu, mInterpolator_set_use_sync_timer, Void, (Game &game, Ptr<Object_089D846C> self, u32 value)) {
    self->use_sync_timer = value;
}

// Registers the two classes and seven members when phase is 1 and magic is 0xFFFF; otherwise returns 1 or 0xFFFF.
GT_FUNCTION(0x089D84E8u, mInterpolator_enlist_class, Word, (Game &game, u32 phase, u32 magic)) {
    GT_FRAME(0x50u);
    if (phase != 1u) return 1u;
    if (magic != 0xFFFFu) return 0xFFFFu;
    u32 result = ClassRecord_enlist(game, &g_interpolator_class_record, text_08CA71C8, 0xA8u, 0x089D8388u, 0x089D95C4u, 0x089D83ACu);
    result = func_0897D534(game, &g_interpolator_class_info, text_08CA71C8, 0x089D9060u, 0x089D8EF8u);
    struct Member {
        u32 destination;
        u32 name;
        u32 pair;
        u32 record_offset;
    };
    static constexpr Member members[] = {
        {data_08CF52FC, text_08CA71D8, method_08C8D1C8, 0x30u}, {data_08CF52EC, text_08CA71E8, method_08C8D1C0, 0x28u},
        {data_08CF52DC, text_08CA71FC, method_08C8D1B8, 0x20u}, {data_08CF52CC, text_08CA7208, method_08C8D1B0, 0x18u},
        {data_08CF52BC, text_08CA7214, method_08C8D1A8, 0x10u}, {data_08CF52AC, text_08CA7220, method_08C8D1A0, 0x8u},
        {data_08CF529C, text_08CA7228, method_08C8D198, 0x0u},
    };
    for (const Member &member : members) {
        const u32 record = frame.at(member.record_offset);
        put(game, record, word(game, member.pair));
        put(game, record + 4u, word(game, member.pair + 4u));
        result = init_minterpolator_global_node(game, member.destination, member.name, record);
    }
    return result;
}

// mInterpolator_update_total_length(this): +0x9C = +0x84 + +0x88 plus, for each of the virtual +0x1C8 parts, the three floats
// +0xC..+0x14 of virtual +0x1D4(i); then virtual +0x19C.
GT_FUNCTION(0x089D8738u, mInterpolator_update_total_length, Void, (Game &game, Ptr<Object_089D8738> self)) {
    self->total_time = self->f84 + self->f88;
    {
        GT_FRAME(0x20u);
        const auto count = static_cast<s32>(call_pointer(game, self->method_table->f1C8, {self}).v0);
        for (s32 i = 0; i < count; ++i) {
            const float total = self->total_time;
            const Ptr<Object_089D8738_part> part = call_pointer(game, self->method_table->f1D4, {self, static_cast<u32>(i)}).v0;
            const float sum = part->fC + part->f10 + part->f14;
            self->total_time = total + sum;
        }
    }
    call_slot(game, self, 0x19Cu, {self});
}

// mInterpolator_set_total_time(this, float total): rescales the layout (+0x9C is the current total) to total >= 0 — the two
// extents (mInterpolator_get_start_delay / mInterpolator_get_end_delay into mInterpolator_set_start_delay / mInterpolator_set_end_delay) and each item's (virtual +0x1D4
// of the count virtual +0x1C8) three sizes +0xC..+0x14; from an empty total the items share it evenly.
GT_FUNCTION(0x089D87E0u, mInterpolator_set_total_time, Void, (Game &game, Ptr<Object_089D83F4> self, float total)) {
    if (!(0.0f <= total)) return;
    GT_FRAME(0x20u);
    const auto count = [&] { return call_pointer(game, self->method_table->part_lookup_method, {self}).v0; };
    const auto item = [&](u32 i) { return call_pointer(game, self->method_table->object_slot, {self, i}).v0; };
    const float current = self->total_time;
    if (0.0f < current) {
        const float width = mInterpolator_get_start_delay(game, self);
        (void)mInterpolator_set_start_delay(game, self, hot::psp_mul(total, width / current));
        const float height = mInterpolator_get_end_delay(game, self);
        (void)mInterpolator_set_end_delay(game, self, hot::psp_mul(total, height / self->total_time));
        const auto n = static_cast<s32>(count());
        for (s32 i = 0; i < n; ++i) {
            const Ptr<Object_089D87E0_entry> entry = item(static_cast<u32>(i));
            const float a = entry->fC, b = entry->f10, c = entry->f14;
            entry->fC = hot::psp_mul(total, a / self->total_time);
            entry->f10 = hot::psp_mul(total, b / self->total_time);
            entry->f14 = hot::psp_mul(total, c / self->total_time);
        }
    } else {
        (void)mInterpolator_set_start_delay(game, self, 0.0f);
        (void)mInterpolator_set_end_delay(game, self, 0.0f);
        const float share = total / static_cast<float>(static_cast<s32>(count()));
        const auto n = static_cast<s32>(count());
        for (s32 i = 0; i < n; ++i) {
            const Ptr<Object_089D87E0_entry_v2> entry = item(static_cast<u32>(i));
            entry->f14 = share;
            entry->fC = 0u;
            entry->f10 = 0u;
        }
    }
    self->total_time = total;
}

GT_FUNCTION(0x089D8974u, mInterpolator_copy_from, Void, (Game &game, Ptr<mInterpolator> self, Ptr<Object_08835168_1> other)) {
    {
        GT_FRAME(0x10u);
        mActor_copy_from(game, pointer_cast<mActor>(self), other);
        if (other == 0u) return;
        (void)String_assign(game, address_of(self->attribute_name), address_of(other->attribute_name));
    }
    put8(game, self + 0x8Du, other->f8D);
    for (u32 offset = 0x7Cu; offset < 0x8Cu; offset += 4u) put(game, self + offset, word(game, other + offset));
    put8(game, self + 0x8Cu, other->f8C);
}

// Forwarders: func_089D8A54(key) -> func_08A0FD20(key, the table at 0x08CF6ED8); func_0894E9B4(this, a)
// -> compute_indexed_side_value(this, a, 0, 0.0); func_08B0EA48(a, b) -> dispatch_to_accepting_entry(b, a).
GT_FUNCTION(0x089D8A54u, func_089D8A54, Void, (Game &game, Ptr<u32> target)) {
    constexpr u32 kLookupTable = &g_empty_holder; func_08A0FD20(game, target, kLookupTable); }

GT_FUNCTION(0x089D8A60u, func_089D8A60, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD20(game, target, source);
}

GT_FUNCTION(0x089D8A68u, func_089D8A68, Void, (Game &game, u32 target, u32 source)) {
    func_08A0FD20(game, target, source);
}

GT_FUNCTION(0x089D8A70u, func_089D8A70, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD30(game, target, source);
}

GT_FUNCTION(0x089D8A78u, func_089D8A78, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD30(game, target, source);
}

GT_FUNCTION(0x089D8A80u, func_089D8A80, Word, (Game &game, u32 target)) {
    return func_08A0FD20(game, target, &g_empty_holder);
}

// 0x089D8B38: call 0x08A0FD20(a0, 0x08CF6ED8); tail 0x089D8A8C(a0, a1).
GT_FUNCTION(0x089D8B38u, mInterpolator_holder_from, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        func_08A0FD20(game, self, &g_empty_holder);
    }
    return mInterpolator_take_or_empty(game, self, other);
}

// 0x089D8B78: call 0x08A0FD20(a0, 0x08CF6ED8); tail 0x089D8A8C(a0, a1).
GT_FUNCTION(0x089D8B78u, mInterpolator_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        func_08A0FD20(game, self, &g_empty_holder);
    }
    return mInterpolator_take_or_empty(game, self, other);
}

// 0x089D8C20 (a0 = the object): the vtables 0x08CBCDE0 at *this and 0x08CBCFCC at +0x38, the block at +0x78
// released, then 0x08A101F8(this) and 0x08A5BC54(this, 0xA8, 4).
GT_FUNCTION(0x089D8C20u, mInterpolator_destroy_and_free, Void, (Game &game, Ptr<mInterpolator> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_mInterpolator;
    self->method_table_2 = methods_08CBCFCC;
    {
        const u32 block = self->attribute_name;
        const u32 inner = block - 0xCu;
        if (inner != &g_empty_string_sentinel) {
            const u32 reference = exchange_and_add(game, block - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(reference) <= 0) String_free_block(game, inner);
        }
    }
    mActor_destroy_2(game, pointer_cast<mActor>(self));
    free_memory(game, self);
}

// 0x089D8DB0 (a0 = this): the vtables at +0 and +0x38, the function table word at +0x78, the zeroed fields. v0 = 0x08D74FDC.
GT_FUNCTION(0x089D8DB0u, mInterpolator_construct, Word, (Game &game, Ptr<mInterpolator> self)) {
    GT_FRAME(0x10u);
    mActor_construct(game, pointer_cast<mActor>(self));
    self->method_table = methods_of_mInterpolator;
    self->method_table_2 = methods_08CBCFCC;
    self->attribute_name = &g_empty_string_table;
    put(game, self + 0xA4u, 0u);
    self->operation_type_name = 0u;
    self->loop_count = 0u;
    put(game, self + 0x84u, 0u);
    put(game, self + 0x88u, 0u);
    put8(game, self + 0x8Cu, 0u);
    put8(game, self + 0x8Du, 0u);
    put(game, self + 0x90u, 0u);
    put(game, self + 0x94u, 0u);
    put(game, self + 0x98u, 0u);
    put(game, self + 0x9Cu, 0u);
    put(game, self + 0xA0u, 0u);
    return &g_empty_string_table;
}

// mInterpolator_construct_2(this): base mActor_construct, two vtables, an empty string at +0x78, the rest cleared;
// mInterpolator_copy_from(this, other): mActor_copy_from, then other's string (String_assign) and fields +0x7C..+0x8D.
GT_FUNCTION(0x089D8E2Cu, mInterpolator_construct_2, Void, (Game &game, Ptr<mInterpolator> self)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    {
        GT_FRAME(0x10u);
        (void)mActor_construct(game, pointer_cast<mActor>(self));
    }
    self->method_table = methods_of_mInterpolator;
    self->method_table_2 = methods_08CBCFCC;
    self->attribute_name = kEmptyString;
    put(game, self + 0xA4u, 0u);
    for (u32 offset = 0x7Cu; offset < 0x8Cu; offset += 4u) put(game, self + offset, 0u);
    put8(game, self + 0x8Cu, 0u);
    put8(game, self + 0x8Du, 0u);
    for (u32 offset = 0x90u; offset < 0xA4u; offset += 4u) put(game, self + offset, 0u);
}

GT_FUNCTION(0x089D8EA8u, func_089D8EA8, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_minterpolator_map_root;
    StringTree_erase_subtree(game, &g_minterpolator_property_map, argument_value);
}

GT_FUNCTION(0x089D8EF8u, func_089D8EF8, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_minterpolator_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089D9060u, func_089D9060, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_minterpolator_property_map(game);
    }
    register_named_node_names(game, object);
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
GT_FUNCTION(0x089D95D0u, visit_bool_member, Void, (Game &game, u32 self, Ptr<Object_089D95D0_1> visitor)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089D95D0_table> table = visitor->method_table;
    put(game, frame.at(0x8u), &g_empty_string_table);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x4u), methods_08CCD9C0);
    put(game, frame.at(0x10u), self + 0x8Du);
    call_pointer(game, table->f8, {visitor, frame.at(0x4u), self + 0x8Du, table});
    const u32 text = word(game, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(game, frame.at(0x4u), methods_08CCD990);
    if (header == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, header);
}

// 0x089D9850 (a0 = destination object, a1 = pointer to the source object): builds a stack wrapper (vtable 0x08CCD9D8, the
// shared reference block, -1 at +0x10, its own address at +0x14) on the source's virtual +8, then runs 0x089D86E8 with the
// destination and the wrapper, releasing both reference blocks the way the smart-pointer temporaries are. v0 is the last
// release call's result, else the wrapper's first word.
GT_FUNCTION(0x089D9850u, mInterpolator_load_operation_type_name, Void, (Game &game, Ptr<mInterpolator> destination, Ptr<Object_089D9850_1> holder)) {
    constexpr u32 kEmptyBlock = &g_empty_string_sentinel;
    GT_FRAME(0x40u);
    const u32 wrapper = frame.at(4u);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x0Cu), kEmptyBlock + 0x0Cu);
    put(game, frame.at(4u), kEmptyBlock + 0x0Cu);
    put(game, frame.at(8u), methods_08CCD9D8);
    put(game, frame.at(0x14u), wrapper);
    const Ptr<Object_089D9850_vtable> vtable = holder->method_table;  // asm: a2 = lw 0($a1); v0 = lw 8($a2)
    call_pointer(game, vtable->f8, {holder, frame.at(8u)});
    put(game, frame.at(8u), methods_08CCD990);
    const u32 first_block = word(game, frame.at(0x0Cu)) - 0x0Cu;
    if (first_block != kEmptyBlock) {
        const u32 count = exchange_and_add(game, word(game, frame.at(0x0Cu)) - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, first_block);
    }
    mInterpolator_set_operation_type_name(game, destination, wrapper);
    const u32 second_block = word(game, frame.at(4u)) - 0x0Cu;
    if (second_block != kEmptyBlock) {
        const u32 count = exchange_and_add(game, word(game, frame.at(4u)) - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, second_block);
    }
}

// mInterpolator_advance(this) -> advance_position(this) (0 when bit 19 of +0x60 is set); 1 unless bit 18 is set, in
// which case the virtual +0x1C4 (this, 1) runs first.
GT_FUNCTION(0x089D9D2Cu, mInterpolator_advance, Word, (Game &game, Ptr<Object_089D83F4> self, Ptr<Object_08809BB0_1> a1)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if ((self->flags & 0x80000u) == 0u) result = advance_position(game, self, a1);
    if ((self->flags & 0x40000u) == 0u) {
        return 1u;
    }
    (void)call_slot(game, self, 0x1C4u, {self, 1u});
    return result;
}

// func_089D9E30(this): mInterpolator_set_time(this, the float at +0x9C), then +0xA0 = the word at +0x80.
GT_FUNCTION(0x089D9E30u, func_089D9E30, Word, (Game &game, Ptr<Object_089D83F4> self)) {
    {
        GT_FRAME(0x10u);
        (void)mInterpolator_set_time(game, self, self->total_time);
    }
    const u32 result = self->step_count;
    self->step_index = result;
    return result;
}

// Calls 089D9B88 with 0.0 and clears the word at +0xA0.
GT_FUNCTION(0x089D9E60u, func_089D9E60, Word, (Game &game, Ptr<Object_089D83F4> self)) {
    GT_FRAME(0x10u);
    const u32 result = mInterpolator_set_time(game, self, 0.0f);
    self->step_index = 0u;
    return result;
}

// 0x089D9F04 (a0 = object, a1 = index, a2 = extra): if byte(this + 0x8C) != 0: index = vcall_slot(0x1C8)(this) - index - 1;
// method = word(vtable + 0x1D4) (read before the test); r = method(this, index); tail call 0x089D7580(r, extra).
GT_FUNCTION(0x089D9F04u, set_easing_type_at_index, Word, (Game &game, Ptr<Object_089D9F04> self, u32 index, Ptr<Object_089D7580_1> extra)) {
    u32 result;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_089D9F04_table> table = self->method_table;
        const u32 method = table->method;
        if (self->f8C != 0u) {
            const u32 count = call_pointer(game, table->f1C8, {self}).v0;
            index = count - index - 1u;
        }
        result = call_address(game, method, {self, index}).v0;
    }
    return set_easing_type_from_name(game, result, extra);
}

GT_FUNCTION(0x089D9F7Cu, set_part_side, Word, (Game &game, Ptr<Object_089D9F7C> self, u32 index, u32 side)) {
    u32 result_side = side;
    u32 wanted_index = index;
    GT_FRAME(0x20u);
    const Ptr<Object_089D9F7C_vt> vt = self->method_table;
    const u32 reversed = self->reverse_flag;
    const u32 lookup = vt->lookup_method;
    if (reversed != 0u) {
        result_side = (side < 1u) ? 1u : 0u;
        const u32 count = call_pointer(game, vt->count_method, {self, index, side, vt}).v0;
        wanted_index = count - index - 1u;
    }
    const Ptr<Object_089D9F7C_result> result = call_pointer(game, lookup, {self, wanted_index, side, vt}).v0;
    result->side = result_side;
    return result;
}

// mInterpolator_setStartDuration(this, i, value): stores value into item i's +0xC (virtual +0x1D4) — counted from the end
// (virtual +0x1C8) into +0x10 when reversed (+0x8C) — then the virtual +0x198 refreshes this.
GT_FUNCTION(0x089DA070u, mInterpolator_setStartDuration, Void, (Game &game, Ptr<Object_089DA070> self, u32 i, float value)) {
    {
        GT_FRAME(0x20u);
        const u32 item_of = self->f0->f1D4;
        if (self->f8C != 0u) {
            // `jalr v0` for the count (v0 = the target), `jalr s0` for the item (v0 = the count)
            const u32 count = call_pointer(game, self->f0->f1C8, {self, i}).v0;
            put_float(game, call_address(game, item_of, {self, count - i - 1u}).v0 + 16u, value);
        } else {
            put_float(game, call_pointer(game, self->f0->f1D4, {self, i}).v0 + 12u, value);
        }
    }
    call_slot(game, self, 408u, {self});
}

// Stores the float in a child picked by index (or the default one), then calls the method at +0x198.
GT_FUNCTION(0x089DA100u, mInterpolator_setEndDuration, Word, (Game &game, Ptr<Object_089DA100> self, u32 index, float amount)) {
    Ptr<Object_089DA100_answer> answer = 0u;
    u32 method = 0u;
    {
        GT_FRAME(0x20u);
        if (self->f8C != 0u) {
            const Ptr<Object_089DA100_answer> table = self->f0;
            const u32 counter = table->counter;
            const u32 picker = table->picker;
            const u32 count = call_pointer(game, counter, {self, index}).v0;
            low_word_before(game, count - index); const Ptr<Object_089DA100_child> child = call_address(game, picker, {self, count - index - 1u}).v0;
            child->fC = amount;
        } else {
            const Ptr<Object_089DA100_child_v2> child = call_pointer(game, self->f0->picker, {self, index}).v0;
            child->f10 = amount;
        }
        low_word_before(game, self->f0); answer = self->f0; low_word_before(game, answer);
        method = answer->method;
    }
    low_word_before(game, answer);
    return call_address(game, method, {self}).v0;
}

GT_FUNCTION(0x089DA190u, mInterpolator_setInterpolationPeriod, Word, (Game &game, Ptr<Object_089DA190> self, u32 index, float value)) {
    // Sets the float at +0x14 of the indexed item (counted from the end when flagged), then notifies.
    GT_FRAME(0x20);
    const Ptr<Object_089DA190_current> table = self->method_table;
    const u32 flag = self->f8C;
    const u32 get_item = table->f1D4;
    if (flag != 0) {
        const u32 count = call_pointer(game, table->count_method, {self, index}).v0;
        index = count - index - 1;
    }
    const Ptr<Object_089DA190_item> item = call_pointer(game, get_item, {self, index}).v0;
    item->interpolation_period = value;
    const Ptr<Object_089DA190_current> current = self->method_table;
    low_word_before(game, current);
    frame.close();
    return call_table(game, current, 0x198, {self}).v0;
}

// A virtual call on this (slot +0x1C8) when the flag byte at +0x8C is set: the count becomes result - count - 1.
// Then the call through slot +0x1D0 with this and the count; v0 = word 4 of its result.
GT_FUNCTION(0x089DA284u, get_part_second_word, Word, (Game &game, Ptr<Object_089DA284> self, u32 count)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089DA284_table> table = self->f0;
    const u32 final_fn = table->final_method;
    if (self->f8C != 0u) {
        const u32 pre = table->pre_method;
        const u32 n = call_pointer(game, pre, {self}).v0;
        count = n - count - 1u;
    }
    const Ptr<Object_089DA284_result_v2> result = call_address(game, final_fn, {self, count}).v0;
    return result->f4;
}

// 0x089DA2EC: count_then_call with the final call 0x089D7640.
GT_FUNCTION(0x089DA2ECu, build_from_part_entry, Word, (Game &game, u32 self, Ptr<Object_089DA2EC_1> other, u32 count)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089DA2EC_vtable> vtable = other->method_table;
    const u32 slot = vtable->slot;
    if (other->f8C != 0u) {
        const u32 r = call_pointer(game, vtable->f1C8, {other, other}).v0;
        count = r - count - 1u;
    }
    const u32 result = call_address(game, slot, {other, count}).v0;
    build_from_table_entry_2(game, self, result);
    return self;
}

// 0x089DA3E4: count_then_call with the final call 0x089D75D8.
GT_FUNCTION(0x089DA3E4u, build_from_part_entry_2, Word, (Game &game, u32 self, Ptr<Object_089DA3E4_1> other, u32 count)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089DA3E4_vtable> vtable = other->f0;
    const u32 slot = vtable->f1D0;
    if (other->f8C != 0u) {
        const u32 r = call_pointer(game, vtable->f1C8, {other, other}).v0;
        count = r - count - 1u;
    }
    const u32 result = call_address(game, slot, {other, count}).v0;
    build_from_table_entry(game, self, result);
    return self;
}

// mInterpolator_getStartDuration(this, i) -> the edge of part i (virtual +0x1D0): its +0xC, or for a reversed list (+0x8C) the
// +0x10 of part (count (virtual +0x1C8) - i - 1).
GT_FUNCTION(0x089DA468u, mInterpolator_getStartDuration, Float, (Game &game, Ptr<Object_089D83F4> self, Ptr<Object_089DA370_1> i)) {
    GT_FRAME(0x10u);
    const u32 part_of = self->method_table->lookup_method;
    if (self->delay_flag != 0u) {
        const u32 count = call_pointer(game, self->method_table->part_lookup_method, {self}).v0;
        low_word_before(game, count - i);
        return float_at(game, call_address(game, part_of, {self, count - i - 1u}).v0 + 16u);
    } else {
          // an empty method hands its own address back
        return float_at(game, call_pointer(game, part_of, {self, i}).v0 + 12u);
    }
}

// get_eased_part_fraction(self, out): answers 1 and stores a fraction through `out`, or 0 (nothing stored). Not applicable (answers 0) when
// self[0xA4] >= self->vtable[0x1C8](self) (signed), when self[0x90] + 1/120 (0x3C088889) is below mInterpolator_get_start_delay(self)'s float, or
// when self[0x9C] - mInterpolator_get_end_delay(self) is below self[0x90] - 1/120.
// Otherwise index = self[0xA4], length = mInterpolator_getInterpolationPeriod(self, index) and offset = (self[0x90] - self[0x94]) -
// mInterpolator_getStartDuration(self, index) when get_part_side(self, index) is 0, else (self[0x98] - self[0x90]) - mInterpolator_getEndDuration(self, index).
// *out = 0.0f when offset < 0 or length <= 0; 1.0f when length < offset; else (the byte self[0x8C] != 0 first turns index into
// self->vtable[0x1C8](self) - index - 1) entry = self->vtable[0x1D0](self, index) (the slot is read before the 0x1C8 call) and
// *out = evaluate_selected_easing(entry, offset / length)'s float result.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent
// read-only review): `if (!(signed_of(index) < signed_of(limit))) {`; `if (position + step < first) {`;
// `if (self->f9C - tail < position - step) {`; `if (length < offset) {`; `if (!(0.0f < length)) {`.
GT_FUNCTION(0x089DA5C0u, get_eased_part_fraction, Word, (Game &game, Ptr<Object_089D83F4> self, Ptr<float> out)) {
    GT_FRAME(0x30u);
    Ptr<Object_089DA370_1> index = self->index;
    const u32 limit = call_virtual(game, self, 0x1C8u, {self}).v0;
    if (!(signed_of(index) < signed_of(limit))) {
        return 0u;
    }
    const float position = self->current_time;
    const float step = std::bit_cast<float>(0x3C088889u);
    const float position_ahead = position + step;
    const float first = mInterpolator_get_start_delay(game, self);
    if (position_ahead < first) {
        return 0u;
    }
    const float tail = mInterpolator_get_end_delay(game, self);
    {
        const float last = self->total_time - tail;
        const float position_behind = position - step;
        if (last < position_behind) {
            return 0u;
        }
    }
    index = self->index;
    const float start = self->start_time;
    const float end = self->end_time;
    const float length = mInterpolator_getInterpolationPeriod(game, self, index);
    const u32 from_end = get_part_side(game, self, index);
    float offset;
    if (from_end == 0u) {
        const float delay = mInterpolator_getStartDuration(game, self, index);
        offset = (position - start) - delay;
    } else {
        const float delay = mInterpolator_getEndDuration(game, self, index);
        offset = (end - position) - delay;
    }
    if (offset < 0.0f) {
        *out = 0.0f;
        return 1u;
    }
    if (length < offset) {
        *out = 1.0f;
        return 1u;
    }
    if (!(0.0f < length)) {
        *out = 0.0f;
        return 1u;
    }
    const u32 entry_slot = self->method_table->lookup_method;
    if (self->delay_flag != 0u) {
        const u32 count = call_virtual(game, self, 0x1C8u, {self}).v0;
        index = (count - index) - 1u;
    }
    const Ptr<Object_089D7294> entry = call_address(game, entry_slot, {self, index}).v0;
    const float fraction = evaluate_selected_easing(game, entry, offset / length);
    *out = fraction;
    return 1u;
}

GT_FUNCTION(0x089DA8B0u, mImageShape_the_class, Word, (Game &game)) {
    return g_m_image_shape_class;
}

GT_FUNCTION(0x089DA8BCu, mImageShape_holder_class, Word, (Game &game)) {
    return mImageShape_the_class(game);
}

GT_FUNCTION(0x089DA8C4u, mImageShape_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_image_shape_class = result;
    return result;
}

GT_FUNCTION(0x089DA8E8u, mImageShape_forget_class, Word, (Game &game)) {
    g_m_image_shape_class = 0u;
    return ((data_image_shape_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089DA8F4u, func_089DA8F4, Word, (Game &, Ptr<Object_089DA8F4> self)) {
    return self + 400u;
}

GT_FUNCTION(0x089DA8FCu, func_089DA8FC, Word, (Game &, Ptr<Object_089DA8FC> self)) {
    return self + 336u;
}

GT_FUNCTION(0x089DA904u, func_089DA904, Word, (Game &, Ptr<Object_089DA904> self)) {
    return self + 368u;
}

GT_FUNCTION(0x089DA950u, mImageShape_call_member, Word, (Game &game, Ptr<mImageShape> self, Ptr<Object_089DA950_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089DA950_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089DA950_slot> slot = object->f0 + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089DA98Cu, mImageShape_get_image_path, Word, (Game &, u32 self)) {
    return self + 308u;
}

// set_vertex_rect(this, i, x, y, dx, dy): writes the point pair (x, y), (x + dx, y + dy) at i of the current
// buffer (bit 7 of +0x140 picks +0xEC or +0xF8).
GT_FUNCTION(0x089DAEA0u, set_vertex_rect, Void, (Game &game, Ptr<mImageShape> self, u32 i, float x, float y, float dx, float dy)) {
    const auto buffer = [&] { return u32(self->vertex_buffers[(word(game, self + 0x140u) >> 7) & 1u].f0[0u]); };
    const float start_x = x + 0.0f;
    const float start_y = y + 0.0f;
    const u32 start = buffer() + (i << 3);
    Ptr<Object_089DAEA0_at_>(start)->f4 = std::bit_cast<u32>(start_y);
    Ptr<Object_089DAEA0_at_>(start)->f0 = std::bit_cast<u32>(start_x);
    const float end_x = x + dx;
    const float end_y = y + dy;
    const u32 end = buffer() + ((i + 1u) << 3);
    Ptr<Object_089DAEA0_at__v2>(end)->f4 = std::bit_cast<u32>(end_y);
    Ptr<Object_089DAEA0_at__v2>(end)->f0 = std::bit_cast<u32>(end_x);
}

// The object's size as two floats.
GT_FUNCTION(0x089DB230u, get_image_size, Void, (Game &game, Ptr<Object_089DB230> self, Ptr<float> first, Ptr<float> second)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089DB230_again> info = self->size_info;
    if (info != 0u) {
        *first = static_cast<float>(info->f12);
        const Ptr<Object_089DB230_again> again = self->size_info;
        if (again == 0u) gt_core_null_object_check(game);
        *second = static_cast<float>(again->second_size);
    }
}

GT_FUNCTION(0x089DB308u, mImageShape_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089DB308_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mImageShape_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x089DB3B4u, mImageShape_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_7(game, out, &g_empty_holder);  // a holder that holds nothing
    mImageShape_take_or_empty(game, out, source);
}

// 0x089D8B78: no class-name constant — the base constructor and the tail call both get the caller's a1.
GT_FUNCTION(0x089DB3F4u, mImageShape_holder_from_2, Word, (Game &game, u32 self, u32 name)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_7(game, self, &g_empty_holder);
    }
    return mImageShape_take_or_empty(game, self, name);
}

GT_FUNCTION(0x089DB434u, func_089DB434, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x089DB43Cu, func_089DB43C, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x089DB444u, func_089DB444, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x089DB44Cu, func_089DB44C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

// Sequences: mImageShape_set_owner_and_reload_image(this): mWidget_set_owner_value_and_mark_dirty(this), then reload_image_from_name(this, 1); mScrollBox_reset_box_children_binding(this):
// func_08A009BC(this), then bind_scroll_box_children(this, 0); compute_wheel_offsets(this): compute_wheel_offsets_z(this), then
// compute_wheel_offsets_xy(this).
GT_FUNCTION(0x089DB55Cu, mImageShape_set_owner_and_reload_image, Word, (Game &game, Ptr<mImageShape> self, u32 a1)) {
    {
        GT_FRAME(0x10u);
        (void)mWidget_set_owner_value_and_mark_dirty(game, pointer_cast<Object_08808D54>(self), a1);
    }
    return reload_image_from_name(game, self, 1u);
}

GT_FUNCTION(0x089DB73Cu, func_089DB73C, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_m_map_root;
    StringTree_erase_subtree(game, &g_m_property_map, argument_value);
}

GT_FUNCTION(0x089DB78Cu, func_089DB78C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_m(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

// Script registration of a class: names `object` through its virtual setter, replaces the weak handle at +0x38, then registers
// the class members and methods on `object`. Returns what the last registration leaves.
GT_FUNCTION(0x089DB7D0u, mImageShape_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08C06A78_2, local_8, 8u);
    const u32 name = frame.at(4u);
    const u32 set_name = object->method_table->registration_method;
    String_from_text(game, name, text_08CA752C, frame.at(1u));
    call_address(game, set_name, {object, name});

    const u32 data = word(game, name);
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, representation);
    }

    const Ptr<Object_08808D54> handle = mWidget_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    // Copies one word of the constant member descriptors into the frame.
    const auto copy = [&](u32 offset, Ptr<u32> source) { put(game, frame.at(offset), *source); };

    register_method_by_symbol(game, object, &g_method_symbol, 0x089DE970u);
    copy(0x58u, method_08C8D3F4);
    copy(0x5Cu, table_08C8D3F8);
    copy(0x50u, method_08C8D3EC);
    copy(0x54u, table_08C8D3F0);
    register_m_3(game, object, text_08CA7440, frame.at(0x58u), frame.at(0x50u));
    register_attribute(game, object, text_08CA7538, 0x089DC10Cu, 0x089DC10Cu);
    register_attribute(game, object, text_08CA7544, 0x089DF050u, 0x089DF050u);
    register_attribute(game, object, text_08CA754C, 0x089DE5C0u, 0x089DE5C0u);
    register_attribute(game, object, text_08CA7558, 0x089DD580u, 0x089DD580u);
    copy(0x48u, method_08C8D3E4);
    copy(0x4Cu, table_08C8D3E8);
    copy(0x40u, method_08C8D3DC);
    copy(0x44u, table_08C8D3E0);
    register_m_2(game, object, text_08CA74B4, frame.at(0x48u), frame.at(0x40u));
    register_attribute(game, object, text_08CA74BC, 0x089DC2C0u, 0x089DC2C0u);
    register_attribute(game, object, text_08CA7474, 0x089DC564u, 0x089DC564u);
    copy(0x38u, method_08C8D3D4);
    copy(0x3Cu, table_08C8D3D8);
    copy(0x30u, method_08C8D3CC);
    copy(0x34u, table_08C8D3D0);
    register_m_2(game, object, text_08CA7490, frame.at(0x38u), frame.at(0x30u));
    register_attribute(game, object, text_08CA7480, 0x089DC808u, 0x089DC808u);
    copy(0x28u, method_08C8D3C4);
    copy(0x2Cu, table_08C8D3C8);
    copy(0x20u, method_08C8D3BC);
    copy(0x24u, table_08C8D3C0);
    register_m(game, object, text_08CA749C, frame.at(0x28u), frame.at(0x20u));
    copy(0x14u, table_08C8D3B0);
    copy(0x18u, method_08C8D3B4);
    copy(0x1Cu, table_08C8D3B8);
    copy(0x10u, method_08C8D3AC);
    register_m(game, object, text_08CA74A8, frame.at(0x18u), frame.at(0x10u));
    copy(0x8u, method_08C8D3A4);
    copy(0xCu, table_08C8D3A8);
    func_08C06A78(game, object, text_08CA7560, &local_8);
    register_native_method(game, object, text_08CA7568, 0x089DEFBCu);
    register_native_method(game, object, text_08CA7570, 0x089DEF28u);
    register_native_method(game, object, text_08CA7578, 0x089DD4ECu);
    return register_native_method(game, object, text_08CA7580, 0x089DEE70u);
}

// Destructor: releases the strings and the two ranges of records, then the base and the memory.
GT_FUNCTION(0x089DBB68u, mImageShape_destroy_and_free, Void, (Game &game, Ptr<mImageShape> self)) {
    GT_FRAME(0x30u);
    self->method_table = methods_of_mImageShape;
    self->f38 = methods_08CBC970;
    gt_core_holder_destroy(game, self + 0x13Cu);
    gt_core_holder_destroy(game, self + 0x138u);
    const u32 data = self->image_path;
    if (data - 0xCu != &g_empty_string_sentinel) {
        if (s32(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, data - 0xCu);
    }
    const Ptr<u32> first = self + 0x11Cu;
    if (first != 0u) {
        u32 record = self + 0x134u;
        if (first != record) {
            do {
                record -= 0xCu;
                func_08C06684(game, word(game, record), word(game, record + 4u));
                const u32 buffer = word(game, record);
                if (buffer != 0u) gt_libc_free(game, buffer);
            } while (first != record);
        }
    }
    const Ptr<u32> second = self + 0x104u;
    if (second != 0u && second != first) {
        u32 record = first;
        do {
            record -= 0xCu;
            func_08BF0BF0(game, word(game, record), word(game, record + 4u));
            const u32 buffer = word(game, record);
            if (buffer != 0u) gt_libc_free(game, buffer);
        } while (second != record);
    }
    const Ptr<Object_089E8408_current> third = self + 0xECu;
    if (third != 0u) {
        u32 record = second;
        while (record != third) {
            record -= 0xCu;
            func_08BF0BF0(game, word(game, record), word(game, record + 4u));
            const u32 buffer = word(game, record);
            if (buffer != 0u) gt_libc_free(game, buffer);
        }
    }
    mWidget_destroy_2(game, pointer_cast<mWidget>(self));
    free_memory(game, self);
}

} // namespace gt::game
