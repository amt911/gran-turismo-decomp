// Structured rewrites of functions from 08AB8D4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Soft knee over several channels: for each channel pointer pair (sources, destinations) and count samples, shapes
// |sample| / threshold through the knee/curve and writes sample / (1 + gain). t0/t1 are the per-element source and
// destination byte steps in elements (scaled by 4 here); f12 = threshold, f13 = knee, f14 = curve.
GT_FUNCTION(0x08AB8D4Cu, func_08AB8D4C, Void,
            (Game &game, u32 sources, u32 destinations, s32 channels, s32 count, u32 a4, u32 a5, float threshold, float knee, float curve)) {
    const u32 source_step = a4 * 4u;
    const u32 destination_step = a5 * 4u;
    if (channels <= 0) return;
    const float inverse_threshold = 1.0f / threshold;
    for (s32 channel = 0; channel != channels; ++channel, sources += 4u, destinations += 4u) {
        u32 source = word(game, sources);
        if (count <= 0) continue;
        u32 destination = word(game, destinations);
        for (s32 index = 0; index != count; ++index) {
            const float sample = float_at(game, source);
            const float over = inverse_threshold * std::fabs(sample) - 1.0f;
            float square = 0.0f;
            float excess = over;
            if (over < 0.0f) {
                excess = 0.0f;
            } else {
                square = over * over;
            }
            const float shaped = curve * square;
            float gain = excess * knee + shaped;
            if (!(gain < excess)) gain = excess;
            source += source_step;
            put_float(game, destination, sample / (gain + 1.0f));
            destination += destination_step;
        }
    }
}

// Constructor: calls 0x08AB94A4(this), installs vtable 0x08CD5F28, clears +0x10..+0x1C and +0x20; v0 = vtable.
GT_FUNCTION(0x08AB92C8u, func_08AB92C8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08AB94A4(game, self);
    put(game, self, 0x08CD5F28u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    return 0x08CD5F28u;
}

// Clears a byte at a2 and words at a3 and t0 when each pointer is non-null.
GT_FUNCTION(0x08AB9ED0u, func_08AB9ED0, Void, (Game &game, u32, u32, u32 byte_ptr, u32 first_ptr, u32 second_ptr)) {
    if (byte_ptr != 0u) put8(game, byte_ptr, 0u);
    if (first_ptr != 0u) put(game, first_ptr, 0u);
    if (second_ptr != 0u) put(game, second_ptr, 0u);
}

// Constructor (a0 = this): vtable 0x08CD5FB8, links the node at +4 in front of the list head at 0x08D77180, calls
// 0x08C3C138(this + 0xC, this, 0x08D70000), stores -1 at +0x18; v0 = -1.
GT_FUNCTION(0x08ABA064u, func_08ABA064, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD5FB8u);
    const u32 node = self + 4u;
    const u32 previous = word(game, 0x08D77180u);
    put(game, node + 4u, self);
    put(game, node, previous);
    put(game, 0x08D77180u, node);
    func_08C3C138(game, self + 0xCu, self);
    put(game, self + 0x18u, 0xFFFFFFFFu);
    return 0xFFFFFFFFu;
}

// a1 points to a node whose +8 holds an object; if non-null, tail-calls the object's virtual slot +0x40(object, node).
GT_FUNCTION(0x08ABA964u, func_08ABA964, Word, (Game &game, u32, u32 a1)) {
    const u32 node = word(game, a1 + 8u);
    if (node == 0u) {
        return 0u;
    }
    const u32 object = word(game, node);
    low_word_before(game, object);
    return call_address(game, word(game, word(game, object) + 0x40u), {object, node}).v0;
}

// a0 = self, a1 = node: locks self + 0x14 (0x08B34888), and if node+0x10 is clear marks it and appends node to the
// self+0x44/0x48 list under the lock (0x08B28BE8); then tail-calls 0x08B34B24(self + 0x14).
GT_FUNCTION(0x08ABAB9Cu, func_08ABAB9C, Word, (Game &game, u32 self, u32 node)) {
    {
        Frame frame(game, 0x10u);
        const u32 lock = self + 0x14u;
        func_08B34888(game, lock);
        if (u8_at(game, node + 0x10u) == 0u) {
            put8(game, node + 0x10u, 1u);
            const u32 last = word(game, self + 0x48u);
            if (last == 0u) {
                put(game, self + 0x44u, node);
            } else {
                put(game, last + 4u, node);
            }
            put(game, self + 0x48u, node);
            func_08B28BE8(game, lock);
        }
    }
    return static_cast<u32>(func_08B34B24(game, self + 0x14u));
}

// If a0 and *a0 are non-null, tail-calls the virtual slot +0x38 of *a0 with (object, holder).
GT_FUNCTION(0x08ABB5F0u, func_08ABB5F0, Void, (Game &game, u32 holder)) {
    if (holder == 0u) return;
    const u32 object = word(game, holder);
    if (object == 0u) {
        return;
    }
    call_address(game, word(game, word(game, object) + 0x38u), {object, holder});
}

} // namespace gt::game
