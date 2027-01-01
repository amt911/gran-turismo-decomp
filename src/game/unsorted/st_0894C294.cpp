// Structured rewrites of functions from 0894C294 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Unpacks the byte settings at source+0x113..0x11B into the float, half and byte fields of destination (+0xD4..+0xFC): a level and
// up to two channels, each with kind, strength, a second value, count (byte * 100) and rate (strength / count^2).
GT_FUNCTION(0x0894C294u, unpack_curve_settings, Void, (Game &game, Ptr<Object_0893C2C0> source, Ptr<Object_0894BFA0> destination)) {
    const u32 level_byte = source->level;
    u32 last_gate = 0u;
    if (level_byte != 0u) {
        destination->multiplier_limit = static_cast<float>(level_byte) * float_of(0x3DCCCCCDu);
        if (source->f116 != 0u && source->f118 != 0u) last_gate = source->last_gate;
    }
    if (last_gate == 0u) destination->multiplier_limit = 0.0f;
    if (destination->multiplier_limit == 0.0f) {
        destination->quadratic_coeffs[1u] = 0.0f;
        destination->limits[1u] = 0u;
        destination->modes[0u] = 0u;
        destination->base_values[0u] = 0.0f;
        destination->gains[0u] = 0.0f;
        destination->quadratic_coeffs[0u] = 0.0f;
        destination->limits[0u] = 0u;
        destination->modes[1u] = 0u;
        destination->base_values[1u] = 0.0f;
        destination->gains[1u] = 0.0f;
        return;
    }

    const u32 first_kind = source->first_kind;
    destination->modes[0u] = first_kind;
    if (first_kind >= 3u) destination->modes[0u] = 0u;
    const float first_strength = static_cast<float>(source->f118) * float_of(0x3DCCCCCDu);
    destination->base_values[0u] = first_strength;
    destination->gains[0u] = static_cast<float>(source->last_gate) * float_of(0x3DCCCCCDu);
    const u32 first_byte = source->f116;
    destination->quadratic_coeffs[1u] = 0.0f;
    const s32 first_count = static_cast<s16>(first_byte * 100u);
    destination->limits[0u] = static_cast<u32>(first_count);
    destination->modes[1u] = 0u;
    const float first_square = static_cast<float>(first_count) * static_cast<float>(first_count);
    destination->base_values[1u] = 0.0f;
    const float first_rate = first_strength / first_square;
    destination->gains[1u] = 0.0f;
    destination->limits[1u] = 0u;
    destination->quadratic_coeffs[0u] = first_rate;

    const u32 strength_byte = source->strength;
    const u32 extra_byte = source->extra_value;
    const u32 count_byte = source->count;
    const u32 sum = strength_byte + extra_byte + count_byte;
    if (sum == 0u || strength_byte == 0u || count_byte == 0u || extra_byte == 0u) {
        return;
    }

    const u32 second_kind = source->second_kind;
    destination->modes[1u] = second_kind;
    if (second_kind >= 3u) destination->modes[1u] = 0u;
    const float second_strength = static_cast<float>(source->strength) * float_of(0x3DCCCCCDu);
    destination->base_values[1u] = second_strength;
    destination->gains[1u] = static_cast<float>(source->extra_value) * float_of(0x3DCCCCCDu);
    const s32 second_count = static_cast<s16>(source->count * 100u);
    destination->limits[1u] = static_cast<u32>(second_count);
    const float second_square = static_cast<float>(second_count) * static_cast<float>(second_count);
    destination->quadratic_coeffs[1u] = second_strength / second_square;
}

// Sets up object: +0xDC = max(a2, 0), +0x20 = whether a1 is set, then runs the set-up calls with the byte mode_word for the first one.
GT_FUNCTION(0x0894D094u, initialize_world_entries, Void, (Game &game, Ptr<World> object, u32 enabled, s32 requested, u32 mode_word)) {
    const u32 amount = static_cast<u32>(requested > 0 ? requested : 0);
    const u32 mode = mode_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        object->mode = amount;
        func_0894D038(game, object, mode);
        object->remaining_count = 0u;
        if (enabled != 0u) {
            object->remaining_count = 1u;
        }
        reset_twelve_word_state(game, object);
        reset_entry_records(game, object, 0xFFFFFFFFu);
        clear_all_entry_statistics(game, object, 0xFFFFFFFFu);
        initialize_parameters_and_tables(game, object, address_of(object->parameters_and_tables));
    }
    func_0894CCAC(game);
}

