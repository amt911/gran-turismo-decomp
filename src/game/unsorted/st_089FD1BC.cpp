// Structured rewrites of functions from 089FD1BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089FD1BC {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters start at `text` (header 0xC bytes before); the static empty string is left alone.
static void release_string_355(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Calls self's virtual +0x108 with a temporary string made from `name`, then releases the string.
static void call_with_name_355(Runtime &rt, AllegrexContext &ctx, u32 self, u32 name, u32 string_slot, u32 allocator, u32 scratch) {
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {string_slot, name, allocator});
    call(rt, ctx, method, {self, string_slot});
    release_string_355(rt, ctx, word(rt, string_slot), scratch);
}

// Copies `source` into the sub-object `target` and its word +0x10, unless they are the same object.
static void copy_sub_object_355(Runtime &rt, AllegrexContext &ctx, u32 target, u32 source) {
    if (source == target) return;
    call(rt, ctx, 0x089641C4u, {target, source});
    put(rt, target + 0x10u, word(rt, source + 0x10u));
}

} // namespace

} // namespace st_089FD1BC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089FD1BC;

// Sets up `self`: calls its virtual +0x108 with a name, replaces the weakly held object at +0x38 with a new one, registers two handlers.
GT_FUNCTION(0x089FD1BCu, mExternalNode_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    call_with_name_355(game.rt, game.ctx, self, text_08CA878C, frame.at(4u), frame.at(1u), frame.at(0u));
    const Ptr<Object_08808D54> made = mNode_the_class(game);
    if (made != 0u) gt_core_object_retain_weak(game, made);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, made);
    register_method_by_symbol(game, self, &g_method_symbol, 0x089FCE88u);
    return register_value_member_with_pair(game, self, table_member_registrations, 0x089FD0D8u);
}

// Sets up `self`: calls its virtual +0x108 with a name, replaces the weakly held object at +0x38 with a new one, registers three handlers.
GT_FUNCTION(0x089FDE5Cu, mEvent_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    call_with_name_355(game.rt, game.ctx, self, text_08CA8818, frame.at(4u), frame.at(1u), frame.at(0u));
    const Ptr<Object_08808D54> made = hObject_the_class(game);
    if (made != 0u) gt_core_object_retain_weak(game, made);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, made);
    register_attribute_with_one_handler(game, self, text_08CA8820, 0x089FDC8Cu, 0u);
    register_attribute(game, self, text_08CA8828, 0x089FDD0Cu, 0x089FDD0Cu);
    return register_native_method(game, self, text_08CA8834, 0x089FDBBCu);
}

// Mode dispatcher (a2 = mode, a3 = value): mode 0 runs 0x089B8BA0 on the object's member +0x78, mode 1 passes a holder made from the value
// to the object's virtual +0x1D4. The object comes from 0x089FF65C; other modes do nothing.
GT_FUNCTION(0x089FFB74u, MCompositeActor_clearChild, Word, (Game &game, u32, u32 second_argument, u32 mode, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, object_holder, 0u);
    if (mode == 0u) {
        mCompositeActor_holder_from(game, address_of(object_holder), second_argument);
        const Ptr<Object_089FFB74_object> object = object_holder;
        if (object == 0u) gt_core_null_object_check(game);
        func_089B8BA0(game, address_of(object->child));
        return gt_core_holder_destroy(game, &object_holder);
    }
      // the constant the mode is compared with
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, value_holder, 4u);
    mCompositeActor_holder_from(game, address_of(object_holder), second_argument);
    mRenderContext_holder_from(game, &value_holder, value);
    const u32 object = object_holder;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x1D4u, {object, value_holder});
    gt_core_holder_destroy(game, &value_holder);
    return gt_core_holder_destroy(game, &object_holder);
}

// Calls virtual +0x22C (with the two float arguments) on every object of the list at self+0xF4, then 0x0896ABF4 on self with the same floats.
GT_FUNCTION(0x08A004F8u, mComposite_scale_bounds_with_children, Word, (Game &game, Ptr<Object_0899AD34> self, float x, float y)) {
    {
        GT_FRAME(0x20u);
        for (Ptr<Object_08808D54> child = self->first_child; child != 0u; child = func_08968A38(game, child)) {
            call_virtual(game, child, 0x22Cu, {child}, {x, y});
        }
    }
    // A call after the frame is closed, not tail_call: the callee takes two float arguments.
    return mWidget_scale_bounds_and_padding(game, pointer_cast<Object_08808D54>(self), x, y);
}

// Bounding box of the children of `object` (list at +0xF4) that have flag 0x1000 in +0xE0; its width and height are given to the object
// with 0x0896A9C4.
GT_FUNCTION(0x08A00E2Cu, mComposite_adjustSize, Void, (Game &game, Ptr<Object_08A00E2C> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_18, 0x18u);
    GT_LOCAL(float, height_slot, 0u);
    const u32 width_slot = frame.at(4u);
    float left = 0.0f, top = 0.0f, width = 0.0f, height = 0.0f;
    for (Ptr<Object_08808D54> child = object->first_child; child != 0u; child = func_08968A38(game, child)) {
        const u32 flags = child->state_flags & 0x1000u;
        if (flags == 0u) continue;
        put(game, frame.at(0x10u), 0u);
        put(game, frame.at(0x14u), 0u);
        bits(local_18) = 0u;
        put(game, frame.at(0x1Cu), 0u);
        const Ptr<Object_0880FA20_table> vtable = child->method_table;
        low_word_before(game, vtable);
        call_address(game, vtable->adjust_size_method, {child, address_of(local_18), frame.at(0x1Cu)});
        bits(height_slot) = 0u;
        put(game, width_slot, 0u);
        set_bounds_2(game, child, &height_slot, width_slot, 0u, 0u);
        const float x = float_at(game, frame.at(0x10u));
        const float new_left = left < x ? left : x;
        const float y = float_at(game, frame.at(0x14u));
        const float new_top = top < y ? top : y;
        float right = width + left;
        const float child_right = x + local_18;
        if (right < child_right) right = child_right;
        float bottom = top + height;
        const float child_bottom = y + float_at(game, frame.at(0x1Cu));
        if (bottom < child_bottom) bottom = child_bottom;
        width = right - new_left;
        height = bottom - new_top;
        top = new_top;
        left = new_left;
    }
    put_float(game, width_slot, width);
    height_slot = height;
    set_bounds_2(game, pointer_cast<Object_08808D54>(object), 0u, 0u, width_slot, &height_slot);
}

