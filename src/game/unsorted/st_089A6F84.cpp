// Structured rewrites of functions from 089A6F84 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF4.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Locks the page heap mutex (0x08CF4994), stores value into self + 0x1C, then tail-calls the unlock.
GT_FUNCTION(0x089A6F84u, set_second_state, Void, (Game &game, Ptr<mRootTransition> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, data_root_transition_lock);
        self->second_state = value;
    }
    gt_libc_page_heap_heap_unlock(game, data_root_transition_lock);
}

// Forwards to 0x08978080: the second argument is dropped and the last two move down one.
GT_FUNCTION(0x089A890Cu, MRenderContext_sync, Word, (Game &game, u32 out, u32, u32 count, Ptr<Object_08978080_2> slot)) {
    return MUpdateContext_Sync(game, out, count, slot);
}

// Tail-calls 0x089A91D4 with (1, 0xFFFF).
GT_FUNCTION(0x089A92F4u, mRenderContext_enlist_at_start, Word, (Game &game)) {
    return mRenderContext_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x089A91D4 with (0, 0xFFFF).
GT_FUNCTION(0x089A9300u, mRenderContext_enlist_at_end, Word, (Game &game)) {
    return mRenderContext_enlist_class(game, 0u, 0xFFFFu);
}

// Under the mutex 0x08CF4A2C: copies f12 / f13 into the object's floats at +0xE4 / +0xE8 when the byte flags +0xF8 /
// +0xF9 are zero, calls 0x089A8A78(object, +0xE4, +0xE8), resets the channels at +0x74 / +0x80 for the zero flags, and
// writes +0xFA = 1 unless both flags are zero; tail-calls the unlock.
GT_FUNCTION(0x089AA9BCu, mRenderContext_setMousePosition, Word, (Game &game, Ptr<Object_089773D0_2> object, float x, float y)) {
    GT_FRAME(0x20u);
    const u32 lock = data_position_pair_lock;
    gt_libc_page_heap_heap_lock(game, lock);
    if (object->x_lock == 0u) object->mouse_x = x;
    if (object->y_lock == 0u) object->mouse_y = y;
    clamp_point_to_rect(game, pointer_cast<Object_08809BB0_1>(object), address_of(object->mouse_x), address_of(object->mouse_y));
    if (object->x_lock == 0u) {
        const float current_x = object->mouse_x;
        object->f74 = 0u;
        object->f78 = 0u;
        object->current_x = current_x;
    }
    if (object->y_lock == 0u) {
        const float current_y = object->mouse_y;
        object->f80 = 0u;
        object->f84 = 0u;
        object->current_y = current_y;
    }
    const u32 flag_a = object->x_lock;
    const u32 flag_b = object->y_lock;
    object->fFA = (flag_a != 0u || flag_b != 0u) ? 1u : 0u;
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Under the mutex 0x08CF4A2C: adds dx (f12) to the float at +0xE4 and dy (f13) to +0xE8 while the byte flags +0xF8 /
// +0xF9 are zero, calls 0x089A8A78(self, +0xE4, +0xE8), copies them into the channels at +0x7C / +0x88 for the zero
// flags, and writes +0xFA = 1 unless both flags are zero; tail-calls the unlock.
GT_FUNCTION(0x089AAA94u, move_position, Word, (Game &game, Ptr<Object_089773D0_2> self, float dx, float dy)) {
    GT_FRAME(0x20u);
    const u32 lock = data_position_pair_lock;
    gt_libc_page_heap_heap_lock(game, lock);
    if (self->x_lock == 0u) self->mouse_x += dx;
    if (self->y_lock == 0u) self->mouse_y += dy;
    clamp_point_to_rect(game, pointer_cast<Object_08809BB0_1>(self), address_of(self->mouse_x), address_of(self->mouse_y));
    if (self->x_lock == 0u) {
        self->f74 = 0u;
        self->current_x = self->mouse_x;
        self->f78 = 0u;
    }
    if (self->y_lock == 0u) {
        self->f80 = 0u;
        self->current_y = self->mouse_y;
        self->f84 = 0u;
    }
    const u32 flag_a = self->x_lock;
    const u32 flag_b = self->y_lock;
    self->fFA = (flag_a != 0u || flag_b != 0u) ? 1u : 0u;
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Allocates a float object into the stack slot (0x08A87EEC, f12 = 60.0), assigns it to self's holder (0x08A5BAD8) unless
// self is the slot itself, then destroys the slot (0x08A5B9EC).
GT_FUNCTION(0x089ADF28u, mRenderContext_frame_rate, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_float_object(game, address_of(slot), 60.0f);
    if (self != address_of(slot)) gt_core_holder_reset(game, self, slot);
    return gt_core_holder_destroy(game, &slot);
}

// Only mode 1 (a2) does anything: fills a value object at frame +0 with 0x089AB370, calls 0x089AFF3C(word, value) where the
// value is 0 if holder->+0 is zero else the word of 0x08969244(temp, holder) (destroyed after), then destroys the first.
GT_FUNCTION(0x089AFF8Cu, set_focused_widget_from_holder, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_0880B184_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, first, 0u);
    GT_LOCAL(u32, second, 4u);
    if (mode != 1u) return 1u;
    mRenderContext_holder_from(game, &first, source);
    const bool empty = holder->f0 == 0u;
    if (empty) {
        const Ptr<Object_08809BB0_1> object = first;
        if (object == 0u) gt_core_null_object_check(game);
        set_widget_focus_locked(game, object, 0u);
    } else {
        mWidget_holder_from(game, address_of(second), holder);
        const Ptr<Object_08809BB0_1> object = first;
        if (object == 0u) gt_core_null_object_check(game);
        set_widget_focus_locked(game, object, second);
        gt_core_holder_destroy(game, &second);
    }
    return gt_core_holder_destroy(game, &first);
}

} // namespace gt::game
