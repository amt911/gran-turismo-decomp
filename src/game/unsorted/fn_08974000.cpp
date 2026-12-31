// Functions from 08974000 on, in address order.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFB.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08974124u, func_08974124, Word, (Game &game, Ptr<mWatcher> self)) {
    self->method_table = methods_of_mWatcher;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08974134u, mWatcher_destroy, Word, (Game &game, Ptr<mWatcher> self)) {
    self->method_table = methods_of_mWatcher;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08974144u, mWatcher_destroy_and_free, Void, (Game &game, Ptr<mWatcher> self)) {
    self->method_table = methods_of_mWatcher;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089742A4u, mVectorInterpolator_the_class, Word, (Game &game)) {
    return g_vector_interpolator_class;
}

GT_FUNCTION(0x089742B0u, mVectorInterpolator_holder_class, Word, (Game &game)) {
    return mVectorInterpolator_the_class(game);
}

GT_FUNCTION(0x089742B8u, mVectorInterpolator_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_vector_interpolator_class = result;
    return result;
}

GT_FUNCTION(0x089742DCu, mVectorInterpolator_forget_class, Word, (Game &game)) {
    g_vector_interpolator_class = 0u;
    return ((data_vector_interpolator_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089742E8u, mVectorInterpolator_release_references_and_clear_field, Word, (Game &game, Ptr<mVectorInterpolator> self)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = mActor_release_references(game, pointer_cast<Object_08A105B8>(self));
    }
    self->current_value = 0u;
    return result;
}

// mWidget_call_member with other constants:
GT_FUNCTION(0x08974310u, mVectorInterpolator_call_member, Word, (Game &game, Ptr<mVectorInterpolator> self, Ptr<Object_08974310_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed_value;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08974310_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_08974310_slot> slot = object->f0 + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x0897434Cu, Class_08CCDE00_call_member_pointer, Word, (Game &game, Ptr<Object_0897434C> self, Ptr<Object_0897434C_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed_value;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_0897434C_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_0897434C_slot> slot = object->f0 + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Module start (1, 0xFFFF): registers the class and its methods by name.
GT_FUNCTION(0x08974388u, mVectorInterpolator_enlist_class, Word, (Game &game, u32 initialise, u32 priority)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08BEC904_2, local_0, 0u);
    GT_LOCAL(Object_08BEC904_2, local_8, 8u);
    GT_LOCAL(Object_08BEC8CC_2, local_10, 0x10u);
    GT_LOCAL(Object_08BEC8CC_2, local_18, 0x18u);
    GT_LOCAL(Object_08BEC8CC_2, local_20, 0x20u);
    if (initialise != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    ClassRecord_enlist(game, &g_vector_interpolator_class_record, text_08CA2CAC, 0xB8u, 0x089742B8u, 0x0897596Cu, 0x089742DCu);
    func_0897D534(game, &g_vector_interpolator_registry_entry_2, text_08CA2CAC, 0x089752F4u, 0x089752B0u);
    u32 first = method_08C8BD44[0u];
    u32 second = g_08C8BD48;
    local_20.f0 = first;
    local_20.f4 = second;
    initialize_vector_interpolator_node(game, &g_vector_interpolator_node_3, text_08CA2CC0, &local_20);
    first = method_08C8BD3C[0u];
    second = g_08C8BD40;
    local_18.f0 = first;
    local_18.f4 = second;
    initialize_vector_interpolator_node(game, &g_vector_interpolator_node_2, text_08CA2CCC, &local_18);
    first = method_08C8BD34[0u];
    second = g_08C8BD38;
    local_10.f0 = first;
    local_10.f4 = second;
    initialize_vector_interpolator_node(game, &g_vector_interpolator_node_1, text_08CA2CD8, &local_10);
    func_0897D534(game, &g_vector_interpolator_registry_entry_1, text_08CA2CE0, 0x08975250u, 0x0897520Cu);
    first = method_08C8BD2C[0u];
    second = g_08C8BD30;
    local_8.f0 = first;
    local_8.f4 = second;
    initialize_global_node(game, &g_vector_interpolator_global_node_2, text_08CA2CC0, &local_8);
    first = method_08C8BD24[0u];
    second = g_08C8BD28;
    local_0.f0 = first;
    local_0.f4 = second;
    return initialize_global_node(game, &g_vector_interpolator_global_node_1, text_08CA2CCC, &local_0);
}

// Builds a temporary resource from the object at +0x78, and stores one of its values at +0xB4.
GT_FUNCTION(0x08974558u, mVectorInterpolator_set_style_and_load_value, Void, (Game &game, Ptr<mVectorInterpolator> self, u32 style)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_089E8408_current, local_8, 8u);
    mActor_set_style(game, pointer_cast<Object_08A0FEC8>(self), style);
    func_08A5D438(game, &local_4);
    const Ptr<Object_08974558_object> object = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
    const Ptr<Object_08974558_table> table = object->table;
    const Ptr<Object_08808D54> made = call_pointer(game, table->make_method, {object}).v0;
    func_08A76724(game, &local_8, self + 0x78u);
    evaluate_path_in_scope_chain(game, &local_0, made, &local_4, address_of(local_8));
    gt_core_holder_destroy(game, &local_0);
    destroy_symbol_vector(game, &local_8.f0[0]);
    const Ptr<Object_08974558_result> result = local_4;
    if (result != 0u) {
        const Ptr<Object_08974558_resultTable> resultTable = result->f0;
        self->current_value = call_pointer(game, resultTable->value_method, {result}).v0;
    }
    gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x08974788u, mVectorInterpolator_getStartValue, Word, (Game &game, Ptr<Object_08974788> self, u32 index)) {
    return self->fA8 + index * 48u + 0x20u;
}

GT_FUNCTION(0x089747A4u, mVectorInterpolator_getEndValue, Word, (Game &game, Ptr<Object_089747A4> self, u32 index)) {
    return self->rows + index * 48u + 0x28u;
}

GT_FUNCTION(0x089747C0u, mVectorInterpolator_take_if_class, Word, (Game &game, u32 self, Ptr<Object_089747C0_1> slot)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const u32 obj = slot->f0;
    if (obj != 0u) {
        const u32 r = mVectorInterpolator_holder_class(game);
        if ((result = gt_game_isInstanceOf(game, obj, r)) != 0u) {
            gt_core_holder_reset(game, self, slot->f0);
            return 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x0897482Cu, mVectorInterpolator_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_0897482C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mVectorInterpolator_holder_class(game);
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

GT_FUNCTION(0x089748D8u, mVectorInterpolator_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089D8A60(game, out, &g_empty_holder);  // a holder that holds nothing
    mVectorInterpolator_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08974918u, mVectorInterpolator_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_089D8A60(game, self, &g_empty_holder);
    }
    return mVectorInterpolator_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08974958u, func_08974958, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A70(game, target, source);
}

GT_FUNCTION(0x08974960u, func_08974960, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A70(game, target, source);
}

GT_FUNCTION(0x08974968u, func_08974968, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A60(game, target, source);
}

GT_FUNCTION(0x08974970u, func_08974970, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A60(game, target, source);
}

// Passes element a1 (48 bytes) of the array at +0xA8 to 08BECA44; nothing for a negative index.
GT_FUNCTION(0x08974978u, mVectorInterpolator_erase_element_at_index, Word, (Game &game, Ptr<mVectorInterpolator> self, u32 index)) {
    const u32 offset = index * 48u;
    if (static_cast<s32>(index) < 0) return self;
    return erase_vector_record(game, address_of(self->elements), self->elements.begin + offset);
}

// mVectorInterpolator_apply_interpolated_value(self): nothing (v0 = 0) when the object o = self[0xB4] is null or get_eased_part_fraction(self, sp) answers 0. Otherwise the pair a = *get_current_start_value(self) (two floats) scaled by 1.0f - sp[0] (scale_vector2(sp + 0x2C; f12) on sp[0x2C] / sp[0x30]) and b = *get_interpolator_end_value_address(self) scaled by sp[0] (scale_vector2(sp + 0x24; f12)) are added into sp[0x34] / sp[0x38] with add_vector2(sp + 0x34, sp + 0x34, sp + 0x24). By self[0x7C] (v0 = 2 when it is none of 0, 1, 2): 0 calls the virtual slot 0x3C of o's table as slot(o, query_first_unflagged_object(self), sp + 0x34); 1 gets the pair p = slot 0x38(sp + 0x14, o, query_first_unflagged_object(self)), adds the sum with add_vector2(sp + 0x1C, sp + 0x1C, sp + 0x34) (p copied to sp[0x1C] / sp[0x20] first) and calls slot 0x3C(o, query_first_unflagged_object(self), sp + 0x1C); 2 does the same with the buffers sp + 4 / sp + 0xC and multiply_vector2_componentwise (a difference) instead of add_vector2.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (object == 0u) return;`; `if (call_set(rt, ctx, 0x089DA5C0u, {self, frame.at(0u)}) == 0u) return;`; `if (kind == 1u || kind == 2u) {`; `const u32 buffer = frame.at(plus ? 0x1Cu : 0xCu);`; `const u32 scratch = frame.at(plus ? 0x14u : 4u);`; `(void)call_set(rt, ctx, plus ? 0x08B4AC0Cu : 0x08B4AC54u, {buffer, buffer, sum});`; `if (kind != 0u) return;`.
GT_FUNCTION(0x08974A14u, mVectorInterpolator_apply_interpolated_value, Word, (Game &game, Ptr<mVectorInterpolator> self)) {
    u32 result = 0u;
    GT_FRAME(0x60u);
    const Ptr<Object_08974A14_current> object = self->current_value;
    if (object == 0u) return object;
    if ((result = get_eased_part_fraction(game, pointer_cast<Object_089D83F4>(self), frame.at(0u))) == 0u) return result;
    const u32 sum = frame.at(0x34u);
    const Ptr<Object_089749A4_result> first = get_current_start_value(game, self);
    put(game, frame.at(0x2Cu), bits(first->f0));
    const float rest = 1.0f - float_at(game, frame.at(0u));
    put(game, frame.at(0x30u), bits(first->f4));
    scale_vector2(game, frame.at(0x2Cu), rest);
    const Ptr<Object_08974718_result> second = get_interpolator_end_value_address(game, self);
    put(game, frame.at(0x24u), bits(second->f0));
    const float share = float_at(game, frame.at(0u));
    put(game, frame.at(0x28u), bits(second->f4));
    scale_vector2(game, frame.at(0x24u), share);
    put(game, frame.at(0x34u), word(game, frame.at(0x2Cu)));
    put(game, frame.at(0x38u), word(game, frame.at(0x30u)));
    add_vector2(game, sum, sum, frame.at(0x24u));
    const u32 kind = self->kind;
    if (kind == 1u || kind == 2u) {
        const bool plus = kind == 1u;
        const u32 buffer = frame.at(plus ? 0x1Cu : 0xCu);
        const u32 scratch = frame.at(plus ? 0x14u : 4u);
        const Ptr<Object_08974A14_current> current = self->current_value;
        const u32 setter = current->method_table->f3C;
        const u32 slot = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
        const Ptr<Object_08974A14_current> o = self->current_value;
        const u32 getter = o->method_table->f38;
        const u32 id = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
        call_address(game, getter, {scratch, o, id});
        put(game, buffer, word(game, scratch));
        put(game, buffer + 4u, word(game, scratch + 4u));
        call_address(game, plus ? 0x08B4AC0Cu : 0x08B4AC54u, {buffer, buffer, sum});
        return call_address(game, setter, {o, slot, buffer}).v0;
    }
    if (kind != 0u) return 2u;
    const Ptr<Object_08974A14_current> o = self->current_value;
    const u32 setter = o->method_table->f3C;
    const u32 slot = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
    return call_address(game, setter, {o, slot, sum}).v0;
}

// mVectorInterpolator_end_value(out, a, mode, value): the pair of the object mVectorInterpolator_holder_from gives for a (mVectorInterpolator_getEndValue(object,
// 0)) — read into out as a make_float_pair_object value (mode 0) or set from value (read_float_pair, set_all_end_values;
// mode 1).
GT_FUNCTION(0x08974D24u, mVectorInterpolator_end_value, Void, (Game &game, u32 out, u32 a, u32 mode, Ptr<Object_08974C20_3> value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_08BE90D8_1, local_C, 0xCu);
    GT_LOCAL(Object_08974698_1, local_14, 0x14u);
    if (mode == 0u) {
        (void)mVectorInterpolator_holder_from(game, address_of(local_4), a);
        const Ptr<Object_089747A4> object = local_4;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_089747A4_result> pair = mVectorInterpolator_getEndValue(game, object, 0u);
        local_C.x = pair->x;
        local_C.y = pair->y;
        (void)make_float_pair_object(game, address_of(local_8), &local_C);
        if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
        (void)gt_core_holder_destroy(game, &local_8);
        gt_core_holder_destroy(game, &local_4);
    } else if (mode == 1u) {
        (void)read_float_pair(game, pointer_cast<Object_089761DC>(&local_14), value);
        (void)mVectorInterpolator_holder_from(game, address_of(local_0), a);
        const Ptr<Object_08974698> object = local_0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)set_all_end_values(game, object, &local_14);
        gt_core_holder_destroy(game, &local_0);
    }
}

// Vtable store, a second vtable store at +0x38, a call with the two members at +0xA8/+0xAC and the frame,
// a call with the member at +0xA8 if it is not null, then a call with this.
GT_FUNCTION(0x08974F00u, mVectorInterpolator_destroy_2, Word, (Game &game, Ptr<mVectorInterpolator> self)) {
    GT_FRAME(0x20u);
    const u32 frame_base = frame.at(0u);
    const Ptr<Object_08BE5A78_1> buffer = pointer_cast<Object_08BE5A78_1>(self->elements.begin);
    const u32 a1 = self->elements.end;
    self->method_table = methods_of_mVectorInterpolator;
    self->second_method_table = methods_08CCD174;
    destroy_vector_interpolator_elements(game, pointer_cast<Object_08BE5BC0>(buffer), a1, frame_base);
    const Ptr<Object_08BE5A78_1> member = pointer_cast<Object_08BE5A78_1>(self->elements.begin);
    if (member != 0u) gt_libc_free(game, member);
    return mInterpolator_destroy_2(game, pointer_cast<mInterpolator>(self));
}

// func_0896BA28 with other constants:
GT_FUNCTION(0x089751ACu, func_089751AC, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76A70;
    StringTree_erase_subtree(game, &g_listed_names_tree, argument_value);
}

GT_FUNCTION(0x089751BCu, func_089751BC, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76A88;
    StringTree_erase_subtree(game, &g_mvectorinterpolator_property_map, argument_value);
}

GT_FUNCTION(0x0897520Cu, func_0897520C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_listed_names_tree(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x08975250u, insert_names_into_container, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_listed_names_tree(game);
    }
    insert_listed_names_into_tree(game, object);
}

GT_FUNCTION(0x08975270u, mVectorInterpolator_property_map, Word, (Game &game, Ptr<mVectorInterpolator> self)) {
    u32 record;
    {
        GT_FRAME(0x10u);
        record = get_mvectorinterpolator_property_map(game);
    }
    const Ptr<Object_08975270_record> result = record;
    if (Ptr<Object_08975270_record>(record)->f14 == 0u) return mInterpolator_property_map(game, pointer_cast<mInterpolator>(self));
    return result;
}

GT_FUNCTION(0x089752B0u, func_089752B0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_mvectorinterpolator_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089752F4u, func_089752F4, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_mvectorinterpolator_property_map(game);
    }
    func_08974F64(game, object);
}

// Members assigned from another object's (+0xA8): mVectorInterpolator_copy_from (assign_30byte_vector_from_other), mScalarInterpolator_copy_from
// (assign_scalar_interpolator_records), mFaceColorInterpolator_copy_from (assign_face_color_interpolator_vector).
GT_FUNCTION(0x0897557Cu, mVectorInterpolator_copy_from, Word, (Game &game, Ptr<mVectorInterpolator> self, Ptr<Object_08835168_1> other)) {
    {
        GT_FRAME(0x10u);
        (void)mInterpolator_copy_from(game, pointer_cast<mInterpolator>(self), other);
    }
    if (other == 0u || self + 0xA8u == other + 0xA8u) return other + 0xA8u;
    return assign_30byte_vector_from_other(game, address_of(self->elements), address_of(other->fA8));
}

// Like mVectorInterpolator_setEndValue for the pair at +0x20, with the neighbour types swapped.
GT_FUNCTION(0x089755D8u, mVectorInterpolator_setStartValue, Word, (Game &game, Ptr<Object_089755D8> self, s32 index, Ptr<Object_089755D8_2> source)) {
    const u32 offset = static_cast<u32>(index) * 0x30u;
    const Ptr<Object_089755D8_entry> entry = self->entries + offset;
    entry->f20 = source->start_x;
    entry->f24 = source->start_y;
    const s32 following = static_cast<s32>(static_cast<u32>(index) + 1u);
    Ptr<Object_089755D8_base> base = self->entries;
    const u32 type = word(game, offset + base + 8u);
    --index;
    if (type == 0u && index >= 0) {
        const Ptr<Object_089755D8_base> previous = base + static_cast<u32>(index) * 0x30u;
        if (previous->f8 == 1u) {
            previous->f20 = source->start_x;
            previous->f24 = source->start_y;
        }
    }
    base = self->entries;
    u32 result = offset + base;
    if (word(game, offset + base + 8u) != 1u) return result;
    const u32 end = self->end_index;
    const Ptr<Object_089755D8_base> next = base + static_cast<u32>(following) * 0x30u;
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(end - base) >> 4) * 0xAAAAAAABu);
    result = 0xAAAAAAABu;
    if (following < count) {
        const u32 next_type = next->f8;
        result = next_type;
        if (next_type == 0u) {
            next->f20 = source->start_x;
            next->f24 = source->start_y;
        }
    }
    return result;
}

// Stores a pair in entry `index` (0x30 bytes) and mirrors it to linked neighbours of another type.
GT_FUNCTION(0x089756C0u, mVectorInterpolator_setEndValue, Word, (Game &game, Ptr<Object_089756C0> self, s32 index, Ptr<Object_089756C0_2> source)) {
    const u32 offset = static_cast<u32>(index) * 0x30u;
    const Ptr<Object_089756C0_entry> entry = self->fA8 + offset;
    entry->f28 = source->end_x;
    entry->f2C = source->end_y;
    const s32 following = static_cast<s32>(static_cast<u32>(index) + 1u);
    Ptr<Object_089756C0_base> base = self->fA8;
    const u32 type = word(game, offset + base + 8u);
    --index;
    if (type == 1u && index >= 0) {
        const Ptr<Object_089756C0_base> previous = base + static_cast<u32>(index) * 0x30u;
        if (previous->f8 == 0u) {
            previous->f28 = source->end_x;
            previous->f2C = source->end_y;
        }
    }
    base = self->fA8;
    if (word(game, offset + base + 8u) != 0u) {
        return offset + base;
    }
    const u32 end = self->fAC;
    const Ptr<Object_089756C0_base> next = base + static_cast<u32>(following) * 0x30u;
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(end - base) >> 4) * 0xAAAAAAABu);
    if (following < count && next->f8 == 1u) {
        next->f28 = source->end_x;
        next->f2C = source->end_y;
    }
    return 1u;
}

