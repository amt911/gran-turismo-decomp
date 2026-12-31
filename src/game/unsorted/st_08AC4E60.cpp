// Structured rewrites of functions from 08AC4E60 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CFF.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets up the timer state of self (a0): locks self+8, clears +0x25A0 and +0x25AC, and stores at +0x25A8 the period
// 1/limit when limit (f12) is above 1/64, else 64.0; then unlocks self+8.
GT_FUNCTION(0x08AC4E60u, start_fade_in, Void, (Game &game, Ptr<Object_08AC4E60> self, float limit)) {
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, self + 8u);
    const float scale = (float_of(0x3C800000u) < limit) ? 1.0f / limit : 64.0f;
    self->f25A0 = 0u;
    self->fade_scale = scale;
    self->f25AC = 0u;
    frame.close();
    gt_libc_page_heap_heap_unlock(game, self + 8u);
}

// Tail-calls 0x08AC4ED4 with a0 = a1 when a1 is non-zero; otherwise returns immediately.
GT_FUNCTION(0x08AC4F80u, func_08AC4F80, Void, (Game &game, Ptr<u32>, Ptr<Object_08AC4ED4> value, float duration)) {
    if (value == 0u) return;
    start_fade_out(game, value, duration);
}

// If a1 (v0) is non-zero, tail-calls 0x08AC4F98(a1, low byte of a2).
GT_FUNCTION(0x08AC4FF4u, Class_08CD66B8_set_flag_if_present, Word, (Game &game, Ptr<u32>, Ptr<Object_08AC4F98> object, u32 a2)) {
    if (object == 0u) return object;
    return set_flag_unless_fading_out(game, object, a2 & 0xFFu);
}

// When a1 is non-zero: calls 0x08AC5014(a1), heap_lock(0x08CFFCCC), 0x08AC653C(a1), 0x08B2B800(0x08CFFCF4, a1),
// then unlocks 0x08CFFCCC; a zero a1 returns at once.
GT_FUNCTION(0x08AC6590u, Class_08CD66B8_destroy_pooled_object, Void, (Game &game, Ptr<u32>, Ptr<Object_08AC4ED4> value)) {
    GT_FRAME(0x10u);
    if (value == 0u) return;
    release_pending_thread(game, value);
    gt_libc_page_heap_heap_lock(game, &g_mp3_pool_lock);
    tear_down_pooled_object(game, value);
    push_node_onto_pool_free_list(game, &g_mp3_pool, pointer_cast<Object_08B2B800_1>(value));
    frame.close();
    gt_libc_page_heap_heap_unlock(game, &g_mp3_pool_lock);
}

// Stores at self+0x5A4 (a0) the integer part of f12 multiplied by 11250.0.
GT_FUNCTION(0x08AC69F4u, set_value_scaled_by_11250, Void, (Game &game, Ptr<Object_08AC69F4> self, float unscaled_value)) {
    const float scaled = unscaled_value * float_of(0x472C4400u);
    self->scaled_value = static_cast<u32>(gt::trunc_word(scaled));
}

// Tail-calls 0x08AC6C60(1, 0xFFFF).
GT_FUNCTION(0x08AC6D20u, func_08AC6D20, Word, (Game &game)) {
    return manage_global_entry_table(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AC6C60(0, 0xFFFF).
GT_FUNCTION(0x08AC6D2Cu, func_08AC6D2C, Word, (Game &game)) {
    return manage_global_entry_table(game, 0u, 0xFFFFu);
}

// Sets up the timer state of self (a0): locks self+8, clears +0x558 and +0x560, and stores at +0x55C the period
// 1/limit when limit (f12) is above 1/64, else 64.0; then unlocks self+8.
GT_FUNCTION(0x08AC75F8u, start_fade_in_2, Void, (Game &game, Ptr<Object_08AC69F4> self, float limit)) {
    GT_FRAME(0x20u);
    RecursiveLock_acquire(game, address_of(self->lock));
    const float scale = (float_of(0x3C800000u) < limit) ? 1.0f / limit : 64.0f;
    put(game, self + 0x558u, 0u);
    put_float(game, self + 0x55Cu, scale);
    put(game, self + 0x560u, 0u);
    frame.close();
    RecursiveLock_release(game, address_of(self->lock));
}

// If a1 (v0) is non-zero, tail-calls 0x08AC766C(a1, low byte of a2).
GT_FUNCTION(0x08AC76C8u, Class_08CD6740_set_flag_if_present, Word, (Game &game, Ptr<Object_08AC6A10>, Ptr<Object_08AC766C> object, u32 a2)) {
    if (object == 0u) return object;
    return set_flag_unless_fading_out_2(game, object, a2 & 0xFFu);
}

// Tail-calls 0x08AC76E8 with a0 = a1 when a1 is non-zero; otherwise returns immediately.
GT_FUNCTION(0x08AC7798u, func_08AC7798, Void, (Game &game, Ptr<Object_08AC6A10>, Ptr<Object_08AC766C> value, float duration)) {
    if (value == 0u) return;
    start_fade_out_2(game, value, duration);
}

} // namespace gt::game
