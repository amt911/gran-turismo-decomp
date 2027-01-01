// Structured rewrites of functions from 08969F64 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA2.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08969F64 {

using namespace gt::game::structured;

namespace {

// Puts the holder's object into *element (retaining it) unless they are the same, then destroys the holder.
static void move_into_054(Runtime &rt, AllegrexContext &ctx, u32 element, u32 holder) {
    if (element != holder) call(rt, ctx, guest::holder_reset, {element, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Calls the empty null check with the class name when the object is null; gives the object back.
static u32 checked_054(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return object;
}

} // namespace

} // namespace st_08969F64
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08969F64;

// The body of 0x08969F64 and 0x0896A09C, which differ in the kind that is left alone / handed to 0x08966040.
static void refresh_tree_054(Game &game, u32 self, u32 recursive_flag, u32 done_kind, u32 recurse) {
    const bool recursive = (recursive_flag & 0xFFu) != 0u;
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(float, local_18, 0x18u);
    GT_LOCAL(float, local_1C, 0x1Cu);
    if (func_08965BD4(game, self) != done_kind) {
        get_screen_box(game, self, &local_0, &local_4, &local_8, &local_C);
        func_08966040(game, self, done_kind);
        bits(local_1C) = bits(local_0);
        bits(local_18) = bits(local_4);
        bits(local_14) = bits(local_8);
        bits(local_10) = bits(local_C);
        set_rectangle_from_screen_coords(game, self, &local_1C, &local_18, &local_14, &local_10);
    }
    if (!recursive || call_virtual(game, self, 0x19Cu, {self}).v0 == 0u) return;
    for (u32 node = word(game, self + 0xF4u); node != 0u; node = func_08968A38(game, node)) {
        call_address(game, recurse, {node, 1u});
    }
}

// Unless the object's kind is already 3: takes its four floats, sets kind 3 and puts them back. With the flag (recursive_flag low byte)
// and virtual +0x19C true, does the same for every node from self+0xF4 on.
GT_FUNCTION(0x08969F64u, set_absolute_layout_mode, Void, (Game &game, Ptr<Object_08808D54> self, u32 recursive_flag)) {
    refresh_tree_054(game, self, recursive_flag, 3u, 0x08969F64u);
}

// Unless the object's kind is already 1: takes its four floats, sets kind 1 and puts them back. With the flag (recursive_flag low byte)
// and virtual +0x19C true, does the same for every node from self+0xF4 on.
GT_FUNCTION(0x0896A09Cu, refresh_tree_kind_one, Void, (Game &game, Ptr<Object_08808D54> self, u32 recursive_flag)) {
    refresh_tree_054(game, self, recursive_flag, 1u, 0x0896A09Cu);
}

// Rebuilds the matrix held at self+0xA0 (made if missing) from the object's translation, pivot, scale, shear and rotation
// fields, skipping the parts that are identity. a0 = the object.
GT_FUNCTION(0x0896AD58u, rebuild_transform_matrix, Void, (Game &game, Ptr<Object_08808D54> self)) {
    constexpr u32 matrix_name = text_08CA28B4;
    const Ptr<Object_0896AD58_slot> slot = address_of(self->matrix);
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    const u32 flags = self->state_flags;
    const Ptr<Object_0897D738> current = slot->current;
    self->state_flags = with_bit_field(flags, 0u, 20u, 1u);
    if (current != 0u) set_identity(game, current);

    const float epsilon = float_of(0x34000000u);
    const float x = self->position_x;
    const float y = self->position_y;
    const float scale_x = self->scale_x;
    const float scale_y = self->scale_y;
    const float shear_first = self->shear_first;
    const float shear_second = self->shear_second;
    const float angle = self->angle;
    const bool translated = epsilon <= std::fabs(x) || epsilon <= std::fabs(y);
    const bool rotated = epsilon <= std::fabs(angle);
    const bool scaled = epsilon <= std::fabs(scale_x - 1.0f) || epsilon <= std::fabs(scale_y - 1.0f);
    const bool has_shear_first = epsilon <= std::fabs(shear_first);
    const bool has_shear_second = epsilon <= std::fabs(shear_second);
    const bool around_pivot = rotated || scaled || has_shear_first || has_shear_second;
    if (!translated && !around_pivot) return;

    if (slot->current == 0u) {
        mTransform_new_object_2(game, &local_0);
        move_into_054(game.rt, game.ctx, slot, address_of(local_0));
    }
    if (translated) {
        const u32 matrix = checked_054(game.rt, game.ctx, slot->current, matrix_name);
        func_0897D7F4(game, matrix, x, y);
    }
    if (!around_pivot) return;

    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &local_4, &local_8);
    const float pivot_x = psp_mul(self->pivot_x, local_4);
    const float pivot_y = psp_mul(self->pivot_y, local_8);
    u32 matrix = checked_054(game.rt, game.ctx, slot->current, matrix_name);
    func_0897D7F4(game, matrix, pivot_x, pivot_y);
    if (rotated) {
        matrix = checked_054(game.rt, game.ctx, slot->current, matrix_name);
        func_0897D7FC(game, matrix, angle);
    }
    if (scaled) {
        matrix = checked_054(game.rt, game.ctx, slot->current, matrix_name);
        scale_matrix_2d(game, matrix, scale_x, scale_y);
    }
    if (has_shear_second) {
        matrix = checked_054(game.rt, game.ctx, slot->current, matrix_name);
        func_0897D80C(game, matrix, shear_second);
    }
    if (has_shear_first) {
        matrix = checked_054(game.rt, game.ctx, slot->current, matrix_name);
        func_0897D804(game, matrix, shear_first);
    }
    matrix = checked_054(game.rt, game.ctx, slot->current, matrix_name);
    func_0897D7F4(game, matrix, -pivot_x, -pivot_y);
}

// Counts the timer at object+0x20 down by 0x089A8E8C(a1); when it runs out and object+0x24 is set, builds an event from a2
// and object+0x24 and hands it to the object at a1+0x14.
GT_FUNCTION(0x0896D72Cu, tick_timer_and_post_event, Void, (Game &game, Ptr<Object_08965B24> object, Ptr<Object_08809BB0_1> context, Ptr<Object_08808D54> value)) {
    GT_FRAME(0x40u);
    const float timer = object->timer;
    if (!(0.0f < timer)) return;
    const float remaining = timer - func_089A8E8C(game, context);
    object->timer = remaining;
    if (0.0f < remaining) return;

    const u32 handler = object->handler;
    if (handler == 0u) return;
    GT_LOCAL(u32, argument_slot, 0u);
    const u32 boxed = frame.at(4u);
    GT_LOCAL(u32, array, 8u);
    GT_LOCAL(u32, event, 0xCu);
    ArrayObject_make(game, &array, 1u);
    const u32 element = word(game, array + 0x14u);
    argument_slot = value;
    Holder_copy_2(game, boxed, address_of(argument_slot));
    move_into_054(game.rt, game.ctx, element, boxed);
    add_new_script_event_2(game, address_of(event), context, value, address_of(object->handler), address_of(array));
    push_event(game, context->event_listener, &event);
    gt_core_holder_destroy(game, &event);
    gt_core_holder_destroy(game, &array);
}

// Mode (a2) 0: stores into the holder a0 an object made from field +0x90 of the current object. Mode 1: resets the current
// object's part at +0x84 and, when *a3 is set, applies the value made from a3 to it. a1 goes on to 0x08969244.
GT_FUNCTION(0x0896DFCCu, mWidget_actor, Word, (Game &game, u32 out, Ptr<Object_0880B184_2> handed, u32 mode, Ptr<Object_08969500_3> source)) {
    constexpr u32 object_name = text_08CA2880;
    GT_FRAME(0x40u);
    if (mode == 0u) {
        GT_LOCAL(u32, current, 0u);
        GT_LOCAL(u32, field, 4u);
        GT_LOCAL(u32, made, 8u);
        mWidget_holder_from(game, address_of(current), handed);
        const Ptr<Object_0896DFCC_object> object = checked_054(game.rt, game.ctx, current, object_name);
        const u32 value = object->f90;
        field = value;
        func_08A0FD28(game, address_of(made), address_of(field));
        move_into_054(game.rt, game.ctx, out, address_of(made));
        return gt_core_holder_destroy(game, &current);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, current, 0xCu);
    GT_LOCAL(u32, made, 0x10u);
    mWidget_holder_from(game, address_of(current), handed);
    Ptr<Object_0896DFCC_object_v2> object = checked_054(game.rt, game.ctx, current, object_name);
    func_089B8BA0(game, address_of(object->f84));
    const u32 armed = source->holder;
    if (armed != 0u) {
        mActor_holder_from_2(game, address_of(made), source);
        object = checked_054(game.rt, game.ctx, current, object_name);
        func_089B8F30(game, address_of(object->f84), made);
        gt_core_holder_destroy(game, &made);
    }
    return gt_core_holder_destroy(game, &current);
}

// Property accessor on the current object (from a1). Mode (a2) 0: stores into the holder a0 an array of its four numbers.
// Mode 1: reads an array from a3 and, if it has four elements, sets the four numbers from them.
GT_FUNCTION(0x0896E614u, mWidget_pack_pad, Word, (Game &game, u32 out, Ptr<Object_0880B184_2> handed, u32 mode, Ptr<Object_0881E0AC_3> source)) {
    constexpr u32 object_name = text_08CA2880;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, current, 0x10u);
    GT_LOCAL(u32, array, 0x24u);
    mWidget_holder_from(game, address_of(current), handed);
    if (mode == 0u) {
        const Ptr<Object_08808D54> object = checked_054(game.rt, game.ctx, current, object_name);
        get_padding(game, object, frame.at(0x14u), &local_18, &local_1C, &local_20);
        ArrayObject_make(game, &array, 4u);
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 number = frame.at(0xCu - i * 4u);
            const u32 value = word(game, frame.at(0x14u + i * 4u));
            const u32 element = word(game, array + 0x14u) + i * 4u;
            adhoc_new_integer_object(game, number, value);
            move_into_054(game.rt, game.ctx, element, number);
        }
        if (out != address_of(array)) gt_core_holder_reset(game, out, array);
        gt_core_holder_destroy(game, &array);
    } else if (mode == 1u) {
        hArray_holder_from(game, &array, source);
        const Ptr<Object_0896E614_vector> vector = checked_054(game.rt, game.ctx, array, text_08CA2ADC);
        const u32 begin = vector->begin;
        const u32 end = vector->end;
        if ((signed_of(end - begin) >> 2) == 4) {
            const Ptr<Object_08808D54> object = checked_054(game.rt, game.ctx, current, object_name);
            u32 numbers[4];
            for (u32 i = 0u; i < 4u; ++i) {
                const Ptr<u32> data = word(game, array + 0x14u);
                const u32 element = checked_054(game.rt, game.ctx, data[i], text_08CA2878);
                numbers[i] = call_virtual(game, element, 0x3Cu, {element}).v0;
            }
            set_padding(game, object, numbers[0], numbers[1], numbers[2], numbers[3]);
        }
        gt_core_holder_destroy(game, &array);
    }
    return gt_core_holder_destroy(game, &current);
}

