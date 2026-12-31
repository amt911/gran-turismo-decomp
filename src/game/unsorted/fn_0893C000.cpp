// Functions from 0893C000 on, in address order.
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// normalize_angle_2(const float *angle) -> the angle wrapped into [-pi, pi] (one turn added or taken; beyond
// three half-turns wrap_angle_2 does it).
GT_FUNCTION(0x0893C54Cu, normalize_angle_2, Float, (Game &game, Ptr<float> source_angle)) {
    const float angle = *source_angle;
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    local_0 = angle;
    const float pi = std::bit_cast<float>(0x40490FDBu), two_pi = std::bit_cast<float>(0x40C90FDBu), three_pi = std::bit_cast<float>(0x4116CBE4u);
    bool far = false;
    if (angle < -pi) {
        if (angle < -three_pi) far = true;
        else local_0 = angle + two_pi;
    } else if (pi <= angle) {
        if (three_pi < angle) far = true;
        else local_0 = angle - two_pi;
    }
    if (far) {
        return wrap_angle_2(game, &local_0);
    }
    return local_0;
}

// get_angle_difference(a, b) -> angle(a) - angle(b), wrapped into [-pi, pi) by one turn.
GT_FUNCTION(0x0893C60Cu, get_angle_difference, Float, (Game &game, Ptr<float> minuend, Ptr<float> b)) {
    constexpr float kPi = std::bit_cast<float>(0x40490FDBu);
    constexpr float kTwoPi = std::bit_cast<float>(0x40C90FDBu);
    GT_FRAME(0x20u);
    const float angle_a = normalize_angle_2(game, minuend);
    float difference = angle_a - normalize_angle_2(game, b);
    if (kPi <= difference) {
        difference = difference - kTwoPi;
    } else if (difference < -kPi) {
        difference = difference + kTwoPi;
    }
    return difference;
}

// func_0893C780(this, i) -> &this->array10[i] (stride 0x38).
GT_FUNCTION(0x0893C780u, func_0893C780, Word, (Game &game, Ptr<Car> self, u32 index)) {
    return self->contacts + index * 0x38u;
}

// Fade level and phase for a frame of a timed display.
GT_FUNCTION(0x0893C798u, get_fade_level_and_phase, Float, (Game &game, s32 frames, Ptr<u32> phase, float value)) {
    if (frames >= 0x2D0) {
        value = 0.0f;
        *phase = 0u;
    } else {
        const float left = static_cast<float>(0x2D0 - frames);
        if (frames >= 0x294) {
            value = hot::psp_mul(value, left) / 60.0f;
            *phase = 1u;
        } else if (frames < 0x3C) {
            value = 0.0f;
            *phase = 0u;
        } else {
            *phase = 2u;
        }
    }
    return value;
}

GT_FUNCTION(0x0893C804u, func_0893C804, Void, (Game &)) {
}

// update_wheel_vectors(this): for the four wheels, entry i (kEntryAt) = {v0, v2, -v1} of the three components
// get_combined_slot_value(this, i, j, get_combined_record_offset(this, i)) gives.
GT_FUNCTION(0x0893C968u, update_wheel_vectors, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x40u);
    for (u32 i = 0; i < 4u; ++i) {
        const Ptr<Object_0893C968_entry> entry = func_0893C780(game, self, i);
        const float t = get_combined_record_offset(game, self, i);
        for (u32 j = 0; j < 3u; ++j)
            put(game, frame.at(4u * j), std::bit_cast<u32>(get_combined_slot_value(game, self, i, j, t)));
        entry->f0 = word(game, frame.at(0u));
        entry->f4 = word(game, frame.at(8u));
        entry->f8 = std::bit_cast<u32>(-float_at(game, frame.at(4u)));
    }
}

