// Functions from 0898C000 on, in address order.
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Init of the object at a0: 0x0896BDF8 on it, vtable 0x08CBC030 at +0 and 0x08CBC26C at +0x38, 0x08984824 on +0xF0 and
// 0x089CC6C0 on +0x1E0, then +0x1F4 = 0x08D74FDC, zeroes at +0x1E4, +0x1EC, +0x1F0 (words) and +0x1E8..+0x1EB (bytes).
// Last, 0x0896A9C4 runs on the object with a1 = a2 = 0, a3 = &256.0f and a4 = &24.0f (both in the frame); its v0 is returned.
GT_FUNCTION(0x0898D484u, mTextFace_construct, Void, (Game &game, Ptr<Object_08969B48> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    mWidget_construct_2(game, pointer_cast<mWidget>(self));
    self->method_table = methods_of_mTextFace;
    self->f38.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CBC26C);
    Class_08CCE158_construct_2(game, self + 0xF0u);
    create_string_holder(game, address_of(self->name_string));
    self->text = &g_empty_string_table;
    self->f1E4 = 0u;
    put8(game, self + 0x1E8u, 0u);
    put8(game, self + 0x1E9u, 0u);
    put8(game, self + 0x1EAu, 0u);
    put8(game, self + 0x1EBu, 0u);
    put(game, self + 0x1ECu, 0u);
    self->timer = 0.0f;
    local_4 = 256.0f;
    local_0 = 24.0f;
    set_bounds_2(game, pointer_cast<Object_08808D54>(self), 0u, 0u, &local_4, &local_0);
}

GT_FUNCTION(0x0898D52Cu, create_text_face, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08969B48> object = allocate_memory(game, 512u, 4u);
    (void)mTextFace_construct(game, object);
    local_0 = object;
    (void)Holder_copy_7(game, address_of(local_4), address_of(local_0));
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x0898D810u, mTextBoxFace_the_class, Word, (Game &game)) {
    return g_text_box_face_class;
}

GT_FUNCTION(0x0898D81Cu, mTextBoxFace_holder_class, Word, (Game &game)) {
    return mTextBoxFace_the_class(game);
}

GT_FUNCTION(0x0898D824u, mTextBoxFace_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_text_box_face_class = result;
    return result;
}

GT_FUNCTION(0x0898D848u, mTextBoxFace_forget_class, Word, (Game &game)) {
    g_text_box_face_class = 0u;
    return ((data_textbox_face_class_id) & 0xFFFF0000u);
}

// 0x0898D854: available = word(a0+0x4A8) - word(a0+0x4BC) - word(a0+0x4AC); not positive returns 0. Otherwise the
// cursor at +0x4BC advances by amount when amount is below that, or to the end otherwise, the flag byte at +0x4C0 becomes 1
// and the function returns 1.
GT_FUNCTION(0x0898D854u, advance_cursor_2, Word, (Game &game, Ptr<mTextBoxFace> object, u32 amount)) {
    const u32 begin = object->cursor_offset;
    const s32 available = static_cast<s32>(object->total_count - begin - object->content_count);
    if (available <= 0) {
        return 0u;
    }
    const bool fits = static_cast<s32>(amount) < available;
    object->cursor_offset = fits ? begin + amount : begin + static_cast<u32>(available);
    object->advance_flag = 1u;
    return 1u;
}

// Decrements the count at self+0x4BC by amount while the flag byte at self+0x4C0 is set; clears both when the
// count reaches zero. Returns 1 when the count was decremented, else 0.
GT_FUNCTION(0x0898D8A0u, rewind_cursor, Word, (Game &game, Ptr<mTextBoxFace> self, u32 amount)) {
    u32 result = 0u;
    if (self->advance_flag != 0u) {
        const u32 count = self->cursor_offset;
        const u32 remaining = count - amount;
        if (static_cast<s32>(count) > 0) {
            self->cursor_offset = remaining;
            result = 1u;
            if (static_cast<s32>(remaining) <= 0) {
                self->advance_flag = 0u;
                self->cursor_offset = 0u;
            }
        }
    }
    return result;
}

