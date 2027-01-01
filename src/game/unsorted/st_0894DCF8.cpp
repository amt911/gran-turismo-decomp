// Structured rewrites of functions from 0894DCF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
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

using namespace structured;

// When `index` is inside the table (count at +8) and its entry has a non-zero word at +4: passes `first` and `second` to the
// entry's object through 0x08941D74 and `first` through 0x08942548. Returns 1 when it did, 0 otherwise.
GT_FUNCTION(0x0894DCF8u, apply_tyre_parameters_to_entry, Word, (Game &game, Ptr<World> table, u32 index, u32 first, Ptr<Object_08941D74_1> second)) {
    GT_FRAME(0x20u);
    if (signed_of(index) >= signed_of(table->car_slot_count)) {
        return 0u;
    }
    const Ptr<Object_08BDFFB0> entry = func_0894CF40(game, table, index);
    if (entry->f4 == 0u) {
        return 0u;
    }
    const Ptr<Object_0894DCF8_block> block = get_entry_member_2010(game, table, index);
    const Ptr<CarRecord> target = block->fC;
    unpack_tyre_parameters(game, target, second, first);
    scale_tyre_values_by_curve(game, target, first);
    return 1u;
}

// For the four indices of `object`, sets the float at +0x1C of the record from 0x089554A8: the source's +0x40 when the record's
// byte +0x21 is set, else a strength from the source's angle (+0x24) and slip (+0x3C), scaled by the byte at 0x08CDE66F.
GT_FUNCTION(0x0894E738u, update_wheel_slip_strengths, Void, (Game &game, Ptr<Car> object)) {
    GT_FRAME(0x30u);
    const float pi = float_of(0x40490FDBu);
    const float half_pi = float_of(0x3FC90FDBu);
    const float per_step = float_of(0x3E8E38E4u);
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_0894E738_source> source = get_indexed_state_member(game, object, index);
        const Ptr<Object_0894E738_record> record = get_indexed_member(game, object, index);
        const u32 fixed = record->is_fixed;
        if (fixed != 0u) {
            record->slip_strength = source->f40;
            continue;
        }
        float angle = source->angle;
        if (angle < 0.0f) angle = -angle;
        if (half_pi < angle) angle = pi - angle;
        const float turn = angle / half_pi;
        const u32 level = g_wheel_slip_strength_level;
        const float slip = source->slip;
        const float gain = static_cast<float>(signed_of(level)) * per_step;
        const float length = sqrt_or_zero(game, turn * turn + slip * slip);
        record->slip_strength = psp_mul(gain, length);
    }
}

// Clears the two flag bytes at `flags`, then sets them according to `kind` (0 to 11): byte 1 for kinds 0 and 7, both for
// kinds 2-6 and 8-11, byte 0 for kind 1.
GT_FUNCTION(0x08950714u, set_flags_by_kind, Void, (Game &game, u32 kind, Ptr<Object_08950714_1> flags)) {
    const u32 bit = 1u << (kind & 31u);
    flags->f0 = 0u;
    flags->f1 = 0u;
    if (kind >= 0xCu) return;
    if ((bit & 0x81u) != 0u) {
        flags->f1 = 1u;
        return;
    }
    if ((bit & 0xF7Cu) != 0u) {
        flags->f1 = 1u;
        flags->f0 = 1u;
    } else if ((bit & 2u) != 0u) {
        flags->f0 = 1u;
    }
}

