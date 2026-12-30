// Structured rewrites of functions from 0894106C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0894106C {

using namespace gt::game::structured;

namespace {

// Add and subtract with the PSP's default NaN (0x7FC00000) for inf - inf.
static float add_zr451(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return float_of(0x7FC00000u);
    return a + b;
}
static float sub_zr451(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return float_of(0x7FC00000u);
    return a - b;
}

} // namespace

} // namespace st_0894106C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0894106C;

// Per-frame car update. Places the body, updates the four wheels' records and transforms, re-derives the axes and
// the angles, then saves the state.
GT_FUNCTION(0x0894106Cu, place_at_pose, Void, (Game &game, Ptr<Car> self, u32 second, u32 first_word, u32 second_word, u32 mode, float start_x, float start_y, float z, float angle)) {
    float x = start_x, y = start_y;
    GT_FRAME(0xB0u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const Ptr<World> world = self->world;
    const Ptr<CarState> state = self->state;
    const Ptr<CarRecord> spec = self->record;
    const u32 placement = frame.at(8u);
    reset_surface_query_record(game, placement);
    float offset = 0.0f;
    if (mode == 2u) {
        offset = spec->x_position;
    } else if (mode == 1u) {
        offset = -spec->x_shift;
    }
    if (mode == 1u || mode == 2u) {
        // move the start point by `offset` along the heading
        compute_sine_cosine(game, address_of(local_0), &local_4, angle);
        x = add_zr451(x, psp_mul(offset, local_0));
        y = sub_zr451(y, psp_mul(offset, local_4));
    }
    put_float(game, frame.at(0xCu), z);
    put_float(game, frame.at(0x10u), -y);
    put(game, frame.at(0x38u), first_word);
    put(game, frame.at(0x3Cu), second_word);
    put_float(game, placement, x);
    const Ptr<Object_088AF0B0> listener = world->listener;
    if (listener != 0u) call_virtual(game, listener, 8u, {listener, placement});
    const float height = float_at(game, frame.at(0x14u));
    state->position[0u] = x;
    state->first_wheel_surface = word(game, frame.at(0x38u));
    state->second_wheel_surface = word(game, frame.at(0x3Cu));
    state->position[1u] = y;
    state->euler[2u] = angle;
    state->euler[0u] = 0.0f;
    state->position[2u] = add_zr451(height, spec->roll_height);
    state->euler[1u] = 0.0f;
    put(game, frame.at(0x40u), state + 0x6FCu);
    put(game, frame.at(0x54u), state + 0x1Cu);
    put(game, frame.at(0x50u), state + 0x28u);
    put(game, frame.at(0x4Cu), state + 0x34u);
    put(game, frame.at(0x48u), state + 0x700u);
    put(game, frame.at(0x44u), state + 0x704u);
    compute_rotation_axes(game, address_of(state->forward), address_of(state->right), state + 0x34u, address_of(state->euler[0u]), address_of(state->euler[1u]),
                  address_of(state->euler[2u]));
    compute_wheel_offsets(game, self);
    u32 flagged_count = 0u;
    u32 low_bit_count = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_0894106C_record> wheel = get_indexed_state_member(game, self, index);
        const Ptr<Object_08954618> transform = func_0893C780(game, self, index);
        const float wheel_y = add_zr451(state->position[1u], wheel->f4);
        const float wheel_z = add_zr451(state->position[2u], wheel->f8);
        const float wheel_x = add_zr451(state->position[0u], wheel->f0);
        transform->wheel_z = wheel_z;
        transform->wheel_x = wheel_x;
        transform->wheel_y = -wheel_y;
        transform->f30 = state->first_wheel_surface;
        transform->f34 = state->second_wheel_surface;
        const Ptr<Object_088AF0B0> object = world->listener;
        if (object != 0u) call_virtual(game, object, 8u, {object, transform});
        wheel->fD0 = 1.0f;
        if (transform->f2C != 0u) {
            wheel->fED = 0u;
            wheel->fBC = add_zr451(height, wheel->f8);
            wheel->fE9 = 0u;
            wheel->fEA = 0u;
            wheel->fEB = 0u;
            wheel->fEC = 0u;
        } else {
            wheel->fBC = transform->fC;
            wheel->fE9 = get_effective_kind(game, transform);
            wheel->fEA = transform->f2E;
            wheel->fEB = transform->flags;
            low_bit_count += transform->flags & 1u;
            if (func_08954670(game, transform) == 0u) {
                wheel->fED = 0u;
            } else {
                ++flagged_count;
                wheel->fED = 1u;
            }
            const u32 ground = func_08954688(game, transform, wheel->fE9);
            wheel->fEC = ground == 0u ? 1u : 0u;
        }
    }
    state->grounded_count = flagged_count;
    state->state_flags &= ~0x10u;
    state->flagged_count = low_bit_count;
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_0894106C_record_v2> wheel = get_indexed_state_member(game, self, index);
        const u32 axle = index >> 1;
        const float across = add_zr451(spec->axle_track[axle] * 0.5f, spec->axles[axle].maximum);
        wheel->f10C = 0u;
        wheel->f58 = across;
        wheel->f54 = across;
        wheel->fCC = gt::bits(spec->axles[axle].spring_rates[0u]);
        wheel->f10 = func_0894E9B4(game, spec, index, 0.0f);
        wheel->f14 = 0u;
        wheel->f18 = 0u;
        if (func_0894E714(game) == 2u) {
            wheel->f18 = 0u;
            wheel->f14 = gt::bits(wheel->f10);
        }
        wheel->f1C = interpolate_indexed_value(game, spec, index, 0.0f, 0.0f);
        wheel->fC = get_wheel_lateral_offset(game, spec, index, 0.0f, 0.0f);
    }
    update_ground_height_and_tilt(game, self);
    const float base_angle = float_of(state->ground_pitch[0u]);
    state->euler[0u] = base_angle;
    gt::bits(state->euler[1u]) = gt::bits(state->ground_roll);
    const float span = sub_zr451(spec->axle_heights[0u], spec->axle_heights[1u]);
    const float tilted_angle = add_zr451(base_angle, compute_arctangent2(game, span, spec->wheel_base));
    state->euler[0u] = tilted_angle;
    compute_rotation_axes(game, word(game, frame.at(0x54u)), word(game, frame.at(0x50u)), word(game, frame.at(0x4Cu)), word(game, frame.at(0x40u)),
                  word(game, frame.at(0x48u)), word(game, frame.at(0x44u)));
    const float rise = spec->roll_height / state->up.z;
    state->position[2u] = add_zr451(state->ground_height, rise);
    compute_wheel_offsets(game, self);
    state->f770 = state->first_wheel_surface;
    state->f774 = state->second_wheel_surface;
    state->x = state->ground_x;
    state->y = state->ground_y;
    state->z = state->ground_height;
    if (state->balance_mode != 4)
        cycle_entry_counter(game, self->world, state->slot_state[0u]);
}

// Passes three scale calls for the object (a0) and x (f12): 0x08947B98 gives a limit, 0x08947B50 takes -x and
// 0x08947B44 takes the excess of the limit over x (0 when the limit is below x). f0 is x, lowered to the limit when below it.
GT_FUNCTION(0x08947C04u, draw_from_stored_level, Float, (Game &game, Ptr<Car> self, float x)) {
    GT_FRAME(0x20u);
    const float limit = func_08947B98(game, self);
    add_to_feedback_level(game, self, -x);
    float excess = 0.0f;
    if (limit < x) {
        x = x - (x - limit);
    } else {
        excess = limit - x;
    }
    func_08947B44(game, self, excess);
    return x;
}

// Returns 2 when a0 is 2, 4 when a0 is 4 and 0 otherwise.
GT_FUNCTION(0x0894D2C0u, keep_two_or_four, Word, (Game &, u32 value)) {
    u32 result = 2u;
    if (value != 2u) result = value == 4u ? 4u : 0u;
    return result;
}

} // namespace gt::game
