// Structured rewrites of functions from 08A37928 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A37928 {

using namespace gt::game::structured;

namespace {

// Drops the reference to the temporary string whose characters are at `data` (its header is 0xC bytes before them).
static void release_text_364(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;  // the shared empty string
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

// The common start of a screen's set-up: virtual +0x108 with the text built from `name`, then a new object at self+0x38.
static void open_screen_364(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 name) {
    const u32 handler = word(rt, word(rt, self) + 0x108u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, name, frame.at(1u)});
    call_pointer(rt, ctx, handler, {self, text});
    release_text_364(rt, ctx, word(rt, text), frame.at(0u));
    const u32 object = call(rt, ctx, 0x08A76A94u);
    if (object != 0u) call(rt, ctx, guest::object_retain_weak, {object});
    const u32 previous = word(rt, self + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, object);
}

} // namespace

} // namespace st_08A37928
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A37928;

// Destructor: deletes the member at +0x18 through its vtable slot 0 (with the word at +0x14), runs the base destructor
// 0x08A780B0 and tail-calls 0x08A5BC54(self, 0x1C, 4).
GT_FUNCTION(0x08A37928u, mRecorder_destroy_and_free, Void, (Game &game, Ptr<mRecorder> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mRecorder;
        const Ptr<Object_08C1B394> member = self->f18;
        if (member != 0u) {
            const Ptr<u32> table = member->method_table;
            call_pointer(game, *table, {member, self->f14});
            self->f18 = 0u;
            self->f14 = 0u;
        }
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// Sets up the screen `self`: opens it with the name at 0x08CAD1C4, then registers its handlers.
GT_FUNCTION(0x08A37998u, mRecorder_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    open_screen_364(game.rt, game.ctx, frame, self, text_08CAD1C4);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A37C7Cu);
    register_native_method(game, self, text_08CAD1D0, 0x08A37634u);
    register_native_method(game, self, text_08CAD1D8, 0x08A3763Cu);
    register_native_method(game, self, text_08CAD1E0, 0x08A37644u);
    return register_native_method(game, self, text_08CAD1E8, 0x08A3764Cu);
}

// Passes the result of 0x08A37DD0(0), by address, to 0x08A76AB4 on `self`.
GT_FUNCTION(0x08A37E90u, copy_shared_instance, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), get_or_reset_shared_instance(game, 0u));
    Holder_copy(game, self, frame.at(0u));
}

// Passes the result of 0x08A37DD0(0), by address, to 0x08A76AB4 on `self`.
GT_FUNCTION(0x08A37EE8u, assign_shared_instance, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), get_or_reset_shared_instance(game, 0u));
    return Holder_copy(game, self, frame.at(0u));
}