// Fills the gear table `out` from the setup `car` (gear count at +0x10, wheel radius-like floats at +0x80): for gears 0..count
// a limit (+4), a ratio (+0x18) and both converted to speeds (+0x2C, +0x54); `final_drive` +0xCC serves the first and last.
GT_FUNCTION(0x089511BCu, build_gear_table, Void, (Game &game, Ptr<Object_089511BC> car, Ptr<Object_089511BC_1> final_drive, Ptr<Object_089511BC_2> out)) {
    const s32 count = signed_of(car->f10);
    out->gear_count = static_cast<u32>(count);
    const float scale = float_of(0x3DD67750u);
    for (s32 gear = 0; gear <= count; ++gear) {
        const u32 step = static_cast<u32>(gear);
        float limit = 1000.0f;
        u32 limit_bits = 0x3E8u;
        if (step >= 2u) {
            limit_bits = car->limit_bits[step];
            limit = static_cast<float>(signed_of(limit_bits));
        }
        out->limit_bits[step] = limit_bits;
        float scaled = limit * scale;
        if (gear == 0) scaled = -scaled;
        out->scaled_ratios[step] = scaled / car->divisors[step];
        u32 ratio;
        if (gear != 0 && gear != count) {
            ratio = car->gear_ratios[step];
        } else {
            ratio = final_drive->final_drive_ratio;
        }
        out->gear_ratios[step] = ratio;
        float converted = static_cast<float>(signed_of(ratio)) * scale;
        if (gear == 0) converted = -converted;
        out->converted_ratios[step] = converted / car->divisors[step];
    }
}

// Per-frame decisions on the state block self->+8 (+0x5EC and +0x530 are two factors in 0..1, +0x510/+0x511 two flags) using
// the input block self->+0xC. `mode` 3 releases, `allow_flag` lets byte +0x510 be set, `force_zero` clears +0x5EC.
GT_FUNCTION(0x089525ECu, update_release_factor_and_flags, Void, (Game &game, Ptr<Car> self, u32 mode, u32 allow_flag_word, u32 force_zero_word)) {
    const u32 allow_flag = allow_flag_word & 0xFFu;
    const u32 force_zero = force_zero_word & 0xFFu;
    GT_FRAME(0x40u);
    const float limit = float_of(0x3E8E38E4u);
    const Ptr<CarRecord> input = self->record;
    const u32 kind = input->vehicle_state.gearbox_type;
    const Ptr<CarState> state = self->state;
    if (kind == 4u) {
        const u32 held = state->engine_stopped;
        if (held != 0u) state->throttle = 0.0f;
        state->f5EC = 1.0f;
        return;
    }
    const Ptr<Object_0893EB08> sensor = address_of(input->vehicle_state);
    if (func_0893EB40(game, sensor) != 0u) {
        const u32 held = state->engine_stopped;
        if (held != 0u) {
            state->f5EC = 0.0f;
        } else {
            const u32 engaged = state->f5F9;
            const float reading = state->brake;
            if (engaged == 0u) {
                state->f5EC = 0.0f;
                if (reading < 0.1f) state->f5EC = 1.0f;
            } else {
                state->f5EC = 1.0f;
                if (0.1f < reading) {
                    const float lean = state->speed;
                    if (lean < limit && -limit < lean) state->f5EC = 0.0f;
                }
            }
        }
        if (state->f5EC == 0.0f) return;
        const u32 reversed = state->gear;
        float lean = state->speed;
        if (reversed == 0u) lean = -lean;
        if (-limit <= lean) {
            const float amount = state->throttle;
            state->throttle = blend_value_towards_one(game, amount, lean);
        }
        if (allow_flag == 0u) return;
        if (state->speed < -limit) state->drive_direction = 1u;
        return;
    }

    const Ptr<CarState> current = self->state;
    const u32 paused = current->engine_stopped;
    const Ptr<CarRecord> controls = self->record;
    if (paused != 0u) {
        current->f5EC = 0.0f;
    } else if (mode == 3u) {
        const float reading = current->brake;
        current->brake = 0.0f;
        const float rest = 1.0f - reading;
        current->f5EC = rest;
        if (!(rest == 0.0f)) {
            current->drive_direction = 0u;
            current->rearm_flag = 0u;
        }
    } else if (force_zero != 0u) {
        current->f5EC = 0.0f;
    } else {
        const Ptr<Object_0893EB08> wheel = address_of(controls->vehicle_state);
        bool cut = false;
        if (controls->vehicle_state.driven_axle == 1u && func_0895BBC4(game, wheel) == 0u) {
            cut = !(current->brake_input <= 0.8f);
        }
        if (!cut && func_08950770(game, wheel) != 0u && !(current->brake_input <= 0.1f)) {
            const float along = current->speed;
            const float across = current->lateral_speed;
            const float speed = sqrt_or_zero(game, along * along + across * across);
            cut = !(limit <= speed);
        }
        if (cut) {
            current->f5EC = 0.0f;
        } else if (current->f5F9 != 0u) {
            current->f5EC = 1.0f;
            const s32 threshold = signed_of(controls->engine.fCE);
            if (current->rpm_limit < threshold) current->f5EC = 0.0f;
        } else {
            current->f5EC = 0.0f;
            const u32 wheel_kind = controls->vehicle_state.driven_axle;
            float pressure = current->brake;
            if (wheel_kind == 1u) {
                const float other = current->brake_input;
                if (pressure < other) pressure = other;
            }
            if (pressure < 0.25f) current->f5EC = 1.0f;
        }
    }

    if (func_08950770(game, sensor) == 0u) return;
    if (!(state->brake_input < 0.1f)) {
        const float along = state->speed;
        const float across = state->lateral_speed;
        const float speed = sqrt_or_zero(game, along * along + across * across);
        if (!(limit <= speed)) return;
    }
    const float front = state->extra_torque;
    const float rear = state->engine_torque;
    const u32 threshold = input->engine.fCE;
    const s32 revs = state->rpm_limit;
    const float share = front / (rear + front);
    const float margin = (static_cast<float>(signed_of(threshold)) + 500.0f - static_cast<float>(revs)) * 0.0005f;
    float target = margin + share;
    if (target < 0.0f) {
        target = 0.0f;
    } else if (1.0f < target) {
        target = 1.0f;
    }
    if (state->throttle < target) state->throttle = target;
    if (allow_flag == 0u) return;
    const u32 reversed = state->gear;
    if (reversed == 0u) state->drive_direction = 1u;
}