// 0x0898D910 (a0 = the object, a1 = ?, a2 = a holder; v0 = 0 by default, else 2): the holder's code at +0x28 selects a step: 0xFF52 and 0xFF97 run
// 0x0898D854(object, 1), 0xFF54 and 0xFF99 run 0x0898D8A0(object, 1), 0xFF55 runs 0x0898D854(object, 0x10) and 0xFF56 runs 0x0898D8A0(object,
// 0x10); every one of them answers 2. Code 0xFF1B clears the object's word +0x4BC and byte +0x4C0 when that byte is set, also answering 2.
GT_FUNCTION(0x0898D910u, mTextBoxFace_key_pressed, Word, (Game &game, Ptr<mTextBoxFace> object, u32, Ptr<Object_0898D910_2> holder)) {
    GT_FRAME(0x10u);
    const u32 code = holder->key_code;
    u32 answer = 0u;
    if (code == 0xFF52u || code == 0xFF97u) {
        advance_cursor_2(game, object, 0x1u);
        answer = 0x2u;
    } else if (code == 0xFF54u || code == 0xFF99u) {
        rewind_cursor(game, object, 0x1u);
        answer = 0x2u;
    } else if (code == 0xFF55u) {
        advance_cursor_2(game, object, 0x10u);
        answer = 0x2u;
    } else if (code == 0xFF56u) {
        rewind_cursor(game, object, 0x10u);
        answer = 0x2u;
    } else if (code == 0xFF1Bu) {
        if (object->advance_flag != 0u) {
            object->cursor_offset = 0u;
            object->advance_flag = 0u;
        }
        answer = 0x2u;
    }
    return answer;
}

// 0x0898D9E8: adds increment to the accumulator at a1, subtracting a2 once when the sum is not below a2 and clamping
// a negative result by adding a2; v0 = 1 when the sum was below a2, 0 otherwise.
GT_FUNCTION(0x0898D9E8u, advance_ring_index, Void, (Game &game, Ptr<mTextBoxFace>, Ptr<Object_0898D9E8_1> address, u32 modulus, u32 increment)) {
    u32 value = address->ring_index + increment;
    const bool below = static_cast<s32>(value) < static_cast<s32>(modulus);
    address->ring_index = value;
    if (!below) {
        value -= modulus;
        address->ring_index = value;
    }
    if (static_cast<s32>(value) < 0) address->ring_index = modulus + value;
}

