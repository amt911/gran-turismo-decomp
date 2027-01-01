// Functions from 08A54000 on, in address order.
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Applies the object of `holder` to `container`. An object whose slot 0x90 is zero only forwards two of its values to the virtual at
// +0xE0 of `parameter` (if slot 0xD4 says so); otherwise its tree is walked with an iterator and each entry found in the container gets one.
GT_FUNCTION(0x08A543C8u, stStructure_assign_members_from_value, Word, (Game &game, Ptr<stStructure> container, Ptr<Object_08A543C8_1> parameter, Ptr<Object_08A543C8_2> holder)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    const auto checked = [&](u32 pointer) {
        if (pointer == 0u) gt_core_null_object_check(game);
        return pointer;
    };
    const u32 object = checked(holder->f0);
    if (call_virtual(game, object, 0x90u, {object}).v0 == 0u) {
        u32 current = checked(holder->f0);
        if (call_slot(game, current, 0xD4u, {current}).v0 == 0u) return 0u;
        const u32 method = parameter->method_table->fE0;
        current = checked(holder->f0);
        const u32 middle = call_virtual(game, current, 0xDCu, {current, 0u}).v0;
        current = checked(holder->f0);
        const u32 last = call_virtual(game, current, 0xD8u, {current}).v0;
        // The method is called from a saved register: v0 still holds the last value.
        low_word_before(game, last);
        return call_address(game, method, {parameter, 0u, middle, last}).v0;
    }
    // This call is compiled with the table left in v0 and the target in v1.
    const Ptr<Object_08A543C8_walked> walked = checked(holder->f0);
    const Ptr<Object_08A543C8_walked_table> walked_table = walked->f0;
    const u32 begin = walked_table->begin;
    low_word_before(game, walked_table);
    high_word_before(game, begin);
    call_address(game, begin, {address_of(local_8), walked});
    for (;;) {
        Ptr<Object_08A543C8_iterator> iterator = local_8;
        if (iterator == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A543C8_advanced> cursor = iterator->cursor;
        if (call_virtual(game, cursor, 8u, {cursor}).v0 == 0u) break;
        const Ptr<Object_08A543C8_advanced> advanced = iterator->cursor;
        call_virtual(game, advanced, 0xCu, {advanced});
        iterator = checked(local_8);
        Holder_copy_3(game, address_of(local_C), address_of(iterator->cursor->f4));
        const u32 first = checked(local_C);
        call_virtual(game, first, 0x84u, {address_of(local_4), first, 0u});
        const u32 second = checked(local_4);
        call_virtual(game, second, 0x5Cu, {address_of(local_10), second, 0u});
        gt_core_holder_destroy(game, &local_4);
        const u32 third = checked(local_C);
        call_virtual(game, third, 0x84u, {address_of(local_14), third, 1u});
        const Ptr<Object_08A543C8_found> found = find_structure_member_node(game, address_of(container->member_tree), address_of(local_10));
        if (found != container + 0x3Cu) {
            const Ptr<Object_08A543C8_entry> entry = checked(found->f14);
            const u32 offset = entry->offset;
            u32 address;
            if (parameter->f1C != 0u) {
                address = parameter->f1C + offset;
            } else {
                const Ptr<Object_08A543C8_base> base = checked(parameter->base);
                address = base->base_address + offset;
            }
            const Ptr<Object_08A543C8_key> key = checked(found->f14);
            construct_st_record(game, address_of(local_0), address_of(key->key), address_of(parameter->base), address);
            const u32 value = checked(local_0);
            call_virtual(game, value, 0xF4u, {value, address_of(local_14)});
            gt_core_holder_destroy(game, &local_0);
        }
        gt_core_holder_destroy(game, &local_14);
        Symbol_release(game, &local_10);
        gt_core_holder_destroy(game, &local_C);
    }
    return gt_core_holder_destroy(game, &local_8);
}

// *result (built empty by Holder_make_empty) = construct_st_record over the entry the map at a1 + 0x38 finds for a3
// (find_structure_member_node; the end is a1 + 0x3C, then nothing more): the entry's object +0x14 (gt_core_null_object_check reports
// 0x08CAF594 when null), its word +0x10 plus a base (a2's word +0x1C, or else the word +0xC of the object at a2 + 0x18,
// 0x08CAF540 reported when null), and a2 + 0x18. Returns result.
GT_FUNCTION(0x08A54A58u, stStructure_get_member_record, Word, (Game &game, Ptr<stStructure> result, Ptr<Object_08A54A58_1> owner, Ptr<Object_08A54A58_2> source, u32 key)) {
    GT_FRAME(0x30u);
    Holder_make_empty(game, result);
    const Ptr<Object_08A54A58_found> found = find_structure_member_node(game, address_of(owner->f38), key);
    if (found == owner + 0x3Cu) {
        return result;
    }
    const auto object_at = [&](Ptr<Object_08A54A58_slot_object_at_> slot) {
        const u32 object = slot->f0;
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    const u32 offset = word(game, object_at(address_of(found->slot_object)) + 0x10u);
    u32 base = source->base;
    if (base == 0u) {
        const Ptr<Object_08A54A58_holder> holder = source->holder;
        if (holder == 0u) gt_core_null_object_check(game);
        base = holder->fC;
    }
    const Ptr<Object_08A54A58_object_v2> object = object_at(address_of(found->slot_object));
    construct_st_record(game, frame.at(0u), address_of(object->fC), address_of(source->holder), base + offset);
    {
        u32 local = frame.at(0u);
        if (result != local) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(result), word(game, local));
        gt_core_holder_destroy(game, local);
    }
    return result;
}

// 0x08A54ED4 (a0 = this, a2 = a pointer): 0x08A52660(this), vtable 0x08CB75B8, the block at +0x38 is initialised (both its
// ends point at self + 0x3C), +0x50 = a2, +0x54 = -1, byte +0x58 = 0. v0 = -1.
GT_FUNCTION(0x08A54ED4u, stStructure_construct_2, Word, (Game &game, Ptr<stStructure> self, u32 source_name, u32 source)) {
    GT_FRAME(0x10u);
    stType_construct_5(game, pointer_cast<Object_08A52660>(self), source_name);
    self->method_table = methods_of_stStructure;
    const Ptr<Object_089BA6E8_2> block = address_of(self->member_tree);
    const Ptr<Object_08B5F174> storage = self + 0x3Cu;
    block->member_list.fC = pointer_cast<Object_08B93AE8_result>(storage);
    block->member_list.key = 0u;
    block->member_list.f0 = 0u;
    block->member_list.f4 = 0u;
    block->member_list.f8 = pointer_cast<Object_08B93AE8_result>(storage);
    self->member_tree.member_list.f14 = source;
    put(game, self + 0x54u, 0xFFFFFFFFu);
    put8(game, self + 0x58u, 0u);
    return 0xFFFFFFFFu;
}

// stStructure_construct(this, a, b): constructor — base stType_construct_5(this, a), vtable 0x08CB75B8, an empty tree at
// +0x38, +0x50 = b, +0x54 = -1, +0x58 cleared.
GT_FUNCTION(0x08A54F3Cu, stStructure_construct, Void, (Game &game, Ptr<stStructure> self, u32 name, u32 b)) {
    {
        GT_FRAME(0x10u);
        (void)stType_construct_5(game, pointer_cast<Object_08A52660>(self), name);
    }
    self->method_table = methods_of_stStructure;
    self->member_tree.member_list.fC = address_of(self->member_tree.member_list);
    self->member_tree.member_list.key = 0u;
    self->member_tree.member_list.f0 = 0u;
    self->member_tree.member_list.f4 = 0u;
    self->member_tree.member_list.f8 = address_of(self->member_tree.member_list);
    self->member_tree.member_list.f14 = b;
    put(game, self + 84u, 0xFFFFFFFFu);
    put8(game, self + 88u, 0u);
}

// create_named_structure(holder *out): out = Holder_copy_6 of a new 92-byte stStructure_construct(a copy of the name
// 0x08CF6FDC, -1).
GT_FUNCTION(0x08A54FA4u, create_named_structure, Void, (Game &game, u32 out)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    (void)Symbol_copy(game, &local_8, &g_empty_symbol);
    (void)Symbol_copy(game, &local_0, &local_8);
    const Ptr<stStructure> object = allocate_memory(game, 92u, 4u);
    (void)stStructure_construct(game, object, address_of(local_0), 0xFFFFFFFFu);
    local_4 = object;
    (void)Holder_copy_6(game, address_of(local_C), address_of(local_4));
    (void)Symbol_release(game, &local_0);
    if (out != address_of(local_C)) (void)gt_core_holder_reset(game, out, local_C);
    (void)gt_core_holder_destroy(game, &local_C);
    Symbol_release(game, &local_8);
}

// vtable 0x08CB75B8, the member at +0x38 built by 0x08C1D728 from its own +8, vtable 0x08CB7440, then a tail call to
// 0x08A7D4E4(self).
GT_FUNCTION(0x08A550A0u, stStructure_destroy, Word, (Game &game, Ptr<stStructure> self)) {
    constexpr u32 kVtable = methods_of_stStructure;
    constexpr u32 kBaseVtable = methods_of_stType;
    {
        GT_FRAME(0x10u);
        self->method_table = kVtable;
        destroy_structure_member_subtree(game, self + 0x38u, self->member_tree.member_list.f4);
        self->method_table = kBaseVtable;
    }
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

GT_FUNCTION(0x08A550E8u, stStructure_destroy_and_free, Void, (Game &game, Ptr<stStructure> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_stStructure;
        destroy_structure_member_subtree(game, self + 0x38u, self->member_tree.member_list.f4);
        self->method_table = methods_of_stType;
        hModule_destroy_2(game, pointer_cast<hModule>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A55140u, stString_the_class, Word, (Game &game)) {
    return g_ststring_class;
}

GT_FUNCTION(0x08A5514Cu, stString_holder_class, Word, (Game &game)) {
    return stString_the_class(game);
}

GT_FUNCTION(0x08A55154u, stString_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_ststring_class = result;
    return result;
}

GT_FUNCTION(0x08A55178u, stString_forget_class, Word, (Game &game)) {
    g_ststring_class = 0u;
    return ((data_st_string_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A55184u, stString_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_st_string_class_record, text_08CAF614, 0x3Cu, 0x08A55154u, 0x08A5586Cu, 0x08A55178u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A551E0u, stString_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A551E0_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = stString_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A5524Cu, stString_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08A5524C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = stString_holder_class(game);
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

GT_FUNCTION(0x08A552F8u, stString_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_6(game, out, &g_empty_holder);  // a holder that holds nothing
    stString_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A55378u, func_08A55378, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A55380u, func_08A55380, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A55388u, func_08A55388, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A55390u, func_08A55390, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A55398u, set_value_from_argument, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_08A55398_3> argument_value)) {
    // With exactly one argument_value, stores its virtual +0x3C value in the current object.
    GT_FRAME(0x20);
    GT_LOCAL(u32, local_0, 0u);
    if (count != 1) return;
    stString_holder_from(game, address_of(local_0), source);
    const Ptr<Object_08A55398_current> current = local_0;
    if (current == 0) gt_core_null_object_check(game);
    const Ptr<Object_08A55398_object> object = argument_value->f0;
    if (object == 0) gt_core_null_object_check(game);
    const Ptr<Object_08A55398_table> table = object->table;
    current->f38 = call_pointer(game, table->f3C, {object}).v0;
    gt_core_holder_destroy(game, &local_0);
}

// create_string_type(holder *out): out = Holder_copy_6 of a new 60-byte node (base stType_construct_5 with the symbol
// of 0x08CAF654, vtable 0x08CB8288, +0x38 cleared).
GT_FUNCTION(0x08A555F0u, create_string_type, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<stString> node = allocate_memory(game, 60u, 4u);
    (void)Symbol_from_text(game, &local_0, text_08CAF654);
    (void)stType_construct_5(game, pointer_cast<Object_08A52660>(node), address_of(local_0));
    (void)Symbol_release(game, &local_0.symbol);
    node->method_table = methods_of_stString;
    node->value_size = 0u;
    local_4 = node;
    (void)Holder_copy_6(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
    gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08A55878u, stShort_the_class, Word, (Game &game)) {
    return g_stshort_class;
}

GT_FUNCTION(0x08A55884u, stShort_holder_class, Word, (Game &game)) {
    return stShort_the_class(game);
}

GT_FUNCTION(0x08A5588Cu, stShort_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_stshort_class = result;
    return result;
}

GT_FUNCTION(0x08A558B0u, stShort_forget_class, Word, (Game &game)) {
    g_stshort_class = 0u;
    return ((data_st_short_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A558BCu, stShort_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_st_short_class_record, text_08CAF6D8, 0x38u, 0x08A5588Cu, 0x08A55C98u, 0x08A558B0u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A55918u, stShort_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A55918_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = stShort_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A55A30u, stShort_holder_from, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, self, &g_empty_holder);
    }
    return stShort_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A55AB0u, func_08A55AB0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A55AB8u, func_08A55AB8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A55AC0u, func_08A55AC0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A55AC8u, func_08A55AC8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A55AD0u, stShort_get_value, Word, (Game &game, Ptr<stShort> output, u32, Ptr<Object_08A55AD0_2> field)) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    GT_FRAME(0x20);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<s16> value = field->f1C;
    if (value == 0) {
        const Ptr<Object_08A55AD0_node> node = field->f18;
        if (node == 0) gt_core_null_object_check(game);
        value = node->fC;
    }
    make_short_object_2(game, &local_0, static_cast<u32>(*value));
    Holder_copy_3(game, output, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return output;
}

GT_FUNCTION(0x08A55CA4u, create_short_type, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<stShort> object = allocate_memory(game, 0x38u, 4u);
    Symbol_from_text(game, &local_0, text_08CAF740);
    stType_construct_5(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
    Symbol_release(game, &local_0.symbol);
    object->method_table = methods_of_stShort;
    local_4 = object;
    Holder_copy_6(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    return gt_core_holder_destroy(game, &local_8);
}

// 0x08A55D40: 0x08A725A0(a0) then the vtable 0x08CD20C0 at +0.
GT_FUNCTION(0x08A55D40u, Class_08CD20C0_construct, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    Class_08CD3990_construct(game, self, source);
    *self = methods_08CD20C0;
    return methods_08CD20C0;
}

GT_FUNCTION(0x08A55D70u, Class_08CD20C0_construct_2, Void, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    Class_08CD3990_construct(game, self, source);
    *self = methods_08CD20C0;
}

// Class_08CD20C0_set_record_member(this, x, y): set_member(object, func_08A5D444(this), y) for the object stRecord_holder_from_2(&t,
// x) gives.
GT_FUNCTION(0x08A55DA0u, Class_08CD20C0_set_record_member, Void, (Game &game, Ptr<u32> self, u32 x, u32 y)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)stRecord_holder_from_2(game, &local_0, x);
    const Ptr<Object_08A54104_1> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 key = func_08A5D444(game, self);
    (void)set_member(game, object, key, y);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A55E14u, Class_08CD20C0_new_object_for, Void, (Game &game, u32 self, u32 key)) {
    const u32 x = false ? static_cast<u32>(static_cast<s32>(static_cast<s8>(key))) : key;
    GT_FRAME(0x20u);
    const Ptr<u32> object = allocate_memory(game, 20u, 4u);
    (void)Class_08CD20C0_construct_2(game, object, x);
    put(game, frame.at(0u), object);
    func_08A7263C(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A55E74u, func_08A55E74, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7263C(game, target, source);
}

GT_FUNCTION(0x08A55E7Cu, func_08A55E7C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7263C(game, target, source);
}

GT_FUNCTION(0x08A55E84u, func_08A55E84, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7264C(game, target, source);
}

GT_FUNCTION(0x08A55E8Cu, func_08A55E8C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7264C(game, target, source);
}

GT_FUNCTION(0x08A55E94u, Class_08CD20C0_get_record_member, Word, (Game &game, Ptr<u32> self, u32 out, u32 key)) {
    // Formats the value for a0 through two temporaries and assigns the string to a1.
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    stRecord_holder_from_2(game, &local_0, key);
    const Ptr<Object_08A56630_1> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = func_08A5D444(game, self);
    get_member(game, pointer_cast<Object_08A54104_1>(&local_4), object, value);
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    gt_core_holder_destroy(game, &local_4);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A55F90u, func_08A55F90, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD20C0;
    return func_08A72654(game, self);
}

GT_FUNCTION(0x08A55FA0u, Class_08CD20C0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD20C0;
    return func_08A72654(game, self);
}

GT_FUNCTION(0x08A55FB0u, Class_08CD20C0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD20C0;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A72654u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A55FECu, stRecord_the_class, Word, (Game &game)) {
    return g_strecord_class;
}

GT_FUNCTION(0x08A55FF8u, func_08A55FF8, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A56000u, func_08A56000, Void, (Game &game, u32 target, u32 source)) {
    gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A56008u, func_08A56008, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x08A56010u, func_08A56010, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return gt_core_holder_copy(game, pointer_cast<Object_08A5BA78>(target), source);
}

GT_FUNCTION(0x08A561A0u, stRecord_holder_class, Word, (Game &game)) {
    return stRecord_the_class(game);
}

GT_FUNCTION(0x08A561A8u, stRecord_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_strecord_class = result;
    return result;
}

GT_FUNCTION(0x08A561CCu, stRecord_forget_class, Word, (Game &game)) {
    g_strecord_class = 0u;
    return ((data_st_record_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A561D8u, stRecord_resize, Void, (Game &)) {
}

GT_FUNCTION(0x08A561E0u, stRecord_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_st_record_class_record, text_08CAF780, 0x20u, 0x08A561A8u, 0x08A582C4u, 0x08A561CCu);
    }
    return 0xFFFFu;
}

// Complement of the value the virtual at +0x158 writes (asserts the object exists).
GT_FUNCTION(0x08A5629Cu, stRecord_getTypeCRC, Word, (Game &game, Ptr<Object_08A5629C> self)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), 0u);
    const Ptr<Object_08A5629C_object> object = self->f14;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A5629C_table> table = object->f0;
    const u32 target = table->target;
    low_word_before(game, table); call_address(game, target, {object, frame.at(0u)});
    return ~word(game, frame.at(0u));
}

GT_FUNCTION(0x08A562F0u, stRecord_copy_of_value, Word, (Game &game, Ptr<Object_08A54104_1> answer, Ptr<Object_08A562F0_1> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A562F0_object> object = holder->f14;
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, object->method_table->f128, {answer, object, holder});
    return answer;
}

// stRecord_is_simple_value(this) -> 0 when the +0x14 object's virtual +0x160 holds, else whether its +0x164 is false.
GT_FUNCTION(0x08A56358u, stRecord_is_simple_value, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    GT_FRAME(0x10u);
    const auto object_of = [&] {
        const Ptr<Object_08A56358_result> object = self->object_ref;
        if (object == 0u) (void)gt_core_null_object_check(game);
        return object;
    };
    u32 object = object_of();
    if (call_pointer(game, Ptr<Object_08A56358_object>(object)->f0->f160, {object}).v0 != 0u) {
        return 0u;
    }
    object = object_of();
    return call_pointer(game, Ptr<Object_08A56358_object_v2>(object)->f0->f164, {object}).v0 == 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A563E8u, func_08A563E8, Word, (Game &game, Ptr<Object_08A54104_1> answer, Ptr<Object_08A563E8_1> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A563E8_object> object = holder->f14;
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, object->method_table->f14C, {answer, object, holder});
    return answer;
}

GT_FUNCTION(0x08A56450u, stRecord_make_member_iterator, Word, (Game &game, Ptr<Object_08A54104_1> self, Ptr<Object_08A56450_1> x)) {
    const Ptr<Object_08A56450_object> object = x->f14;
    GT_FRAME(0x10u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->f0->f16C, {object, x}).v0;
    (void)hIterator_new_object_for_2(game, pointer_cast<u32>(self), value);
    return self;
}

// stRecord_key_count(this): the virtual +0x168 of the object at +0x14 (gt_core_null_object_check(message) when null; tail call).
GT_FUNCTION(0x08A564C0u, stRecord_key_count, Void, (Game &game, Ptr<Object_08A54104_1> self)) {
    const Ptr<Object_08A56358_result> object = self->object_ref;
    if (object == 0u) {
        GT_FRAME(0x10u);
        (void)gt_core_null_object_check(game);
    }
    call_pointer(game, object->method_table->f168, {object});
}

// stRecord_length(this): the virtual +0x168 of the object at +0x14 (gt_core_null_object_check(message) when null; tail call).
GT_FUNCTION(0x08A5657Cu, stRecord_length, Void, (Game &game, Ptr<Object_08A54104_1> self)) {
    const Ptr<Object_08A56358_result> object = self->object_ref;
    if (object == 0u) {
        GT_FRAME(0x10u);
        (void)gt_core_null_object_check(game);
    }
    call_pointer(game, object->method_table->f168, {object});
}

GT_FUNCTION(0x08A5677Cu, stRecord_set_element, Word, (Game &game, Ptr<Object_08A54104_1> self, u32 arg1, u32 arg2)) {
    return set_element_2(game, self, arg1, arg2);
}

GT_FUNCTION(0x08A567FCu, stRecord_get_element, Word, (Game &game, Ptr<Object_08A54104_1> self, Ptr<Object_08A56504_1> source, u32 argument)) {
    GT_FRAME(0x10u);
    get_element(game, self, source, argument);
    return self;
}

// build_held_value_from_object(holder *out, x) -> out: the virtual +0x128(out, x's object +0x14, x).
GT_FUNCTION(0x08A56884u, build_held_value_from_object, Void, (Game &game, Ptr<stArray> out, Ptr<Object_08A54104_1> x)) {
    const Ptr<Object_08A56358_result> object = x->object_ref;
    GT_FRAME(0x10u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, object->method_table->f128, {out, object, x});
}

// stRecord_find_member_with_fallback(this, a, b): hObject_forward_to_class_method(this, a, b); while *a is still empty, the virtual +0x10C (a, b)
// of the object at +0x14. When *a is already set the function returns it (the `lw v0, 0(s1)` the test reads: batch 95's real-time
// full gate hit that path once, on the options route, and the original's v0 was *a where this returned the call's result).
GT_FUNCTION(0x08A568ECu, stRecord_find_member_with_fallback, Word, (Game &game, Ptr<Object_08A54104_1> self, Ptr<Object_08A568EC_1> a, u32 b)) {
    {
        GT_FRAME(0x10u);
        hObject_forward_to_class_method(game, pointer_cast<hObject>(self), a, b);
        const u32 answer = a->f0;
        const u32 result = answer;
        if (answer != 0u) return result;
        if (self->object_ref == 0u) (void)gt_core_null_object_check(game);
    }
    const Ptr<Object_08A56358_result> object = self->object_ref;
    low_word_before(game, object->method_table);
    const Ptr<Object_08A5623C_table> answer_2 = object->method_table;
    low_word_before(game, answer_2);
    return call_address(game, answer_2->fallback_method, {object, a, b}).v0;
}

GT_FUNCTION(0x08A56B28u, stRecord_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A56B28_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = stRecord_holder_class(game);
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

// stRecord_get_member_by_value_key(out, a, holder) -> out: get_member(out, a, the key the held object's virtual +0x5C builds).
GT_FUNCTION(0x08A56E8Cu, stRecord_get_member_by_value_key, Word, (Game &game, Ptr<Object_08A54104_1> out, Ptr<Object_08A56630_1> a, Ptr<Object_08A56E8C_2> holder)) {
    const Ptr<Object_08A56E8C_object> object = holder->f0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, object->method_table->f5C, {address_of(local_0), object});
    (void)get_member(game, out, a, address_of(local_0));
    (void)Symbol_release(game, &local_0);
    return out;
}

// Sets the vtable, builds the two sub-objects at +0x14 and +0x18, and stores the third argument at +0x1C.
GT_FUNCTION(0x08A57784u, stRecord_construct_3, Word, (Game &game, Ptr<Object_08A54104_1> self, Ptr<u32> first, u32 second, u32 third)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = pointer_cast<Object_08A56CD8_table>(methods_of_stRecord);
    func_08A52A98(game, address_of(self->object_ref), first);
    const u32 result = func_08A56010(game, self + 0x18u, second);
    self->f1C = third;
    return result;
}

GT_FUNCTION(0x08A577F4u, func_08A577F4, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A577FCu, func_08A577FC, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A57804u, func_08A57804, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A5780Cu, func_08A5780C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A57814u, stRecord_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    stRecord_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A57854u, stRecord_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    stRecord_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A579E4u, func_08A579E4, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A579F0u, func_08A579F0, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

// Resets the two strings at +0x14 and +0x18 (loading a default source when none) and refreshes the object.
GT_FUNCTION(0x08A579FCu, stRecord_reset, Void, (Game &game, Ptr<Object_08A54104_1> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<u32> first = address_of(self->object_ref);
    const Ptr<u32> second = self + 0x18u;
    if (self->f1C == 0u) {
        Holder_make_empty(game, address_of(local_8));
        set_record_value_2(game, self, address_of(local_8));
        gt_core_holder_destroy(game, &local_8);
    }
    func_08A52AA8(game, address_of(local_4), &g_empty_holder);
    if (first != address_of(local_4)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(first), local_4);
    gt_core_holder_destroy(game, &local_4);
    func_08A56000(game, address_of(local_0), &g_empty_holder);
    if (second != address_of(local_0)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(second), local_0);
    gt_core_holder_destroy(game, &local_0);
    self->f1C = 0u;
    hObject_release_block576_tree(game, pointer_cast<hObject>(self));
}

// A new 0x20-byte object built by stRecord_construct, handed in a stack word to Holder_copy.
GT_FUNCTION(0x08A57AD4u, create_record_holder, Word, (Game &game, Ptr<u32> self, Ptr<u32> first, u32 second, u32 third)) {
    GT_FRAME(0x30u);
    const u32 slot = frame.at(0u);
    const Ptr<Object_08A54104_1> object = allocate_memory(game, 0x20u, 4u);
    stRecord_construct(game, object, first, second, third);
    put(game, slot, object);
    return Holder_copy(game, self, slot);
}

// 0x08A57EE0 (a0 = object): vtable 0x08CD2100; if the hook at +0x14 is set, v0 = the member at +0xC and, when that is
// set, the hook is called with it; then a tail call 0x08A5BB5C with the object.
GT_FUNCTION(0x08A57EE0u, destroy_object_calling_release_hook, Word, (Game &game, Ptr<Object_08A56018> self)) {
    GT_FRAME(0x10u);
    const u32 hook = self->handler;
    self->method_table = methods_08CD2100;
    if (hook != 0u) {
        const Ptr<u8> member = self->fC;
        low_word_before(game, member);
        if (member != 0u) call_address(game, hook, {member});
    }
    frame.close();
    return func_08A5BB5C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08A57F2Cu, Class_08CD2100_destroy, Word, (Game &game, Ptr<Object_08A56018> self)) {
    {
        GT_FRAME(0x10u);
        {
            const u32 handler = self->handler;
            self->method_table = methods_08CD2100;
            if (handler != 0u) {
                const Ptr<u8> object = self->fC;
                if (object != 0u) call_pointer(game, handler, {object});
            }
        }
    }
    return func_08A5BB5C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08A57FD4u, stRecord_destroy_2, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08A56CD8_table>(methods_of_stRecord);
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, address_of(self->object_ref));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

} // namespace gt::game