// 0x0893CBCC (a0 = self): one grip/slip update step. state = self[8], q = self[0xC]. Nothing happens when state[0x69C] is
// zero or func_089557BC(self) answers non-zero. Otherwise compute_wheel_offsets_z(self), update_slot_records_2(self; f12 = state[0x6A8]) and
// state[0x69C] = flag_wheels_below_limit(self, state[0x69C] << 4) & 0xFF run; with a non-zero low nibble of that byte: for i = 0..3
// d_i = q[0x364 + 116 * (i >> 1)] - get_indexed_state_member(self, i)[0xC8] (0 when negative) fill sp[0..0xC]; with a = d0, b = d1,
// c = d2, e = d3, rate = q[0x20]: x = a + (c - a) * rate, y = b + (e - b) * rate, u = (a + b) / 2, w = (c + e) / 2. The
// smaller of x / y (when they differ) goes through compute_arctangent2(x - y; f13 = q[0x1C]) whose answer is added to
// state[0x700], and half of it accumulates; the same with u / w (f13 = q[0x18]) into state[0x6FC]. The sum goes into
// state[0x18] (the whole block is skipped when x and y are both zero, and the u / w half when u and w are both zero).
// Then compute_rotation_axes(state + 0x1C, + 0x28, + 0x34, + 0x6FC, + 0x700, + 0x704), and v = state[0x54] * sum_j
// state[0x6CC + 4j] * state[0x4C + 4j] + state[0x60] * sum_j state[0x6CC + 4j] * state[0x58 + 4j] (j = 0..2) is clamped to
// at most 0 and kept in state[0x6D4] when it is above the old value. v0 = state + 0xC (the loop's leftover pointer) on
// every path that reaches the tail; the two early exits leave 0 and the first call's answer.
GT_FUNCTION(0x0893CBCCu, update_tilt_from_wheel_gaps, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x60u);
    const Ptr<Object_0893CBCC_state> state = pointer_cast<Object_0893CBCC_state>(self->state);  // s1
    if (state->f69C == 0u) {
          // the lbu of the byte
        return;
    }
    const Ptr<CarRecord> q = self->record;  // s4
    if (func_089557BC(game, self) != 0u) return;
    compute_wheel_offsets_z(game, self);
    update_slot_records_2(game, self);
    const u32 nibbles = flag_wheels_below_limit(game, self, u32(state->f69C) << 4u) & 0xFFu;
    state->f69C = nibbles;
    const float half = std::bit_cast<float>(0x3F000000u);
    if ((nibbles & 0xFu) != 0u) {
        for (u32 i = 0u; i != 4u; ++i) {
            const float base = q->axles[i >> 1u].position_thresholds[1u];  // the delay slot of the call
            const Ptr<Object_0893CBCC_entry> entry = get_indexed_state_member(game, self, i);
            const float gap = base - entry->position;
            if (gap < 0.0f) put(game, frame.at(4u * i), 0u);
            else put_float(game, frame.at(4u * i), gap);
        }
        const float a = float_at(game, frame.at(0u));
        const float b = float_at(game, frame.at(4u));
        const float c = float_at(game, frame.at(8u));
        const float e = float_at(game, frame.at(0xCu));
        const float rate = q->axle_shares[0u];
        const float x = a + hot::psp_mul(c - a, rate);
        const float y = b + hot::psp_mul(rate, e - b);
        const float u = hot::psp_mul(a + b, half);
        const float w = hot::psp_mul(c + e, half);
        float total = 0.0f;
        if (!(x == 0.0f && y == 0.0f)) {
            if (y < x) {
                const float answer = compute_arctangent2(game, x - y, q->track);
                state->accumulated_b = answer + state->accumulated_b;
                total = hot::psp_mul(y, half);
            } else if (x < y) {
                const float answer = compute_arctangent2(game, x - y, q->track);
                state->accumulated_b = answer + state->accumulated_b;
                total = hot::psp_mul(x, half);
            } else {
                total = hot::psp_mul(x, half);
            }
        }
        if (u != 0.0f || w != 0.0f) {
            float smaller;
            if (w < u) {
                const float answer = compute_arctangent2(game, u - w, q->wheel_base);
                state->accumulated_a = answer + state->accumulated_a;
                smaller = hot::psp_mul(w, half);
            } else if (u < w) {
                const float answer = compute_arctangent2(game, u - w, q->wheel_base);
                state->accumulated_a = answer + state->accumulated_a;
                smaller = hot::psp_mul(u, half);
            } else {
                smaller = hot::psp_mul(u, half);
            }
            total = total + smaller;
        }
        state->accumulated_total = total + state->accumulated_total;
    }
    compute_rotation_axes(game, address_of(state->x_axis), address_of(state->y_axis), address_of(state->z_axis), address_of(state->accumulated_a), address_of(state->accumulated_b), address_of(state->f704));
    float sum_a = 0.0f;  // f3
    float sum_b = 0.0f;  // f4
    for (u32 j = 0u; j != 3u; ++j) {
        const float weight = state->f6CC[j];
        sum_a = sum_a + hot::psp_mul(weight, state->a_components[j]);
        sum_b = sum_b + hot::psp_mul(weight, state->b_components[j]);
    }
    float value = hot::psp_mul(state->a_components[2u], sum_a) + hot::psp_mul(sum_b, state->b_components[2u]);
    if (0.0f < value) value = 0.0f;
    if (state->f6CC[2u] < value) state->f6CC[2u] = value;
}