// When bit 2 of self+0x60 is set, calls the method found under the name at 0x08CA2B3C with the arguments (a1, a2, self) and
// returns the number it gives (virtual +0x3C of the result), else 0.
GT_FUNCTION(0x0896FC0Cu, mWidget_call_named_method_with_self, Word, (Game &game, Ptr<mWidget> self, u32 first, u32 second)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_10, 0x10u);
    if ((self->event_flags & 0x4u) == 0u) {
        return 0u;
    }
    GT_LOCAL(u32, method, 0x1Cu);
    GT_LOCAL(Object_08A69B3C, name, 0x18u);
    GT_LOCAL(u32, answer, 0x20u);
    const u32 arguments = frame.at(0x24u);
    Holder_make_empty(game, address_of(method));
    Symbol_from_text(game, &name, text_08CA2B3C);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), address_of(method), address_of(name));
    Symbol_release(game, &name.symbol);
    if (method == 0u) {
        gt_core_holder_destroy(game, &method);
        return 0u;
    }
    Holder_make_empty(game, address_of(answer));
    for (u32 i = 0u; i < 3u; ++i) Holder_make_empty(game, arguments + i * 4u);

    local_10 = first;
    Holder_copy_2(game, frame.at(0x14u), address_of(local_10));
    move_into_054(game.rt, game.ctx, arguments, frame.at(0x14u));
    local_8 = second;
    Holder_copy_2(game, frame.at(0xCu), address_of(local_8));
    move_into_054(game.rt, game.ctx, arguments + 4u, frame.at(0xCu));
    local_0 = self;
    Holder_copy_2(game, frame.at(4u), address_of(local_0));
    move_into_054(game.rt, game.ctx, arguments + 8u, frame.at(4u));

    const u32 callee = checked_054(game.rt, game.ctx, method, text_08CA2878);
    call_virtual(game, callee, 0xCCu, {callee, address_of(answer), 3u, arguments});
    const u32 returned = answer;
    u32 result = 0u;
    if (returned != 0u) result = call_virtual(game, returned, 0x3Cu, {returned}).v0;
    for (u32 i = 3u; i-- > 0u;) gt_core_holder_destroy(game, arguments + i * 4u);
    gt_core_holder_destroy(game, &answer);
    gt_core_holder_destroy(game, &method);
    return result;
}

} // namespace gt::game
