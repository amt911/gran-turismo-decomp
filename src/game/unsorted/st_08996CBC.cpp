// Structured rewrites of functions from 08996CBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089A.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08996CBC {

using namespace gt::game::structured;

namespace {

// The FPU's square root: a negative operand gives the PSP's default NaN.
static float psp_sqrt_345(float value) {
    if (value < 0.0f) return float_of(0x7FC00000u);
    return std::sqrt(value);
}

// Releases a string of the frame: unless it is the shared empty one, its count drops and the last use frees it (scratch is for the free).
static void release_string_345(Runtime &rt, AllegrexContext &ctx, u32 string, u32 scratch) {
    const u32 data = word(rt, string);
    const u32 header = data - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header != &g_empty_string_sentinel) {
        const s32 count = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (count <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_08996CBC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08996CBC;

// Script setup of `object`: hands its virtual +0x108 a formatted name, replaces the handle at +0x38 with the one of 0x08994488
// and registers six pairs of 8-byte constants with 0x08BF3968.
GT_FUNCTION(0x0899B224u, mScrollArea_register_members, Word, (Game &game, Ptr<Object_0899B224> object)) {
    GT_FRAME(0x80u);
    GT_LOCAL(Object_08B85EB8, text, 4u);
    const Ptr<Object_0899B224_table> table = object->method_table;
    const u32 method = table->method;
    String_from_text(game, &text, text_08CA46AC, frame.at(1u));
    call_address(game, method, {object, address_of(text)});
    release_string_345(game.rt, game.ctx, address_of(text), frame.at(0u));
    const u32 handle = mScrollable_the_class(game);
    u32 result = handle;
    if (handle != 0u) result = gt_core_object_retain_weak(game, handle);
    const u32 old = object->f38;
    if (old != 0u) result = gt_core_object_release_weak(game, old);

    struct Registration {
        u32 first;
        u32 second;
        u32 first_slot;
        u32 second_slot;
        u32 name;
    };
    static constexpr Registration registrations[] = {
        {method_08C8C418, method_08C8C410, 0x60u, 0x58u, text_08CA4600}, {method_08C8C408, method_08C8C400, 0x50u, 0x48u, text_08CA4610},
        {method_08C8C3F8, method_08C8C3F0, 0x40u, 0x38u, text_08CA4620}, {method_08C8C3E8, method_08C8C3E0, 0x30u, 0x28u, text_08CA4630},
        {method_08C8C3D8, method_08C8C3D0, 0x20u, 0x18u, text_08CA46B8}, {method_08C8C3C8, method_08C8C3C0, 0x10u, 0x8u, text_08CA46C4},
    };
    object->f38 = handle;
    for (const Registration &entry : registrations) {
        const u32 first_high = word(game, entry.first + 4u);
        const u32 second_high = word(game, entry.second + 4u);
        const u32 first_low = word(game, entry.first);
        const u32 second_low = word(game, entry.second);
        const u32 first_slot = frame.at(entry.first_slot);
        const u32 second_slot = frame.at(entry.second_slot);
        put(game, first_slot, first_low);
        put(game, first_slot + 4u, first_high);
        put(game, second_slot, second_low);
        put(game, second_slot + 4u, second_high);
        result = register_scroll_area_member(game, object, entry.name, first_slot, second_slot);
    }
    return result;
}

// Script setup of `object`: hands its virtual +0x108 a formatted name, replaces the handle at +0x38 with the one of 0x08973B48,
// installs two handlers and registers one pair of 8-byte constants.
GT_FUNCTION(0x0899C0C4u, mScriptWatcher_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B85EB8, text, 4u);
    const Ptr<Object_0880FA20_table> table = object->method_table;
    const u32 method = table->registration_method;
    String_from_text(game, &text, text_08CA4750, frame.at(1u));
    call_address(game, method, {object, address_of(text)});
    release_string_345(game.rt, game.ctx, address_of(text), frame.at(0u));
    const Ptr<Object_08808D54> handle = mWatcher_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x0899BCDCu);
    register_value_member_with_pair(game, object, table_member_registrations, 0x0899BD6Cu);
    const u32 first_high = g_08C8C450;
    const u32 second_high = g_08C8C448;
    const u32 first_low = method_08C8C44C[0u];
    const u32 second_low = method_08C8C444[0u];
    const u32 first_slot = frame.at(0x10u);
    GT_LOCAL(u32[2], second_slot, 8u);
    put(game, first_slot, first_low);
    put(game, first_slot + 4u, first_high);
    second_slot[0] = second_low;
    second_slot[1] = second_high;
    return func_08BF3FC4(game, object, text_08CA4778, first_slot, address_of(second_slot[0]));
}

// Stores into the holder `out` the object 0x0899C764 builds from the text at 0x08C8C454.
GT_FUNCTION(0x0899CD50u, create_script_event_3, Void, (Game &game, u32 out)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B85EB8, text, 8u);
    GT_LOCAL(u32, name, 4u);
    GT_LOCAL(u32, result, 0xCu);
    String_from_text(game, &text, table_script_event_3_text, frame.at(1u));
    hArray_new_object(game, &name);
    add_new_script_event(game, address_of(result), 0u, 0u, address_of(text), address_of(name));
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
    gt_core_holder_destroy(game, &name);
    release_string_345(game.rt, game.ctx, address_of(text), frame.at(0u));
}

