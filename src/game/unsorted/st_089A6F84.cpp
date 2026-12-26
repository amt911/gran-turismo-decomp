// Structured rewrites of functions from 089A6F84 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x089A6F84u, func_089A6F84, Void, (Game &game, u32 self, u32 value)) {
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, 0x08CF4994u);
        put(game, self + 0x1Cu, value);
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF4994u);
}

// Forwards (a0, a2, a3) to 0x08978080: the second argument is dropped and the last two move down one.
GT_FUNCTION(0x089A890Cu, MRenderContext_sync, Word, (Game &game, u32 a0, u32, u32 a2, u32 a3)) {
    return MUpdateContext_Sync(game, a0, a2, a3);
}

// Tail-calls 0x089A91D4 with (1, 0xFFFF).
GT_FUNCTION(0x089A92F4u, func_089A92F4, Word, (Game &game)) {
    return func_089A91D4(game, 1u, 0xFFFFu);
}

// Tail-calls 0x089A91D4 with (0, 0xFFFF).
GT_FUNCTION(0x089A9300u, func_089A9300, Word, (Game &game)) {
    return func_089A91D4(game, 0u, 0xFFFFu);
}

// Under the mutex 0x08CF4A2C: copies f12 / f13 into the object's floats at +0xE4 / +0xE8 when the byte flags +0xF8 /
// +0xF9 are zero, calls 0x089A8A78(object, +0xE4, +0xE8), resets the channels at +0x74 / +0x80 for the zero flags, and
// writes +0xFA = 1 unless both flags are zero; tail-calls the unlock.
GT_FUNCTION(0x089AA9BCu, func_089AA9BC, Word, (Game &game, u32 object, float x, float y)) {
    Frame frame(game, 0x20u);
    const u32 lock = 0x08CF4A2Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    if (u8_at(game, object + 0xF8u) == 0u) put_float(game, object + 0xE4u, x);
    if (u8_at(game, object + 0xF9u) == 0u) put_float(game, object + 0xE8u, y);
    func_089A8A78(game, object, object + 0xE4u, object + 0xE8u);
    if (u8_at(game, object + 0xF8u) == 0u) {
        const float current_x = float_at(game, object + 0xE4u);
        put(game, object + 0x74u, 0u);
        put(game, object + 0x78u, 0u);
        put_float(game, object + 0x7Cu, current_x);
    }
    if (u8_at(game, object + 0xF9u) == 0u) {
        const float current_y = float_at(game, object + 0xE8u);
        put(game, object + 0x80u, 0u);
        put(game, object + 0x84u, 0u);
        put_float(game, object + 0x88u, current_y);
    }
    const u32 flag_a = u8_at(game, object + 0xF8u);
    const u32 flag_b = u8_at(game, object + 0xF9u);
    put8(game, object + 0xFAu, (flag_a != 0u || flag_b != 0u) ? 1u : 0u);
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Under the mutex 0x08CF4A2C: adds dx (f12) to the float at +0xE4 and dy (f13) to +0xE8 while the byte flags +0xF8 /
// +0xF9 are zero, calls 0x089A8A78(self, +0xE4, +0xE8), copies them into the channels at +0x7C / +0x88 for the zero
// flags, and writes +0xFA = 1 unless both flags are zero; tail-calls the unlock.
GT_FUNCTION(0x089AAA94u, func_089AAA94, Word, (Game &game, u32 self, float dx, float dy)) {
    Frame frame(game, 0x20u);
    const u32 lock = 0x08CF4A2Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    if (u8_at(game, self + 0xF8u) == 0u) put_float(game, self + 0xE4u, float_at(game, self + 0xE4u) + dx);
    if (u8_at(game, self + 0xF9u) == 0u) put_float(game, self + 0xE8u, float_at(game, self + 0xE8u) + dy);
    func_089A8A78(game, self, self + 0xE4u, self + 0xE8u);
    if (u8_at(game, self + 0xF8u) == 0u) {
        put(game, self + 0x74u, 0u);
        put_float(game, self + 0x7Cu, float_at(game, self + 0xE4u));
        put(game, self + 0x78u, 0u);
    }
    if (u8_at(game, self + 0xF9u) == 0u) {
        put(game, self + 0x80u, 0u);
        put_float(game, self + 0x88u, float_at(game, self + 0xE8u));
        put(game, self + 0x84u, 0u);
    }
    const u32 flag_a = u8_at(game, self + 0xF8u);
    const u32 flag_b = u8_at(game, self + 0xF9u);
    put8(game, self + 0xFAu, (flag_a != 0u || flag_b != 0u) ? 1u : 0u);
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Allocates a float object into the stack slot (0x08A87EEC, f12 = 60.0), assigns it to self's holder (0x08A5BAD8) unless
// self is the slot itself, then destroys the slot (0x08A5B9EC).
GT_FUNCTION(0x089ADF28u, func_089ADF28, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0u);
    adhoc_new_float_object(game, slot, 60.0f);
    if (self != slot) gt_core_holder_reset(game, self, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// Only mode 1 (a2) does anything: fills a value object at frame +0 with 0x089AB370, calls 0x089AFF3C(word, value) where the
// value is 0 if holder->+0 is zero else the word of 0x08969244(temp, holder) (destroyed after), then destroys the first.
GT_FUNCTION(0x089AFF8Cu, func_089AFF8C, Word, (Game &game, u32, u32 a1, u32 mode, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 first = frame.at(0u);
    const u32 second = frame.at(4u);
    if (mode != 1u) return 1u;
    func_089AB370(game, first, a1);
    const bool empty = word(game, holder) == 0u;
    if (empty) {
        const u32 object = word(game, first);
        if (object == 0u) gt_core_null_object_check(game);
        func_089AFF3C(game, object, 0u);
    } else {
        func_08969244(game, second, holder);
        const u32 object = word(game, first);
        if (object == 0u) gt_core_null_object_check(game);
        func_089AFF3C(game, object, word(game, second));
        gt_core_holder_destroy(game, second);
    }
    return gt_core_holder_destroy(game, first);
}

} // namespace gt::game