// update_downforce_shares(this): the car's (+0x8) downforce share +0x6A8 — 1 on the ground (func_089557BC), else the
// dot of +0x64.. and +0x34.. (at least 0.5) — and each wheel's (get_indexed_state_member) +0xD0 — 1, or its contact
// normal (func_0893C780) dotted with the car's up (+0x34, -+0x38, +0x3C), at least 0.5; then
// update_slot_records_2(share) and +0x69C = flag_wheels_below_limit(this, 0).
GT_FUNCTION(0x0893CF04u, update_downforce_shares, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> car = self->state;
    GT_FRAME(0x30u);
    const u32 grounded = func_089557BC(game, self);
    if (grounded != 0u) {
        car->downforce_share = 1.0f;
    } else {
        float share = 0.0f;
        car->downforce_share = share;
        for (u32 i = 0u; i < 3u; ++i) share = share + hot::psp_mul(car->ground_normal.f0[i], float_at(game, car + 52u + i * 4u));
        car->downforce_share = share;
        if (share < 0.5f) car->downforce_share = 0.5f;
    }
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0893CF04_wheel> wheel = get_indexed_state_member(game, self, i);
        if (grounded != 0u) {
            wheel->downforce_share = 1.0f;
            continue;
        }
        const Ptr<Object_0893CF04_normal> normal = func_0893C780(game, self, i);
        const float dot = (hot::psp_mul(normal->x, car->up.x) - hot::psp_mul(normal->z, car->up.y)) +
                          hot::psp_mul(normal->y, car->up.z);
        wheel->downforce_share = dot;
        if (dot < 0.5f) wheel->downforce_share = 0.5f;
    }
    (void)update_slot_records_2(game, self);
    car->wheels_below_limit = static_cast<u8>(static_cast<u8>(flag_wheels_below_limit(game, self, 0u)));
}

// Float table lookup: the entry for a1 >> 1 at self holds floats at +0x1384 (first) and +0x28 (second). When first is nonzero,
// second -= first * (1 - 0x08B499B8(0x08B4A430(a1-float, first))). Returns second, negated when a1 is even.
GT_FUNCTION(0x0893D064u, get_wheel_lateral_offset, Float, (Game &game, Ptr<CarRecord> self, u32 selector, float, float past)) {
    float kept_f21 = 0.0f;
    float kept_f20 = 0.0f;
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    local_14 = kept_f21;
    local_10 = kept_f20;
    const float first = self->lateral_offset[static_cast<s32>(selector) >> 1];
    float second = self->half_track_widths[static_cast<s32>(selector) >> 1];
    if (!(first == 0.0f)) {
        const float answer = compute_arctangent2(game, past, first);
        const float next_f0_2 = answer;
        const float answer_2 = compute_sine(game, next_f0_2);
        second = second - first * (1.0f - answer_2);
    }
    if ((selector & 1u) == 0u) second = -second;
    return second;
}

// Interpolates between the two floats at self + (a1 >> 1) * 4 + 0x136C / + 0x1374 by f13 (an extra term from the scale at
// self + 0x1394 scaled by f12, signed by a1, when a1 < 2), and answers it in extra_amount; v0 keeps the address that was indexed.
GT_FUNCTION(0x0893D0F4u, interpolate_indexed_value, Float, (Game &game, Ptr<CarRecord> self, u32 index, float extra_amount, float blend)) {
    const float origin = self->camber[static_cast<s32>(index) >> 1];
    const float step = self->toe[static_cast<s32>(index) >> 1] * blend;
    float value = origin + step;
    if (static_cast<s32>(index) < 2) {
        const float scale = self->turn_scale;
        const float zero = 0.0f;
        const float scaled_extra = scale * extra_amount;
        if (scale != zero) {
            const bool above = zero <= scaled_extra;
            const u32 offset = (above == (index != 0u)) ? 0x13Cu : 0x138u;
            const float term = scaled_extra * float_at(game, self + offset);
            value += index != 0u ? -term : term;
        }
    }
    return value;
}