// When 0x0899D3D8 or else 0x0899D48C accepts the item at event + 0x28, runs 0x0899D108 with the float at self + 0x120.
// Then always goes on to 0x0896EFAC(self, arg1, event).
GT_FUNCTION(0x0899D540u, mScaleBar_handle_arrow_key_event, Word, (Game &game, Ptr<mScaleBar> self, u32 arg1, Ptr<Object_0899D540_2> event)) {
    {
        GT_FRAME(0x20u);
        const u32 item = event->item;
        if (is_left_or_up_key(game, self, item) != 0u || is_right_or_down_key(game, self, item) != 0u) {
            clamp_scalebar_value_set_flag(game, pointer_cast<Object_0899D06C>(self), self->position);
        }
    }
    return mWidget_dispatch_top_bit_event(game, pointer_cast<mWidget>(self), arg1, event);
}

// Property accessor of bit 3 of the word at +0x13C of the object 0x0899DD60 finds: mode 0 stores it into the holder `out`
// as an integer, mode 1 sets it from virtual +0x3C of the value in `values`. Other modes return 1.
GT_FUNCTION(0x0899F4C8u, mScaleBar_popup, Word, (Game &game, u32 out, u32 source, u32 mode, Ptr<Object_0899F4C8_3> values)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, found, 4u);
    if (mode == 0u) {
        mScaleBar_holder_from(game, address_of(found), source);
        const Ptr<Object_0899F4C8_object> object = found;
        if (object == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, number, 0u);
        adhoc_new_integer_object(game, address_of(number), bit_field(object->f13C, 3, 1));
        if (out != address_of(number)) gt_core_holder_reset(game, out, number);
        gt_core_holder_destroy(game, &number);
        return gt_core_holder_destroy(game, &found);
    }
    if (mode != 1u) return 1u;
    mScaleBar_holder_from(game, address_of(found), source);
    const Ptr<Object_0899F4C8_object_v2> object = found;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = values->f0;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 flag = call_virtual(game, value, 0x3Cu, {value}).v0 != 0u ? 1u : 0u;
    object->f13C = with_bit_field(object->f13C, flag, 3, 1);
    return gt_core_holder_destroy(game, &found);
}