// mVectorInterpolator_construct with other constants:
GT_FUNCTION(0x08975978u, mVectorInterpolator_construct_2, Word, (Game &game, Ptr<mVectorInterpolator> owner)) {
    GT_FRAME(0x60u);
    const u32 scratch = frame.at(0x4u);
    const Ptr<Object_08BE5A78> sub = address_of(owner->elements);
    mInterpolator_construct_2(game, pointer_cast<mInterpolator>(owner));
    owner->method_table = methods_of_mVectorInterpolator;
    owner->second_method_table = methods_08CCD174;
    sub->begin = 0u;
    sub->end = 0u;
    sub->capacity = 0u;
    const Ptr<Object_0897434C> block = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0u));
    sub->begin = pointer_cast<Object_089A0774>(block);
    sub->end = pointer_cast<Object_08BECEAC_2>(block);
    sub->capacity = block;
    Class_08CCF440_construct_2(game, scratch);
    put(game, frame.at(0x4u), methods_08CCDE00);
    put(game, frame.at(0x24u), 0u);
    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(0x30u), 0u);
    construct_copies_n_2(game, block, 0u, scratch);
    put(game, frame.at(0x4u), methods_08CCDE00);
    func_089D6684(game, scratch);
    const Ptr<Object_0897434C> value = pointer_cast<Object_0897434C>(sub->begin);
    sub->end = pointer_cast<Object_08BECEAC_2>(value);
    owner->current_value = 0u;
    return value;
}

