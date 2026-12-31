// Functions from 08A04000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A04204u, mColorObject_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mColorObject> object = allocate_memory(game, 0x40u, 0x4u);
    mColorObject_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

// assign rows
GT_FUNCTION(0x08A04254u, mColorObject_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local, 0u);
    (void)mColorObject_new_object_2(game, &local);
    if (out != address_of(local)) (void)gt_core_holder_reset(game, out, local);
    return gt_core_holder_destroy(game, &local);
}

GT_FUNCTION(0x08A044D4u, create_color_object, Void, (Game &game, u32 self, Ptr<Object_08A03BB8_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mColorObject_new_object_for_2(game, &local_0, source);
    (void)Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A04514u, func_08A04514, Word, (Game &game, Ptr<mColorObject> self)) {
    self->method_table = methods_of_mColorObject;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A04524u, mColorObject_destroy, Word, (Game &game, Ptr<mColorObject> self)) {
    self->method_table = methods_of_mColorObject;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A04534u, mColorObject_destroy_and_free, Void, (Game &game, Ptr<mColorObject> self)) {
    self->method_table = methods_of_mColorObject;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// Registers the script callbacks, tables and text on the object at a0: builds strings, retains/releases weak handles,
// sets up the paired tables and calls the registration helpers.
GT_FUNCTION(0x08A04860u, mColorObject_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x90u);
    GT_LOCAL(Object_08C108DC_2, local_8, 8u);
    GT_LOCAL(u32[2], local_10, 0x10u);
    GT_LOCAL(u32[2], local_18, 0x18u);
    GT_LOCAL(u32[2], local_20, 0x20u);
    GT_LOCAL(u32[2], local_28, 0x28u);
    GT_LOCAL(u32[2], local_30, 0x30u);
    GT_LOCAL(u32[2], local_38, 0x38u);
    GT_LOCAL(u32[2], local_40, 0x40u);
    GT_LOCAL(u32[2], local_48, 0x48u);
    GT_LOCAL(u32[2], local_50, 0x50u);
    GT_LOCAL(u32[2], local_58, 0x58u);
    GT_LOCAL(u32[2], local_60, 0x60u);
    GT_LOCAL(u32[2], local_68, 0x68u);
    GT_LOCAL(u32[2], local_70, 0x70u);
    const Ptr<Object_0880FA20_table> vtable = self->method_table;
    const u32 target = vtable->registration_method;
    String_from_text(game, frame.at(4u), text_08CA8D40, frame.at(1u));
    low_word_before(game, vtable);
    call_address(game, target, {self, frame.at(4u)});
    const u32 data = word(game, frame.at(4u));
    if (data - 0xCu != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, data - 0xCu);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A04254u);
    register_value_member_with_pair(game, self, table_member_registrations, 0x08A03FFCu);
    register_named_method(game, self, text_08CA8DC0, 0x08A04354u);
    put(game, frame.at(0x78u), method_08C8DD10[0u]);
    put(game, frame.at(0x7Cu), g_08C8DD14);
    local_70[0] = method_08C8DD08[0u];
    local_70[1] = g_08C8DD0C;
    register_color_object_bound_member(game, self, data_color_member_78, frame.at(0x78u), address_of(local_70[0]));
    local_68[0] = method_08C8DD00[0u];
    local_68[1] = g_08C8DD04;
    local_60[0] = method_08C8DCF8[0u];
    local_60[1] = g_08C8DCFC;
    register_color_object_bound_member(game, self, data_color_member_68, address_of(local_68[0]), address_of(local_60[0]));
    local_58[0] = method_08C8DCF0[0u];
    local_58[1] = g_08C8DCF4;
    local_50[0] = method_08C8DCE8[0u];
    local_50[1] = g_08C8DCEC;
    register_color_object_bound_member(game, self, data_color_member_58, address_of(local_58[0]), address_of(local_50[0]));
    local_48[0] = method_08C8DCE0[0u];
    local_48[1] = g_08C8DCE4;
    local_40[0] = method_08C8DCD8[0u];
    local_40[1] = g_08C8DCDC;
    register_color_object_bound_member(game, self, data_color_member_48, address_of(local_48[0]), address_of(local_40[0]));
    local_38[0] = method_08C8DCD0[0u];
    local_38[1] = g_08C8DCD4;
    local_30[0] = method_08C8DCC8[0u];
    local_30[1] = g_08C8DCCC;
    register_color_object_bound_member(game, self, data_color_member_38, address_of(local_38[0]), address_of(local_30[0]));
    local_28[0] = method_08C8DCC0[0u];
    local_28[1] = g_08C8DCC4;
    local_20[0] = method_08C8DCB8[0u];
    local_20[1] = g_08C8DCBC;
    register_color_object_bound_member(game, self, data_color_member_28, address_of(local_28[0]), address_of(local_20[0]));
    local_18[0] = method_08C8DCB0[0u];
    local_18[1] = g_08C8DCB4;
    local_10[0] = method_08C8DCA8[0u];
    local_10[1] = g_08C8DCAC;
    register_color_object_bound_member(game, self, data_color_member_18, address_of(local_18[0]), address_of(local_10[0]));
    register_attribute(game, self, text_08CA8DE8, 0x08A04704u, 0x08A04704u);
    register_attribute(game, self, text_08CA8DF4, 0x08A04570u, 0x08A04570u);
    local_8.low = method_08C8DCA0[0u];
    local_8.high = g_08C8DCA4;
    return register_color_object_member_with_pair(game, self, text_08CA8E00, &local_8, 0u);
}

