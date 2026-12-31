// Functions from 08A84000 on, in address order.
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CF7.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x08A840F4 (a0 = the counted value's low word at +0x18 / high word at +0x1C, a1 = destination, a3 = holder
// pointer): the holder's virtual +0x4C is the shift count; the 64-bit value is shifted right by it (the asm's
// sllv/srlv/srav with the movn pair for counts >= 32) and new_long_holder_from_words(sp, count & 0x20, low, high) builds a
// value object that gt_core_holder_reset assigns to a1 unless it is the frame address; gt_core_holder_destroy releases it.
GT_FUNCTION(0x08A840F4u, shift_right_long, Word, (Game &game, Ptr<Object_08A840F4> pair_value, u32 out, u32, Ptr<Object_08A840F4_3> holder_ref)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 low = pair_value->low_word;
    const u32 high = pair_value->high_word;
    const Ptr<Object_08A840F4_holder> holder = holder_ref->holder_object;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 shift = call_pointer(game, holder->method_table->f4C, {holder}).v0;
    const u32 amount = shift & 31u;
    u32 result_low = (low >> amount) | ((high << 1u) << ((~shift) & 31u));
    u32 result_high = static_cast<u32>(static_cast<s32>(high) >> amount);
    if ((shift & 0x20u) != 0u) {
        result_low = static_cast<u32>(static_cast<s32>(high) >> amount);
        result_high = static_cast<u32>(static_cast<s32>(high) >> 31);
    }
    new_long_holder_from_words(game, &local_0, shift & 0x20u, result_low, result_high);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A841A4u, bitwise_not_long, Word, (Game &game, Ptr<Object_08A841A4> self, u32 argument_value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, record, 0u);
    new_long_holder_from_words(game, &record, argument_value, ~self->low_word, ~self->f1C);
    if (argument_value != address_of(record)) gt_core_holder_reset(game, argument_value, record);
    return gt_core_holder_destroy(game, &record);
}

GT_FUNCTION(0x08A844C4u, hLocalVariable_the_class, Word, (Game &game)) {
    return g_local_variable_class_handle;
}

GT_FUNCTION(0x08A844D0u, hLocalVariable_holder_class, Word, (Game &game)) {
    return hLocalVariable_the_class(game);
}

GT_FUNCTION(0x08A844D8u, hLocalVariable_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_local_variable_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A844FCu, hLocalVariable_forget_class, Word, (Game &game)) {
    g_local_variable_class_handle = 0u;
    return ((data_h_local_variable_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A84508u, func_08A84508, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08A84510u, hLocalVariable_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_local_variable, text_08CB1710, 0x20u, 0x08A844D8u, 0x08A84C80u, 0x08A844FCu);
    }
    return 0xFFFFu;
}

// hModuleVariable_construct_2 with other constants:
GT_FUNCTION(0x08A8456Cu, hLocalVariable_construct_2, Word, (Game &game, Ptr<hLocalVariable> self, u32 base_argument, Ptr<u32> first, Ptr<u32> second)) {
    {
        GT_FRAME(0x10u);
        hVariable_construct(game, pointer_cast<hVariable>(self), base_argument);
        self->method_table = methods_of_hLocalVariable;
        Holder_copy_3(game, self + 0x18u, first);
    }
    return Holder_copy_3(game, self + 0x1Cu, second);
}

GT_FUNCTION(0x08A84624u, func_08A84624, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D190(game, target, source);
}

GT_FUNCTION(0x08A8462Cu, func_08A8462C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D190(game, target, source);
}

GT_FUNCTION(0x08A84634u, func_08A84634, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D1A0(game, target, source);
}

GT_FUNCTION(0x08A8463Cu, func_08A8463C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D1A0(game, target, source);
}

// 0x08A846F0: call 0x08A5D190; tail 0x08A84644.
GT_FUNCTION(0x08A846F0u, hLocalVariable_holder_from, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A5D190(game, object, &g_empty_holder);
    }
    return hLocalVariable_take_or_empty(game, object, argument_value);
}

GT_FUNCTION(0x08A84730u, hLocalVariable_holder_from_2, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A5D190(game, object, &g_empty_holder);
    }
    return hLocalVariable_take_or_empty(game, object, argument_value);
}

GT_FUNCTION(0x08A84770u, hLocalVariable_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A84770_1> slot)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const u32 obj = slot->f0;
    if (obj != 0u) {
        const u32 r = hLocalVariable_holder_class(game);
        if ((result = gt_game_isInstanceOf(game, obj, r)) != 0u) {
            gt_core_holder_reset(game, self, slot->f0);
            return 1u;
        }
    }
    return result;
}

// hLocalVariable_refresh_and_call_if_true(this): the held object (+0x1C, refreshed by get_attribute_value from the owner +0x18) gets its
// virtual +0x20 when its virtual +0xC8 holds.
GT_FUNCTION(0x08A847DCu, hLocalVariable_refresh_and_call_if_true, Void, (Game &game, Ptr<hLocalVariable> self)) {
    Ptr<Object_08A847DC_object> object = self->f1C;
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        if (const u32 owner = self->value_holder; owner != 0u) {
            (void)get_attribute_value(game, owner, self + 0x1Cu, data_local_variable_attribute);
            object = self->f1C;
        }
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 answer = call_pointer(game, object->method_table->fC8, {object}).v0;
        if (answer == 0u) return;
        object = self->f1C;
        if (object == 0u) (void)gt_core_null_object_check(game);
    }
    call_slot(game, object, 0x20u, {object});
}