// Sets up the object at a0 (vtables 0x08CCCF88 and 0x08CCD174, a 0x10-byte block from 0x08B35840 linked at +0xA8),
// calls 0x089D76A8 and 0x08BE6674 on it, then 0x089D6684 on the frame's cell; returns the +0xA8 value.
GT_FUNCTION(0x08975A54u, mVectorInterpolator_construct, Void, (Game &game, Ptr<mVectorInterpolator> owner)) {
    GT_FRAME(0x60u);
    const u32 scratch = frame.at(0x4u);
    const Ptr<Object_08BE5A78> sub = address_of(owner->elements);
    mInterpolator_construct_2(game, pointer_cast<mInterpolator>(owner));
    owner->method_table = methods_of_mVectorInterpolator;
    owner->second_method_table = methods_08CCD174;
    sub->begin = 0u;
    sub->end = 0u;
    sub->capacity = 0u;
    const Ptr<Object_0897434C> block = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0u));
    sub->begin = pointer_cast<Object_089A0774>(block);
    sub->end = pointer_cast<Object_08BECEAC_2>(block);
    sub->capacity = block;
    Class_08CCF440_construct_2(game, scratch);
    put(game, frame.at(0x4u), methods_08CCDE00);
    put(game, frame.at(0x24u), 0u);
    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(0x30u), 0u);
    construct_copies_n_2(game, block, 0u, scratch);
    put(game, frame.at(0x4u), methods_08CCDE00);
    func_089D6684(game, scratch);
    const Ptr<Object_0897434C> value = pointer_cast<Object_0897434C>(sub->begin);
    sub->end = pointer_cast<Object_08BECEAC_2>(value);
    owner->current_value = 0u;
}

