// Functions that share the helpers of this file.
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

static float ordered_mul(float a, float b) { return std::isnan(a) ? a + a : psp_mul(a, b); }
static float ordered_add(float a, float b) { return std::isnan(a) ? a + a : a + b; }

} // namespace

// Computes the float at state + 0x684 and the pair at state + 0x688 of a car object from its state (+8) and tables (+0xC),
// then ends in func_089582AC with the common factor of the pair.
GT_FUNCTION(0x089572C4u, func_089572C4, Void, (Game &game, u32 object)) {
    float scale;
    {
        Frame frame(game, 0x40u);
        const u32 state = word(game, object + 8u);
        const u32 base = word(game, object);
        const u32 table = word(game, object + 0xCu);
        const u32 params = base + 0x37Cu;
        func_0895549C(game, object);
        const float x_part = ordered_mul(float_at(game, state + 0x6CCu), float_at(game, state + 0x34u));
        const float y_part = ordered_mul(float_at(game, state + 0x6D0u), float_at(game, state + 0x38u));
        const float z_factor = float_at(game, state + 0x6D4u);
        const float z_value = float_at(game, state + 0x3Cu);
        const float speed = float_at(game, state + 0x6C4u);
        const float ratio = float_at(game, state + 0x67Cu);
        const float dot = ordered_add(ordered_add(x_part, y_part), ordered_mul(z_factor, z_value));
        put_float(game, state + 0x680u, ratio);
        const float speed_squared = ordered_mul(speed, speed);
        const float rest = 1.0f - ratio;
        float slip = func_08B4A430(game, dot, speed);
        const float low_gain = float_at(game, params + 4u);
        const float table_gain = float_at(game, table + 0x1400u);
        const u32 kind = u8_at(game, table + 0x52u);
        const float gain = ordered_add(low_gain, ordered_mul(1.0f - low_gain, rest));
        // gain first: with two NaNs the original keeps the gain's
        float force = ordered_mul(ordered_mul(gain, speed_squared), table_gain);
        if (kind == 8u) force = ordered_mul(force, func_08954AB8(game, object));
        if (0.0f <= float_at(game, state + 0x6C4u)) force = -force;
        put_float(game, state + 0x684u, force);
        const bool negative = slip < 0.0f;
        const float base_grip = float_at(game, params + 8u);
        float grip = ordered_add(base_grip, ordered_mul(rest, 1.0f - base_grip));
        if (negative) slip = -slip;
        const float limit = float_of(0x3E32B8C2u);
        if (limit < slip) {
            grip = 0.0f;
        } else {
            const float width = float_of(0x3DB2B8C2u);
            if (width < slip) grip = ordered_mul(grip, (limit - slip) / width);
        }
        scale = ordered_mul(grip, speed_squared);
        for (u32 i = 0u; i < 2u; ++i) {
            put_float(game, state + 0x688u + i * 4u, ordered_mul(scale, float_at(game, table + 0x1404u + i * 4u)));
        }
    }
    func_089582AC(game, object, scale);
}

// When the flag at +0x48 is set: replaces the reference at +0x44 by the one at +0x10, clears the flag, asks the virtual at slot +8 and,
// if it answers zero, drops the reference at +0x10. All under the lock at self + 0x18. Returns the unlock's result, or 0 with no flag.
GT_FUNCTION(0x08961784u, func_08961784, Word, (Game &game, u32 self)) {
    if (u8_at(game, self + 0x48u) == 0u) return 0u;
    const u32 lock = self + 0x18u;
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, lock);
        put(game, self + 0x40u, word(game, self + 0x0Cu));
        const u32 next = word(game, self + 0x10u);
        const u32 slot = self + 0x44u;
        if (next != word(game, slot)) {
            retain_block(game, next);
            release_block(game, word(game, slot));
            put(game, slot, next);
        }
        put8(game, self + 0x48u, 0u);
        if (call_virtual(game, self, 8u, {self}).v0 == 0u) {
            const u32 held = word(game, self + 0x10u);
            put(game, self + 0x0Cu, 0u);
            put(game, self + 0x10u, 0u);
            release_block(game, held);
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

} // namespace gt::game
