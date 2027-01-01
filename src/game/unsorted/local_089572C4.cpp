// Functions that share the helpers of this file.
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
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
// then ends in add_amount_for_device_types with the common factor of the pair.
GT_FUNCTION(0x089572C4u, compute_slope_force_and_grip, Void, (Game &game, Ptr<Car> object)) {
    float scale;
    {
        GT_FRAME(0x40u);
        const Ptr<CarState> state = object->state;
        const Ptr<World> base = object->world;
        const Ptr<CarRecord> table = object->record;
        const Ptr<Object_089572C4_params> params = base + 0x37Cu;
        func_0895549C(game, object);
        const float x_part = ordered_mul(state->velocity.velocity[0u], state->up.x);
        const float y_part = ordered_mul(state->velocity.velocity[1u], state->up.y);
        const float z_factor = state->velocity.velocity[2u];
        const float z_value = state->up.z;
        const float speed = state->speed;
        const float ratio = state->first_curve_damping;
        const float dot = ordered_add(ordered_add(x_part, y_part), ordered_mul(z_factor, z_value));
        state->second_curve_damping = ratio;
        const float speed_squared = ordered_mul(speed, speed);
        const float rest = 1.0f - ratio;
        float slip = compute_arctangent2(game, dot, speed);
        const float low_gain = params->low_gain;
        const float table_gain = table->drag_factor;
        const u32 kind = table->layout;
        const float gain = ordered_add(low_gain, ordered_mul(1.0f - low_gain, rest));
        // gain first: with two NaNs the original keeps the gain's
        float force = ordered_mul(ordered_mul(gain, speed_squared), table_gain);
        if (kind == 8u) force = ordered_mul(force, get_state_row_value(game, object));
        if (0.0f <= state->speed) force = -force;
        state->slope_force = force;
        const bool negative = slip < 0.0f;
        const float base_grip = params->base_grip;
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
            state->suspension_offsets[i] = ordered_mul(scale, table->axle_drag[i]);
        }
    }
    add_amount_for_device_types(game, object, scale);
}

// When the flag at +0x48 is set: replaces the reference at +0x44 by the one at +0x10, clears the flag, asks the virtual at slot +8 and,
// if it answers zero, drops the reference at +0x10. All under the lock at self + 0x18. Returns the unlock's result, or 0 with no flag.
GT_FUNCTION(0x08961784u, apply_pending_if_flagged, Word, (Game &game, Ptr<Object_08961784> self)) {
    if (self->f48 == 0u) return 0u;
    const u32 lock = self + 0x18u;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, lock);
        self->applied_value = self->pending_value;
        const u32 next = self->next;
        const Ptr<Object_08961784_slot> slot = address_of(self->f44);
        if (next != slot->f0) {
            retain_block(game, next);
            release_block(game, slot->f0);
            slot->f0 = next;
        }
        self->f48 = 0u;
        if (call_virtual(game, self, 8u, {self}).v0 == 0u) {
            const u32 held = self->next;
            self->pending_value = 0u;
            self->next = 0u;
            release_block(game, held);
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

} // namespace gt::game