// update_wheel_surface_state(self): the four wheels' drive shares of a car (self+8 = car state). With func_089557BC(self) set it
// only copies wheel 0's position (+0x30 / +0x34) to state+0x690 unless that wheel is off (+0x2C). Otherwise it counts
// the wheels on the ground (func_08954670) and those with surface flag +0x2F bit 0, then per wheel: the surface type
// (get_effective_kind, steady when func_08954688 confirms it, +0xEC), the surface table self->+0xE4 by type (+0x1A8 grip,
// +0x208 frequency, +0x280 squared bumps, +0x268 scaled by the wheel's +0x4C) gives the bump force +0xC4 = grip x
// (cos(x f) + sin(z f) [- 2] ...). From state byte +1 >= 0x7D the slip +0xC0 also follows the wheel's speed and the
// sideways slip for types 3-4, the axle weights self+0xC +0x60 are summed, and the slip share goes to state+0x698.
// Ends storing the counts and wheel 0's position in the state; returns the grounded count.
GT_FUNCTION(0x0893D188u, update_wheel_surface_state, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, grounded_slot, 0u);
    const Ptr<CarState> state = self->state;
    const bool driven = !(state->slot_state[1u] < 0x7Du);
    state->wheel_load = 0.0f;
    if (func_089557BC(game, self) != 0u) {
        const Ptr<Object_08954618> wheel = func_0893C780(game, self, 0u);
        const u32 off = wheel->f2C;
        if (off != 0u) {
            return;
        }
        state->first_wheel_surface = wheel->f30;
        state->second_wheel_surface = wheel->f34;
        return;
    }
    grounded_slot = 0u;
    u32 flagged = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0893D188_tyre> tyre = get_indexed_state_member(game, self, i);
        const Ptr<Object_08954618> wheel = func_0893C780(game, self, i);
        tyre->fED = 0u;
        if (wheel->f2C != 0u) continue;
        flagged += wheel->flags & 1u;
        if (func_08954670(game, wheel) != 0u) {
            grounded_slot = grounded_slot + 1u;
            tyre->fED = 1u;
        }
    }
    float weight_sum = 0.0f;
    float slip_sum = 0.0f;
    const Ptr<Object_0893D188_surfaces> surfaces = self->world + 0xE4u;
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0893BB3C_wheel> tyre = get_indexed_state_member(game, self, i);
        const Ptr<Object_08954618> wheel = func_0893C780(game, self, i);
        const float previous_slip = tyre->fC4;
        if (wheel->f2C != 0u) {
            tyre->fC4 = 0.0f;
            tyre->fEC = 0u;
        } else {
            const u32 old_type = tyre->column_index;
            const float height = wheel->fC;
            const u32 type = get_effective_kind(game, wheel);
            tyre->column_index = type;
            const bool steady = old_type == type && func_08954688(game, wheel, old_type) != 0u;
            tyre->fEC = steady ? 1u : 0u;
            tyre->fBC = height;
            tyre->fEA = wheel->f2E;
            const u32 current = tyre->column_index;
            tyre->fEB = wheel->flags;
            const float grip = surfaces->surface_grip[current];
            if (grip == 0.0f) {
                tyre->fC4 = 0.0f;
            } else {
                const float frequency = surfaces->surface_frequency[current];
                const float z = wheel->wheel_y;
                const u32 squared = static_cast<u32>(static_cast<s32>(static_cast<s8>(surfaces->f280[current])));
                const float a = compute_cosine(game, hot::psp_mul(wheel->wheel_x, frequency));
                float bump = a + compute_sine(game, hot::psp_mul(z, frequency));
                if (squared == 1u) {
                    const bool negative = bump < 0.0f;
                    bump = hot::psp_mul(bump, bump);
                    if (negative) bump = -bump;
                }
                bump = bump - 2.0f;
                if (tyre->fED != 0u && grounded_slot != 4u) bump = hot::psp_mul(bump, 0.5f);
                if (static_cast<u32>(static_cast<s32>(static_cast<s8>((u8_at(game, surfaces + tyre->column_index + 0x268u))))) != 0u)
                    bump = hot::psp_mul(bump, tyre->f4C);
                tyre->fC4 = hot::psp_mul(bump, grip);
            }
        }
        if (!driven) continue;
        const float axle = self->record->axle_heights[i >> 1];
        weight_sum = weight_sum + axle;
        float limit = 0.0f;
        float slip = 0.0f;
        const u32 type = (tyre->column_index - 3u) & 0xFFu;
        if (!(tyre->f54 <= 0.0f) && type < 2u) {
            const float speed = tyre->heat;
            const float threshold = std::bit_cast<float>(0x4031C71Du);
            if (threshold < speed) {
                limit = hot::psp_mul(speed - threshold, 0.5f) / std::bit_cast<float>(0x40B1C71Du);
                if (0.5f < limit) limit = 0.5f;
                const float current_slip = tyre->fC0;
                const float answer = func_0895549C(game, self);
                const float rate = answer;
                slip = current_slip - hot::psp_mul(limit, rate);
                tyre->fC0 = slip;
                if (slip < -axle) tyre->fC0 = -axle;
            } else {
                float sideways = tyre->reference;
                if (sideways < 0.0f) sideways = -sideways;
                float gain = hot::psp_mul(sideways, std::bit_cast<float>(0x3DDD2F1Bu));
                if (std::bit_cast<float>(0x3E99999Au) < gain) gain = std::bit_cast<float>(0x3E99999Au);
                const float current_slip = tyre->fC0;
                const float answer_2 = func_0895549C(game, self);
                const float rate = answer_2;
                slip = current_slip + hot::psp_mul(gain, rate);
                tyre->fC0 = slip;
                if (0.0f < slip) tyre->fC0 = 0.0f;
            }
            const float bump = tyre->fC4;
            slip = tyre->fC0;
            if (slip < bump) slip_sum = slip_sum + (bump - slip);
        } else {
            if (previous_slip < 0.0f) tyre->fC0 = previous_slip;
            slip = tyre->fC0;
            if (!(slip < 0.0f)) continue;
            const float answer_3 = func_0895549C(game, self);
                const float rate = answer_3;
            slip = slip + hot::psp_mul(rate, 0.5f);
            tyre->fC0 = slip;
            if (0.0f < slip) {
                slip = 0.0f;
                tyre->fC0 = 0.0f;
            }
        }
        if (slip < 0.0f && slip < tyre->fC4) tyre->fC4 = slip;
    }
    if (driven && 0.0f < slip_sum) {
        const float share = slip_sum / weight_sum;
        float stored;
        if (1.0f < share) stored = 1.0f;
        else if (share < 0.0f) stored = 0.0f;
        else stored = hot::psp_mul(share, share);
        state->wheel_load = stored;
    }
    const Ptr<Object_0893D188_wheel> wheel = func_0893C780(game, self, 0u);
    const u32 flags = state->state_flags & ~0x10u;
    const u32 x = wheel->f30;
    const u32 y = wheel->f34;
    const u32 grounded = grounded_slot;
    state->state_flags = flags;
    state->grounded_count = grounded;
    state->first_wheel_surface = x;
    state->second_wheel_surface = y;
    state->flagged_count = flagged;
}