// Releases entry `index` of object: if the index is in range (+8) and its record holds something at +4, clears it and refreshes.
// Returns 1 when it did, else 0.
GT_FUNCTION(0x0894D63Cu, release_entry_by_index, Word, (Game &game, Ptr<World> object, u32 index)) {
    GT_FRAME(0x10u);
    if (signed_of(index) < signed_of(object->car_slot_count)) {
        const Ptr<Object_08BDFFB0> record = func_0894CF40(game, object, index);
        if (record->f4 != 0u) {
            record->present = 0u;
            const Ptr<Object_08BDFFB0> again = func_0894CF40(game, object, index);
            again->f4 = 0u;
            set_entry_state_three(game, object, index);
            notify_and_reset_entry(game, object, index);
            return 1u;
        }
    }
    return 0u;
}

// Runs 0x08945664 on the part at (object+0xC)+0x1430, then hands object, part and "record float +0x53C below 0.1" to 0x0895FFBC.
GT_FUNCTION(0x0894F5D0u, update_traction_and_wheel_factors, Void, (Game &game, Ptr<Car> object)) {
    u32 part;
    u32 is_low;
    {
        GT_FRAME(0x10u);
        part = object->record + 0x1430u;
        const Ptr<CarState> record = object->state;
        apply_traction_control(game, object, part);
        is_low = record->brake_input < float_of(0x3DCCCCCDu) ? 1u : 0u;
    }
    update_wheel_drive_brake_factors(game, object, part, is_low);
}

// Looks up the object's current entry, runs 0x08945664 on it, then hands it to 0x0895FFBC with a flag: byte +0x5F9 of the record
// is not 2, dropped when 0x08949A08 says yes and the global byte at 0x08CDE084 is set.
GT_FUNCTION(0x0894F63Cu, update_current_entry_wheel_factors, Void, (Game &game, Ptr<Car> object)) {
    u32 entry;
    u32 flag;
    {
        GT_FRAME(0x10u);
        const Ptr<World> owner = object->world;
        const u32 key = func_089552F4(game, object);
        entry = get_entry_member_14ac(game, owner, key);
        apply_traction_control(game, object, entry);
        const Ptr<CarState> record = object->state;
        const Ptr<CarRecord> part = object->record;
        flag = record->f5F9 != 2u ? 1u : 0u;
        if (func_08949A08(game, part) != 0u) {
            if (g_08CDE084 != 0u) flag = 0u;
        }
    }
    update_wheel_drive_brake_factors(game, object, entry, flag);
}

// Index of the signed byte argument in the 8-entry table at 0x08CDE0A0, or the value itself when it is not there.
GT_FUNCTION(0x0895064Cu, find_byte_in_table, Word, (Game &game, u32 value)) {
    const s32 wanted = static_cast<s8>(value);
    for (u32 index = 0u; index < 8u; ++index) {
        if (s8_at(game, table_byte_remap + index) == wanted) {
            return index;
        }
    }
    return static_cast<u32>(wanted);
}

// The float argument times 3.8197 (0x40747645), clamped to [-1, 1].
GT_FUNCTION(0x08952550u, scale_and_clamp_unit, Float, (Game &, float input)) {
    float value = input * float_of(0x40747645u);
    if (1.0f < value) {
        value = 1.0f;
    } else if (value < -1.0f) {
        value = -1.0f;
    }
    return value;
}

// Restarts the state at object+8 from settings (four floats and a kind word): clears its flags, copies the floats, derives the
// values at +0x518 / +0x51C and takes +0x560 from 0x0894FE10.
GT_FUNCTION(0x08952A5Cu, reset_state_from_settings, Void, (Game &game, Ptr<Car> object, Ptr<Object_08952A5C_1> settings)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_C, 0xCu);
    const Ptr<CarState> state = object->state;
    const u32 previous = state->f500;
    state->new_bits = 0u;
    state->f502 = previous;
    state->previous_bits = 0u;
    state->f50A = 0u;
    state->f500 = 0u;
    update_release_factor_and_flags(game, object, 0u, 0u, 0u);
    state->steering_angle = settings->steering_angle;
    const float start = settings->start_value;
    state->throttle = start;
    state->throttle_input = start;
    state->brake = settings->brake;
    func_089567B4(game, object, settings->brake);
    const float field_53C = settings->fC;
    state->drive_direction = 0u;
    state->brake_input = field_53C;
    u32 kind = settings->f10;
    if (kind == 2u) {
        state->drive_direction = 1u;
        kind = settings->f10;
    }
    if (kind == 1u) state->f512 = kind;
    const float range = state->steering_angle;
    const float clamped = scale_and_clamp_unit(game, range);
    const float scaled = clamped * float_of(0x3F2AACDAu);
    state->steering_range = range;
    state->scaled_input = scaled;
    compute_yaw_ratio_and_gain(game, object, &local_4, &local_0, frame.at(8u), &local_C, 0.0f);
    state->sensitivity = local_4;
}