// Resets the record that 0x08959180 gives for (`self`, `index`), then tail-calls 0x0895A0D8 with the block of 0x0894CFF8, the
// record's +4 and the value of 0x08958D40(self).
GT_FUNCTION(0x08958E98u, reset_entry_state_record, Void, (Game &game, Ptr<World> self, u32 index)) {
    u32 block;
    u32 record;
    u32 setting;
    {
        GT_FRAME(0x20u);
        record = get_indexed_entry_block(game, self, index);
        block = get_entry_member_2010(game, self, index);
        Ptr<Object_089593B8>(record)->f74 = 1u;
        Ptr<Object_089593B8>(record)->second_sample.sample_time = 0xFFFFFFFFu;
        Ptr<Object_089593B8>(record)->start_id = 0xFFFFFFFFu;
        Ptr<Object_089593B8>(record)->stop = 0xFFFFFFFFu;
        Ptr<Object_089593B8>(record)->f78 = 0u;
        setting = func_08958D40(game, self);
    }
    pack_car_state_record(game, block, address_of(Ptr<Object_089593B8>(record)->first_sample), setting);
}

// For (`self`, `index`): when the kind byte of the 0x0894CFF8 block is 4, runs 0x0895A004 unless the record has byte +0x76 set
// and word +0 equal to -1. Then tail-calls 0x089593B8 with the record from 0x08959180.
GT_FUNCTION(0x0895A050u, clear_entry_block, Void, (Game &game, Ptr<World> self, u32 index)) {
    u32 record;
    bool skipped = false;
    {
        GT_FRAME(0x10u);
        record = get_indexed_entry_block(game, self, index);
        const Ptr<Object_0895A050_block> block = get_entry_member_2010(game, self, index);
        const s32 kind = block->f8->f3;
        if (kind == 4) {
            const u32 marked = Ptr<Object_089593B8>(record)->f76;
            if (marked != 0u) {
                skipped = Ptr<Object_089593B8>(record)->start_id == 0xFFFFFFFFu;
            }
            if (!skipped) cycle_entry_counter(game, self, index);
        }
    }
    if (skipped) {
        clear_two_word_triples(game, record);
    } else {
        clear_two_word_triples(game, record);
    }
}

} // namespace gt::game