// 0x0893D6A4 (a0 = a curve block with the breakpoints at +0x18..+0x34, a1 = a table index, f12 = x): maps x through
// the block. The byte at 0x08CDE655 selects the plain piecewise form; otherwise the shape is eased through the curve
// at 0x08B49D7C and blended with the weights at 0x08CF2A28..0x08CF2A40 when the byte at 0x08CF2A48 is set.
// v0 = f0 = the mapped value.
GT_FUNCTION(0x0893D6A4u, map_input_through_curve, Float, (Game &game, Ptr<Object_0893D6A4> block, u32 index, float input)) {
    GT_FRAME(0x30u);
    const float a18 = block->f18;
    const float negative_knee_output = block->negative_knee_output;
    const float a20 = block->f20;
    const float a24 = block->f24;
    const float a28 = block->f28;
    const float positive_knee_output = block->positive_knee_output;
    const float a30 = block->f30;
    const float a34 = block->f34;
    const auto curve = [&](float x) { return sqrt_or_zero(game, x); };
    float result;
    if (static_cast<u8>(g_08CDE655) != 0u) {
        if (input < 0.0f) {
            if (input <= -a20) {
                result = a24;
            } else if (-a18 <= input) {
                result = hot::psp_mul(-input, negative_knee_output) / a18;
            } else {
                result = negative_knee_output + hot::psp_mul(-input - a18, a24 - negative_knee_output) / (a20 - a18);
            }
        } else if (!(0.0f < input)) {
            result = 0.0f;
        } else if (a30 <= input) {
            result = -a34;
        } else if (input <= a28) {
            result = hot::psp_mul(-input, positive_knee_output) / a28;
        } else {
            result = -(positive_knee_output + hot::psp_mul(input - a28, a34 - positive_knee_output) / (a30 - a28));
        }
    } else if (input < 0.0f) {
        float shaped = input;
        float base = -input;
        if (input < -1.0f) {
            shaped = -1.0f;
            base = 1.0f;
        }
        const float plain = negative_knee_output + hot::psp_mul(a20, curve(base - a18));
        if (static_cast<u8>(g_mapping_enabled) == 0u) {
            result = plain;
        } else {
            const u32 offset = index * 4u;
            const float entry = float_at(game, table_curve_entry_scaled + offset);
            const float edge = -entry;
            if (!(edge < shaped)) {
                result = plain;
            } else {
                const float weight = float_at(game, table_curve_weight_divided + offset);
                const float scaled = hot::psp_mul(hot::psp_mul(negative_knee_output + hot::psp_mul(a20, curve(entry - a18)), hot::psp_mul(shaped, shaped)) /
                                                 hot::psp_mul(edge, edge),
                                             weight);
                result = hot::psp_mul(plain, 1.0f - weight) + scaled;
            }
        }
    } else {
        const float shaped = 1.0f < input ? 1.0f : input;
        const float plain = -positive_knee_output - hot::psp_mul(a30, curve(shaped - a28));
        if (static_cast<u8>(g_mapping_enabled) == 0u) {
            result = plain;
        } else {
            const u32 offset = index * 4u;
            const float edge = float_at(game, table_curve_edge_scaled_second + offset);
            if (!(shaped < edge)) {
                result = plain;
            } else {
                const float weight = float_at(game, table_curve_weight_divided_second + offset);
                const float scaled = hot::psp_mul(hot::psp_mul(-positive_knee_output - hot::psp_mul(a30, curve(edge - a28)), hot::psp_mul(shaped, shaped)) /
                                                 hot::psp_mul(edge, edge),
                                             weight);
                result = hot::psp_mul(plain, 1.0f - weight) + scaled;
            }
        }
    }
    return result;
}