// Writes to out the blend of the object's vector for wheel/entry `index` with the 12-byte record `index` of 0x089551B0 (+0xC8);
// the weight of the record is the float argument plus what 0x089559C4 returns.
GT_FUNCTION(0x08955AD0u, get_interpolated_wheel_vector, Word, (Game &game, Ptr<Car> object, Ptr<Vector3> out, u32 index, float blend)) {
    GT_FRAME(0x30u);
    const float weight = func_089559C4(game, object) + blend;
    const Ptr<Object_08955AD0_records> records = func_089551B0(game, object);
    const Ptr<Object_08955AD0_vector> vector = func_0893C780(game, object, index);
    const Ptr<Object_088A3EF0_result> other = get_indexed_state_member(game, object, index);
    const float rest = 1.0f - weight;
    out->x = weight * records->wheel_records[index].f0 + vector->x * rest;
    out->y = weight * records->wheel_records[index].f4 + rest * other->y;
    out->z = weight * records->wheel_records[index].f8 + rest * vector->z;
    return other;
}

// Updates the flag byte at (object+8)+0x74B (bits 2 and 4) from a lean value of that state, then continues in 0x0893E0A4 when
// bit 4 is set, else runs 0x0895469C, 0x08960EF0 and 0x0893C968.
GT_FUNCTION(0x08956930u, update_lean_flag_byte, Void, (Game &game, Ptr<Car> object)) {
    bool engaged = false;
    {
        GT_FRAME(0x30u);
        if (func_0894CCB8(game) != 0u) {
            const Ptr<CarState> state = object->state;
            const float weight = state->ground_normal.f0[2u];
            float value;
            if (weight < 0.5f) {
                value = state->up.z;
            } else {
                const float first = psp_mul(state->up.x, state->ground_normal.f0[0u]);
                const float second = psp_mul(state->up.y, state->ground_normal.f0[1u]);
                value = (first + second) + psp_mul(weight, state->up.z);
            }
            const Ptr<u8> flags_address = address_of(state->flags);
            u32 flags = *flags_address;
            if ((flags & 2u) == 0u) {
                bool start = value < float_of(0x3DCCCCCDu);
                if (!start && value < float_of(0x3E19999Au)) {
                    float sum = 0.0f;
                    for (u32 index = 0u; index != 4u; ++index) {
                        const Ptr<Object_08956930_entry> entry = get_indexed_state_member(game, object, index);
                        sum = sum + entry->lean_value;
                    }
                    flags = *flags_address;
                    start = sum == 0.0f;
                }
                if (start) {
                    *flags_address = flags | 6u;
                    func_089557CC(game, object, 0x78u);
                    flags = *flags_address;
                }
            }
            if ((flags & 2u) == 0u) {
                engaged = (flags & 4u) != 0u;
            } else if ((flags & 4u) != 0u) {
                if (float_of(0x3F000000u) < value) {
                    *flags_address = flags ^ 4u;
                } else {
                    engaged = true;
                }
            } else if (value < float_of(0x3E19999Au)) {
                *flags_address = flags | 4u;
                engaged = true;
            }
        }
        if (!engaged) {
            compute_wheel_offsets_xy(game, object);
            set_normalized_vector_lengths(game, object);
        }
    }
    if (engaged) {
        set_vector_from_position(game, object);
        return;
    }
    update_wheel_vectors(game, object);
}

// Steps the value at (object+8)+0x77C towards a target chosen from the table at 0x08CF34D0 by the state's float +0x6C4; the step
// is the table gain times what 0x0895549C returns. Only while 0x08958904 says yes and the byte at +0x780 is set.
GT_FUNCTION(0x08958974u, update_feedback_offset, Void, (Game &game, Ptr<Car> object)) {
    GT_FRAME(0x20u);
    if (is_feedback_flag_set(game, object) == 0u) return;
    const Ptr<CarState> state = object->state;
    const Ptr<Object_08958974_motion> motion = state + 0x778u;
    if (motion->f8 == 0u) {
        return;
    }
    const Ptr<Object_08958974_table> table = pointer_cast<Object_08958974_table>(&g_feedback_settings);
    const float speed = state->speed;
    float gain = table->high_speed_gain;
    float span = 0.0f;
    float low = 0.0f;
    if (table->high_speed_threshold < speed) {
        span = state->steering_angle * table->mid_speed_span_scale;
        gain = table->mid_speed_gain;
        low = table->mid_speed_low;
    } else if (table->low_speed_threshold < speed) {
        span = state->steering_angle * table->high_speed_span_scale;
        low = table->f68;
    }
    const float step = gain * func_0895549C(game, object);
    float target = low;
    if (!(low < span)) {
        target = -low;
        if (!(span < target)) target = span;
    }
    const float value = motion->f4;
    if (value < target) {
        const float next = step + value;
        motion->f4 = next;
        if (target < next) motion->f4 = target;
    } else {
        const float next = value - step;
        motion->f4 = next;
        if (next < target) motion->f4 = target;
    }
}

} // namespace gt::game