GT_FUNCTION(0x08A84890u, call_with_constructed_local, Word, (Game &game, u32 self, u32 base_argument, u32 first, u32 second)) {
    GT_FRAME(0x30u);
    const Ptr<hLocalVariable> block = allocate_memory(game, 0x20u, 4u);
    hLocalVariable_construct(game, block, base_argument, first, second);
    put(game, frame.at(0u), block);
    return func_08A5D190(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A84910u, func_08A84910, Void, (Game &game, u32 self, Ptr<Object_08A84910_1> x, u32 y, u32 z)) {
    GT_FRAME(0x30u);
    const Ptr<hLocalVariable> object = allocate_memory(game, 32u, 4u);
    (void)hLocalVariable_construct(game, object, x, y, z);
    put(game, frame.at(0u), object);
    func_08A5D190(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A849B0u, hLocalVariable_set_held_value, Word, (Game &game, Ptr<hLocalVariable> self, Ptr<Object_08A849B0_1> object)) {
    const Ptr<u32> member = address_of(self->value_holder);
    if (member == object) return member;
    return gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(member), object->f0);
}

// hLocalVariable_clear_held_values(this): empties the values at +0x1C and +0x18 (Holder_make_empty locals assigned), then
// hObject_release_block576_tree(this).
GT_FUNCTION(0x08A849CCu, hLocalVariable_clear_held_values, Void, (Game &game, Ptr<hLocalVariable> self)) {
    GT_FRAME(0x30u);
    // v0 is chained through the calls: hObject_release_block576_tree can return without writing it.
    for (const auto [offset, local] : {std::pair{0x1Cu, 4u}, std::pair{0x18u, 0u}}) {
        Holder_make_empty(game, frame.at(local));
        if (self + offset != frame.at(local)) gt_core_holder_reset(game, self + offset, word(game, frame.at(local)));
        gt_core_holder_destroy(game, frame.at(local));
    }
    hObject_release_block576_tree(game, pointer_cast<hObject>(self));
}

GT_FUNCTION(0x08A84A58u, hLocalVariable_destroy_2, Word, (Game &game, Ptr<hLocalVariable> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_hLocalVariable;
        gt_core_holder_destroy(game, self + 0x1Cu);
        gt_core_holder_destroy(game, address_of(self->value_holder));
    }
    return hVariable_destroy_2(game, pointer_cast<hVariable>(self));
}

GT_FUNCTION(0x08A84A98u, hLocalVariable_destroy, Word, (Game &game, Ptr<hLocalVariable> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_of_hLocalVariable;
            gt_core_holder_destroy(game, self + 0x1Cu);
            gt_core_holder_destroy(game, self + 0x1Cu - 4u);
        }
    }
    return hVariable_destroy_2(game, pointer_cast<hVariable>(self));
}

GT_FUNCTION(0x08A84AD8u, hLocalVariable_destroy_and_free, Void, (Game &game, Ptr<hLocalVariable> self)) {
    self->method_table = methods_of_hLocalVariable;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, self + 0x1Cu);
        (void)gt_core_holder_destroy(game, address_of(self->value_holder));
        hVariable_destroy_2(game, pointer_cast<hVariable>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A84C8Cu, hIterator_the_class, Word, (Game &game)) {
    return g_iterator_class_handle;
}

GT_FUNCTION(0x08A84C98u, hIterator_holder_class, Word, (Game &game)) {
    return hIterator_the_class(game);
}

GT_FUNCTION(0x08A84CA0u, hIterator_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_iterator_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A84CC4u, hIterator_forget_class, Word, (Game &game)) {
    g_iterator_class_handle = 0u;
    return ((data_h_iterator_class) & 0xFFFF0000u);
}

// 0x08A84730: call 0x08A5D190; tail 0x08A84644.
// 0x08A84CD0: object initialiser, vtable 0x08CBEA58.
GT_FUNCTION(0x08A84CD0u, hIterator_construct_2, Word, (Game &game, Ptr<hIterator> object, Ptr<Object_08A84CD0_1> value)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->held_object = value;
    object->method_table = pointer_cast<Object_08A84CD0_0>(methods_of_hIterator);
    return methods_of_hIterator;
}

GT_FUNCTION(0x08A84D10u, hIterator_construct, Void, (Game &game, Ptr<hIterator> object, Ptr<Object_08A84CD0_1> stored_value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<hIterator> self = object;
        const Ptr<Object_08A84CD0_1> value = stored_value;
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->held_object = value;
        self->method_table = pointer_cast<Object_08A84CD0_0>(methods_of_hIterator);
    }
}

// hIterator_delete_held_object(this): after hObject_release_block576_tree, the virtual +0x4 (a deleting destructor) of the object at
// +0x14, then clears it.
GT_FUNCTION(0x08A84D50u, hIterator_delete_held_object, Void, (Game &game, Ptr<hIterator> self)) {
    {
        GT_FRAME(0x10u);
        (void)hObject_release_block576_tree(game, pointer_cast<hObject>(self));
        const Ptr<Object_08A84CD0_1> object = self->held_object;
        low_word_before(game, object);
        if (object != 0u) (void)call_address(game, object->f0->f4, {object});
    }
    self->held_object = 0u;
}