GT_FUNCTION(0x0898DA18u, mTextBoxFace_call_member, Word, (Game &game, Ptr<mTextBoxFace> self, Ptr<Object_0898DA18_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_0898DA18_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_0898DA18_slot> slot = object->method_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x0898DA54u, mTextBoxFace_dispatch_value_to_members, Word, (Game &game, Ptr<mTextBoxFace> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    u32 accepted = 1u;
    if (dispatch_value_for_key(game, address_of(self->f38), first, second) == 0u &&
        dispatch_value_for_key(game, self + 0x130u, first, second) == 0u) {
        accepted = 0u;
    }
    return accepted;
}

GT_FUNCTION(0x0898E0C4u, mTextBoxFace_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_0898E0C4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mTextBoxFace_holder_class(game);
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

GT_FUNCTION(0x0898E170u, mTextBoxFace_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_0899537C(game, out, &g_empty_holder);  // a holder that holds nothing
    mTextBoxFace_take_or_empty(game, out, source);
}

// 0x0898E1B0: its own selection helper and assign tail.
GT_FUNCTION(0x0898E1B0u, mTextBoxFace_holder_from_2, Word, (Game &game, u32 self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        func_0899537C(game, self, &g_empty_holder);
    }
    return mTextBoxFace_take_or_empty(game, self, handle);
}

GT_FUNCTION(0x0898E1F0u, func_0898E1F0, Word, (Game &game, u32 target, u32 source)) {
    return func_0899538C(game, target, source);
}

GT_FUNCTION(0x0898E1F8u, func_0898E1F8, Word, (Game &game, u32 target, u32 source)) {
    return func_0899538C(game, target, source);
}

GT_FUNCTION(0x0898E200u, func_0898E200, Word, (Game &game, u32 target, u32 source)) {
    return func_0899537C(game, target, source);
}

GT_FUNCTION(0x0898E208u, func_0898E208, Word, (Game &game, u32 target, u32 source)) {
    return func_0899537C(game, target, source);
}

// assign_string_or_default(self, source): the string at self+0x12C is assigned from a frame temporary, built by func_08A399C0(temp,
// 0x08CF6ED8) when *source is 0 and by mPipe_holder_from(temp) otherwise; the temporary is destroyed.
GT_FUNCTION(0x0898E268u, assign_string_or_default, Void, (Game &game, u32 self, Ptr<u32> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 member = self + 0x12Cu;
    if (*source == 0u) {
        func_08A399C0(game, &local_4, &g_empty_holder);
        if (member != address_of(local_4)) gt_core_holder_reset(game, member, local_4);
        gt_core_holder_destroy(game, &local_4);
        return;
    }
    mPipe_holder_from(game, &local_0, source);
    if (member != address_of(local_0)) gt_core_holder_reset(game, member, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// 0x0898E358 (a0 = an out record, source = unused, a2 unused, a3 = a pointer to an object): 0x0898E170(&temporary),
// 0x0898D8D4(temporary, object's virtual at +0x3C), released, then the result through 0x08A85B1C into a stack slot given to a0.
GT_FUNCTION(0x0898E358u, MTextBoxFace_scroll, Word, (Game &game, u32 out, u32 source, u32, Ptr<Object_0898E358_3> object_pointer)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, slot, 4u);
    mTextBoxFace_holder_from(game, address_of(slot), source);
    const Ptr<mTextBoxFace> temporary = slot;
    if (temporary == 0u) gt_core_null_object_check(game);
    const u32 object = object_pointer->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
    const u32 result = move_cursor_by(game, temporary, value);
    gt_core_holder_destroy(game, &slot);
    adhoc_new_integer_object(game, address_of(local_0), result);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x0898E41Cu, mTextBoxFace_pipe, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mTextBoxFace_holder_from(game, address_of(local_0), source);
    const Ptr<Object_0898E41C_object> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    if (destination != object + 0x12Cu)
        gt_core_holder_reset(game, destination, object->holder);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x0898F454 (a0 = the output string, key unused, a2 = a count, a3 = pointer to the source object): the 0x08981620 shape, but
// the looked-up object's field block sits at +0x130 (the flag byte at +0x1F4, the floats at +0x1EC and +0x170), so it is
// written out instead of going through update_float_field.
GT_FUNCTION(0x0898F454u, mTextBoxFace_scale_x, Word, (Game &game, u32 out, u32 key, u32 count, Ptr<Object_0898F454_3> source)) {
    GT_FRAME(0x20u);
    if (static_cast<s32>(count) > 0) {
        GT_LOCAL(u32, handle, 0u);
        mTextBoxFace_holder_from(game, address_of(handle), key);
        const Ptr<Object_0898F454_holder> holder = handle;
        if (holder == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0898F454_object> object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const float value = call_pointer(game, object->f0->f54, {object}).f0;
        const Ptr<Object_0898F454_fields> fields = address_of(holder->f130);
        fields->fC4 = 1u;
        fields->fBC = value;
        fields->f40 = value;
        return gt_core_holder_destroy(game, &handle);
    }
    GT_LOCAL(u32, handle, 4u);
    mTextBoxFace_holder_from(game, address_of(handle), key);
    const Ptr<Object_0898F454_object_v2> object = handle;
    if (object == 0u) gt_core_null_object_check(game);
    const float value = object->f1EC;
    GT_LOCAL(u32, text, 8u);
    adhoc_new_float_object(game, address_of(text), value);
    // The original loads key = the temporary's word in the `beq` delay slot, so it holds that value at the next call
    // whether or not the assignment runs (its $key is not the previous callee's anymore); the decompiled side has to
    // set it the same way, before the branch.
    const u32 appended = text;
    if (out != address_of(text)) gt_core_holder_reset(game, out, appended);
    gt_core_holder_destroy(game, &text);
    return gt_core_holder_destroy(game, &handle);
}

GT_FUNCTION(0x0898FF78u, func_0898FF78, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76B44;
    StringTree_erase_subtree(game, &g_empty_textbox_face_property_map, argument_value);
}

GT_FUNCTION(0x0898FFC8u, func_0898FFC8, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_empty_textbox_face_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

} // namespace gt::game