GT_FUNCTION(0x08A04BD0u, mColorInterpolator_the_class, Word, (Game &game)) {
    return g_m_color_interpolator_class;
}

GT_FUNCTION(0x08A04BDCu, mColorInterpolator_holder_class, Word, (Game &game)) {
    return mColorInterpolator_the_class(game);
}

GT_FUNCTION(0x08A04BE4u, mColorInterpolator_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_color_interpolator_class = result;
    return result;
}

GT_FUNCTION(0x08A04C08u, mColorInterpolator_forget_class, Word, (Game &game)) {
    g_m_color_interpolator_class = 0u;
    return ((data_color_interpolator_class_id) & 0xFFFF0000u);
}

// mColorInterpolator_release_references(this) -> mActor_release_references(this), then this->+0xB4 = 0.
GT_FUNCTION(0x08A04C14u, mColorInterpolator_release_references, Word, (Game &game, Ptr<mColorInterpolator> self)) {
    GT_FRAME(0x10u);
    const u32 result = mActor_release_references(game, pointer_cast<Object_08A105B8>(self));
    self->fB4 = 0u;
    return result;
}

GT_FUNCTION(0x08A04C3Cu, mColorInterpolator_call_member, Word, (Game &game, Ptr<mColorInterpolator> self, Ptr<Object_08A04C3C_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08A04C3C_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_08A04C3C_slot> slot = object->method_table + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x08A04C78u, Class_08CCFF88_call_member_pointer, Word, (Game &game, Ptr<Object_089D76A8> self, Ptr<Object_08A04C78_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08A04C78_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_08A04C78_slot> slot = object->method_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x08A04CB4u, mColorInterpolator_enlist_class, Word, (Game &game, u32 initialise, u32 priority)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08C109D0_2, local_0, 0u);
    GT_LOCAL(Object_08C109D0_2, local_8, 8u);
    GT_LOCAL(Object_08C10998_2, local_10, 0x10u);
    GT_LOCAL(Object_08C10998_2, local_18, 0x18u);
    GT_LOCAL(Object_08C10998_2, local_20, 0x20u);
    if (initialise != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    ClassRecord_enlist(game, &g_color_interpolator_class_record, text_08CA8E18, 0xB8u, 0x08A04BE4u, 0x08A0640Cu, 0x08A04C08u);
    func_0897D534(game, &g_08CF5DA4, text_08CA8E18, 0x08A05D1Cu, 0x08A05CD8u);
    u32 first = method_08C8DD44[0u];
    u32 second = g_08C8DD48;
    local_20.f0 = first;
    local_20.f4 = second;
    register_color_interpolator_list_property(game, &g_08CF5E10, text_08CA8E2C, &local_20);
    first = method_08C8DD3C[0u];
    second = g_08C8DD40;
    local_18.f0 = first;
    local_18.f4 = second;
    register_color_interpolator_list_property(game, &g_08CF5E00, text_08CA8E38, &local_18);
    first = method_08C8DD34[0u];
    second = g_08C8DD38;
    local_10.f0 = first;
    local_10.f4 = second;
    register_color_interpolator_list_property(game, &g_08CF5DF0, text_08CA8E44, &local_10);
    func_0897D534(game, &g_08CF5D94, text_08CA8E4C, 0x08A05C78u, 0x08A05C34u);
    first = method_08C8DD2C[0u];
    second = g_08C8DD30;
    local_8.f0 = first;
    local_8.f4 = second;
    register_color_interpolator_second_list_property(game, &g_08CF5DE0, text_08CA8E2C, &local_8);
    first = method_08C8DD24[0u];
    second = g_08C8DD28;
    local_0.f0 = first;
    local_0.f4 = second;
    return register_color_interpolator_second_list_property(game, &g_08CF5DD0, text_08CA8E38, &local_0);
}

GT_FUNCTION(0x08A04E84u, mColorInterpolator_set_style_and_load_value, Void, (Game &game, Ptr<mColorInterpolator> self, u32 style)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_089E8408_current, local_8, 8u);
    mActor_set_style(game, pointer_cast<Object_08A0FEC8>(self), style);
    func_08A5D438(game, &local_4);
    const Ptr<Object_08A04E84_object> object = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
    const Ptr<Object_08A04E84_table> table = object->table;
    const Ptr<Object_08808D54> made = call_pointer(game, table->method, {object}).v0;
    func_08A76724(game, &local_8, self + 0x78u);
    evaluate_path_in_scope_chain(game, &local_0, made, &local_4, address_of(local_8));
    gt_core_holder_destroy(game, &local_0);
    destroy_symbol_vector(game, &local_8.f0[0]);
    const Ptr<Object_08A04E84_result> result = local_4;
    if (result != 0u) {
        const Ptr<Object_08A04E84_resultTable> resultTable = result->f0;
        self->fB4 = call_pointer(game, resultTable->method, {result}).v0;
    }
    gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x08A04FB4u, mColorInterpolator_getStartValue, Word, (Game &game, Ptr<Object_08A04FB4> self, u32 index)) {
    return self->entries + index * 96u + 0x20u;
}

GT_FUNCTION(0x08A04FD0u, mColorInterpolator_getEndValue, Word, (Game &game, Ptr<Object_08A04FD0> self, u32 index)) {
    return self->fA8 + index * 96u + 0x40u;
}

GT_FUNCTION(0x08A04FECu, mColorInterpolator_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A04FEC_1> slot)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const u32 obj = slot->f0;
    if (obj != 0u) {
        const u32 r = mColorInterpolator_holder_class(game);
        if ((result = gt_game_isInstanceOf(game, obj, r)) != 0u) {
            gt_core_holder_reset(game, self, slot->f0);
            return 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A05058u, mColorInterpolator_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08A05058_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mColorInterpolator_holder_class(game);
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

GT_FUNCTION(0x08A05144u, mColorInterpolator_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_089D8A60(game, self, &g_empty_holder);
    }
    return mColorInterpolator_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A05184u, func_08A05184, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A70(game, target, source);
}

GT_FUNCTION(0x08A0518Cu, func_08A0518C, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A70(game, target, source);
}

GT_FUNCTION(0x08A05194u, func_08A05194, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A60(game, target, source);
}

GT_FUNCTION(0x08A0519Cu, func_08A0519C, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A60(game, target, source);
}

// 0x08A05214 (a0 = object): nothing when the +0xB4 member is null. Otherwise 0x089DA5C0(a0, sp) must answer, and the
// 0x08A051A4 and 0x08A04F44 float blocks are blended by the float 0x089DA5C0 left at sp(+0): scaled = (1 - t) * first +
// t * second, stored at sp+0x90..0x9C with -1 at sp+0xA0. The +0x7C mode then picks the path: 0 calls the +0xB4 object's
// vtable slot 0x3C with the 0x08A0F8C8 answer and sp+0x90; 1 and 2 first run two more vtable calls (slot 0x38 into
// sp+0x50 / sp+0x10, slot 0x3C last) with the blended floats added (1) or multiplied (2) into sp+0x70 / sp+0x30 and -1
// after them; any other mode answers 2. v0 is the last call's.
GT_FUNCTION(0x08A05214u, mColorInterpolator_apply_interpolated_color, Word, (Game &game, Ptr<mColorInterpolator> self)) {
    GT_FRAME(0xE0u);
    GT_LOCAL(float, local_0, 0u);
    if (self->fB4 == 0u) {
        return 0u;
    }
    if (get_eased_part_fraction(game, pointer_cast<Object_089D83F4>(self), &local_0) == 0u) {
        return 0u;
    }
    const Ptr<Vector4> first_block = get_current_first_color(game, self);
    const float blend = 1.0f - local_0;
    float alpha = hot::psp_mul(blend, first_block->w);
    float x = hot::psp_mul(blend, first_block->x);
    float y = hot::psp_mul(blend, first_block->y);
    float z = hot::psp_mul(blend, first_block->z);

    const Ptr<Vector4> second_block = get_current_second_color(game, self);
    const float weight = local_0;
    alpha = alpha + hot::psp_mul(weight, second_block->w);
    x = x + hot::psp_mul(weight, second_block->x);
    y = y + hot::psp_mul(weight, second_block->y);
    z = z + hot::psp_mul(weight, second_block->z);

    put_float(game, frame.at(0x90u), x);
    put_float(game, frame.at(0x94u), y);
    put_float(game, frame.at(0x98u), z);
    put_float(game, frame.at(0x9Cu), alpha);
    put(game, frame.at(0xA0u), 0xFFFFFFFFu);

    const u32 mode = self->mode;
    if (mode == 1u) {
        const Ptr<Object_08A05214_object> object = self->fB4;
        const u32 last_target = object->method_table->f3C;
        const u32 first_answer = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
        const Ptr<Object_08A05214_object> second_object = self->fB4;
        const u32 filler_target = second_object->method_table->f38;
        const u32 second_answer = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
        call_address(game, filler_target, {frame.at(0x50u), second_object, second_answer});
        put_float(game, frame.at(0x70u), float_at(game, frame.at(0x50u)) + float_at(game, frame.at(0x90u)));
        put_float(game, frame.at(0x74u), float_at(game, frame.at(0x54u)) + float_at(game, frame.at(0x94u)));
        put_float(game, frame.at(0x78u), float_at(game, frame.at(0x58u)) + float_at(game, frame.at(0x98u)));
        put_float(game, frame.at(0x7Cu), float_at(game, frame.at(0x5Cu)) + float_at(game, frame.at(0x9Cu)));
        put(game, frame.at(0x80u), 0xFFFFFFFFu);
        return call_address(game, last_target, {second_object, first_answer, frame.at(0x70u)}).v0;
    }
    if (mode == 2u) {
        const Ptr<Object_08A05214_object> object = self->fB4;
        const u32 last_target = object->method_table->f3C;
        const u32 first_answer = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
        const Ptr<Object_08A05214_object> second_object = self->fB4;
        const u32 filler_target = second_object->method_table->f38;
        const u32 second_answer = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
        call_address(game, filler_target, {frame.at(0x10u), second_object, second_answer});
        put_float(game, frame.at(0x30u), hot::psp_mul(float_at(game, frame.at(0x10u)), float_at(game, frame.at(0x90u))));
        put_float(game, frame.at(0x34u), hot::psp_mul(float_at(game, frame.at(0x14u)), float_at(game, frame.at(0x94u))));
        put_float(game, frame.at(0x38u), hot::psp_mul(float_at(game, frame.at(0x18u)), float_at(game, frame.at(0x98u))));
        put_float(game, frame.at(0x3Cu), hot::psp_mul(float_at(game, frame.at(0x1Cu)), float_at(game, frame.at(0x9Cu))));
        put(game, frame.at(0x40u), 0xFFFFFFFFu);
        return call_address(game, last_target, {second_object, first_answer, frame.at(0x30u)}).v0;
    }
    if (mode == 0u) {
        const Ptr<Object_08A05214_object> object = self->fB4;
        const u32 target = object->method_table->f3C;
        const u32 answer = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
        return call_address(game, target, {object, answer, frame.at(0x90u)}).v0;
    }
    return 2u;
}

// mColorInterpolator_destroy_and_free(this): vtables 0x08CC7188 / +0x38 0x08CC738C, destroy_color_interpolator_elements(the array +0xA8, its end +0xAC, &local), the array's 32-byte records freed
// (free_memory(array, bytes, 4)) when set, mInterpolator_destroy_2(this), then free_memory(this, 184, 4).
GT_FUNCTION(0x08A057F0u, mColorInterpolator_destroy_and_free, Void, (Game &game, Ptr<mColorInterpolator> self)) {
    self->method_table = pointer_cast<Object_08A04C14_0>(methods_of_mColorInterpolator);
    self->second_method_table = methods_08CC738C;
    GT_FRAME(0x20u);
    (void)destroy_color_interpolator_elements(game, pointer_cast<Object_08BE5C58>(self->elements.begin), self->elements.end, frame.at(0u));
    const Ptr<Object_08BE7730> array = self->elements.begin;
    if (array != 0u) (void)free_memory(game, array);
    (void)mInterpolator_destroy_2(game, pointer_cast<mInterpolator>(self));
    (void)free_memory(game, self);
}

GT_FUNCTION(0x08A05884u, mColorInterpolator_destroy, Word, (Game &game, Ptr<mColorInterpolator> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_08A04C14_0>(methods_of_mColorInterpolator);
    self->second_method_table = methods_08CC738C;
    destroy_color_interpolator_elements(game, pointer_cast<Object_08BE5C58>(self->elements.begin), self->elements.end, frame.at(0));
    const Ptr<Object_08BE7730> begin = self->elements.begin;
    if (begin != 0u) free_memory(game, begin);
    return mInterpolator_destroy_2(game, pointer_cast<mInterpolator>(self));
}

// 0x08A05908 (a0 = the object, a destructor): vtable 0x08CC71A0 at +0 and 0x08CC738C at +0x38; the 0x20-byte-element
// range at +0xA8 (end +0xAC, limit +0xB0) destroyed through destroy_color_interpolator_elements(begin, end, sp) and its storage released by
// free_memory(begin read again, (limit - begin) rounded down to 0x20, 4) when that begin is non-null; mInterpolator_destroy_2(self) ends it.
GT_FUNCTION(0x08A05908u, mColorInterpolator_destroy_2, Word, (Game &game, Ptr<mColorInterpolator> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_08A04C14_0>(methods_of_mColorInterpolator);
    self->second_method_table = methods_08CC738C;
    const Ptr<Object_08BE6244> range = address_of(self->elements);  // s0 in the asm: begin at +0, end at +4, limit at +8
    const Ptr<Object_08C10EE8_2> begin = pointer_cast<Object_08C10EE8_2>(range->begin);
    const Ptr<Object_08C10EE8_2> end = pointer_cast<Object_08C10EE8_2>(range->end);
    destroy_color_interpolator_elements(game, pointer_cast<Object_08BE5C58>(begin), end, frame.at(0u));
    const Ptr<Object_08C10EE8_2> released = pointer_cast<Object_08C10EE8_2>(range->begin);  // read again: the destructors run in between
    if (released != 0u) {
        free_memory(game, released);
    }
    return mInterpolator_destroy_2(game, pointer_cast<mInterpolator>(self));
}

GT_FUNCTION(0x08A05BD4u, func_08A05BD4, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_string_tree_static_root;
    StringTree_erase_subtree(game, &g_string_tree_static_map, argument_value);
}

GT_FUNCTION(0x08A05BE4u, func_08A05BE4, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_mcolor_interpolator_root;
    StringTree_erase_subtree(game, &g_mcolor_interpolator_property_map, argument_value);
}

GT_FUNCTION(0x08A05C34u, func_08A05C34, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_string_tree_static_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x08A05C78u, register_static_map_names_3, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_string_tree_static_map(game);
    }
    func_08A05AB0(game, object);
}

GT_FUNCTION(0x08A05C98u, mColorInterpolator_property_map, Word, (Game &game, Ptr<mColorInterpolator> self)) {
    u32 record;
    {
        GT_FRAME(0x10u);
        record = get_mcolor_interpolator_property_map(game);
    }
    const Ptr<Object_08A05C98_record> result = record;
    if (Ptr<Object_08A05C98_record>(record)->f14 == 0u) return mInterpolator_property_map(game, pointer_cast<mInterpolator>(self));
    return result;
}

GT_FUNCTION(0x08A05CD8u, func_08A05CD8, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_mcolor_interpolator_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x08A05D1Cu, collect_property_map_nodes, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_mcolor_interpolator_property_map(game);
    }
    collect_named_nodes(game, object);
}

// Propagates a source payload into the slot at index (and adjacent slots in its group).
// self is the owning object, index selects the slot, source is the payload to copy.
GT_FUNCTION(0x08A060F4u, mColorInterpolator_setEndValue, Word, (Game &game, Ptr<Object_08A060F4> self, u32 index, Ptr<Object_08A060F4_2> source)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A060F4_table> table = address_of(self->table);
    const u32 stride = index * 0x60u;
    Ptr<Object_08A060F4_base> base = table->base;
    Ptr<Object_08A060F4_payload> payload = base + stride + 0x40u;
    if (source != payload) {
        Vector4_assign(game, payload, source);
        payload->end_value = source->f10;
        base = table->base;
    }
    if (word(game, stride + base + 8u) == 1u) {
        const s32 previous = static_cast<s32>(index - 1u);
        if (previous >= 0) {
            const Ptr<Object_08A060F4_base> element = base + static_cast<u32>(previous) * 0x60u;
            if (element->f8 == 0u) {
                payload = address_of(element->payload);
                if (source != payload) {
                    Vector4_assign(game, payload, source);
                    payload->end_value = source->f10;
                }
            }
        }
    }
    base = table->base;
    if (word(game, stride + base + 8u) != 0u) return 0xAAAA0000u;
    const u32 count = static_cast<u32>(static_cast<s32>(table->end - base) >> 5) * 0xAAAAAAABu;
    const s32 next = static_cast<s32>(index + 1u);
    if (!(next < static_cast<s32>(count))) return 0xAAAAAAABu;
    const Ptr<Object_08A060F4_base> next_element = base + static_cast<u32>(next) * 0x60u;
    if (next_element->f8 != 1u) return 1u;
    payload = address_of(next_element->payload);
    if (source == payload) return 1u;
    const u32 copied = Vector4_assign(game, payload, source);
    payload->end_value = source->f10;
    return copied;
}

// Passes element a1 (96 bytes) of the array at +0xA8 to 08C111CC; nothing for a negative index.
GT_FUNCTION(0x08A06418u, mColorInterpolator_erase_element_at_index, Word, (Game &game, Ptr<mColorInterpolator> self, u32 index)) {
    const u32 offset = index * 96u;
    if (static_cast<s32>(index) < 0) return self;
    return erase_vector_element(game, address_of(self->elements), self->elements.begin + offset);
}

// mColorInterpolator_copy_from(this, const source *other): mInterpolator_copy_from(this, other), then the list +0xA8 copied from the
// other's (assign_element_vector_2).
GT_FUNCTION(0x08A06444u, mColorInterpolator_copy_from, Void, (Game &game, Ptr<mColorInterpolator> self, Ptr<Object_08835168_1> other)) {
    {
        GT_FRAME(0x10u);
        (void)mInterpolator_copy_from(game, pointer_cast<mInterpolator>(self), other);
    }
    if (other == 0u || self + 168u == other + 168u) return;
    assign_element_vector_2(game, address_of(self->elements), address_of(other->fA8));
}

// 0x08A064A0: constructor — a vtable, an 8-byte allocation stored three times, a stack object built by two callees and then
// handed on; v0 ends as the field at +0xA8.
GT_FUNCTION(0x08A064A0u, mColorInterpolator_construct_2, Word, (Game &game, Ptr<mColorInterpolator> self)) {
    GT_FRAME(0x90u);
    GT_LOCAL(Object_089D76A8, temp, 0x10u);
    mInterpolator_construct_2(game, pointer_cast<mInterpolator>(self));
    self->method_table = pointer_cast<Object_08A04C14_0>(methods_of_mColorInterpolator);
    self->second_method_table = methods_08CC738C;
    self->elements.begin = 0u;
    self->elements.end = 0u;
    self->elements.capacity = 0u;
    const Ptr<Object_08BE7730> block = allocate_memory(game, 0u, 4u);
    self->elements.begin = block;
    self->elements.end = pointer_cast<Object_08BE7730_1>(block);
    self->elements.capacity = pointer_cast<Object_08C10EE8_2>(block);
    Class_08CCF440_construct_2(game, &temp);
    temp.element[0].f50 = 0xFFFFFFFFu;
    temp.element[0].f30 = 0xFFFFFFFFu;
    temp.element[0].f40 = 1.0f;
    temp.element[0].f0 = methods_08CCFF88;
    temp.element[0].f2C = 1.0f;
    temp.element[0].f28 = 1.0f;
    temp.element[0].f24 = 1.0f;
    temp.element[0].f20 = 1.0f;
    temp.element[0].f4C = 1.0f;
    temp.element[0].f48 = 1.0f;
    temp.element[0].f44 = 1.0f;
    construct_element_copies_3(game, pointer_cast<Object_08BE78E8>(block), 0u, pointer_cast<Object_08BE78E8_2>(&temp));
    temp.element[0].f0 = methods_08CCFF88;
    func_089D6684(game, &temp.element[0].f0);
    self->elements.end = pointer_cast<Object_08BE7730_1>(self->elements.begin);
    self->fB4 = 0u;
    return self->elements.begin;
}

GT_FUNCTION(0x08A066A0u, mColorInterpolator_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mColorInterpolator> object = allocate_memory(game, 0xB8u, 0x4u);
    mColorInterpolator_construct(game, object);
    put(game, frame.at(0u), object);
    func_089D8A60(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A066F0u, mColorInterpolator_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mColorInterpolator_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x08A06BF8 (a0 = object, a1 = pointer to a source): a 0x34-byte record at sp+4 (vtable 0x08CCE190, a static head,
// -1, four 1.0 floats and a pointer to sp+0x20) goes to the source's virtual +8; the head is released and 0x08A05490
// runs on the object with the record. v0 = that call's.
GT_FUNCTION(0x08A06BF8u, set_first_colors_from_source, Word, (Game &game, Ptr<Object_08A05490> self, Ptr<Object_08A06BF8_1> source)) {
    GT_FRAME(0x60u);
    const u32 record = frame.at(0x20u);
    put(game, frame.at(4u), methods_08CCE190);
    put(game, frame.at(8u), &g_empty_string_table);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x30u), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), record);
    put_float(game, frame.at(0x20u), 1.0f);
    put_float(game, frame.at(0x24u), 1.0f);
    put_float(game, frame.at(0x28u), 1.0f);
    put_float(game, frame.at(0x2Cu), 1.0f);
    call_pointer(game, source->method_table->f8, {source, frame.at(4u)});
    const u32 temporary = word(game, frame.at(8u));
    const u32 head = temporary - 0xCu;
    put(game, frame.at(4u), methods_08CCD990);
    if (head != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, temporary - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, head);
    }
    return set_all_first_colors(game, self, record);
}

GT_FUNCTION(0x08A06E14u, mColorFace_the_class, Word, (Game &game)) {
    return g_m_color_face_class;
}

GT_FUNCTION(0x08A06E20u, mColorFace_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_color_face_class = result;
    return result;
}

GT_FUNCTION(0x08A06E44u, mColorFace_forget_class, Word, (Game &game)) {
    g_m_color_face_class = 0u;
    return ((data_color_face_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A06E50u, mColorFace_holder_class, Word, (Game &game)) {
    return mColorFace_the_class(game);
}

GT_FUNCTION(0x08A06E58u, mColorFace_call_member, Word, (Game &game, Ptr<Object_089E1F4C> self, Ptr<Object_08A06E58_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08A06E58_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_08A06E58_slot> slot = object->method_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// func_08A06E94 / func_08A06EC8(this): the item accessor / the count of the vector at +0x10C.
GT_FUNCTION(0x08A06E94u, func_08A06E94, Word, (Game &game, Ptr<Object_08A06E94> self, u32 index)) {
    return func_089F9B54(game, address_of(self->f10C), index);
}

// Virtual call through slot +0x1B0 with a zero argument.
GT_FUNCTION(0x08A06EACu, func_08A06EAC, Word, (Game &game, Ptr<Object_08A06EAC> self)) {
    const Ptr<Object_08A06EAC_vtable> vtable = self->method_table;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self, 0u}).v0;
}

GT_FUNCTION(0x08A06EC0u, mColorFace_get_face_color, Word, (Game &, u32 self)) {
    return self + 268u;
}

GT_FUNCTION(0x08A06EC8u, func_08A06EC8, Word, (Game &game, Ptr<Object_08A06EC8> self)) {
    return func_089FA8A0(game, address_of(self->f10C));
}

GT_FUNCTION(0x08A06ED0u, func_08A06ED0, Word, (Game &game, Ptr<Object_08A06ED0> self, u32 count)) {
    return resize_entries(game, address_of(self->f10C), count);
}

GT_FUNCTION(0x08A06F7Cu, mColorFace_set_face_color, Word, (Game &game, Ptr<mColorFace> self, Ptr<Object_089F7BD4_1> source)) {
    {
        GT_FRAME(0x10u);
        (void)assign_element_vector_and_word(game, address_of(self->face_color), source);
    }
    return update_all_levels_full_flag(game, self);
}

GT_FUNCTION(0x08A06FA8u, func_08A06FA8, Word, (Game &, Ptr<Object_089BE884> object)) {
    return object + 0xE8u;
}

GT_FUNCTION(0x08A06FB0u, func_08A06FB0, Word, (Game &, Ptr<Object_089BE884> object)) {
    return object + 0xF4u;
}

// Member addresses: func_08A06FB8 / func_08A06FB0 / func_08A06FA8(this) -> this + 0x100 / 0xF4 / 0xE8;
GT_FUNCTION(0x08A06FB8u, func_08A06FB8, Word, (Game &, Ptr<Object_089BE884> object)) {
    return object + 0x100u;
}

// With command == 1 and value == 0xFFFF: registers seventeen name/constant table entries (a word pair copied out of each
// source pair into a stack slot, then one four-argument call per entry). On the two early exits the result is the constant
// the guard compared, else the last call's result.
GT_FUNCTION(0x08A06FC0u, mColorFace_enlist_class, Word, (Game &game, u32 command, u32 value)) {
    if (command != 1u) return 1u;
    if (value != 0xFFFFu) return 0xFFFFu;

    GT_FRAME(0xA0u);
    func_08B2095C(game, &g_blend_func_name_table, data_blend_func_names, 3u);
    ClassRecord_enlist(game, &g_color_face_class_record, text_08CA8F54, 0x1B0u, 0x08A06E20u, 0x08A09268u, 0x08A06E44u);
    func_0897D534(game, &g_08CF5E20, text_08CA8F54, 0x08A09510u, 0x08A08F38u);

    struct Entry {
        u32 source;  // the word pair copied to the stack slot
        u32 slot;    // frame offset of that slot (two words)
        u32 name;    // first argument of the registration call
        u32 key;     // second argument of the registration call
    };
    static constexpr Entry kEntries[] = {
        {method_08C8DE50, 0x80u, data_color_face_80_symbol, text_08CA8F60}, {method_08C8DE48, 0x78u, data_color_face_78_symbol, text_08CA8F70},
        {method_08C8DE40, 0x70u, data_color_face_70_symbol, text_08CA8F7C}, {method_08C8DE38, 0x68u, data_color_face_68_symbol, text_08CA8F88},
        {method_08C8DE30, 0x60u, data_color_face_60_symbol, text_08CA8F98}, {method_08C8DE28, 0x58u, data_color_face_58_symbol, text_08CA8FA0},
        {method_08C8DE20, 0x50u, data_color_face_50_symbol, text_08CA8FA8}, {method_08C8DE18, 0x48u, data_08CF5EDC, text_08CA8FB0},
        {method_08C8DE10, 0x40u, data_08CF5ECC, text_08CA8FC0}, {method_08C8DE08, 0x38u, data_08CF5EBC, text_08CA8FD0},
        {method_08C8DE00, 0x30u, data_08CF5EAC, text_08CA8FE8}, {method_08C8DDF8, 0x28u, data_08CF5E9C, text_08CA9004},
        {method_08C8DDF0, 0x20u, data_08CF5E8C, text_08CA9014}, {method_08C8DDE8, 0x18u, data_08CF5E7C, text_08CA902C},
        {method_08C8DDE0, 0x10u, data_08CF5E6C, text_08CA9044}, {method_08C8DDD8, 0x08u, data_08CF5E5C, text_08CA9060},
        {method_08C8DDD0, 0x00u, data_08CF5E4C, text_08CA9078},
    };
    u32 result = 0u;
    for (const Entry &entry : kEntries) {
        put(game, frame.at(entry.slot), word(game, entry.source));
        put(game, frame.at(entry.slot + 4u), word(game, entry.source + 4u));
        result = init_and_push_list3_node(game, entry.name, entry.key, frame.at(entry.slot));
    }
    return result;
}

// The float at +0xC of element a1 (clamped to the list) of the list at +0x10C.
GT_FUNCTION(0x08A0758Cu, mColorFace_get_clamped_element_level, Float, (Game &game, u32 owner, s32 requested)) {
    const u32 list = owner + 0x10Cu;
    GT_FRAME(0x10u);
    const s32 count = static_cast<s32>(func_089FA8A0(game, list));
    s32 index = requested > 0 ? requested : 0;
    if (!(index < count)) index = count - 1;
    const Ptr<Object_08A0758C_element> element = func_089F9B54(game, list, static_cast<u32>(index));
    return element->element_level;
}

GT_FUNCTION(0x08A07660u, mColorFace_set_penumbra_color, Word, (Game &game, Ptr<Object_08A0761C> self, Ptr<Object_08A07660_1> source)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A07660_target> target = address_of(self->penumbra_color);
        if (target != source) {
            Vector4_assign(game, target, source);
            target->penumbra_color = source->penumbra_color;
        }
    }
    return update_both_values_one_flag(game, self);
}

// mColorFace_draw_color_face(self, obj): draw_back_border(self), clear_state_fields(obj), the virtual slot 0x110 of obj (obj, (self[0x1A0] >> 6) & 3), x = func_089A8B68(obj) (f20) and y = func_089A8B80(obj) (f21). With bit 4 of the flags self[0x1A0] and mRenderContext_get_opacity(obj) not below 1.0f the virtual slot 0x150 of obj runs. With bit 0x20: draw_gradient_quad_grid(obj, self + 0xE8, self + 0xF4, self + 0x100, 0; f12 = x, f13 = y).
// Otherwise m = func_08A06EC8(self): m == 1 runs the slot 0x108 of obj with (obj, func_08A06E94(self, 0)) and then draw_rounded_rectangle(obj, 0, 0; x, y, self[0x11C]) when bit 0x20 is set, or |self[0x11C]| is not below 0x34000000, or |func_089A8B20(obj)[4]| / [0xC] is not below it (with the self[0x11C] re-read), otherwise pass_two_floats_to_virtual(self, obj); any other m runs func_08A06EC8(self) again and, when that answers 4, copies func_08A06E94(self, k) into the four records sp + 0x10 * k (copy_vec4_over_default_2) and runs draw_rounded_rectangle(obj, 0, sp; x, y, self[0x11C]).
// At the end (self[0x1A0] re-read): bit 4 with mRenderContext_get_opacity(obj) not below 1.0f runs the slot 0x154 of obj, the slot 0x114 runs and draw_front_border(self, obj) ends: v0 = its result.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `bool draw = bit20 || epsilon <= std::fabs(draw_value);`; `if (!draw) {`; `if (epsilon <= std::fabs(float_at(rt, entry + 4u)) || epsilon <= std::fabs(float_at(rt, entry + 0xCu))) {`; `if (draw) (void)call_setf(rt, ctx, 0x089A9654u, {obj, 0u, 0u}, {x, y, f14_draw});`; `if (call_set(rt, ctx, 0x08A06EC8u, {self}) == 4u) {`
GT_FUNCTION(0x08A07E28u, mColorFace_draw_color_face, Word, (Game &game, Ptr<Object_089E1F4C> self, Ptr<Object_08809BB0_1> obj)) {
    GT_FRAME(0x60u);
    draw_back_border(game, pointer_cast<Object_08A076B4>(self), obj);
    clear_state_fields(game, obj);
    const u32 slot110 = obj->method_table->f110;
    const u32 mode = self->mode_flags;
    call_pointer(game, slot110, {obj, (mode >> 6u) & 3u});
    const float x = func_089A8B68(game, obj);
    const float y = func_089A8B80(game, obj);
    u32 flags = self->mode_flags;
    const float one = 1.0f;
    if ((flags & 4u) != 0u) {
        if (!(mRenderContext_get_opacity(game, obj) < one)) (void)call_pointer(game, obj->method_table->f150, {obj});
        flags = self->mode_flags;
    }
    u32 after;
    if ((flags & 0x20u) != 0u) {
        draw_gradient_quad_grid(game, obj, address_of(self->fE8), address_of(self->fF4), address_of(self->f100), 0u, x, y);
        after = self->mode_flags;
    } else if (func_08A06EC8(game, pointer_cast<Object_08A06EC8>(self)) == 1u) {
        const u32 slot108 = obj->method_table->callback;  // the delay slot of the next jal
        const u32 record = func_08A06E94(game, pointer_cast<Object_08A06E94>(self), 0u);
        call_address(game, slot108, {obj, record});
        const bool bit20 = (self->mode_flags & 0x20u) != 0u;
        const float draw_value = float_at(game, self + 0x11Cu);
        const float epsilon = std::bit_cast<float>(0x34000000u);
        bool draw = bit20 || epsilon <= std::fabs(draw_value);
        float f14_draw = draw_value;
        if (!draw) {
            const Ptr<Object_08A07E28_entry> entry = func_089A8B20(game, obj);
            if (epsilon <= std::fabs(float(entry->f4)) || epsilon <= std::fabs(float(entry->fC))) {
                draw = true;
                f14_draw = float_at(game, self + 0x11Cu);
            } else {
                pass_two_floats_to_virtual(game, self, obj);
            }
        }
        if (draw) (void)draw_rounded_rectangle(game, obj, 0u, 0u, x, y, f14_draw);
        after = self->mode_flags;
    } else {
        if (func_08A06EC8(game, pointer_cast<Object_08A06EC8>(self)) == 4u) {
            for (u32 k = 0u; k != 4u; ++k) {
                const u32 record = func_08A06E94(game, pointer_cast<Object_08A06E94>(self), k);
                copy_vec4_over_default_2(game, frame.at(0x10u * k), record);
            }
            draw_rounded_rectangle(game, obj, 0u, frame.at(0u), x, y, float_at(game, self + 0x11Cu));
        }
        after = self->mode_flags;
    }
    if ((after & 4u) != 0u) {
        if (!(mRenderContext_get_opacity(game, obj) < one)) (void)call_pointer(game, obj->method_table->f154, {obj});
    }
    call_pointer(game, obj->method_table->draw_callback, {obj});
    return draw_front_border(game, pointer_cast<Object_08A076B4>(self), obj);
}

} // namespace gt::game