GT_FUNCTION(0x08A84D94u, hIterator_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_iterator, text_08CB1794, 0x18u, 0x08A84CA0u, 0x08A84ED4u, 0x08A84CC4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A84EE0u, func_08A84EE0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A84EE8u, func_08A84EE8, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A84EF0u, hIterator_pass_value_to_iterator, Word, (Game &game, Ptr<hIterator> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    func_08A84EE8(game, pointer_cast<u32>(self), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08A84F20u, func_08A84F20, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A84F28u, func_08A84F28, Void, (Game &game, u32 target, u32 source)) {
    Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A84F30u, hIterator_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A84F30_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hIterator_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A84F9Cu, hIterator_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A84F9C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hIterator_holder_class(game);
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

GT_FUNCTION(0x08A85048u, hIterator_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hIterator_take_or_empty(game, out, source);
}

// 0x08A85088: call 0x08A76AB4; tail 0x08A84F9C.
GT_FUNCTION(0x08A85088u, hIterator_holder_from_2, Word, (Game &game, Ptr<u32> object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, object, &g_empty_holder);
    }
    return hIterator_take_or_empty(game, object, argument_value);
}

// hIterator_store_next_value(this, holder): a local null value (Holder_make_empty) that, when the source +0x14 is ready
// (virtual +0x8), it fills (its virtual +0xC, then this's virtual +0xC0); the held object takes it
// (func_08A61584).
GT_FUNCTION(0x08A850C8u, hIterator_store_next_value, Void, (Game &game, Ptr<hIterator> self, Ptr<Object_08A850C8_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    (void)Holder_make_empty(game, address_of(local_0));
    const Ptr<Object_08A84CD0_1> source = self->held_object;
    if (call_pointer(game, source->f0->f8, {source}).v0 != 0u) {
        const Ptr<Object_08A84CD0_1> again = self->held_object;
        call_pointer(game, again->f0->fC, {again});
        call_pointer(game, self->method_table->fC0, {self, address_of(local_0)});
    }
    const Ptr<Object_08A61584> held = holder->f0;
    if (held == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A61584(game, held, &local_0);
    gt_core_holder_destroy(game, &local_0.holder);
}

GT_FUNCTION(0x08A8516Cu, hIterator_new_object_for, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    GT_FRAME(0x20u);
    const Ptr<hIterator> block = allocate_memory(game, 0x18u, 4u);
    hIterator_construct(game, block, argument_value);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A851CCu, hIterator_new_object_for_2, Void, (Game &game, Ptr<u32> self, u32 value)) {
    const u32 x = false ? static_cast<u32>(static_cast<s32>(static_cast<s8>(value))) : value;
    GT_FRAME(0x20u);
    const Ptr<hIterator> object = allocate_memory(game, 24u, 4u);
    (void)hIterator_construct(game, object, x);
    put(game, frame.at(0u), object);
    Holder_copy(game, self, frame.at(0u));
}

// 0x08A8522C (a0 = object): *object = 0x08CBEA58; when the word at +0x14 (member) exists, calls its virtual at +4 with member; then tail
// call 0x08A780B0 with object. v0 is the vtable word when no call is made.
GT_FUNCTION(0x08A8522Cu, hIterator_destroy_2, Word, (Game &game, Ptr<hIterator> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08A84CD0_0>(methods_of_hIterator);
        const Ptr<Object_08A84CD0_1> member = self->held_object;
        if (member != 0u) {
            call_pointer(game, member->f0->f4, {member});
        }
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A852C4u, hIterator_destroy_and_free, Void, (Game &game, Ptr<hIterator> self)) {
    const Ptr<Object_08A84CD0_1> object = self->held_object;
    self->method_table = pointer_cast<Object_08A84CD0_0>(methods_of_hIterator);
    {
        GT_FRAME(0x10u);
        if (object != 0u) (void)call_slot(game, object, 0x4u, {object});
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// hIterator_fetch_next(holder *out): out = a bool value of whether the +0x14 member of hIterator_holder_from's object
// answers virtual +0x8 (then also running its virtual +0xC).
GT_FUNCTION(0x08A85320u, hIterator_fetch_next, Void, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)hIterator_holder_from(game, &local_0, source);
    const Ptr<Object_08A85320_object> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    u32 flag = 0u;
    const Ptr<Object_08A85320_again> member = object->member_object;
    if (call_pointer(game, member->method_table->f8, {member}).v0 != 0u) {
        const Ptr<Object_08A85320_again> again = object->member_object;
        call_pointer(game, again->method_table->fC, {again});
        flag = 1u;
    }
    (void)adhoc_new_bool_object(game, address_of(local_4), flag);
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A85448u, hInt_the_class, Word, (Game &game)) {
    return g_int_class_handle;
}

GT_FUNCTION(0x08A85454u, hInt_holder_class, Word, (Game &game)) {
    return hInt_the_class(game);
}

GT_FUNCTION(0x08A8545Cu, hInt_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_int_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A85480u, hInt_forget_class, Word, (Game &game)) {
    g_int_class_handle = 0u;
    return ((data_h_int_class) & 0xFFFF0000u);
}

// 0x08A8548C: object initialiser, vtable 0x08CB8578.
GT_FUNCTION(0x08A8548Cu, hInt_construct, Word, (Game &game, Ptr<hInt> object, Ptr<u8> value)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->f14 = value;
    object->method_table = pointer_cast<Object_08A8548C_0>(methods_of_hInt);
    return methods_of_hInt;
}

// ---- 0x08A85594: as 0x08A5F4C0 with the word at +0x14 (byte-identical body to 0x08A5F4C0). ----
GT_FUNCTION(0x08A85594u, copy_tree_with_word_field, Word, (Game &game, Ptr<Object_08A5B8B0> self, Ptr<Object_08A5D888_1> other)) {
    GT_FRAME(0x10u);
    if (self != other) {
        assign_tree(game, self, other);
        self->string_vector.begin = pointer_cast<u32>(other->string_vector.source);
    }
    return self;
}

GT_FUNCTION(0x08A855D8u, func_08A855D8, Void, (Game &game, Ptr<Object_08A855D8> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08A855E0u, hInt_value, Void, (Game &)) {
}

GT_FUNCTION(0x08A855E8u, func_08A855E8, Word, (Game &game, Ptr<Object_0881B068> self)) {
    return self->interface_objects[1u].begin;
}

GT_FUNCTION(0x08A855F0u, hInt_to_bool, Word, (Game &game, Ptr<hInt> self)) {
    return self->f14 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A8560Cu, hInt_to_int32, Word, (Game &game, Ptr<hInt> self)) {
    return self->f14;
}

// Signed field as a 64-bit result.
GT_FUNCTION(0x08A85614u, hInt_to_int64, DoubleWord, (Game &game, Ptr<hInt> self)) {
    const s32 value = static_cast<s32>(self->f14);
    return pair(static_cast<u32>(value), static_cast<u32>(value >> 31));
}

GT_FUNCTION(0x08A85624u, hInt_to_uint8, Word, (Game &game, Ptr<hInt> self)) {
    return u8_at(game, self + 20u);
}

GT_FUNCTION(0x08A8562Cu, hInt_to_uint16, Word, (Game &game, Ptr<hInt> self)) {
    return u16_at(game, self + 0x14u);
}

GT_FUNCTION(0x08A85634u, hInt_to_uint32, Word, (Game &game, Ptr<hInt> self)) {
    return self->f14;
}

// Unsigned word field as a 64-bit result.
GT_FUNCTION(0x08A8563Cu, hInt_to_uint64, DoubleWord, (Game &game, Ptr<hInt> self)) {
    const Ptr<u8> value = self->f14;
    return pair(value, 0u);
}

// The integer at +0x14 as a float.
GT_FUNCTION(0x08A8564Cu, hInt_to_float, Float, (Game &game, Ptr<hInt> self)) {
    const auto value = static_cast<s32>(self->f14);
    return static_cast<float>(value);
}

GT_FUNCTION(0x08A85658u, hInt_to_double, Word, (Game &game, Ptr<hInt> self)) {
    const Ptr<u8> object = self->f14;
    GT_FRAME(0x10u);
    return static_cast<u32>(convert_int_to_double(game, object));
}

GT_FUNCTION(0x08A85674u, hInt_copy_from, Void, (Game &game, Ptr<hInt> value, Ptr<Object_0896E9F4_1> source_object)) {
    GT_FRAME(0x10u);
    {
        const Ptr<hInt> self = value;
        const Ptr<Object_0896E9F4_1> source = source_object;
        hObject_copy_from(game, pointer_cast<Object_08A7A3D4>(self), source_object);
        if (source != 0u) {
            const Ptr<u8> answer = source->f14;
            self->f14 = answer;
        }
    }
}

GT_FUNCTION(0x08A856B4u, hInt_byte_address, Word, (Game &game, Ptr<hInt> self, u32 index)) {
    u32 count;
    {
        GT_FRAME(0x10u);
        count = call_pointer(game, self->method_table->fD8, {self, index}).v0;
    }
    const u32 value = index < count ? self + 20u + index : 0u;
    return value;
}

GT_FUNCTION(0x08A857C0u, hInt_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_int, text_08CB1824, 0x18u, 0x08A8545Cu, 0x08A86AB0u, 0x08A85480u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A8581Cu, func_08A8581C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A85824u, func_08A85824, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A8582Cu, func_08A8582C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A85834u, func_08A85834, Void, (Game &game, u32 target, u32 source)) {
    Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A85890u, convert_to_integer, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A85890_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hInt_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    assign_integer_from_holder(game, address_of(made), source);
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A85940u, convert_to_integer_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    convert_to_integer(game, out, source);
}

// 0x08A85A10: call 0x08A76AB4; tail 0x08A85890.
GT_FUNCTION(0x08A85A10u, make_integer_from_value, Word, (Game &game, Ptr<u32> object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, object, &g_empty_holder);
    }
    return convert_to_integer(game, object, argument_value);
}

GT_FUNCTION(0x08A85A50u, hInt_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A85A50_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = hInt_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A85ABCu, new_int_holder, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A854CC> block = allocate_memory(game, 0x18u, 4u);
    adhoc_construct_integer(game, block, argument_value);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

// hInt_converted(value *out, _, holder) -> out: out = an int value of the held object's virtual +0x3C.
GT_FUNCTION(0x08A85B7Cu, hInt_converted, Word, (Game &game, Ptr<hInt> out, u32, Ptr<Object_08A85B7C_2> holder)) {
    const Ptr<Object_08A85B7C_object> object = holder->f0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f3C, {object}).v0;
    (void)adhoc_new_integer_object(game, address_of(local_0), value);
    (void)Holder_copy_3(game, out, &local_0);
    (void)gt_core_holder_destroy(game, &local_0);
    return out;
}

// 0x08A85C34: the same allocation shape, with 0x08A854CC as the constructor.
GT_FUNCTION(0x08A85C34u, new_zero_int_holder, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A854CC> allocated = allocate_memory(game, 0x18u, 4u);
    adhoc_construct_integer(game, allocated, 0u);
    put(game, frame.at(0u), allocated);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A85C88u, make_zero_int_holder, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<Object_08A854CC> node = allocate_memory(game, 0x18u, 4u);
    adhoc_construct_integer(game, node, 0u);
    put(game, slot, node);
    Holder_copy(game, out, slot);
}

GT_FUNCTION(0x08A85CDCu, assign_zero_int, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    make_zero_int_holder(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A85D1Cu, func_08A85D1C, Word, (Game &game, Ptr<hInt> self)) {
    self->method_table = pointer_cast<Object_08A8548C_0>(methods_of_hInt);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A85D2Cu, hInt_destroy, Word, (Game &game, Ptr<hInt> self)) {
    self->method_table = pointer_cast<Object_08A8548C_0>(methods_of_hInt);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A85D3Cu, hInt_destroy_and_free, Void, (Game &game, Ptr<hInt> self)) {
    self->method_table = pointer_cast<Object_08A8548C_0>(methods_of_hInt);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// int_equal_holder(this, out, _, p): out = adhoc_new_integer_object(whether +0x14 equals *p's virtual +0x3C).
GT_FUNCTION(0x08A86110u, int_equal_holder, Void, (Game &game, Ptr<Object_08A86110> self, u32 destination, u32, Ptr<Object_08A86110_3> other_holder)) {
    const Ptr<Object_08A86110_object> object = other_holder->f0;
    const u32 value = self->f14;
    u32 other;
    {
        GT_FRAME(0x20u);
        if (object == 0u) (void)gt_core_null_object_check(game);
        other = call_pointer(game, object->f0->f3C, {object}).v0;
    }
    {
        u32 x = value == other ? 1u : 0u;
        const u32 out = destination;
        GT_FRAME(0x20u);
        GT_LOCAL(u32, local_0, 0u);
        (void)adhoc_new_integer_object(game, address_of(local_0), x);
        if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
        gt_core_holder_destroy(game, &local_0);
    }
}

// int_less_than_holder(this, out, _, p): out = adhoc_new_integer_object(whether +0x14 is below *p's virtual +0x3C).
GT_FUNCTION(0x08A8631Cu, int_less_than_holder, Void, (Game &game, Ptr<Object_08A8631C> self, u32 destination, u32, Ptr<Object_08A8631C_3> limit_holder)) {
    const Ptr<Object_08A8631C_object> object = limit_holder->limit_object;
    const auto value = static_cast<s32>(self->f14);
    u32 limit;
    {
        GT_FRAME(0x20u);
        if (object == 0u) (void)gt_core_null_object_check(game);
        limit = call_pointer(game, object->method_table->f3C, {object}).v0;
    }
    {
        u32 x = value < static_cast<s32>(limit) ? 1u : 0u;
        const u32 out = destination;
        GT_FRAME(0x20u);
        GT_LOCAL(u32, local_0, 0u);
        (void)adhoc_new_integer_object(game, address_of(local_0), x);
        if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
        gt_core_holder_destroy(game, &local_0);
    }
}

// Values assigned to *out built by adhoc_new_integer_object: is_zero_3(this, out) (whether +0x14 is 0),
// negate_int_field (its negation).
GT_FUNCTION(0x08A86420u, is_zero_3, Void, (Game &game, Ptr<Object_08A86420> self, u32 out)) {
    u32 x = self->f14 == 0u ? 1u : 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)adhoc_new_integer_object(game, address_of(local_0), x);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A86468u, negate_int_field, Void, (Game &game, Ptr<Object_08A86468> self, u32 out)) {
    u32 x = 0u - self->f14;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)adhoc_new_integer_object(game, address_of(local_0), x);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// 0x08A85B1C(slot, word(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A864B0u, copy_value_4, Word, (Game &game, Ptr<Object_08A864B0> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 value = self->f14;
    adhoc_new_integer_object(game, address_of(slot), value);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

// pre_increment_int_field(this, out): out = an int value of the incremented counter +0x14.
GT_FUNCTION(0x08A864F8u, pre_increment_int_field, Void, (Game &game, Ptr<Object_08A864F8> self, u32 out)) {
    const u32 value = self->f14 + 1u;
    self->f14 = value;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)adhoc_new_integer_object(game, address_of(local_0), value);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A8654Cu, pre_decrement_int_field, Word, (Game &game, Ptr<Object_08A8654C> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 old = 4u == 4u ? self->f14
                  : 4u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 0xFFFFFFFFu;
    if (4u == 4u) self->f14 = stepped;
    else if (4u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    adhoc_new_integer_object(game, address_of(slot), true ? stepped : old);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

// post_increment_int_field(this, out): out = a value adhoc_new_integer_object builds from the counter at +0x14, post-incremented.
GT_FUNCTION(0x08A865A0u, post_increment_int_field, Void, (Game &game, Ptr<Object_08A865A0> self, u32 value)) {
    const u32 count = self->f14;
    self->f14 = count + 1u;
    {
        const u32 out = value;
        GT_FRAME(0x20u);
        GT_LOCAL(u32, local_0, 0u);
        (void)adhoc_new_integer_object(game, address_of(local_0), count);
        if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
        gt_core_holder_destroy(game, &local_0);
    }
}

// post_decrement_int_field(this, holder *out): out = the value adhoc_new_integer_object makes of the counter +0x14, which is then
// decremented (post-decrement).
GT_FUNCTION(0x08A865F4u, post_decrement_int_field, Void, (Game &game, Ptr<Object_08A865F4> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 count = self->f14;
    self->f14 = count - 1u;
    (void)adhoc_new_integer_object(game, address_of(local_0), count);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// int_value_bitwise_not(this, holder *out): out = the value adhoc_new_integer_object makes of ~+0x14.
GT_FUNCTION(0x08A868C8u, int_value_bitwise_not, Void, (Game &game, Ptr<Object_08A868C8> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)adhoc_new_integer_object(game, address_of(local_0), ~self->f14);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// hUInt_to_string with other constants:
GT_FUNCTION(0x08A86ABCu, hInt_to_string, Word, (Game &game, Ptr<hInt> out, Ptr<Object_08A86ABC_1> source)) {
    // Returns in a0 a string built from a1's field, releasing the temporary.
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    func_08AAB5DC(game, &local_4);
    append_signed_int(game, address_of(local_4), source->f14);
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

GT_FUNCTION(0x08A86BDCu, Class_08CD42B8_construct, Void, (Game &game, Ptr<u32> self, u32 holder)) {
    GT_FRAME(0x10u);
    Class_08CD2578_construct(game, pointer_cast<Object_08A5D544>(self), holder);
    *self = methods_08CD42B8;
}

// 0x08A86C0C: 0x08A5D5A0(this, base_argument), vtable 0x08CD42B8.
GT_FUNCTION(0x08A86C0Cu, Class_08CD42B8_construct_2, Word, (Game &game, Ptr<u32> self, u32 base_argument)) {
    {
        GT_FRAME(0x10u);
        Class_08CD2578_construct(game, pointer_cast<Object_08A5D544>(self), base_argument);
        *self = methods_08CD42B8;
        return methods_08CD42B8;
    }
}

GT_FUNCTION(0x08A86C3Cu, func_08A86C3C, Word, (Game &game, u32 target)) {
    return func_08A5D40C(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A86C48u, func_08A86C48, Void, (Game &)) {
}

GT_FUNCTION(0x08A86C50u, ensure_resolved_child_mode_two, Word, (Game &game, u32 first, Ptr<Object_08A192D4_1> second)) {
    u32 answer;
    {
        GT_FRAME(0x10u);
        answer = func_08A5D444(game, first);
    }
    return ensure_child_with_mode_two(game, second, answer);
}

// Values stored through a new object: new_function_object(x, out) (24 bytes, hFunctionObject_construct(object, x),
// func_08A87328), create_text_face(out) (512, mTextFace_construct, Holder_copy_7), create_new_object(out) (20,
// hObject_construct, Holder_copy_2).
GT_FUNCTION(0x08A86C7Cu, new_function_object, Void, (Game &game, u32 arg, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<hFunctionObject> object = allocate_memory(game, 24u, 4u);
    (void)hFunctionObject_construct(game, object, arg);
    local_0 = object;
    (void)func_08A87328(game, &local_4, address_of(local_0));
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x08A86CF8u, func_08A86CF8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D40C(game, target, source);
}

GT_FUNCTION(0x08A86D00u, func_08A86D00, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A5D40C(game, target, source);
}

GT_FUNCTION(0x08A86D08u, func_08A86D08, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D41C(game, target, source);
}

GT_FUNCTION(0x08A86D10u, func_08A86D10, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A5D41C(game, target, source);
}

GT_FUNCTION(0x08A86D18u, func_08A86D18, Word, (Game &game, u32 target)) {
    return func_08A5D40C(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A86D24u, func_08A86D24, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD42B8;
    return destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
}

GT_FUNCTION(0x08A86D34u, Class_08CD42B8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD42B8;
    return destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
}

GT_FUNCTION(0x08A86D44u, Class_08CD42B8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD42B8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A5D638u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A86D80u, hFunctionObject_the_class, Word, (Game &game)) {
    return g_function_object_class_handle;
}

GT_FUNCTION(0x08A86D8Cu, hFunctionObject_holder_class, Word, (Game &game)) {
    return hFunctionObject_the_class(game);
}

GT_FUNCTION(0x08A86D94u, hFunctionObject_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_function_object_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A86DB8u, hFunctionObject_forget_class, Word, (Game &game)) {
    g_function_object_class_handle = 0u;
    return ((data_h_function_object_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A86DC4u, hFunctionObject_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_function_object, text_08CB18A4, 0x18u, 0x08A86D94u, 0x08A87678u, 0x08A86DB8u);
    }
    return 0xFFFFu;
}

// Whether the object and the one *object points at differ in +0x14 (a null one is reported).
GT_FUNCTION(0x08A86E20u, is_not_equal_to_object, Word, (Game &game, Ptr<Object_08A86E20> self, Ptr<Object_08A86E20_1> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A86E20_other> other = object->f0;
    if (other == 0u) {
        gt_core_null_object_check(game);
    }
    const u32 mine = self->f14;
    const u32 theirs = other->f14;
    return (mine ^ theirs) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A86F58u, is_equal_to_object, Word, (Game &game, Ptr<Object_08A86F58> self, Ptr<Object_08A86F58_1> other_holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A86F58_object> object = other_holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 other = object->f14;
    return (self->f14 ^ other) == 0u ? 1u : 0u;
}

// hFunctionObject_construct(this, x): base SlotObject_construct(this, x), the vtable, then func_08A86D00(this + 0x14, &x).
GT_FUNCTION(0x08A86FA8u, hFunctionObject_construct, Void, (Game &game, Ptr<hFunctionObject> self, u32 x)) {
    GT_FRAME(0x20u);
    (void)SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hFunctionObject;
    put(game, frame.at(0u), x);
    func_08A86D00(game, address_of(self->target), frame.at(0u));
}

// 0x08A86FF4: base constructor, vtable at +0, then the word from a1 is written to the local at sp+0 and the sub-object at
// +0x14 is initialised from it (its own call's result is what comes back).
GT_FUNCTION(0x08A86FF4u, hFunctionObject_construct_3, Word, (Game &game, Ptr<hFunctionObject> self, u32 value)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hFunctionObject;
    put(game, frame.at(0u), value);
    const u32 result = func_08A86D00(game, address_of(self->target), frame.at(0u));
    return result;
}

// hFunctionObject_construct_2(this, x): constructor — base SlotObject_construct, vtable 0x08CBEF70, then func_08A86D10(this + 0x14,
// x).
GT_FUNCTION(0x08A87040u, hFunctionObject_construct_2, Void, (Game &game, Ptr<hFunctionObject> self, u32 x)) {
    {
        GT_FRAME(0x10u);
        (void)SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_hFunctionObject;
    func_08A86D10(game, address_of(self->target), x);
}

// 0x08A8712C (a0 = out, a1, a2, a3 = arguments): builds a three-word object, runs the chain of calls on it and returns a0.
GT_FUNCTION(0x08A8712Cu, hFunctionObject_create_iterator_on_new_thread, Word, (Game &game, Ptr<hFunctionObject> self, u32 a1in, u32 a2in, u32 a3in)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, sp, 0u);
    GT_LOCAL(Object_08A641F4_1, p4, 4u);
    const u32 p8v = frame.at(8u);
    (void)p8v;
    sp = a1in;
    Holder_copy_2(game, address_of(p4), address_of(sp));
    const Ptr<Object_08C2822C> obj = static_cast<u32>(operator_new(game, 0xCu));
    obj->method_table = methods_08CD1F30;
    Holder_make_empty(game, obj + 4u);
    obj->method_table = methods_08CD4168;
    hThread_new_object(game, obj + 8u);
    const Ptr<Object_08A61584> held_object = obj->member;
    if (held_object == 0u) (void)gt_core_null_object_check(game);
    call_object_and_resume(game, held_object, &p4, a2in, a3in);
    hIterator_new_object_for_2(game, pointer_cast<u32>(self), obj);
    gt_core_holder_destroy(game, pointer_cast<u32>(&p4));
    return self;
}

GT_FUNCTION(0x08A87274u, hFunctionObject_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A87274_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = hFunctionObject_holder_class(game);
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

GT_FUNCTION(0x08A87320u, func_08A87320, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A87328u, func_08A87328, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A87330u, func_08A87330, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A87338u, func_08A87338, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A87340u, hFunctionObject_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hFunctionObject_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A87380u, hFunctionObject_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hFunctionObject_take_or_empty(game, out, source);
}

// hFunctionObject_forward_call_to_target(this, a, b, c) -> the virtual +0x34 (object, a, b, c) of the object at +0x14.
GT_FUNCTION(0x08A873C0u, hFunctionObject_forward_call_to_target, Word, (Game &game, Ptr<hFunctionObject> self, u32 a, u32 b, u32 c)) {
    const Ptr<Object_08A870C8_object> object = self->target;
    if (object == 0u) {
        GT_FRAME(0x20u);
        gt_core_null_object_check(game);
    }
    low_word_before(game, object->f0);
    const Ptr<Object_08A873C0_answer> answer = object->f0;
    low_word_before(game, answer);
    return call_address(game, answer->target_function, {object, a, b, c}).v0;
}

// hFunctionObject_forward_call_to_target with other constants:
GT_FUNCTION(0x08A87430u, hFunctionObject_forward_call_to_target_slot, Word, (Game &game, Ptr<hFunctionObject> self, u32 a, u32 b, u32 c)) {
    const Ptr<Object_08A870C8_object> object = self->target;
    if (object == 0u) {
        GT_FRAME(0x20u);
        gt_core_null_object_check(game);
    }
    low_word_before(game, object->f0);
    const Ptr<Object_08A873C0_answer> answer = object->f0;
    low_word_before(game, answer);
    return call_address(game, answer->slot_function, {object, a, b, c}).v0;
}

GT_FUNCTION(0x08A874A0u, hFunctionObject_destroy_2, Word, (Game &game, Ptr<hFunctionObject> self)) {
    self->method_table = methods_of_hFunctionObject;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->target));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A874D8u, hFunctionObject_destroy, Word, (Game &game, Ptr<hFunctionObject> self)) {
    self->method_table = methods_of_hFunctionObject;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->target));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Deleting destructors that release the member at +0x14 then run a base destructor, freeing 24 bytes
// aligned to 4: hFunctionObject_destroy_and_free (SlotObject_destroy), Class_08CD0618_destroy_and_free (destroy_holder_and_weak_reference), Class_08CD3A58_destroy_and_free
// (func_08A8036C), Class_08CD3AA0_destroy_and_free (func_08A86D24), Class_08CD3A18_destroy_and_free (func_08A72654); and with the member at
// +0xC over destroy_shared_symbol_base_object, freeing 16: Class_08CD2BB0_destroy_and_free, Class_08CD2A20_destroy_and_free.
GT_FUNCTION(0x08A87510u, hFunctionObject_destroy_and_free, Void, (Game &game, Ptr<hFunctionObject> self)) {
    self->method_table = methods_of_hFunctionObject;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, address_of(self->target));
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    if (true) free_memory(game, self);
    else free_memory_2(game, self);
}

GT_FUNCTION(0x08A87684u, hFloat_the_class, Word, (Game &game)) {
    return g_float_class_handle;
}

GT_FUNCTION(0x08A87690u, hFloat_holder_class, Word, (Game &game)) {
    return hFloat_the_class(game);
}

GT_FUNCTION(0x08A87698u, hFloat_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_float_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A876BCu, hFloat_forget_class, Word, (Game &game)) {
    g_float_class_handle = 0u;
    return ((data_h_float_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A87814u, func_08A87814, Void, (Game &game, Ptr<Object_08A87814> self, float value)) {
    self->f14 = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08A8781Cu, hFloat_value, Void, (Game &)) {
}

GT_FUNCTION(0x08A87824u, func_08A87824, Float, (Game &game, Ptr<Object_08A87824> self)) {
    return self->f14;
}

// Whether the float at +0x14 is further than 2^-23 from zero.
GT_FUNCTION(0x08A8782Cu, hFloat_to_bool, Word, (Game &game, Ptr<hFloat> self)) {
    const float value = self->f14;
    return (value <= std::bit_cast<float>(0xB4000000u) || std::bit_cast<float>(0x34000000u) <= value) ? 1u : 0u;
}

// The float at +0x14 truncated to a signed byte.
GT_FUNCTION(0x08A8786Cu, hFloat_to_int8, Word, (Game &game, Ptr<hFloat> self)) {
    const u32 whole = truncated_word(self->f14);
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(whole)));
}

// The float at +0x14 truncated to a signed halfword.
GT_FUNCTION(0x08A87880u, hFloat_to_int16, Word, (Game &game, Ptr<hFloat> self)) {
    const u32 whole = truncated_word(self->f14);
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(whole)));
}

GT_FUNCTION(0x08A878A4u, hFloat_to_int64, Void, (Game &game, Ptr<hFloat> self)) {
    const float held_value = self->f14;
    {
        GT_FRAME(0x10u);
        {
            convert_float_to_int64(game, held_value);
        }
    }
}

GT_FUNCTION(0x08A87968u, hFloat_to_uint64, Void, (Game &game, Ptr<hFloat> self)) {
    const float held_value = self->f14;
    {
        GT_FRAME(0x10u);
        {
            convert_float_to_uint64(game, held_value);
        }
    }
}

GT_FUNCTION(0x08A87984u, hFloat_to_float, Float, (Game &game, Ptr<hFloat> self)) {
    return self->f14;
}

// hFloat_to_double(object = self): float_to_double(f12 = object[0x14]); v0 / f0 are its answers.
GT_FUNCTION(0x08A8798Cu, hFloat_to_double, Word, (Game &game, Ptr<hFloat> self)) {
    return static_cast<u32>(float_to_double(game, self->f14));
}

GT_FUNCTION(0x08A879E8u, hFloat_byte_address, Word, (Game &game, Ptr<hFloat> self, u32 index)) {
    u32 count;
    {
        GT_FRAME(0x10u);
        count = call_pointer(game, self->method_table->fD8, {self, index}).v0;
    }
    const u32 value = index < count ? self + 20u + index : 0u;
    return value;
}

GT_FUNCTION(0x08A87AF4u, hFloat_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_float, text_08CB1964, 0x18u, 0x08A87698u, 0x08A88B74u, 0x08A876BCu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A87BB4u, func_08A87BB4, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A87BBCu, func_08A87BBC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A87BC4u, func_08A87BC4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A87BCCu, func_08A87BCC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A87CD8u, construct_entry_and_assign, Void, (Game &game, Ptr<u32> self, u32 second)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    assign_or_insert_entry(game, self, second);
}

GT_FUNCTION(0x08A87D18u, construct_and_assign_entry_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, kTableArgument);
    }
    return assign_or_insert_entry(game, self, argument_value);
}

GT_FUNCTION(0x08A87D58u, hFloat_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A87D58_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = hFloat_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

// 0x08A87E8C (a0 = self, f12 = float): block = allocate(0x18, 4); 0x08A87708(block, f12); local = block;
// 0x08A76AB4(self, &local). As in 0x0881A708 the delay slot of the constructor's jal captures the allocator's answer in
// s0, so the local is the block, not the constructor's v0 (0x08CBBF20, the new object's vtable: the gate saw that vtable
// at self+0 and a counter bumped inside .rodata).
GT_FUNCTION(0x08A87E8Cu, make_float_value, Word, (Game &game, Ptr<u32> self, float value)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A87708> block = allocate_memory(game, 0x18u, 4u);
    adhoc_construct_float(game, block, value);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

// hFloat_converted(holder *out, _, holder) -> out: out = a float value (adhoc_new_float_object) of what the held object's
// virtual +0x54 returns.
GT_FUNCTION(0x08A87F4Cu, hFloat_converted, Word, (Game &game, Ptr<hFloat> out, u32, Ptr<Object_08A87F4C_2> holder)) {
    const Ptr<Object_08A87F4C_object> object = holder->f0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float value = call_pointer(game, object->method_table->f54, {object}).f0;
    (void)adhoc_new_float_object(game, address_of(local_0), value);
    (void)Holder_copy_3(game, out, &local_0);
    (void)gt_core_holder_destroy(game, &local_0);
    return out;
}

} // namespace gt::game