// Destructor: sets the vtable 0x08CD16E0, calls 0x08A37DD0(1) and tail-calls the base destructor 0x08A780B0.
GT_FUNCTION(0x08A380F0u, mRandom_destroy, Word, (Game &game, Ptr<mRandom> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mRandom;
        get_or_reset_shared_instance(game, 1u);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Deleting destructor: as 0x08A380F0, then tail-calls 0x08A5BC54(self, 0x9DC, 4).
GT_FUNCTION(0x08A38128u, mRandom_destroy_and_free, Void, (Game &game, Ptr<mRandom> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mRandom;
        get_or_reset_shared_instance(game, 1u);
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// Stores two floats at +0x14 / +0x18, runs 0x08A38D28(self, 0) and keeps the float of 0x08A38BE0(self) at +0x2C.
GT_FUNCTION(0x08A38F98u, set_range, Void, (Game &game, Ptr<Object_08A38BE0> self, float from, float second)) {
    GT_FRAME(0x10u);
    self->base = from;
    self->span = second;
    update_progress_time_estimate(game, self, 0.0f);
    self->displayed_progress.z_position = get_progress_ratio(game, self);
}

// (out string, -, count, source pointer): for a positive count hands the source's virtual +0x54 float to 0x08A38D28 on
// the looked-up object; otherwise formats that object's float at +0x20 into `out`.
GT_FUNCTION(0x08A395B4u, mProgress_value, Word, (Game &game, u32 out, u32 object_reference, s32 count, Ptr<Object_08A395B4_3> source)) {
    GT_FRAME(0x20u);
    if (count > 0) {
        GT_LOCAL(u32, holder, 8u);
        mProgress_holder_from_2(game, &holder, object_reference);
        const Ptr<Object_08A38BE0> target = holder;
        if (target == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A395B4_object> object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 getter = object->method_table->f54;
        low_word_before(game, getter);
        const float value = call_pointer(game, getter, {object}).f0;
        update_progress_time_estimate(game, target, value);
        return gt_core_holder_destroy(game, &holder);
    }
    GT_LOCAL(u32, holder, 0u);
    mProgress_holder_from_2(game, &holder, object_reference);
    const Ptr<Object_08A395B4_target> target = holder;
    if (target == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, text, 4u);
    adhoc_new_float_object(game, address_of(text), target->f20);
    const u32 formatted = text;
    if (out != address_of(text)) gt_core_holder_reset(game, out, formatted);
    gt_core_holder_destroy(game, &text);
    return gt_core_holder_destroy(game, &holder);
}

// Sets up the screen `self`: opens it with the name at 0x08CAD378, then registers its handlers.
GT_FUNCTION(0x08A3972Cu, mProgress_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    open_screen_364(game.rt, game.ctx, frame, self, text_08CAD378);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A3948Cu);
    register_native_method(game, self, text_08CAD3C8, 0x08A392C8u);
    register_attribute(game, self, text_08CAD3D4, 0x08A394CCu, 0x08A394CCu);
    register_attribute(game, self, text_08CAD3DC, 0x08A395B4u, 0x08A395B4u);
    register_native_method(game, self, text_08CAD3E4, 0x08A3927Cu);
    register_native_method(game, self, text_08CAD3F0, 0x08A396A4u);
    return register_native_method(game, self, text_08CAD400, 0x08A39230u);
}

// Sets up the screen `self`: opens it with the name at 0x08CAD480, then registers its handlers.
GT_FUNCTION(0x08A39FA4u, mPipe_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    open_screen_364(game.rt, game.ctx, frame, self, text_08CAD480);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A39D6Cu);
    register_native_method(game, self, text_08CAD4B4, 0x08A39C4Cu);
    register_native_method(game, self, text_08CAD4BC, 0x08A3A1F8u);
    register_native_method(game, self, text_08CAD4C0, 0x08A3A0F0u);
    return register_native_method(game, self, text_08CAD4C4, 0x08A39B70u);
}

// (self, flag): stores the flag byte at +0x2C and, if there is an object at +0x18, passes the flag on to it.
GT_FUNCTION(0x08A3A4A0u, set_paused_2, Void, (Game &game, Ptr<Object_08A3A4A0> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_08ABCBEC> object = self->f18;
    self->f2C = flag;
    if (object != 0u) forward_flag_to_object(game, object, flag);
}

// (self, a, b, flag byte, scale): if +0x14 is set, updates the float at +0x28 through 0x08A3A4CC, then starts with it
// (0x08ABC9D0, when above zero) or without it (0x08ABC990); the result goes to +0x18 and is returned.
GT_FUNCTION(0x08A3A5BCu, start_playback_with_params, Void, (Game &game, Ptr<mMusic> self, u32 first, u32 second, u32 raw_flag, float scale)) {
    const u32 flag = raw_flag & 0xFFu;
    GT_FRAME(0x30u);
    const Ptr<Object_08ABC92C> source = self->source;
    if (source == 0u) return;
    stop_playback_2(game, self, self->fade_time);
    const float value = self->fade_time;
    u32 result;
    if (0.0f < value) {
        result = forward_values_flag_and_floats(game, pointer_cast<Object_08ABC9D0>(self->source), first, second, flag, value, scale);
    } else {
        result = forward_values_flag_and_scale(game, pointer_cast<Object_08ABC990>(self->source), first, second, flag, scale);
    }
    self->playback_handle = result;
}

} // namespace gt::game