// update_suspension(car): one suspension step for the four wheels (get_indexed_state_member(car, i); axle i/2 has its parameters at
// state+0x360 + 0x74 * axle, state = car+0xC, constants = car+8).
// 1. Each wheel's +0xE4 gets a load-transfer term built from the axle's state+0x10 / +0x28 values, the wheel geometry
//    of func_0893C780 and the constants +0x34.. / +0x6CC...
// 2. The wheel travel +0xCC integrates with the time step func_0895549C over the spring force +0xDC, damper force +0xE0
//    (per the axle's mass +0x40) and gravity (constants +0x3C * 9.8), clamped to the axle's range [+4, +8]. Above the
//    ground height +0xC8 the wheel is airborne: rate +0xD4 kept within [-1, 1], damper map_input_through_curve, no load. On it
//    the travel is held at the ground, the rate follows the ground (constants +0x4F8), the spring and bump stop
//    (+0x14, +0x3C below +0) and the damper (with the bump term +0x48, plus compute_suspension_force when state+0x140E is set)
//    give the load +0x54 (zero below 0.0098). Byte +0xE8 records the contact change (0 none, 1 kept, 2 landed, 3 left).
//    get_wheel_lateral_offset and interpolate_indexed_value then fill +0xC and +0x1C from the travel past the axle's +0x10.
// 3. Each axle's anti-roll term (by +0x5C: clamped constants +0x720 x +0x50 or a squared spring +0x38) and the
//    roll / pitch terms (constants +0x6B8, +0x6A4, +0x688 / +0x68C, mode byte 0x08CDE508+0x185) give each wheel's +0xD8.
GT_FUNCTION(0x0893D9ACu, update_suspension, Void, (Game &game, Ptr<Car> car)) {
    GT_FRAME(0x60u);
    const Ptr<CarState> constants = car->state;
    const Ptr<CarRecord> state = car->record;
    const auto wheel_of = [&](u32 index) { return get_indexed_state_member(game, car, index); };
    const auto axle_of = [&](u32 index) { return state + 0x360u + (index >> 1) * 0x74u; };
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0893D9AC_wheel> wheel = wheel_of(i);
        float lateral = hot::psp_mul(state->half_track_widths[i >> 1], constants->roll_rate);
        const float longitudinal = hot::psp_mul(state->f10[i >> 1], constants->body_pitch_rate);
        lateral = (i & 1u) != 0u ? 0.0f - lateral : lateral + 0.0f;
        const float shift = i < 2u ? lateral + longitudinal : lateral - longitudinal;
        const Ptr<Object_0893CF04_normal> geometry = func_0893C780(game, car, i);
        const float x = constants->velocity.velocity[0u] + hot::psp_mul(shift, constants->up.x);
        const float y = constants->velocity.velocity[1u] + hot::psp_mul(shift, constants->up.y);
        const float z = constants->velocity.velocity[2u] + hot::psp_mul(shift, constants->up.z);
        wheel->fE4 = (hot::psp_mul(x, geometry->x) - hot::psp_mul(geometry->z, y)) + hot::psp_mul(z, geometry->y);
    }
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(i);
        const u32 axle_index = i >> 1;
        const Ptr<Object_0893D6A4> axle = axle_of(i);
        const Ptr<CarState> params = car->state;
        const float high = axle->high;
        const float ground = wheel->fC8;
        const float old_load = wheel->f54;
        float spring = axle->spring_rates[1u];
        const float step = func_0895549C(game, car);
        const float accel = (wheel->fDC + wheel->fE0) / axle->accel_divisor[1u] + hot::psp_mul(params->up.z, 9.8f);
        float rate = wheel->fD4;
        const float travel = wheel->fCC;
        float position = travel + hot::psp_mul(step, rate + hot::psp_mul(step, hot::psp_mul(accel, 0.5f)));
        if (high < position) {
            position = high;
        } else if (position < axle->position_thresholds[1u]) {
            position = axle->position_thresholds[1u];
        }
        float load;
        if (position < ground) {
            wheel->fDC = hot::psp_mul(spring, -position);
            if (position == high) {
                rate = 0.0f;
                wheel->fD4 = rate;
            } else {
                // the asm adds the step and the acceleration here
                rate = rate + (step + accel);
                wheel->fD4 = rate;
                if (1.0f < rate) {
                    rate = 1.0f;
                    wheel->fD4 = rate;
                } else if (rate < -1.0f) {
                    rate = -1.0f;
                    wheel->fD4 = rate;
                }
            }
            wheel->fE0 = map_input_through_curve(game, axle, axle_index, rate);
            wheel->fCC = position;
            wheel->f54 = 0.0f;
            load = 0.0f;
        } else {
            float held = axle->position_thresholds[1u];
            if (!(ground < held)) held = ground;
            const float compression = held - axle->position_thresholds[0u];
            spring = hot::psp_mul(spring, -held);
            if (compression < 0.0f) spring = spring + hot::psp_mul(hot::psp_mul(compression, compression), axle->accel_divisor[0u]);
            float follow = hot::psp_mul(params->suspension_factor, ground - travel);
            wheel->fD4 = follow;
            float damper = map_input_through_curve(game, axle, axle_index, follow);
            if (follow < 0.0f && compression < 0.0f) {
                if (follow < -1.0f) follow = -1.0f;
                damper = damper - hot::psp_mul(follow, axle->damper_coefficient);
            }
            if (car->record->suspension_type != 0u) {
                damper = damper + compute_suspension_force(game, car, i, held);
            }
            wheel->fCC = held;
            wheel->fDC = spring;
            wheel->fE0 = damper;
            load = (damper + spring) + axle->maximum;
            wheel->f54 = load;
            if (load < 0.0f) wheel->f54 = 0.0f;
            load = wheel->f54;
            if (load < std::bit_cast<float>(0x3C20902Fu)) {
                load = 0.0f;
                wheel->f54 = 0.0f;
            }
        }
        u32 contact;
        if (0.0f < old_load) {
            contact = load == 0.0f ? 3u : 1u;
        } else {
            contact = load <= 0.0f ? 0u : 2u;
        }
        wheel->fE8 = contact;
        const float past = wheel->fCC - axle->spring_rates[0u];
        wheel->fC = get_wheel_lateral_offset(game, state, i, constants->steering_angle, past);
        wheel->f1C = interpolate_indexed_value(game, state, i, constants->steering_angle, past);
    }
    float roll[2];
    for (u32 axle_index = 0u; axle_index < 2u; ++axle_index) {
        const Ptr<Object_0893D6A4> axle = address_of(state->axles[axle_index]);
        const Ptr<Object_0893D9AC_left> left = wheel_of(axle_index * 2u);
        const Ptr<Object_0893D9AC_right> right = wheel_of(axle_index * 2u + 1u);
        float difference = left->suspension_value - right->suspension_value;
        float limit = constants->velocity_factor;
        if (axle->f5C == 1u) {
            const float gain = axle->gain;
            difference = hot::psp_mul(difference, axle->difference_scale);
            if (0.0f < gain) {
                if (4.9f < limit) {
                    limit = 4.9f;
                } else if (limit < -4.9f) {
                    limit = -4.9f;
                }
                difference = difference - hot::psp_mul(limit, gain);
            }
        } else if (0.0f <= difference) {
            difference = hot::psp_mul(difference, hot::psp_mul(difference, axle->difference_scale));
        } else {
            difference = hot::psp_mul(difference, hot::psp_mul(difference, -axle->difference_scale));
        }
        roll[axle_index] = difference;
    }
    const Ptr<u8> mode_address = table_suspension_modes;
    float pitch = 0.0f;
    if (*mode_address == 0u) pitch = hot::psp_mul(state->height_track_ratio, -constants->lateral_acceleration);
    const float yaw = hot::psp_mul(constants->f6A4, state->pitch);
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(i);
        const u32 axle_index = i >> 1;
        const bool odd = (i & 1u) != 0u;
        float value = wheel->fDC;
        if (wheel->f54 == 0.0f) value = -state->axles[axle_index].maximum;
        value = odd ? value + roll[axle_index] : value - roll[axle_index];
        value = i < 2u ? yaw + (value - hot::psp_mul(constants->suspension_offsets[0u], 0.5f))
                       : (value - hot::psp_mul(constants->suspension_offsets[1u], 0.5f)) - yaw;
        const u32 mode = *mode_address;
        if (mode == 1u) {
            const float term = hot::psp_mul((((wheel->fC8 - state->axles[axle_index].fC) + state->vehicle_state.axle_torque_factors[axle_index]) + state->extra_travel) /
                                           state->half_track_widths[axle_index],
                                       wheel->f80);
            value = odd ? value + term : value - term;
        } else if (mode != 2u) {
            value = odd ? value - pitch : value + pitch;
        }
        wheel->fD8 = value;
    }
}