// Under the lock at 0x08CF5D34, rebuilds the string held at self+0x108 from the text at +0x104 (when `force` is set or nothing is held yet),
// then sets the word +0x114 to 1.
GT_FUNCTION(0x08A02110u, reload_object_from_name, Word, (Game &game, Ptr<Object_08A02110> self, u32 force_word)) {
    const u32 force = force_word & 0xFFu;
    GT_FRAME(0x30u);
    const u32 lock = &g_m_composite_mutex;
    gt_libc_page_heap_heap_lock(game, lock);
    if (force != 0u || self->mask_path_id == 0u) {
        const u32 held = self + 0x108u;
        const Ptr<u32> source = address_of(self->mask_path);
        if (word(game, *source - 0xCu) != 0u) {
            GT_LOCAL(u32, made_holder, 4u);
            const Ptr<Object_089A41A8> made = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
            const u32 flags = word(game, self + 0x110u);
            get_or_create_value_object(game, &made_holder, made, source, bit_field(flags, 3u, 1u), bit_field(flags, 2u, 1u), bit_field(flags, 1u, 1u));
            if (held != address_of(made_holder)) gt_core_holder_reset(game, held, made_holder);
            gt_core_holder_destroy(game, &made_holder);
        } else {
            GT_LOCAL(u32, empty_holder, 0u);
            func_089E4C14(game, &empty_holder, &g_empty_holder);
            if (held != address_of(empty_holder)) gt_core_holder_reset(game, held, empty_holder);
            gt_core_holder_destroy(game, &empty_holder);
        }
    }
    put(game, self + 0x114u, 1u);
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Has `object` (a1) fill a stack-built formatter through its virtual +8, turns that into a string with 0x089ECF44 and stores it in the
// string at self+0x104 (a0).
GT_FUNCTION(0x08A03354u, mComposite_load_mask_path, Void, (Game &game, Ptr<Object_08A03354> self, Ptr<Object_08A03354_1> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, text_slot, 4u);
    GT_LOCAL(u32, format_slot, 8u);
    const u32 sink = frame.at(0xCu);
    const u32 empty_text = &g_empty_string_table;
    const Ptr<u32> target = address_of(self->mask_path);
    const Ptr<Object_08A03354_vtable> vtable = object->method_table;
    put(game, frame.at(0x14u), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), empty_text);
    format_slot = empty_text;
    put(game, sink, methods_08CCD9D8);
    put(game, frame.at(0x18u), address_of(format_slot));
    call_pointer(game, vtable->f8, {object, sink, vtable});
    const u32 sink_text = word(game, frame.at(0x10u));
    put(game, sink, methods_08CCD990);
    release_string_355(game.rt, game.ctx, sink_text, frame.at(2u));
    copy_string_2(game, address_of(text_slot), object, &format_slot);
    String_assign(game, target, &text_slot);
    release_string_355(game.rt, game.ctx, text_slot, frame.at(1u));
    const u32 format_text = format_slot;
    release_string_355(game.rt, game.ctx, format_text, frame.at(0u));
}

// Reads two floats of `object` (a1) and passes them, as the last half of a {0, 0, first, second} record, to its virtual +0x10C.
GT_FUNCTION(0x08A073E0u, pass_two_floats_to_virtual, Void, (Game &game, Ptr<Object_089E1F4C>, Ptr<Object_08809BB0_1> object)) {
    GT_FRAME(0x30u);
    const float first = func_089A8B68(game, object);
    const float second = func_089A8B80(game, object);
    const Ptr<Object_08988F44_answer> vtable = object->method_table;
    put_float(game, frame.at(8u), first);
    put_float(game, frame.at(0xCu), second);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    const u32 method = vtable->draw_method;
    low_word_before(game, 0x08C90000u);  // v0 holds the upper half of the global's address when the method starts
    call_address(game, method, {object, g_08C8CC00, 2u, frame.at(0u), 0u, 0u});
}

// Builds into `result` (a0) from the name that 0x08B20968 gives for bits 6-7 of record+0x1A0 (a1 = record); returns `result`.
GT_FUNCTION(0x08A08384u, get_blend_func_name, Void, (Game &game, u32 result, Ptr<Object_08A08384_1> record)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, names, 4u);
    set_entries_and_count_2(game, &names, data_blend_func_names);
    const u32 name = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&names), bit_field(record->flags, 6u, 2u));
    String_from_text(game, result, name, frame.at(0u));
}

// Returns the first of the three values that 0x08A0AD9C gives for the object.
GT_FUNCTION(0x08A0ADE8u, get_hue, Float, (Game &game, u32 object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    convert_color_to_hsv(game, object, &local_0, &local_4, &local_8);
    return local_0;
}

// Returns the second of the three values that 0x08A0AD9C gives for the object.
GT_FUNCTION(0x08A0AE10u, get_saturation, Float, (Game &game, u32 object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    convert_color_to_hsv(game, object, &local_0, &local_4, &local_8);
    return local_4;
}

} // namespace gt::game