GT_FUNCTION(0x08975B30u, mVectorInterpolator_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mVectorInterpolator> object = allocate_memory(game, 0xB8u, 0x4u);
    mVectorInterpolator_construct(game, object);
    put(game, frame.at(0u), object);
    func_089D8A60(game, out, frame.at(0u));
}

GT_FUNCTION(0x08975B80u, mVectorInterpolator_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mVectorInterpolator_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08975BC0u, mVectorInterpolator_new_object_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mVectorInterpolator> object = allocate_memory(game, 0xB8u, 4u);
    mVectorInterpolator_construct(game, object);
    put(game, block, object);
    return func_089D8A60(game, out, block);
}

// 0x08975F1C (a0 = self, a1 = an object): fill a temporary request at +0xC..+0x18 (0x08D74FD0+0xC, -1, 0x08CCDA08, and an
// output slot) and hand it to the object's virtual at +8; then release the first temporary and 0x08974698(self, &output).
GT_FUNCTION(0x08975F1Cu, read_and_set_end_values, Word, (Game &game, Ptr<Object_08974698> self, u32 object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08974698_1, out, 4u);
    put(game, frame.at(0x10u), &g_empty_string_table);
    put(game, frame.at(0x14u), 0xFFFFFFFFu);
    put(game, frame.at(0xCu), methods_08CCDA08);
    put(game, frame.at(0x18u), address_of(out));
    call_virtual(game, object, 8u, {object, frame.at(0xCu)});
    const u32 link = word(game, frame.at(0x10u));
    const u32 block = link - 0xCu;
    put(game, frame.at(0xCu), methods_08CCD990);
    if (block != &g_empty_string_sentinel) {
        // The asm's delay slot passes v1 - 4 (the link word minus 4), not the block address.
        const u32 status = exchange_and_add(game, link - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(status) <= 0) String_free_block(game, block);
    }
    return set_all_end_values(game, self, &out);
}

// get_float_pair(float out[2], holder) -> out: the held object's two components (its virtual +0x84(i), each
// read with the virtual +0x54).
GT_FUNCTION(0x089761DCu, get_float_pair, Void, (Game &game, Ptr<Object_089761DC> out, Ptr<Object_08974C20_3> holder)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    float parts[2];
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 slot = frame.at(4u - i * 4u);
        const Ptr<Object_089761DC_object> object = holder->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)call_address(game, object->method_table->f84, {slot, object, i});
        const Ptr<Object_089761DC_part> part = word(game, slot);
        if (part == 0u) (void)gt_core_null_object_check(game);
        parts[i] = call_address(game, part->method_table->f54, {part}).f0;
    }
    out->f4 = parts[1];
    out->f0 = parts[0];
    (void)gt_core_holder_destroy(game, frame.at(0u));
    (void)gt_core_holder_destroy(game, &local_4);
}