GT_FUNCTION(0x0893E0F4u, func_0893E0F4, Word, (Game &)) {
    return 0u;
}

// classify_value_into_band(this): the byte at +0x12 = 1, 2 or 3 for the u16 at +0x36 below 4500, below 5000, or more.
GT_FUNCTION(0x0893EB08u, classify_value_into_band, Void, (Game &game, Ptr<Object_0893EB08> self)) {
    const u32 value = self->rpm_offsets[0u];
    const u32 band = value < 4500u ? 1u : (value < 5000u ? 2u : 3u);
    self->profile_type = static_cast<u8>(band);
}

// func_0893EB40(this) -> whether the byte at +0x11 is 3.
GT_FUNCTION(0x0893EB40u, func_0893EB40, Word, (Game &game, Ptr<Object_0893EB08> self)) {
    return self->gearbox_type == 3u ? 1u : 0u;
}

GT_FUNCTION(0x0893EB50u, func_0893EB50, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0893EB58u, func_0893EB58, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x0893EB60u, func_0893EB60, Word, (Game &)) {
    return 0u;
}

// 0x0893EB68 (a0 = the object, a1 = the float out; result in f0, v0 as left): with state = word(object + 8): when the floats at state + 0x538 or state + 0x5EC are 0
// *out = 1.0 and the result is 0 (v0 = state). Otherwise the side s = byte(word(object + 0xC) + 0x272) * 2 and its pair s ^ 1 index two 0x08955300(object, n)
// records: r = (value +0x34 of both added) / 2 (made positive) goes to *out as r * the constant 0x3C449BA5 + the constant 0x3E99999A, and the result is the
// sum of the two +0x84 values times the constant 0x3E4CCCCD.
GT_FUNCTION(0x0893EB68u, compute_wheel_pair_slip_factor, Float, (Game &game, Ptr<Car> object, Ptr<float> out)) {
    GT_FRAME(0x30u);
    const Ptr<CarState> state = object->state;
    if (state->brake == 0.0f || state->f5EC == 0.0f) {
        *out = 1.0f;
        return 0.0f;
    }
    const u32 side = static_cast<u32>(object->record->vehicle_state.driven_axle) << 1;
    const u32 pair_value = side ^ 1u;
    const Ptr<Object_0893EB68_first> first = get_indexed_state_member(game, object, side);
    const float first_speed = first->speed;
    const Ptr<Object_0893EB68_second> second = get_indexed_state_member(game, object, pair_value);
    float half = hot::psp_mul(first_speed + second->f34, 0.5f);
    if (half < 0.0f) half = -half;
    const Ptr<Object_0893EB68_first_again> first_again = get_indexed_state_member(game, object, side);
    const float first_load = first_again->load;
    const Ptr<Object_0893EB68_second_again> second_again = get_indexed_state_member(game, object, pair_value);
    const float total = first_load + second_again->f84;
    const float blend = hot::psp_mul(half, std::bit_cast<float>(0x3C449BA5u)) + std::bit_cast<float>(0x3E99999Au);
    const float result = hot::psp_mul(total, std::bit_cast<float>(0x3E4CCCCDu));
    *out = blend;
    return result;
}