// Getter of bit 4 of the word at +0x13C of the object 0x0899DD60 finds: with mode (argument 2) 0, stores it into the holder
// `out` as an integer; any other mode does nothing.
GT_FUNCTION(0x0899F5CCu, mScaleBar_cancel, Void, (Game &game, u32 out, u32 source, u32 mode)) {
    GT_FRAME(0x20u);
    if (mode != 0u) return;
    GT_LOCAL(u32, found, 4u);
    mScaleBar_holder_from(game, address_of(found), source);
    const Ptr<Object_0899F5CC_object> object = found;
    if (object == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, number, 0u);
    adhoc_new_integer_object(game, address_of(number), bit_field(object->flags, 4, 1));
    if (out != address_of(number)) gt_core_holder_reset(game, out, number);
    gt_core_holder_destroy(game, &number);
    gt_core_holder_destroy(game, &found);
}

// Notifies an object, refreshes three values when bit 4 of self + 0x13C is set, clears bit 3 and hands bit 2 to `other`;
// with a listener at +0x164, calls its virtual +0xCC with a one-element list holding `other`.
GT_FUNCTION(0x0899FD68u, finish_scalebar_edit, Void, (Game &game, Ptr<Object_0899D06C> self, Ptr<Object_08809BB0_1> other)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, found, 8u);
    get_shared_instance(game, address_of(found));
    const Ptr<Object_08A34DA8> object = found;
    if (object == 0u) gt_core_null_object_check(game);
    func_08A34DA8(game, object, text_08CA4A14);
    gt_core_holder_destroy(game, &found);
    u32 flags = self->flags;
    if ((flags & 0x10u) != 0u) {
        set_clamped_value(game, self, self->target_value);
        set_clamped_position(game, self, self->position);
        clamp_scalebar_value_set_flag(game, self, self->position);
        flags = self->flags;
    }
    const u32 cleared = with_bit_field(flags, 0u, 3, 1);
    self->flags = cleared;
    mRenderContext_set_cursor_visible(game, other, bit_field(cleared, 2, 1));
    set_selected_object(game, other, 0u);
    const Ptr<Object_0899FD68_has_listener> has_listener = self->listener;
    if (has_listener == 0u) return;

    GT_LOCAL(u32, name, 0xCu);
    GT_LOCAL(Object_08A5BAD8, list, 0x10u);
    GT_LOCAL(u32, element, 4u);
    GT_LOCAL(u32, element_source, 0u);
    Holder_make_empty(game, address_of(name));
    Holder_make_empty(game, address_of(list));
    element_source = other;
    Holder_copy_2(game, address_of(element), address_of(element_source));
    if (address_of(list) != address_of(element)) gt_core_holder_reset(game, &list, element);
    gt_core_holder_destroy(game, &element);
    const Ptr<Object_0899FD68_has_listener> listener = self->listener;
    if (listener == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0899FD68_table> table = listener->f0;
    const u32 method = table->method;
    low_word_before(game, table);
    call_address(game, method, {listener, address_of(name), 1u, address_of(list)});
    gt_core_holder_destroy(game, &list.core);
    gt_core_holder_destroy(game, &name);
}

// Asks the value `source` (virtual +8) to fill a record on the frame, frees the record's string and calls
// 0x0899D5C0(self, the flag the callee wrote is zero).
GT_FUNCTION(0x089A0610u, mScaleBar_load_scale_direction, Word, (Game &game, Ptr<mScaleBar> self, Ptr<Object_089A0610_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, flag, 4u);
    const u32 record = frame.at(8u);
    const u32 empty = &g_empty_string_sentinel;
    const Ptr<Object_089A0610_table> table = source->method_table;
    put(game, record + 4u, empty + 0xCu);
    put(game, record + 8u, 0xFFFFFFFFu);
    put(game, record + 0xCu, address_of(flag));
    put(game, record, methods_08CCD978);
    call_pointer(game, table->method, {source, record, table});
    const u32 data = word(game, record + 4u);
    const u32 header = data - 0xCu;
    put(game, record, methods_08CCD990);
    if (header != empty) {
        const s32 count = signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (count <= 0) String_free_block(game, header);
    }
    return mScaleBar_set_horizontal(game, self, flag == 0u ? 1u : 0u);
}

} // namespace gt::game