// parse_float_triple_if_named(self = a0, stream = a1): compares the string at self + 4 with the literal D_08CA2E30 (both built by
// String_copy / String_from_text, compared by gt_libc_memcmp with the min length; the result falls back to the length
// difference when gt_libc_memcmp answers 0), releases the two temporaries, and unless they differ parses three floats
// with read_and_store_token / func_08B77BF4 / double_to_float, stopping at -1 or code 0x7D, and writes them to the block at
// self + 0xC. Return value left as the original leaves it.
GT_FUNCTION(0x089763C0u, parse_float_triple_if_named, Void, (Game &game, Ptr<Object_089763C0> self, Ptr<Object_08970758_1> stream)) {
    GT_FRAME(0x60u);
    const u32 sp = frame.at(0u);
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;

    String_copy(game, sp + 0x08u, address_of(self->f4));
    String_from_text(game, sp + 0x04u, text_08CA2E30, sp + 0x03u);
    const Ptr<Object_08838DA8_1> text_a = word(game, sp + 0x08u);
    const Ptr<Object_08838DA8_1> text_b = word(game, sp + 0x04u);
    const u32 length_a = word(game, text_a - 0x0Cu);
    const u32 length_b = word(game, text_b - 0x0Cu);
    put(game, sp + 0x0Cu, length_a);
    put(game, sp + 0x10u, length_b);
    const u32 shorter = (length_b < length_a) ? length_b : length_a;
    const u32 compared = gt_libc_memcmp(game, text_a, text_b, shorter);
    s32 difference = static_cast<s32>(length_a - length_b);
    const u32 rep_b = text_b - 0x0Cu;
    // The comparison decides whenever it is not zero (the `movn` sits in a delay slot), the lengths otherwise.
    if (compared != 0u) difference = static_cast<s32>(compared);
    if (rep_b != kEmptyRep && signed_of(exchange_and_add(game, text_b - 0x04u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, rep_b);
    }
    const u32 rep_a = text_a - 0x0Cu;
    if (rep_a != kEmptyRep) {
        if (signed_of(exchange_and_add(game, text_a - 0x04u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, rep_a);
    }
    if (difference != 0) return;

    put(game, sp + 0x14u, kEmptyRep + 0x0Cu);
    read_and_store_token(game, stream, sp + 0x14u);
    constexpr u32 kDefaultTriple = data_default_triple;
    put(game, sp + 0x18u, word(game, kDefaultTriple + 0x00u));
    put(game, sp + 0x1Cu, word(game, kDefaultTriple + 0x04u));
    put(game, sp + 0x20u, word(game, kDefaultTriple + 0x08u));

    Ptr<float> slot = sp + 0x18u;
    const u32 slots_end = sp + 0x24u;
    for (;;) {
        const u32 code = read_and_store_token(game, stream, sp + 0x14u);
        if (code == 0xFFFFFFFFu) {
            skip_brace_block(game, stream, 1u);
            break;
        }
        if (code == 0x7Du) break;
        const u64 number = func_08B77BF4(game, word(game, sp + 0x14u));
        const float value = double_to_float(game, static_cast<u32>(number), static_cast<u32>(number >> 32));
        *slot = value;
        ++slot;
        if (slot == slots_end) {
            skip_brace_block(game, stream, 1u);
            break;
        }
    }

    put_float(game, self->value_handle, float_at(game, sp + 0x18u));
    put_float(game, self->value_handle + 0x04u, float_at(game, sp + 0x1Cu));
    put_float(game, self->value_handle + 0x08u, float_at(game, sp + 0x20u));

    const u32 parsed = word(game, sp + 0x14u);
    const u32 parsed_rep = parsed - 0x0Cu;
    if (parsed_rep != kEmptyRep) {
        if (signed_of(exchange_and_add(game, parsed - 0x04u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, parsed_rep);
    }
}

GT_FUNCTION(0x089767ACu, mVScrollbar_the_class, Word, (Game &game)) {
    return g_vscrollbar_class;
}

GT_FUNCTION(0x089767B8u, mVScrollbar_holder_class, Word, (Game &game)) {
    return mVScrollbar_the_class(game);
}

GT_FUNCTION(0x089767C0u, mVScrollbar_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_vscrollbar_class = result;
    return result;
}

GT_FUNCTION(0x089767E4u, mVScrollbar_forget_class, Word, (Game &game)) {
    g_vscrollbar_class = 0u;
    return ((data_vscrollbar_class_id) & 0xFFFF0000u);
}

// 0x089767F0 (a0 = object): base constructor with (a0, 1), then +0x38 and +0 get their tables; v0 = the +0x38 one.
GT_FUNCTION(0x089767F0u, mVScrollbar_construct_2, Word, (Game &game, Ptr<mVScrollbar> self)) {
    {
        GT_FRAME(0x10u);
        mScrollbar_construct(game, pointer_cast<mScrollbar>(self), 1u);
        self->second_method_table = methods_08CCCF68;
        self->method_table = methods_of_mVScrollbar;
    }
    return methods_08CCCF68;
}

GT_FUNCTION(0x08976830u, mVScrollbar_construct, Void, (Game &game, Ptr<mVScrollbar> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<mVScrollbar> self = value;
        mScrollbar_construct(game, pointer_cast<mScrollbar>(self), 1u);
        self->second_method_table = methods_08CCCF68;
        self->method_table = methods_of_mVScrollbar;
    }
}

GT_FUNCTION(0x08976870u, mVScrollbar_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_vscrollbar_class_record, text_08CA2E60, 0x150u, 0x089767C0u, 0x08976CC4u, 0x089767E4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089768CCu, mVScrollbar_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089768CC_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mVScrollbar_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089769E4u, func_089769E4, Word, (Game &game, u32 target, u32 source)) {
    return func_08993BF4(game, target, source);
}

GT_FUNCTION(0x089769ECu, func_089769EC, Word, (Game &game, u32 target, u32 source)) {
    return func_08993BF4(game, target, source);
}

GT_FUNCTION(0x089769F4u, func_089769F4, Word, (Game &game, u32 target, u32 source)) {
    return func_08993C04(game, target, source);
}

GT_FUNCTION(0x089769FCu, func_089769FC, Word, (Game &game, u32 target, u32 source)) {
    return func_08993C04(game, target, source);
}

GT_FUNCTION(0x08976A04u, mVScrollbar_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08993BF4(game, out, &g_empty_holder);  // a holder that holds nothing
    mVScrollbar_take_or_empty(game, out, source);
}

// 0x08976A44: the 0x08CF6ED8 selection, then the assign tail.
GT_FUNCTION(0x08976A44u, mVScrollbar_holder_from_2, Word, (Game &game, u32 self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        func_08993BF4(game, self, &g_empty_holder);
    }
    return mVScrollbar_take_or_empty(game, self, handle);
}

GT_FUNCTION(0x08976A84u, mVScrollbar_new_object, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mVScrollbar> object = allocate_memory(game, 0x150u, 4u);
    mVScrollbar_construct(game, object);
    put(game, block, object);
    return func_08993BF4(game, out, block);
}

GT_FUNCTION(0x08976AD4u, mVScrollbar_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mVScrollbar> object = allocate_memory(game, 0x150u, 0x4u);
    mVScrollbar_construct(game, object);
    put(game, frame.at(0u), object);
    func_08993BF4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08976B24u, mVScrollbar_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mVScrollbar_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x08976B64u, mVScrollbar_destroy_2, Word, (Game &game, Ptr<mVScrollbar> self)) {
    self->second_method_table = methods_08CCCF68;
    self->method_table = methods_of_mVScrollbar;
    return mScrollbar_destroy_2(game, pointer_cast<mScrollbar>(self));
}

// mFBox_destroy_2 with other constants:
GT_FUNCTION(0x08976B80u, mVScrollbar_destroy, Word, (Game &game, Ptr<mVScrollbar> self)) {
    self->second_method_table = methods_08CCCF68;
    self->method_table = methods_of_mVScrollbar;
    return mScrollbar_destroy_2(game, pointer_cast<mScrollbar>(self));
}

GT_FUNCTION(0x08976B9Cu, mVScrollbar_destroy_and_free, Void, (Game &game, Ptr<mVScrollbar> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mVScrollbar;
        self->second_method_table = methods_08CCCF68;
        mScrollbar_destroy_2(game, pointer_cast<mScrollbar>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08976CD0u, mVBox_the_class, Word, (Game &game)) {
    return g_vbox_class;
}

GT_FUNCTION(0x08976CDCu, mVBox_holder_class, Word, (Game &game)) {
    return mVBox_the_class(game);
}

GT_FUNCTION(0x08976CE4u, mVBox_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_vbox_class = result;
    return result;
}

GT_FUNCTION(0x08976D08u, mVBox_forget_class, Word, (Game &game)) {
    g_vbox_class = 0u;
    return ((data_vbox_class_id) & 0xFFFF0000u);
}

// 0x08976D14 (a0 = object): the 0x089767F0 shape with its own base and tables.
GT_FUNCTION(0x08976D14u, mVBox_construct_2, Word, (Game &game, Ptr<mVBox> self)) {
    {
        GT_FRAME(0x10u);
        mDBox_construct(game, pointer_cast<mDBox>(self), 1u);
        self->second_method_table = methods_08CCABF0;
        self->method_table = methods_of_mVBox;
    }
    return methods_08CCABF0;
}

GT_FUNCTION(0x08976D54u, mVBox_construct, Void, (Game &game, Ptr<mVBox> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<mVBox> self = value;
        mDBox_construct(game, pointer_cast<mDBox>(self), 1u);
        self->second_method_table = methods_08CCABF0;
        self->method_table = methods_of_mVBox;
    }
}

GT_FUNCTION(0x08976D94u, mVBox_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_vbox_class_record, text_08CA2ED0, 0x140u, 0x08976CE4u, 0x089771E8u, 0x08976D08u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08976DF0u, mVBox_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08976DF0_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mVBox_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08976E5Cu, mVBox_take_or_empty, Void, (Game &game, u32 out, Ptr<Object_08976E5C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = mVBox_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08976F08u, func_08976F08, Word, (Game &game, u32 target, u32 source)) {
    return func_089FE8D8(game, target, source);
}

GT_FUNCTION(0x08976F10u, func_08976F10, Word, (Game &game, u32 target, u32 source)) {
    return func_089FE8D8(game, target, source);
}

GT_FUNCTION(0x08976F18u, func_08976F18, Word, (Game &game, u32 target, u32 source)) {
    return func_089FE8E8(game, target, source);
}

GT_FUNCTION(0x08976F20u, func_08976F20, Word, (Game &game, u32 target, u32 source)) {
    return func_089FE8E8(game, target, source);
}

GT_FUNCTION(0x08976F28u, mVBox_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089FE8D8(game, out, &g_empty_holder);  // a holder that holds nothing
    mVBox_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08976F68u, mVBox_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_089FE8D8(game, out, &g_empty_holder);  // a holder that holds nothing
    mVBox_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08976FA8u, mVBox_new_object, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mVBox> object = allocate_memory(game, 0x140u, 4u);
    mVBox_construct(game, object);
    put(game, block, object);
    return func_089FE8D8(game, out, block);
}

GT_FUNCTION(0x08976FF8u, mVBox_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mVBox> object = allocate_memory(game, 0x140u, 0x4u);
    mVBox_construct(game, object);
    put(game, frame.at(0u), object);
    func_089FE8D8(game, out, frame.at(0u));
}

GT_FUNCTION(0x08977048u, mVBox_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mVBox_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x08977088u, mVBox_destroy_2, Word, (Game &game, Ptr<mVBox> self)) {
    self->second_method_table = methods_08CCABF0;
    self->method_table = methods_of_mVBox;
    return mDBox_destroy_2(game, pointer_cast<mDBox>(self));
}

GT_FUNCTION(0x089770A4u, mVBox_destroy, Word, (Game &game, Ptr<mVBox> self)) {
    self->second_method_table = methods_08CCABF0;
    self->method_table = methods_of_mVBox;
    return mDBox_destroy_2(game, pointer_cast<mDBox>(self));
}

GT_FUNCTION(0x089770C0u, mVBox_destroy_and_free, Void, (Game &game, Ptr<mVBox> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mVBox;
        self->second_method_table = methods_08CCABF0;
        mDBox_destroy_2(game, pointer_cast<mDBox>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x0897721Cu, mUpdateContext_the_class, Word, (Game &game)) {
    return g_update_context_class;
}

GT_FUNCTION(0x08977228u, mUpdateContext_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_update_context_class = result;
    return result;
}

GT_FUNCTION(0x0897724Cu, mUpdateContext_forget_class, Word, (Game &game)) {
    g_update_context_class = 0u;
    return ((data_update_context_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08977258u, mUpdateContext_holder_class, Word, (Game &game)) {
    return mUpdateContext_the_class(game);
}

GT_FUNCTION(0x08977260u, func_08977260, Word, (Game &game, Ptr<Object_08977260> self)) {
    return self->f180;
}

GT_FUNCTION(0x08977268u, func_08977268, Void, (Game &)) {
}

// func_08977270(this, i) -> the word i of the array at +0x8C.
GT_FUNCTION(0x08977270u, func_08977270, Word, (Game &game, Ptr<Object_089771F4> object, u32 index)) {
    return word(game, (index << 2) + object + 0x8Cu);
}

GT_FUNCTION(0x08977280u, func_08977280, Word, (Game &game, Ptr<Object_089771F4> object, u32 index)) {
    return word(game, (index << 2) + object + 0x90u);
}

GT_FUNCTION(0x089772B8u, MUpdateContext_createRenderContext, Void, (Game &)) {
}

GT_FUNCTION(0x089772C0u, func_089772C0, Void, (Game &game, Ptr<Object_089772C0> target, u32 handle, float first_value, float second_value)) {
    target->f1C0 = bits_of(second_value);
    target->handle = handle;
    target->f1BC = bits_of(first_value);
}

GT_FUNCTION(0x089772D0u, MUpdateContext_getPortBlockWindowEvent, Void, (Game &)) {
}

GT_FUNCTION(0x089772D8u, MUpdateContext_setPortBlockWindowEvent, Void, (Game &)) {
}

GT_FUNCTION(0x089772E0u, func_089772E0, Void, (Game &game, Ptr<Object_089772E0> target, float x, float y, float z, float w)) {
    target->w = bits_of(w);
    target->f1C8 = bits_of(x);
    target->y = bits_of(y);
    target->z = bits_of(z);
}

GT_FUNCTION(0x08977318u, func_08977318, Void, (Game &game, Ptr<Object_089771F4> self)) {
    wait_for_signal_locked(game, address_of(self->signal_waiter));
}

// Keeps the current values as previous ones, then vtable slot 0x10C.
GT_FUNCTION(0x08977320u, save_previous_values, Word, (Game &game, Ptr<Object_089771F4> self)) {
    put(game, self + 0x90u, word(game, self + 0x8Cu));
    for (u32 i = 0u; i < 22u; ++i) put(game, self + 0xECu + i * 4u, word(game, self + 0x94u + i * 4u));
    const Ptr<Object_08977320_table> table = self->method_table;
    low_word_before(game, table);
    return call_address(game, table->f10C, {self, 22u}).v0;
}

// func_08977358(this, i, value): the word i of the array at +0x8C = value.
GT_FUNCTION(0x08977358u, func_08977358, Void, (Game &game, Ptr<Object_089771F4> self, u32 index, u32 value)) {
    put(game, (index << 2) + self + 0x8Cu, value);
}

// set_current_value(table, row, column, value): table->cells[row][column] = value
// (rows of 22 floats from +0x94).
GT_FUNCTION(0x08977368u, set_current_value, Word, (Game &game, Ptr<Object_089771F4> table, u32 row, u32 column, float value)) {
    const u32 cell = ((row * 22u + column) << 2) + table;
    put(game, cell + 0x94u, std::bit_cast<u32>(value));
    return cell;
}

// func_08977390(this, i): clears entry i's bytes at +0x14A and +0x14B and its halfword at +0x156
// (entries of 2 bytes).
GT_FUNCTION(0x08977390u, func_08977390, Void, (Game &game, Ptr<Object_089771F4> self, u32 index)) {
    self->f14A[index].f1 = 0u;
    self->repeat_counters[index] = 0u;
    self->f14A[index].f0 = 0u;
}

// func_089773A8(this, row, column) -> the signed byte grid[row][column] (rows of 2 at +0x154);
// func_08977280(this, i) -> the word table[i] at +0x90.
GT_FUNCTION(0x089773A8u, func_089773A8, Word, (Game &game, Ptr<Object_089771F4> self, u32 row, u32 column)) {
    const Ptr<s8> cell = (row << 1) + self + column + 0x154u;
    return static_cast<u32>(*cell);
}

// 0x089773D0: bump the four counters selected by the bit mask, decay the others, then hand a direction to 0x089AAA94.
// The v0 left in the register by the decay loop is the answer when the mask is empty (sext8(last byte - 3)).
GT_FUNCTION(0x089773D0u, update_hold_counters_and_move, Word, (Game &game, Ptr<Object_089771F4> self, u32 index, Ptr<Object_089773D0_2> out)) {
    GT_FRAME(0x10u);
    const u32 shifted = index << 2;
    const u32 selected = func_08977270(game, self, index);
    const Ptr<Object_089773D0_base> base = shifted + self;
    Ptr<u8> cursor = address_of(base->hold_counters);
    u32 flags = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        if ((selected & word(game, data_selected_mask_table + 4u * i)) != 0u) {
            flags |= 1u << i;
            const s32 grown = static_cast<s8>(static_cast<u8>(*cursor + 1u));
            *cursor = grown < 0x1F ? static_cast<u32>(grown) : 0x1Eu;
        }
        ++cursor;
    }
    Ptr<u8> at = address_of(base->hold_counters);
    u32 leftover = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        leftover = 0u;
        if (((flags >> i) & 1u) == 0u) {
            const s32 shrunk = static_cast<s8>(static_cast<u8>(*at - 3u));
            leftover = static_cast<u32>(shrunk);
            *at = shrunk >= 0 ? static_cast<u32>(shrunk) : 0u;
        }
        ++at;
    }
    if (flags == 0u) {
        return leftover;
    }
    const float second_x = static_cast<float>(base->second_x);
    const float second_y = static_cast<float>(base->f159);
    const float first_x = static_cast<float>(s8(base->hold_counters));
    const float first_y = static_cast<float>(base->f15B);
    float dx = (second_y - first_x) / 30.0f;
    float dy = (first_y - second_x) / 30.0f;
    const float length = std::sqrt(dx * dx + dy * dy);
    if (1.0f < length) {
        dy = dy / length;
        dx = dx / length;
    }
    const float scaled_x = dx * 10.0f;
    const float scaled_y = dy * 10.0f;
    frame.close();
    return move_position(game, out, scaled_x, scaled_y);
}

// func_08977558(this, i): the halfword +0x156 + 2 * i = 1.
GT_FUNCTION(0x08977558u, func_08977558, Void, (Game &game, Ptr<Object_089771F4> self, u32 index)) {
    self->repeat_counters[index] = 1u;
}

GT_FUNCTION(0x089775B8u, func_089775B8, Word, (Game &game, Ptr<Object_089771F4> self, u32 index)) {
    return self->f15C[index];
}

GT_FUNCTION(0x089775C8u, func_089775C8, Void, (Game &game, Ptr<Object_089771F4> self, u32 index, u32 value)) {
    self->f15C[index] = value;
}

GT_FUNCTION(0x08977650u, func_08977650, Word, (Game &game, Ptr<Object_08977650> self)) {
    return self->f180;
}

GT_FUNCTION(0x08977674u, func_08977674, Void, (Game &)) {
}

// push_event(this, holder): unless this is closed (+0x1B4) or busy (+0x88), a held object whose virtual
// +0x10C allows gets the next id (counter at 0x08CF4070, into its +0x14) and is queued on +0x18
// (insert_by_descending_rank) under the lock at +0x20.
GT_FUNCTION(0x0897783Cu, push_event, Void, (Game &game, Ptr<Object_089771F4> self, Ptr<u32> holder)) {
    if (self->f1B4 != 0u || u8_at(game, self + 0x88u) != 0u) return;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_0897783C_object> object = *holder;
        if (object == 0u) (void)gt_core_null_object_check(game);
        if (call_pointer(game, object->method_table->f10C, {object}).v0 == 0u) return;
        const Ptr<u8> id = g_next_event_id;
        g_next_event_id = id + 1u;
        put(game, *holder + 0x14u, id);
        (void)gt_libc_page_heap_heap_lock(game, self + 0x20u);
        insert_by_descending_rank(game, address_of(self->event_list), holder);
    }
    gt_libc_page_heap_heap_unlock(game, self + 0x20u);
}

// Takes the vector (x, y) of one side of a pair from get_current_value (values 0 and 1, or 2 and 3 when `side` is 0) and replaces the float kept for that side
// with its length. The answer is the direction of the vector as one of the positions of a circle cut in `steps`, or 0 when the angle divides to `steps` itself.
// When the length is above 0.5: if the old one was below 0.5, func_08977390 runs and the side's byte becomes 1; otherwise a non-zero byte goes on by one,
// wrapping to the halfword self[0x174] when it reaches self[0x174] + self[0x176], and the answer is -1 when the byte differed from self[0x174].
// A length of 0.5 or less clears the byte and the answer is -1.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08977904u, get_stick_direction_with_repeat, Word, (Game &game, Ptr<Object_089771F4> self, u32 pair, u32 side, u32 steps)) {
    GT_FRAME(0x30u);
    float x = get_current_value(game, self, pair, side != 0u ? 0u : 2u);
    float y = get_current_value(game, self, pair, side != 0u ? 1u : 3u);
    const float length = std::sqrt(hot::psp_mul(x, x) + hot::psp_mul(y, y));
    if (0.0f < length) {
        x = x / length;
        y = y / length;
    }
    const u32 step_unit = steps == 0u ? 0xFFFFFFFFu : static_cast<u32>(8 / signed_of(steps));
    u32 result = 0u;
    const float radians = compute_arctangent2_checked(game, y, x);
    const float degrees = hot::psp_mul(radians, std::bit_cast<float>(0x43340000u)) / std::bit_cast<float>(0x40490FDBu);
    const float unit = static_cast<float>(signed_of(step_unit));
    const float half_step = hot::psp_mul(unit, std::bit_cast<float>(0x41B40000u));  // 22.5 degrees each
    const float step_angle = hot::psp_mul(unit, std::bit_cast<float>(0x42340000u));  // 45 degrees each
    const u32 step_index = truncated_word((degrees + std::bit_cast<float>(0x43340000u) + half_step) / step_angle);
    if (steps != step_index) result = step_unit * step_index;
    const u32 pair_start = pair << 1u;
    const float old_length = self->stick_lengths[pair_start + side];
    self->stick_lengths[pair_start + side] = length;
    const Ptr<Object_08977904_flag> flag = self + pair_start + side;
    if (std::bit_cast<float>(0x3F000000u) < length) {
        if (old_length < std::bit_cast<float>(0x3F000000u)) {
            func_08977390(game, self, pair);
            flag->f14A = 1u;
        } else {
            const u32 current = flag->f14A;
            if (current != 0u) {
                const u32 first = static_cast<u32>(static_cast<s32>(static_cast<s16>(self->repeat_start)));
                const u32 count = static_cast<u32>(static_cast<s32>(static_cast<s16>(self->repeat_span)));
                const u32 next = (current + 1u) & 0xFFu;
                if (current != first) result = 0xFFFFFFFFu;
                if (signed_of(next) < signed_of(first + count)) {
                    flag->f14A = next;
                } else {
                    flag->f14A = first;
                }
            }
        }
    } else {
        flag->f14A = 0u;
        result = 0xFFFFFFFFu;
    }
    return result;
}

GT_FUNCTION(0x08977ADCu, func_08977ADC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08977AE4u, func_08977AE4, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08977AECu, func_08977AEC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08977AF4u, func_08977AF4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08977AFCu, func_08977AFC, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08977B08u, func_08977B08, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

// 0x08977B14 (a0 = an object with its mode at +0x178, a1 = a second object, a2 / a3 = the two float outputs): the steering
// factor: the two axle angles from 0x08977290 / 0x089771F1, the magnitude's cubed falloff against the weight at 0x08CDE764,
// the per-mode adjustment (0: a decay of the value at 0x08CF4078, 1: the maximum at 0x08CF4074 and the flag byte at
// 0x08CDE7B8, 2: dropped when the axes did not move, 3: kept unless bit 0x400), then the clamped, normalised pair.
GT_FUNCTION(0x08977B14u, compute_steering_vector, Void, (Game &game, Ptr<Object_089771F4> self, u32 other, Ptr<float> out_a, Ptr<float> out_b)) {
    GT_FRAME(0x30u);
    const auto measure = [&](u32 target, u32 which) { return call_address(game, target, {self, other, which}).f0; };
    const float previous_a = measure(0x08977290u, 2u);
    const float previous_b = measure(0x08977290u, 3u);
    const float axle_a = measure(0x089771F4u, 2u);
    const float axle_b = measure(0x089771F4u, 3u);
    const u32 flags = func_08977270(game, self, other);
    const float magnitude = std::sqrt(hot::psp_mul(axle_a, axle_a) + hot::psp_mul(axle_b, axle_b));
    const float weight = hot::psp_mul(g_default_width, 5.0f) / 640.0f;
    float factor = hot::psp_mul(hot::psp_mul(magnitude, hot::psp_mul(magnitude, magnitude)), weight - 1.0f) + 1.0f;
    const float low = -0.2890625f;
    if (low < axle_a && axle_a < 0.2890625f && low < axle_b && axle_b < 0.2890625f) {
        const u32 mode = self->f178;
        const float moved_a = std::fabs(axle_a - previous_a);
        const float moved_b = std::fabs(axle_b - previous_b);
        if (mode == 0u) {
            if (0.015625f <= moved_a || 0.015625f <= moved_b) {
                g_08CF4078 = 1.0f;
            } else {
                g_08CF4078 = g_08CF4078 - 0.1f;
            }
            const float decay = g_08CF4078;
            if (decay < 0.0f) {
                g_08CF4078 = 0.0f;
                factor = hot::psp_mul(factor, 0.0f);
            } else {
                factor = hot::psp_mul(factor, decay);
            }
        } else if (mode == 1u) {
            if (0.015625f <= moved_a || 0.015625f <= moved_b) {
                const float top = g_steering_vector_magnitude;
                if (magnitude < top) {
                    g_steering_vector_flag = 1u;
                } else if (top < magnitude) {
                    g_steering_vector_flag = 0u;
                }
                g_steering_vector_magnitude = magnitude;
            }
            if (static_cast<u8>(g_steering_vector_flag) != 0u) factor = 0.0f;
        } else if (mode == 2u) {
            if (moved_a < 0.015625f && moved_b < 0.015625f) factor = 0.0f;
        } else if (mode == 3u) {
            if ((flags & 0x400u) == 0u) factor = 0.0f;
        }
    }
    if (factor < 0.0f) factor = 0.0f;
    if (weight < factor) factor = weight;
    float x = axle_a;
    float y = axle_b;
    if (0.0f < magnitude) {
        y = axle_b / magnitude;
        x = axle_a / magnitude;
    }
    *out_a = hot::psp_mul(x, factor);
    *out_b = hot::psp_mul(y, factor);
}

// update_pending_flag_and_signal(this): +0x1B5 = whether the list at +0x18 is non-empty (under the mutex at +0x20),
// then signal_waiter_locked(this + 0x48).
GT_FUNCTION(0x08977E1Cu, update_pending_flag_and_signal, Word, (Game &game, Ptr<Object_089771F4> self)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0x20u);
        self->pending_flag = self->event_list.head != self + 0x18u ? 1u : 0u;
        gt_libc_page_heap_heap_unlock(game, self + 0x20u);
    }
    return signal_waiter_locked(game, address_of(self->signal_waiter));
}

// func_08B17444 with other constants:
GT_FUNCTION(0x08977E70u, func_08977E70, Word, (Game &game, Ptr<Object_089771F4> self)) {
    put8(game, self + 0x88u, 0x1u);
    return update_pending_flag_and_signal(game, self);
}

// Resets the object's list head after stopping its member, under the lock at +0x20.
GT_FUNCTION(0x08977E7Cu, mUpdateContext_release_handle_and_clear_list, Word, (Game &game, Ptr<mUpdateContext> self)) {
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->mutex);
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089A94B8> member = self->handle;
        const Ptr<Object_08BEDD64> head = address_of(self->list);
        call_pointer(game, member->f0->f190, {member});
        gt_core_object_release(game, pointer_cast<Object_08A5B970>(self->handle));
        gt_libc_page_heap_heap_lock(game, lock);
        clear_release_handle_holder_list(game, head);
        self->list.next = pointer_cast<Object_08BEDD64_next>(head);
        head->f4 = head;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

GT_FUNCTION(0x08977F54u, mUpdateContext_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08977F54_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mUpdateContext_holder_class(game);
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

} // namespace gt::game