// forward_to_embedded_object(this) -> func_0893EB40(&the object at +0xC's +0x270).
GT_FUNCTION(0x0893ECA4u, forward_to_embedded_object, Word, (Game &game, Ptr<Car> self)) {
    const Ptr<Object_0893EB08> target = address_of(self->record->vehicle_state);
    GT_FRAME(0x10u);
    return func_0893EB40(game, target);
}

GT_FUNCTION(0x0893ECC4u, get_torque_at_speed, Float, (Game &game, Ptr<Car> self, float angular_speed)) {
    constexpr float kTwoPi = 6.283185482025146484375f;  // 0x40C90FDB
    float rpm = angular_speed * 60.0f;
    rpm = rpm / kTwoPi;
    if (rpm < 0.0f) rpm = -rpm;
    const Ptr<Object_0893EB08> profile = address_of(self->record->vehicle_state);
    const u32 kind = profile->profile_type;
    if (kind == 3u) {
        if (rpm < 1200.0f) return 399.839996337890625f;                    // 0x43C7EB85
        else if (rpm < 1500.0f) return 477275.71875f / rpm;                // 0x48E90B77
        else if (rpm < 5900.0f)
            return ((rpm - 1500.0f) * -0.0015454543754458426818847656f + 68.0f)
                         * 716.20001220703125f * 9.80000019073486328125f / rpm;         // 0x44330CCD, 0x411CCCCD
        else if (rpm < 6500.0f) return (6500.0f - rpm) / 600.0f * 72.8047637939453125f;  // 0x42919C0A
        else return 0.0f;
    } else {
        if (rpm < 400.0f) return 349.860015869140625f;  // 0x43AEEE15
        else if (rpm < 1040.0f)
            return (rpm - 400.0f) * -0.0721218958497047424316406250f + 349.860015869140625f;  // 0xBD93B4A5
        else if (rpm < 5600.0f) return 315844.21875f / rpm;                                       // 0x489A3887
        else if (rpm < 6000.0f) return (6000.0f - rpm) / 400.0f * 56.400753021240234375f;          // 0x42619A5F
        else return 0.0f;
    }
}

GT_FUNCTION(0x0893F010u, unpack_status_flags, Word, (Game &game, Ptr<Car> self, Ptr<Object_0893F010_1> out)) {
    GT_FRAME(0x10u);
    u32 ret = 0u;
    if (forward_to_embedded_object(game, self) != 0u) {
        const Ptr<Object_0893F010_base> base = address_of(self->state->f778);
        const u32 flags = u8_at(game, base + 8u);
        out->f0 = flags & 1u;
        out->f1 = (flags >> 1) & 3u;
        out->f2 = (flags >> 3) & 1u;
        out->f3 = (flags >> 4) & 3u;
        ret = 1u;
    }
    return ret;
}

} // namespace gt::game
