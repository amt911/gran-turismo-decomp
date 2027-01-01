// Structured rewrites of functions from 0890B218 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds the 0x18-byte settings object and writes it to out[0]; out[1] gets the address of the guarded static at 0x08D769D8,
// which the first caller through the guard byte at 0x08D769D0 initialises.
static u32 make_settings_746(Game &game, u32 out) {
    u32 result = 0u;
    constexpr u32 guard = &g_08D769D0;
    constexpr u32 shared_static = &g_08D769D8;
    GT_FRAME(0x10u);
    const u32 settings = static_cast<u32>(operator_new(game, 0x18u));
    put8(game, settings + 4u, 1u);
    put(game, settings, 0u);
    put(game, settings + 0x14u, 0x3CBF258Cu);
    put(game, settings + 8u, methods_08CC57B0);
    put(game, settings + 0xCu, 0x40333333u);   // 2.8f
    put(game, settings + 0x10u, 0x461C4000u);  // 10000.0f
    put(game, out, settings);
    const s32 initialised = s8_at(game, guard);
    result = static_cast<u32>(initialised);
    if (initialised == 0 && (result = static_cast<u32>(cxa_guard_acquire(game, guard))) != 0u) {
        put(game, shared_static, methods_08CC5660);
        result = static_cast<u32>(cxa_guard_release(game, guard));
    }
    put(game, out + 4u, shared_static);
    return result;
}

// Runs 0x08910C84 on the object, then releases the shared pointers of its 8-byte slots from +0x18 down to +0x10
// (control block at +4 of each slot).
static void release_slots_746(Game &game, u32 object) {
    GT_FRAME(0x20u);
    const u32 first = object + 0x10u;
    u32 slot = object + 0x18u;
    release_shared_reference(game, object);
    if (first == 0u) return;
    while (slot != first) {
        slot -= 8u;
        release_block(game, word(game, slot + 4u));
    }
}

// Creates the default settings object for out (a0): out[0] = the object, out[1] = the address of the guarded static.
GT_FUNCTION(0x0890B218u, create_default_settings, Word, (Game &game, Ptr<Object_0890AFC0> out)) {
    return make_settings_746(game, out);
}

// Creates the default settings object for out (a0): out[0] = the object, out[1] = the address of the guarded static.
GT_FUNCTION(0x0890B2F4u, create_default_settings_2, Word, (Game &game, Ptr<Object_0890AFC0> out)) {
    return make_settings_746(game, out);
}

// Forwards to 0x0890B504 with (1, 0xFFFF).
GT_FUNCTION(0x0890B554u, func_0890B554, Word, (Game &game)) {
    return init_or_destroy_global_object(game, 1u, 0xFFFFu);
}

// Forwards to 0x0890B504 with (0, 0xFFFF).
GT_FUNCTION(0x0890B560u, func_0890B560, Word, (Game &game)) {
    return init_or_destroy_global_object(game, 0u, 0xFFFFu);
}

// Forwards its two arguments to 0x0890E41C with a third argument of 0.
GT_FUNCTION(0x0890E75Cu, func_0890E75C, Word, (Game &game, Ptr<Object_0887C894> self, u32 mode)) {
    return set_up_lit_render_pass(game, self, mode, 0u);
}

// Forwards to 0x0890E764 with (1, 0xFFFF).
GT_FUNCTION(0x0890E7D0u, func_0890E7D0, Word, (Game &game)) {
    return construct_static_records(game, 1u, 0xFFFFu);
}

// If object (a0) holds something at +8, passes it to 0x08ABC584, clears the shared pointer at +0/+4 and releases it;
// the final destroy (virtual +0xC) is a tail call.
GT_FUNCTION(0x0890EFC0u, release_held_shared_block, Void, (Game &game, Ptr<Object_0890EFC0> object)) {
    Ptr<Object_0890EFC0_block> block = 0u;
    {
        GT_FRAME(0x10u);
        const u32 held = object->held;
        if (held == 0u) return;
        object->held = 0u;
        release_held_sound(game, held);
        block = object->f4;
        object->f0 = 0u;
        object->f4 = 0u;
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const Ptr<Object_0890EFC0_vtable> vtable = block->vtable;
    call_address(game, vtable->release_method, {block});
}

// Empties the object (a0) through 0x08910C84 and releases the shared pointers of its slots.
GT_FUNCTION(0x08910D2Cu, clear_and_release_slots, Void, (Game &game, Ptr<Object_08910C84> object)) {
    release_slots_746(game, object);
}

// Empties the object (a0) through 0x08910C84 and releases the shared pointers of its slots.
GT_FUNCTION(0x08910DF4u, clear_and_release_slots_2, Void, (Game &game, Ptr<Object_08910C84> object)) {
    release_slots_746(game, object);
}

// Smoother step on a0: {value, last, output, previous output, factor, step count}. The first two steps copy the value;
// later ones blend from the last value by the factor. The step count saturates at 2.
GT_FUNCTION(0x08911044u, update_smoothed_value, Void, (Game &game, Ptr<Object_08911044> smoother)) {
    const u32 steps = smoother->steps;
    const u32 value = bits(smoother->f0);
    if (steps < 2u) {
        bits(smoother->level) = value;
        smoother->fC = value;
    } else {
        const float last = smoother->last_value;
        const float factor = smoother->factor;
        const u32 output = bits(smoother->level);
        smoother->fC = output;
        smoother->level = last + psp_mul(float_of(value) - last, factor);
    }
    bits(smoother->last_value) = value;
    const u32 next = steps + 1u;
    smoother->steps = next < 3u ? next : 2u;
}

// Forwards to 0x089112C8 with (0, 0xFFFF).
GT_FUNCTION(0x0891152Cu, func_0891152C, Word, (Game &game)) {
    return init_or_destroy_static_tables(game, 0u, 0xFFFFu);
}

// Forwards to 0x089112C8 with (1, 0xFFFF).
GT_FUNCTION(0x08911538u, func_08911538, Word, (Game &game)) {
    return init_or_destroy_static_tables(game, 1u, 0xFFFFu);
}

} // namespace gt::game
