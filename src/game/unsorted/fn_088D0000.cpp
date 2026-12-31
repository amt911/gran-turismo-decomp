// Functions from 088D0000 on, in address order.
#include "gt/globals/08CDD.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// update_car_track_progress_state(self, flag): a state step of an object whose word +0x98 is 2 (else v0 = 2, nothing done): e = get_entry_vehicle(
// self->+0, self->+0x10) (v0 = 0 and nothing else when 0), mode m = is_turn_orientation_positive(self); state word +0x12C (1 <-> 2, 0 -> 1, when m
// is 1 and byte +0x95 is 0); update_track_progress_measures(self, e); the phase word +0x9C (0: clear_phase_fields and +0x9C = 1 when m != 0) selects
// the update of +0xB8 / +0xD0 / +0xD4 from is_record_span_short / 168 / B14 / EA60 / F2CC (float current_value), +0x130 counts down and +0x134
// counts up to 0x79; in state 2 the words +0xA8 / +0xB0 / +0xDC are refreshed (get_total_with_excess, 088CF2CC, 088CF6D8, 088CEF98).
// Then +0xE4 eases toward get_scaled_ratio(self) by 1/10 (0.1 x difference), update_mode_and_tagged_floats when m is 1; when has_positive_turn_orientation says so
// the object at +8 gets virtual slot 0xA8(+8, +4, frame{halfword +0x10}, 1, 0, 1) (byte +0x94 = 0), the height record at
// +0xA0..+0xA5 is refreshed from func_088CEF68 / 088984C4 / 08897014 when *flag is set, byte +0x94 moves +0xA8 to +0xAC, and
// with byte +0x95 set the state becomes 3 (+0x130 = 0x78, +0x134 = 0, +0x9C = 1, +0xE4 = 0, update_count_ratio_level, clear_phase_fields,
// +0xB0 = +0xAC).
GT_FUNCTION(0x088D00B0u, update_car_track_progress_state, Void, (Game &game, Ptr<Object_088CEA34> self, Ptr<u8> flag)) {
    GT_FRAME(0x40u);
    if (self->state != 2u) return;
    const Ptr<Object_088CF168_1> e = get_entry_vehicle(game, self->context_object, self->slot_key);
    if (e == 0u) return;
    const u32 m = is_turn_orientation_positive(game, self);
    if (m == 1u && self->active_flag == 0u) {
        const u32 state = self->ratio_mode;
        if (state == 1u) self->ratio_mode = 2u;
        else if (state == 2u) self->ratio_mode = 1u;
        else if (state == 0u) self->ratio_mode = 1u;
    }
    update_track_progress_measures(game, self, e);
    const u32 phase = self->phase;
    bool main_pass = true;
    if (phase == 0u) {
        if (m == 0u) {
            main_pass = false;
        } else {
            clear_phase_fields(game, self);
            const u32 count = self->phase;
            self->stored_total = 0u;
            self->phase = count + 1u;
        }
    } else if (phase != 1u) {
        main_pass = false;
    }
    if (main_pass) {
        const u32 answer = is_record_span_short(game, self);
        s32 level = 0;
        if (answer == 0u) level = 2;
        const s32 second_level = signed_of(evaluate_entry_flag_counts(game, self, e));
        level = std::max(level, second_level);
        float current_value;
        if (level == 0) {
            current_value = compute_track_view_angle_rate(game, self, e);
            const u32 truncated = truncated_word(current_value);
            const u32 current = self->scale_value;
            self->scale_value = func_088CF2CC(game, self, current, truncated);
        } else {
            current_value = 0.0f;
            if (level == 2) {
                clear_six_words_2(game, self);
                self->scale_value = 0u;
                self->excess_value = 0u;
                self->increment_value = current_value;
                self->accumulated_value = current_value;
            }
        }
        accumulate_weighted_increment(game, self, current_value);
        u32 active = self->active_flag;
        u32 amount;
        const auto own_count_down = [&]() { self->countdown_timer -= 1u; };
        if (active == 0u) {
            amount = self->scale_value;
            own_count_down();
        } else if (self->ratio_mode == 1u || current_value <= 0.0f) {
            amount = self->scale_value;
            own_count_down();
        } else {
            amount = self->scale_value;
            if (signed_of(amount) <= 0) {
                own_count_down();
            } else if (signed_of(self->countdown_timer) >= 0) {
                own_count_down();
            } else {
                self->ratio_mode = 1u;
            }
        }
        if (signed_of(amount) > 0 && current_value == 0.0f) {
            accumulate_amount_above_threshold(game, self);
            clear_six_words_2(game, self);
            active = self->active_flag;
        }
        const u32 mode = self->ratio_mode;
        u32 marker = 0u;
        if (active == 0u) {
            self->f134 = 0u;
        } else if (mode != 1u) {
            self->f134 = 0u;
        } else {
            bool counting = signed_of(self->scale_value) > 0 || !(current_value == 0.0f);
            bool advance = true;
            if (counting) {
                if (m != mode) {
                    self->f134 = 0u;
                    advance = false;
                }
            }
            if (advance) {
                const u32 ticks = self->f134 + 1u;
                self->f134 = ticks;
                if (!(signed_of(ticks) < 0x79) || m == 1u) {
                    self->countdown_timer = 0x3Cu;
                    self->ratio_mode = 2u;
                    marker = 1u;
                    self->f134 = 0u;
                }
            }
        }
        if (self->ratio_mode == 2u && (m == 1u || marker != 0u)) {
            const u32 chosen = get_total_with_excess(game, self);
            const u32 previous = self->previous_value;
            self->previous_value = func_088CF2CC(game, self, previous, chosen);
            update_ratio_level_and_history(game, self);
            self->stored_total = get_total_with_excess(game, self);
            const float answer_2 = get_scaled_ratio(game, self);
            self->count_ratio = answer_2;
            clear_six_words_2(game, self);
            if (self->active_flag != 0u) clear_phase_fields(game, self);
            else self->phase = 0u;
        }
    }
    float current_value = self->current_value;
    const float answer_3 = get_scaled_ratio(game, self);
    float difference = answer_3 - current_value;
    difference = hot::psp_mul(difference, std::bit_cast<float>(0x3DCCCCCDu));
    current_value = current_value + difference;
    self->current_value = current_value;
    if (m == 1u) update_mode_and_tagged_floats(game, self);
    if (has_positive_turn_orientation(game, self) == 0u) return;
    const u32 id = self->slot_key;
    const u32 quiet = self->quiet_flag;
    put16(game, frame.at(0u), id);
    if (quiet == 0u) {
        const Ptr<Object_0888B208> owner = self->owner_object;
        call_virtual(game, owner, 0xA8u, {owner, self->second_context, frame.at(0u), 1u, 0u, 1u});
    }
    if (*flag != 0u) {
        const u32 measure = func_088CEF68(game, self);
        if (!(signed_of(measure) < signed_of(self->measure_threshold))) {
            const Ptr<Object_08865F04_2> root = self->context_object;
            self->measure_threshold = measure;
            const Ptr<Object_08865F04_2> table = word(game, root + 0x14Cu);
            const u32 record = func_088984C4(game, table, self->slot_key, 0u);
            const u32 result = CarDriverParameter_physics_pro(game, record + 0x20u);
            const u32 active = self->active_flag;
            self->expected_result = result;
            self->previous_active_flag = active;
        }
    }
    const u32 active = self->active_flag;
    if (self->quiet_flag != 0u) {
        const u32 held = self->previous_value;
        self->previous_value = 0u;
        self->held_count = held;
    }
    if ((active & 0xFFu) == 0u) {
        return;
    }
    self->ratio_mode = 3u;
    self->countdown_timer = 0x78u;
    self->f134 = 0u;
    update_count_ratio_level(game, self);
    self->phase = 1u;
    self->current_value = 0.0f;
    clear_phase_fields(game, self);
    const u32 carried = self->held_count;
    self->stored_total = carried;
}

GT_FUNCTION(0x088D04F0u, func_088D04F0, Void, (Game &game, Ptr<Object_088D04F0> self)) {
    self->extra_value = 0.0f;
    self->f0 = 0.0f;
}

GT_FUNCTION(0x088D04FCu, func_088D04FC, Void, (Game &game, Ptr<Object_088D04FC> self, Ptr<Object_088D04F0> object)) {
    const float kept_f0 = object->extra_value;
    const float kept_f1 = object->f0;
    self->f4 = bits_of(kept_f0);
    self->f0 = bits_of(kept_f1);
}

// reset_arrays_and_records(table): clears the two 16-word arrays and resets the four records +0x80..+0x98
// (func_088D04F0).
GT_FUNCTION(0x088D0514u, reset_arrays_and_records, Void, (Game &game, Ptr<Object_088D0514> self)) {
    for (u32 i = 0u; i < 16u; ++i) {
        self->f0[i] = 0u;
        self->f40[i] = 0u;
    }
      // the loop pointer, then each call's result, as the original leaves v0
    {
        GT_FRAME(0x10u);
        for (const u32 at : {128u, 136u, 144u}) func_088D04F0(game, self + at);
    }
    func_088D04F0(game, address_of(self->f98));
}

GT_FUNCTION(0x088D0570u, func_088D0570, Void, (Game &game, u32 self)) {
    reset_arrays_and_records(game, self);
}

GT_FUNCTION(0x088D0578u, func_088D0578, Void, (Game &game, u32 self)) {
    reset_arrays_and_records(game, self);
}

// sets entry `index` of the float table to `value`
GT_FUNCTION(0x088D0580u, func_088D0580, Void, (Game &game, Ptr<u32> table, u32 index, float value)) {
    table[index] = std::bit_cast<u32>(value);
}

// update_maximum_value_records(this, a, b): the value of get_entry_vehicle(a, b)'s virtual +0x1C, offered (func_088D04FC) to
// the two maxima at +0x80 and +0x88 it exceeds, with get_slot_subobject(a, b)'s word beside it.
GT_FUNCTION(0x088D05BCu, update_maximum_value_records, Void, (Game &game, Ptr<Object_088D0514> self, Ptr<Object_08865F04_2> a, u32 b)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_088D04F0, local_0, 0u);
    const Ptr<Object_088D05BC_object> object = get_entry_vehicle(game, a, b);
    const float value = call_pointer(game, object->f0->f1C, {object}).f0;
    bits(local_0.f0) = std::bit_cast<u32>(value);
    const Ptr<u32> extra = get_slot_subobject(game, a, b);
    bits(local_0.extra_value) = *extra;
    float current = local_0.f0;
    if (float_of(self->maximum_record.f0) < current) {
        (void)func_088D04FC(game, address_of(self->maximum_record), &local_0);
        current = local_0.f0;
    }
    if (float_of(self->second_maximum_record.f0) < current) (void)func_088D04FC(game, address_of(self->second_maximum_record), &local_0);
}

GT_FUNCTION(0x088D06A4u, func_088D06A4, Word, (Game &)) {
    return 464u;
}

// func_088D089C(this): +0x1C = +0x18 and +0x20 = +0x0.
GT_FUNCTION(0x088D089Cu, func_088D089C, Void, (Game &game, Ptr<Object_088D089C> self)) {
    self->f1C = self->f18;
    self->f20 = self->f0;
}

GT_FUNCTION(0x088D08B0u, func_088D08B0, Void, (Game &game, Ptr<Object_088D08B0> self)) {
    self->f24 = 0u;
}

// func_088D0918(this): the byte at +0x26 = 1 (v0 = 1).
GT_FUNCTION(0x088D0918u, func_088D0918, Void, (Game &game, Ptr<Object_088D0918> self)) {
    self->f26 = 1u;
}

// func_088D0924(this, value) -> the old value of +0x40, which moves to +0x44 (+0x40 = value).
GT_FUNCTION(0x088D0924u, func_088D0924, Void, (Game &game, Ptr<Object_088D0924> self, u32 index)) {
    const u32 old = self->f40;
    self->f40 = index;
    self->f44 = old;
}

// Records sample `value` (a2) in slot `index` (a1) of the table at self: slot + 0x100 = value, slot + 0xC0 = value - word(self + 0x70)
// (minus slot + 0xBC when index > 0). slot + 0x144 takes that delta when it is smaller (unsigned); v0 = 1 when it did.
GT_FUNCTION(0x088D0934u, record_sample_and_best_delta, Void, (Game &game, Ptr<Object_0888C228_1> self, u32 index, u32 value)) {
    const u32 sample = value - self->position;
    self->current_values[index] = value;
    self->sample_values[index] = sample;
    u32 delta = sample;
    if (static_cast<s32>(index) > 0) delta = sample - self->previous_samples[index + 15u];
    const u32 answer = delta < self->best_deltas[index] ? 1u : 0u;
    if (answer != 0u) self->best_deltas[index] = delta;
}

// Leaves.
GT_FUNCTION(0x088D0974u, func_088D0974, Word, (Game &, Ptr<Object_0888C228_1>, u32 position, u32 offset)) {
    return position - offset;
}

GT_FUNCTION(0x088D097Cu, update_entry_from_position, Void, (Game &game, Ptr<Object_0888C228_1> self, u32 position)) {
    GT_FRAME(0x10u);
    const u32 extra = self->position;
    self->time = func_088D0974(game, self, position, extra);
}

// get_entry_difference(this, i) -> the difference of the words i and i-1 of the table at +0xBC (the first
// word alone for i = 0).
GT_FUNCTION(0x088D09A8u, get_entry_difference, Word, (Game &game, Ptr<Object_0888C228_1> self, u32 i)) {
    if (i == 0u) {
        return self->sample_values[0u];
    }
    const u32 value = self->previous_samples[i + 15u];
    return self->sample_values[i] - value;
}

// get_time_if_flagged(this) -> the word at +0x194 when the flag byte at +0x27 is set, else 0x481907FF.
GT_FUNCTION(0x088D09CCu, get_time_if_flagged, Word, (Game &game, Ptr<Object_0888C228_1> self)) {
    return self->is_flagged != 0u ? u32(self->total_time) : 0x481907FFu;
}

GT_FUNCTION(0x088D0A14u, update_current_row_index, Void, (Game &game, Ptr<Object_0888C228_1> self, Ptr<Object_08898918_1> clock)) {
    GT_FRAME(0x10u);
    const float time = self->limit_position;
    const u32 previous = self->slot_index;
    const u32 current = find_row_above_in_either(game, clock, time);
    self->slot_index = current;
    if (previous != current) {
        self->mode = 1u;
        self->f30 = previous;
    }
}

// Byte state machine on the object at a0: when the byte at +0x24 is set, the byte at +0x198 is copied to +0x199;
// if it was below 2 it becomes 0, otherwise it becomes 1. v0 = the old byte (1 in the second case); v1 = (old < 2).
GT_FUNCTION(0x088D0AD8u, update_state_byte, Void, (Game &game, Ptr<Object_0888C228_1> self)) {
    const u32 answer = self->f24;
    if (answer == 0u) return;
    const u32 state = self->f198;
    self->f199 = state;
    if (state < 2u) {
        self->f198 = 0u;
        return;
    }
    self->f198 = 1u;
}

// 0x088D0CCC (a0 = the output object, object_index = an index the first callee reads, converter = a value): 0x088DCD28(converter, object_index) names
// an object; its virtual at vtable +0x8C gives a count, and for every index below it the virtual at vtable +0x90
// runs: a non-zero answer increments the word at +0x5C of the output, a zero answer lowers the flag (s4) to 0. The
// byte at +0x5B becomes the flag, and v0 = the last virtual answer or the incremented counter.
GT_FUNCTION(0x088D0CCCu, count_passing_vehicle_items, Void, (Game &game, Ptr<Object_0888C228_1> self, u32 object_index, Ptr<Object_08865F04_2> converter)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088D0CCC_object> object = get_entry_vehicle(game, converter, object_index);
    u32 flag = 1u;
    const u32 answer_2 = call_pointer(game, object->method_table->f8C, {object}).v0;
    if (static_cast<s32>(answer_2) > 0) {  // blez: the signed count
        const u32 count = answer_2;
        for (u32 index = 0u; index != count; ++index) {
            // the vtable word is reloaded every iteration (the loop's back-branch delay slot)
            const u32 answer = call_pointer(game, object->method_table->f90, {object, index}).v0;
            if (answer != 0u) {
                const u32 answer_3 = self->passing_vehicle_count + 1u;
                self->passing_vehicle_count = answer_3;
            } else {
                flag = 0u;
            }
        }
    }
    self->f5B = static_cast<u8>(flag);
}

GT_FUNCTION(0x088D0D78u, update_current_and_previous_value, Void, (Game &game, Ptr<Object_0888C228_1> self, u32 object_index, Ptr<Object_08865F04_2> argument_value)) {
    GT_FRAME(0x10u);
    self->previous_value = self->current_value;
    const Ptr<Object_088D0D78_object> object = get_entry_vehicle(game, argument_value, object_index);
    if (object != 0u) self->current_value = call_pointer(game, object->method_table->f20, {object}).v0;
}

// When *gate is set and self's measured value (+0x18, +0) reaches its limit (+0x1C, +0x20), converts up to four fixed-point values of
// source and marks self (+0x5A) and re-fills the slot (+0x184) for each one that hits while the slot holds 0x481907FF.
GT_FUNCTION(0x088D0DC4u, record_mark_crossing_times, Void, (Game &game, Ptr<Object_0888C228_1> self, u32, Ptr<Object_08865F04_2> source, Ptr<u8> gate, Ptr<Object_08898918_1> converter)) {
    const u32 enabled = *gate;
    GT_FRAME(0x40u);
    if (enabled == 0u) return;

    float limit = static_cast<float>(signed_of(self->lap_count));
    const float limit_scale = get_first_header_float(game, pointer_cast<Object_088FB028>(converter));
    limit = psp_mul(limit, limit_scale);
    float measure = static_cast<float>(signed_of(self->f18));
    limit = limit + self->limit_step;
    const float measure_scale = get_first_header_float(game, pointer_cast<Object_088FB028>(converter));
    measure = psp_mul(measure, measure_scale);
    measure = measure + self->current_position;
    if (measure < limit) return;

    for (u32 index = 0u; index != 4u; ++index) {
        const u32 raw = get_big_endian_table_value(game, address_of(source->course_codes[0u]), index);
        const float value = static_cast<float>(signed_of(raw));
        if (value < 0.0f) continue;
        const float scaled = wrap_by_period_3(game, converter, value);
        const u32 hit = get_turn_orientation_2(game, pointer_cast<Object_088FB144>(converter), scaled, self->previous_position, self->current_position);
        if (signed_of(hit) <= 0) continue;
        const Ptr<Object_088D0DC4_slot> slot = address_of(self->crossing_slots[index]);
        if (slot->magic != 0x481907FFu) continue;
        const float second = self->previous_position;
        const float first = self->current_position;
        self->f5A = 1u;
        const float rescaled = get_crossing_ratio_3(game, converter, scaled, second, first);
        const u32 next = add_ticks_to_time(game, self, gate, rescaled);
        slot->magic = next;
    }
}

// 0x088D0F38: descends context's +0x14C object to its +0x40 object and calls that object's vtable entry at +0x1C; the
// result's own vtable entry at +0x28 is called and its result returned, 0 when either object or that result is null.
GT_FUNCTION(0x088D0F38u, call_nested_object_query, Word, (Game &game, Ptr<Object_0888C228_1>, u32 a1, Ptr<Object_08865F04_2> context)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    const Ptr<Object_08865F04_2> owner = word(game, context + 0x14Cu);
    if (owner != 0u) {
        const Ptr<Object_088984E4> object = word(game, owner + 0x40u);
        if (object != 0u) {
            const Ptr<Object_088D0F38_inner> inner = call_pointer(game, object->method_table->f1C, {object, a1}).v0;
            if (inner != 0u) result = call_pointer(game, inner->method_table->f28, {inner}).v0;
        }
    }
    return result;
}

// subtract_wrapped_positions(a, b, wrap) -> (whole steps, remainder) of b - a for (int, float) pairs, borrowing one
// `wrap` when the fraction has the other sign.
GT_FUNCTION(0x088D0F98u, subtract_wrapped_positions, DoubleWord, (Game &game, Ptr<Object_088D0F98> a, Ptr<Object_088D0F98_1> b, float wrap_length)) {
    auto steps = static_cast<s32>(b->f0 - a->wrapped_steps);
    float fraction = b->fraction - a->fraction;
    if (steps > 0) {
        if (!(0.0f <= fraction)) {
            fraction = fraction + wrap_length;
            --steps;
        }
    } else if (steps < 0) {
        if (0.0f < fraction) {
            fraction = fraction - wrap_length;
            ++steps;
        }
    }
    return pair(static_cast<u32>(steps), std::bit_cast<u32>(fraction));
}

// get_entry_difference with other constants:
GT_FUNCTION(0x088D1010u, get_entry_difference_2, Word, (Game &game, Ptr<Object_088D1010> self, u32 i)) {
    if (i == 0u) {
        return word(game, self + 0x80u);
    }
    const u32 base = (i << 2) + self;
    const u32 value = self->f7C[i];
    return word(game, base + 0x80u) - value;
}

// Copies 0x1CC bytes from `source` to `dest` (16-byte turns of four loads and four stores up to 0x1C0, then three words; byte by byte stores
// when either address is not word aligned). Returns dest + func_088D06A4() (a constant 0x1D0).
// Branches the routes do not take (checked against the asm by hand): the unaligned arm; source and destination were always word aligned.
GT_FUNCTION(0x088D176Cu, copy_record_to_buffer, Word, (Game &game, Ptr<Object_088D176C> source, Ptr<Object_088A220C_2> dest)) {
    GT_FRAME(0x10u);
    const bool unaligned = ((source | dest) & 3u) != 0u;
    auto store = [&](Ptr<Object_088D176C_address_store> address, u32 value) {
        if (unaligned) {
            for (unsigned i = 0u; i < 4u; ++i) put8(game, address + i, static_cast<u8>(value >> (8u * i)));
        } else {
            address->f0 = value;
        }
    };
    for (u32 offset = 0u; offset < 0x1C0u; offset += 0x10u) {
        const u32 first = word(game, source + offset);
        const u32 second = word(game, source + offset + 4u);
        const u32 third = word(game, source + offset + 8u);
        const u32 fourth = word(game, source + offset + 0xCu);
        store(dest + offset, first);
        store(dest + offset + 4u, second);
        store(dest + offset + 8u, third);
        store(dest + offset + 0xCu, fourth);
    }
    const u32 tail_first = source->f1C0;
    const u32 tail_second = source->tail_second;
    const u32 tail_third = source->tail_third;
    if (unaligned) {
        store(address_of(dest->tail_first), tail_first);
        store(address_of(dest->f1C4), tail_second);
        store(address_of(dest->tail_third), tail_third);
    } else {
        dest->tail_third.f0 = tail_third;
        dest->tail_first.f0 = tail_first;
        dest->f1C4.f0 = tail_second;
    }
    const u32 size = func_088D06A4(game);
    return dest + size;
}

// Resets the animation state at `self` (+0x19C..+0x1CC, +0x24/+0x34/+0x5A/+0x5B/+0x28/+0x5C) from `vector`, transforms a copy
// of it and runs the step functions; unless byte +0x27 or +0x25 is 1, ends with 0x088D10E4, 0x088D1034 and 0x088D0AD8.
GT_FUNCTION(0x088D1858u, update_progress_from_position, Void, (Game &game, Ptr<Object_0888C228_1> self, Ptr<Vector4> vector, Ptr<Object_088D1858_2> context, Ptr<Object_08898918_1> clock, Ptr<Object_08865F04_2> converter, u32 source)) {
    GT_FRAME(0x50u);
    GT_LOCAL(float[4], local_10, 0x10u);
    const Ptr<Vector4> from = address_of(self->from_position);
    const Ptr<Vector4> target = address_of(self->target_position);
    const Ptr<Object_088D1858_result> result = address_of(self->f1BC);
    target->x = self->from_position.x;
    self->f10 = self->current_lap;
    self->previous_position = self->current_position;
    target->y = from->y;
    target->z = from->z;
    target->w = from->w;
    self->f24 = 0u;
    self->mode = 0u;
    self->tick_offset = 0.0f;
    self->f5A = 0u;
    self->f5B = 0u;
    self->passing_vehicle_count = 0u;
    const u32 saved = self->slot_index;
    from->x = vector->x;
    from->y = vector->y;
    local_10[1] = vector->y;
    from->z = vector->z;
    local_10[2] = vector->z;
    from->w = vector->w;
    local_10[3] = vector->w;
    local_10[0] = self->from_position.x;
    subtract_vector4(game, &local_10[0], &local_10[0], address_of(target->x));
    self->f1BC.f0 = local_10[0];
    result->f4 = local_10[1];
    result->f8 = local_10[2];
    result->fC = local_10[3];
    put_float(game, frame.at(0u), vector->x);
    put_float(game, frame.at(4u), vector->y);
    put_float(game, frame.at(8u), vector->z);
    put_float(game, frame.at(0xCu), vector->w);
    advance_track_position_and_count(game, self, frame.at(0u), clock);
    update_current_row_index(game, self, clock);
    update_negative_difference_flag(game, self, clock);
    scan_records_2(game, self, converter, source, clock);
    if (tick_countdown(game, self) != 0u) clear_indexed_object_slot(game, converter, source);
    update_passage_state_machine(game, self, source, converter, clock);
    update_current_and_previous_value(game, self, source, converter);
    record_mark_crossing_times(game, self, source, converter, address_of(context->entries[0u].f0), clock);
    count_passing_vehicle_items(game, self, source, converter);
    if (self->is_flagged == 1u) return;
    if (self->f25 == 1u) return;
    update_current_timing_entry(game, self, address_of(context->entries[0u].f0), converter, source, static_cast<s32>(saved));
    record_last_row_crossing_time(game, self, address_of(context->entries[0u].f0), clock, saved);
    update_state_byte(game, self);
}

// reset_race_times_and_state(state): resets a race-state record — counters and flags cleared, +0x50 = 1, +0x8 = 1, the
// ready bytes +0x58 / +0x59 = 1, the sixteen best times (+0xC0) and four lap times (+0x184) = 0x481907FF
// ("no time"), their companions cleared.
GT_FUNCTION(0x088D1A90u, reset_race_times_and_state, Void, (Game &game, Ptr<Object_0888C228_1> self)) {
    constexpr u32 kNoTime = 0x481907FFu;
    self->f50 = 1.0f;
    self->previous_value = 1u;
    for (const u32 at : {0u, 4u}) put(game, self + at, 0u);
    self->f8 = 1u;
    for (const u32 at : {12u, 40u, 16u, 20u, 24u, 28u, 32u}) put(game, self + at, 0u);
    for (u32 at = 36u; at <= 39u; ++at) put8(game, self + at, 0u);
    self->slot_index = 0u;
    self->f30 = 0u;
    self->mode = 0u;
    self->extra_input_step = 0u;
    self->negative_difference_flag = 0u;
    self->f40 = 0u;
    self->f44 = 0u;
    self->f48 = 0u;
    self->countdown = 0u;
    self->passage_state = 0u;
    self->current_value = 1u;
    self->f5A = 0u;
    self->f5B = 0u;
    for (u32 at = 92u; at <= 116u; at += 4u) put(game, self + at, 0u);
    self->time = kNoTime;
    for (u32 i = 0u; i < 16u; ++i) {
        self->sample_values[i] = kNoTime;
        self->current_values[i] = 0u;
    }
    self->last_row_crossing_time = 0u;
    self->total_time = 0u;
    self->f198 = 0u;
    self->f199 = 0u;
    for (u32 at = 412u; at <= 456u; at += 4u) put(game, self + at, 0u);
    for (u32 i = 0u; i < 4u; ++i) self->crossing_slots[i].magic = kNoTime;
}

// Raises vector->y by 3 and asks get_distance_along_track_3 about the vector (its pair of words starts as 0 and -1). When the answer is not negative, stores it
// (0 when not above zero) in the first two words of `object`, and when get_wrapped_difference_2 then answers above zero sets the four words +0x10 .. +0x1C to 1.
// With `step` not zero those four words get trunc(step / get_first_header_float(source)), plus 1 for a positive step; a mode byte of 1 zeroes them.
// Ends by filling +0x30 / +0x2C, +0x70 and the four words from +0x184.
GT_FUNCTION(0x088D1BD0u, init_track_progress_state, Word, (Game &game, Ptr<Object_0888C228_1> object, Ptr<Vector3> vector, u32 third, Ptr<Object_08898918_1> source, u32 mode_word, float step)) {
    GT_FRAME(0x50);
    GT_LOCAL(Object_088FBA1C_2, local_C, 0xCu);
    const u32 mode = mode_word & 0xFFu;
    vector->y += std::bit_cast<float>(0x40400000u);
    local_C.high = 0xFFFFFFFFu;
    local_C.low = 0u;
    const float found = get_distance_along_track_3(game, source, vector, &local_C);
    if (0.0f <= found) {
        const float clipped = (0.0f < found) ? found : 0.0f;
        object->current_position = clipped;
        object->previous_position = clipped;
        const float position = object->current_position;
        const float source_value = get_second_header_float(game, source);
        const float answer = get_wrapped_difference_2(game, pointer_cast<Object_088FB100>(source), 0u, position, source_value);
        if (0.0f < answer) {
            object->lap_count = 1u;
            object->f10 = 1u;
            object->current_lap = 1u;
            object->f18 = 1u;
        }
    }
    if (!(step == 0.0f)) {
        const float divisor = get_first_header_float(game, pointer_cast<Object_088FB028>(source));
        u32 count = truncated_word(step / divisor);
        if (0.0f < step) ++count;
        object->f10 = count;
        object->lap_count = count;
        object->f18 = count;
        object->current_lap = count;
    }
    if (mode == 1u) {
        object->lap_count = 0u;
        object->f18 = 0u;
        object->current_lap = 0u;
        object->f10 = 0u;
    }
    const u32 made = find_row_above_in_either(game, source, object->current_position);
    object->f30 = made;
    object->slot_index = made;
    const u32 from_third = get_time_in_minute_thousandths(game, third);
    object->position = from_third;
    for (u32 i = 0u; i < 4u; ++i) object->crossing_slots[i].magic = 0x481907FFu;
    return 0x481907FFu;
}

GT_FUNCTION(0x088D1D90u, clear_time_entry, Word, (Game &game, Ptr<Object_088D1D90> self)) {
    const u32 value = 0xFFFFFFFFu;
    self->f8 = value;
    self->f4 = 0x481907FFu;
    self->key = 0u;
    return 0x481907FFu;
}

// When the signed word at +8 is below `key`, stores `key`, `first` and `second` at +8, +0 and +4 and returns 0;
// otherwise returns -1 when that word differs from `key`, else 1.
GT_FUNCTION(0x088D1DCCu, store_if_key_greater, Word, (Game &game, Ptr<Object_088D1D90> self, u32 first, u32 second, u32 key)) {
    const u32 current = self->f8;
    if (static_cast<s32>(current) < static_cast<s32>(key)) {
        self->f8 = key;
        self->key = first;
        self->f4 = second;
        return 0u;
    }
    return (current ^ key) != 0u ? 0xFFFFFFFFu : 1u;
}

GT_FUNCTION(0x088D1E04u, func_088D1E04, Void, (Game &)) {
}

GT_FUNCTION(0x088D1E0Cu, func_088D1E0C, Void, (Game &)) {
}

// clear_time_entries(this): clear_time_entry on this + 0x22C, on the 16 12-byte entries from +0x238, and (tail call) on +0x2F8.
GT_FUNCTION(0x088D1E14u, clear_time_entries, Word, (Game &game, Ptr<Object_088D1858_2> self)) {
    {
        GT_FRAME(0x20u);
        (void)clear_time_entry(game, address_of(self->threshold_entry));
        for (u32 k = 0u; k < 16u; ++k) (void)clear_time_entry(game, address_of(self->f238[k]));
    }
    return clear_time_entry(game, address_of(self->f238[16u]));
}

GT_FUNCTION(0x088D1E78u, func_088D1E78, Void, (Game &)) {
}

// reset_button_states(this): clear_time_entry on the 16 entries of 12 bytes from +0xC and from +0x14C (the word at +0xCC + 4 i cleared), then on
// +0x20C, (+0x218 = 0) and +0x220 (tail call).
GT_FUNCTION(0x088D1E80u, reset_button_states, Word, (Game &game, Ptr<Object_088D1858_2> self)) {
    {
        GT_FRAME(0x20u);
        for (u32 k = 0u; k < 16u; ++k) {
            (void)clear_time_entry(game, address_of(self->button_entries[k]));
            self->fCC[k] = 0u;
            (void)clear_time_entry(game, address_of(self->extra_time_entries[k]));
        }
        (void)clear_time_entry(game, address_of(self->extra_time_entries[16u]));
        self->f218 = 0u;
    }
    return clear_time_entry(game, address_of(self->extra_entry));
}

GT_FUNCTION(0x088D1F14u, reset_entries_and_buttons, Word, (Game &game, Ptr<Object_088D1858_2> self)) {
    self->f310 = 0u;
    self->entries[0u].f0 = 0u;
    for (const u32 offset : {4u, 772u, 776u, 780u}) put(game, self + offset, 0u);
    return reset_button_states(game, self);
}

// reset_times_and_buttons(this): clear_time_entries(this), reset_entries_and_buttons(this), +0x8 = 0; reset_entries_and_buttons(this): the members cleared (+0x310,
// byte +0x0, +0x4, +0x304, +0x308, +0x30C), then reset_button_states(this) (tail call).
GT_FUNCTION(0x088D1F30u, reset_times_and_buttons, Word, (Game &game, Ptr<Object_088D1858_2> self)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        (void)clear_time_entries(game, self);
        (void)(result = reset_entries_and_buttons(game, self));
    }
    self->entries[0u].f8 = 0u;
    return result;
}

GT_FUNCTION(0x088D1F60u, func_088D1F60, Void, (Game &)) {
}

// add_if_enabled(counter, n): adds n to the word at +0x4 when the byte at +0x0 is set.
GT_FUNCTION(0x088D1F68u, add_if_enabled, Void, (Game &game, Ptr<Object_088D1858_2> counter, u32 delta)) {
    const u32 enabled = counter->entries[0u].f0;
    if (enabled == 0u) return;
    const u32 answer = counter->entries[0u].f4 + delta;
    counter->entries[0u].f4 = answer;
}

// is_mask_bit_set(this, i) -> bit i of the mask at +8 for i 0..3, else 0.
GT_FUNCTION(0x088D1F88u, is_mask_bit_set, Word, (Game &game, Ptr<Object_088D1F88> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    return (i >= 0 && i < 4) ? (self->mask[i >> 5] >> (i & 31)) & 1u : 0u;
}

// set_mask_bit(this, bit, on): the bit set +0x8 — `on` sets bit (only 0..3), otherwise it is cleared.
GT_FUNCTION(0x088D1FBCu, set_mask_bit, Void, (Game &game, Ptr<Object_088D1858_2> self, u32 bit, u32 enabled)) {
    const Ptr<u32> at = self + 8u + 4u * static_cast<u32>(static_cast<s32>(bit) >> 5);
    if ((enabled & 255u) == 0u) {
        *at &= ~(1u << (bit & 31u));
        return;
    }
    if (static_cast<s32>(bit) < 0 || static_cast<s32>(bit) >= 4) return;
    *at |= (1u << bit);
}

// 0x088D201C (self = object): the word at +4 counts hundredths of a second; /100 and then /60 split it into minutes and a
// remainder, and v0 returns minutes*1000 + (remainder*1000)/60.
GT_FUNCTION(0x088D201Cu, get_time_in_minute_thousandths, Word, (Game &game, Ptr<Object_088D201C> self)) {
    const u32 hundredths_of_second = self->hundredths_of_second;
    const u32 hundredths = static_cast<u32>((static_cast<u64>(hundredths_of_second) * 0x51EB851Fu) >> 32) >> 4;
    const u32 minutes = static_cast<u32>((static_cast<u64>(hundredths) * 0x88888889u) >> 32) >> 5;
    const u32 remainder = hundredths - minutes * 60u;
    const u32 remainder_ms =
        static_cast<u32>((static_cast<u64>(remainder * 1000u) * 0x88888889u) >> 32) >> 5;
    return minutes * 1000u + remainder_ms;
}

// func_088D2090() -> 501.
GT_FUNCTION(0x088D2090u, func_088D2090, Word, (Game &)) {
    return 501u;
}

// get_input_edge_state(this, x, i) -> the edge of input i: func_088D26A0 on its 12-byte state (+0xC + 12 i) feeds
// the held counter +0xCC + 4 i (counting up while pressed) and the latch +0x10C; 1 on a fresh press, -1 while
// held or latched, 0 when released; then copy_three_words(+0x14C + 12 i, x).
GT_FUNCTION(0x088D26B4u, get_input_edge_state, Word, (Game &game, Ptr<Object_088D1858_2> self, Ptr<Object_088D1D90> x, u32 i)) {
    GT_FRAME(0x20u);
    const u32 state = func_088D26A0(game, address_of(self->button_entries[i]), x);
    u32 result = 0u;
    if (state == 0u) {
        self->f10C[i] = 0u;
        self->fCC[i] = 0u;
    } else if (state == 1u) {
        result = self->fCC[i] + 1u;
        self->fCC[i] = result;
    } else if (self->fCC[i] != 0u || self->f10C[i] != 0u) {
        result = 0xFFFFFFFFu;
    } else {
        result = 1u;
        self->f10C[i] = 1u;
    }
    (void)copy_three_words(game, address_of(self->extra_time_entries[i]), x);
    return result;
}

// get_extra_input_step(this, x) -> the lap step: func_088D26A0 of +0x20C gives 1 (count +0x218 up, returned), 0
// (both counters reset, 0) or else -1 — 1 the first time +0x21C is set; then x goes to +0x220
// (copy_three_words).
GT_FUNCTION(0x088D2774u, get_extra_input_step, Word, (Game &game, Ptr<Object_088D1858_2> self, Ptr<Object_088D1D90> x)) {
    GT_FRAME(0x10u);
    const u32 state = func_088D26A0(game, address_of(self->extra_time_entries[16u]), x);
    u32 step = 0u;
    if (state == 0u) {
        self->f218 = 0u;
        self->f21C = 0u;
    } else if (state == 1u) {
        step = self->f218 + 1u;
        self->f218 = step;
    } else {
        step = 0xFFFFFFFFu;
        if (self->f218 == 0u && self->f21C == 0u) {
            step = 1u;
            self->f21C = 1u;
        }
    }
    (void)copy_three_words(game, address_of(self->extra_entry), x);
    return step;
}

// store_entry_with_sector_values(this, list, const entry *e, i) -> whether i is in range of the slots +0x22C: then the slot
// list +0x2F8 and the slot get e (copy_three_words), and each listed car (get_sector_count count, get_entry_data)
// its entry +0x80 + 4i into 12-byte records from +0x238.
GT_FUNCTION(0x088D2808u, store_entry_with_sector_values, Void, (Game &game, Ptr<Object_088D2808> self, Ptr<Object_08865F04_2> list, Ptr<Object_088D2808_2> entry, u32 i)) {
    const Ptr<Object_088D1D90> slots = address_of(self->slots);
    if (!(i < slots->f4)) return;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088D1D90, local_0, 0u);
    GT_LOCAL(Object_088D1D90, local_C, 0xCu);
    (void)copy_three_words(game, address_of(self->f2F8), slots);
    local_C.key = entry->f0;
    local_C.f4 = i;
    local_C.f8 = entry->f8;
    (void)copy_three_words(game, slots, &local_C);
    Ptr<Object_088D1D90> record = address_of(self->record);
    for (u32 k = 0u; !(static_cast<s32>(get_sector_count(game, list)) < static_cast<s32>(k)); ++k, ++record) {
        const u32 car = entry->f0;
        const Ptr<Object_088D2808_table> table = get_entry_data(game, list, car);
        local_0.key = car;
        local_0.f4 = table->f80[k];
        local_0.f8 = entry->f8;
        (void)copy_three_words(game, record, &local_0);
    }
}

// 0x088D2904 (a0 = self): clears self+8, runs 0x088D1D90 on the 16 twelve-byte slots from +0xC, on the 16 from +0x14C,
// on +0x20C, +0x220, +0x22C, on the 16 from +0x238 and on +0x2F8, then tail-calls 0x088D1F30(self).
GT_FUNCTION(0x088D2904u, reset_all_time_entries, Word, (Game &game, Ptr<Object_088D1858_2> self)) {
    GT_FRAME(0x10u);
    self->entries[0u].f8 = 0u;
    for (u32 i = 0; i < 16u; ++i) clear_time_entry(game, address_of(self->button_entries[i]));
    for (u32 i = 0; i < 16u; ++i) clear_time_entry(game, address_of(self->extra_time_entries[i]));
    clear_time_entry(game, address_of(self->extra_time_entries[16u]));
    clear_time_entry(game, address_of(self->extra_entry));
    clear_time_entry(game, address_of(self->threshold_entry));
    for (u32 i = 0; i < 16u; ++i) clear_time_entry(game, address_of(self->f238[i]));
    clear_time_entry(game, address_of(self->f238[16u]));
    frame.close();
    return reset_times_and_buttons(game, self);
}

// reset_all_time_entries_v2(this): +0x8 = 0; clear_time_entry on the 16 entries from +0xC, from +0x14C, +0x20C, +0x220, +0x22C, the 16 from +0x238, +0x2F8; then
// reset_times_and_buttons(this) (tail call).
GT_FUNCTION(0x088D29B0u, reset_all_time_entries_v2, Void, (Game &game, Ptr<Object_088D1858_2> self)) {
    {
        GT_FRAME(0x10u);
        self->entries[0u].f8 = 0u;
        for (u32 k = 0u; k < 16u; ++k) (void)clear_time_entry(game, address_of(self->button_entries[k]));
        for (u32 k = 0u; k < 16u; ++k) (void)clear_time_entry(game, address_of(self->extra_time_entries[k]));
        for (const u32 offset : {524u, 544u, 556u}) (void)clear_time_entry(game, self + offset);
        for (u32 k = 0u; k < 16u; ++k) (void)clear_time_entry(game, address_of(self->f238[k]));
        (void)clear_time_entry(game, address_of(self->f238[16u]));
    }
    reset_times_and_buttons(game, self);
}

GT_FUNCTION(0x088D2A5Cu, func_088D2A5C, Void, (Game &game, Ptr<Object_088D2A5C> self, u32 second, u32 first)) {
    self->f4 = first;
    self->f0 = second;
}

GT_FUNCTION(0x088D2A68u, func_088D2A68, Void, (Game &game, Ptr<Object_088D2A68> self, Ptr<Object_08865F04_2> second, u32 first)) {
    self->f4 = first;
    self->f0 = second;
}

// is_kind_in_set(_, k) -> whether k is 1, 3, 4 or 6.
GT_FUNCTION(0x088D2A74u, is_kind_in_set, Word, (Game &, Ptr<Object_088D2A74>, u32 k)) {
    return (k == 1u || k == 3u || k == 4u || k == 6u) ? 1u : 0u;
}

// is_kind_outside_set(-, kind) -> 0 for kinds 1, 3, 6 and 9, else 1.
GT_FUNCTION(0x088D2AB0u, is_kind_outside_set, Word, (Game &, Ptr<Object_088D2A74>, u32 kind)) {
    return (kind == 1u || kind == 3u || kind == 6u || kind == 9u) ? 0u : 1u;
}

// is_entry_last_word_zero(_, i) -> whether the word +0x14 of the 24-byte entry i of the table at 0x08CDD244 is 0.
GT_FUNCTION(0x088D2AECu, is_entry_last_word_zero, Word, (Game &game, Ptr<Object_088D2A74>, u32 index)) {
    return word(game, data_event_table + index * 24u + 20u) == 0u ? 1u : 0u;
}

// is_entry_second_word_zero(_, i) -> whether the word +0x4 of entry i of the table kEventTable is 0.
GT_FUNCTION(0x088D2B10u, is_entry_second_word_zero, Word, (Game &game, Ptr<Object_088D2A74>, u32 entry_index)) {
    constexpr u32 kEventTable = data_event_table;
    return word(game, kEventTable + 24u * entry_index + 4u) == 0u ? 1u : 0u;
}

GT_FUNCTION(0x088D2BB8u, func_088D2BB8, Void, (Game &game, Ptr<Object_088D2BB8> self, u32 value)) {
    self->f0 = value;
}

GT_FUNCTION(0x088D2BC0u, func_088D2BC0, Void, (Game &game, Ptr<Object_088D2BC0> self, Ptr<Object_08865F04_2> value)) {
    self->f0 = value;
}

GT_FUNCTION(0x088D2C28u, func_088D2C28, Float, (Game &game, Ptr<Object_088C9544_1> self)) {
    return get_course_length(game, self->course);
}

GT_FUNCTION(0x088D2D08u, func_088D2D08, Float, (Game &game, u32 self, u32 value, float scale)) {
    return get_clamped_track_position(game, self, value, scale);
}

// cast_down_to_floor_2 on the object that `self` points to first.
GT_FUNCTION(0x088D2D10u, cast_down_to_course_floor, Word, (Game &game, Ptr<Object_088D2D10> self, Ptr<Object_088D2D10_1> object, Ptr<Vector3> vector)) {
    GT_FRAME(0x10u);
    return cast_down_to_floor_2(game, self->course, object, vector);
}

// Wraps the angle f12 by whole turns.
GT_FUNCTION(0x088D2D88u, wrap_angle, Float, (Game &, float angle)) {
    const float two_pi = std::bit_cast<float>(0x40C90FDBu);
    const float turns = (std::fabs(angle) + std::bit_cast<float>(0x40490FDBu)) / two_pi;
    const s32 whole = turns < 2147483648.0f ? gt::trunc_word(turns) : 0x7FFFFFFF;
    const float step = angle < 0.0f ? two_pi : std::bit_cast<float>(0xC0C90FDBu);
    return angle + hot::psp_mul(step, static_cast<float>(whole));
}

// 0x088D2DE0 (f12 = angle): wraps the angle into [-pi, pi) by +-2pi (f0 = the result); outside [-3pi, 3pi] it tail-calls the
// modulo function 0x088D2D88 with f12 unchanged. v0 unused.
GT_FUNCTION(0x088D2DE0u, normalize_angle, Float, (Game &game, float value)) {
    const float pi = float_of(0x40490FDBu);
    const float neg_pi = float_of(0xC0490FDBu);
    const float two_pi = float_of(0x40C90FDBu);
    const float three_pi = float_of(0x4116CBE4u);
    const float neg_three_pi = float_of(0xC116CBE4u);
    if (value < neg_pi) {
        const float shifted = value + two_pi;
        if (value < neg_three_pi) {
            return wrap_angle(game, value);
        }
        return shifted;
    }
    if (pi <= value) {
        const float shifted = value - two_pi;
        if (three_pi < value) {
            return wrap_angle(game, value);
        }
        return shifted;
    }
    return value;
}

// clear_contact_record with other constants:
GT_FUNCTION(0x088D2F70u, clear_record_fields, Word, (Game &game, Ptr<Object_088D2F70> self)) {
    for (const u32 offset : {0x0u, 0x4u, 0x8u, 0xCu, 0x14u, 0x10u}) put(game, self + offset, 0u);
    self->f20 = 0u;
    self->f18 = 0u;
    self->f1C = 0u;
    return self + 0xCu;
}

GT_FUNCTION(0x088D2F9Cu, clear_contact_record, Void, (Game &game, Ptr<Object_088D2F9C> self)) {
    for (const u32 offset : {0x0u, 0x4u, 0x8u, 0xCu, 0x14u, 0x10u}) put(game, self + offset, 0u);
    self->f20 = 0u;
    self->distance = 0.0f;
    self->f1C = 0u;
}

// copy_contact_record(dest, source) -> dest: copies a contact record (six words, +0x18, +0x1C and byte +0x20).
GT_FUNCTION(0x088D2FC8u, copy_contact_record, Void, (Game &game, Ptr<Object_088D2FC8> dest, Ptr<Object_088D2FC8> source)) {
    for (u32 at = 0; at < 24u; at += 4u) put(game, dest + at, word(game, source + at));
    const u32 flag = source->pose_kind;
    const u32 a = source->f18;
    const u32 b = source->f1C;
    dest->pose_kind = static_cast<u8>(flag);
    dest->f18 = a;
    dest->f1C = b;
}

// apply_table_event(this, a, i): event i of kEventTable — flag 1 sets the byte at the object's (+0x0) +0x618;
// kind 2, when race_parameter::race_type(object + 0x4, a) agrees, gives get_slot_subobject(object, a)'s +0x4C = 180.
GT_FUNCTION(0x088D3020u, apply_table_event, Void, (Game &game, Ptr<Object_088D2A74> self, u32 a, u32 state)) {
    constexpr u32 kEventTable = data_event_table;
    const Ptr<Object_088D3020_entry> entry = kEventTable + 24u * state;
    const Ptr<Object_08865F04_2> object = self->header;
    const u32 flag = entry->f10;
    if (flag == 1u) put8(game, object->race_session.channel.head, flag);
    if (entry->event_type != 2u) return;
    GT_FRAME(0x10u);
    if (RaceParameter_race_type(game, object + 4u) == 0u) return;
    Ptr<Object_088D3020_given>(get_slot_subobject(game, self->header, a))->f4C = 180u;
}

// get_node_floor_position(out, holder, a2, f12) -> out: a position, zero unless o = holder->+0->+0x14C's virtual slot 0x2C gives a
// model m, m's slot 0x1C gives a node n and func_088DB5C4(holder->+0) agrees. Then n's slot 8 (n, m, &query) answers a
// query {1, 0, a2, 0, f12, 0} in the frame with a point p (at query + 0x28): out = (p.x, p.y + 5, -p.z), which
// cast_down_to_floor(func_088DB5C4(holder->+0), &tmp, out) converts into the frame copy that becomes out.
GT_FUNCTION(0x088D32E0u, get_node_floor_position, Void, (Game &game, Ptr<Object_088D32E0> out, Ptr<Object_088C9544_1> holder, u32 third, float value)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(Object_088D2D10_1, local_0, 0u);
    out->position.x = 0.0f;
    out->position.y = 0.0f;
    out->position.z = 0.0f;
    const Ptr<Object_08865F04_2> owner = word(game, holder->course + 0x14Cu);
    const u32 model = call_virtual(game, owner, 0x2Cu, {owner}).v0;
    if (model == 0u) {
        return;
    }
    const u32 node = call_virtual(game, model, 0x1Cu, {model}).v0;
    if (node == 0u || func_088DB5C4(game, holder->course) == 0u) {
        return;
    }
    const u32 query = frame.at(0x38u);
    put(game, query, 1u);
    put(game, query + 8u, third);
    put_float(game, query + 0x10u, value);
    put(game, query + 4u, 0u);
    put(game, query + 0xCu, 0u);
    put(game, query + 0x14u, 0u);
    call_virtual(game, node, 8u, {node, model, query});
    const float y = float_at(game, frame.at(0x68u)) + 5.0f;
    out->position.y = y;
    bits(out->position.x) = word(game, frame.at(0x60u));
    out->position.z = -float_at(game, frame.at(0x64u));
    local_0.f34 = 0xFFFFFFFFu;
    local_0.f30 = 0u;
    const Ptr<Object_08898918_1> context = func_088DB5C4(game, holder->course);
    cast_down_to_floor(game, context, &local_0, address_of(out->position));
    const u32 z = bits(local_0.z);
    const u32 x = bits(local_0.x);
    const u32 y2 = bits(local_0.y);
    bits(out->position.z) = z;
    bits(out->position.y) = y2;
    bits(out->position.x) = x;
}

// set_start_grid_pose(out, obj, a2, a3): clear_contact_record(out, obj, a2, a3); n = a3 < 0 ? a2 : a2 - a3; k = obj[0][0x61C]; r = get_value_with_override(obj). Without r: spacing = 20.0f and base_offset = -400.0f (0xC3C80000). With it, by RaceParameter_race_type(obj[0] + 4) (asked once, and again unless the first answer is 1):
// answer 1 or 2: spacing = 0.0f, base_offset = (float)(-10 * r[0x19]); other: spacing = (float)r[0x25], base_offset = (float)(-10 * r[0x23]); base_offset == 0 becomes -400.0f and spacing == 0 becomes 20.0f. out[0x18] = v = base_offset - spacing * (float)n, then wrap_by_selected_period(k; f12 = v) gives a float w; compute_view_from_track(k, out, out + 0xC, 6; f12 = w, f13 = 0.0f); out[0x1C] = get_start_type_dependent_value(obj), out[0x20] = 1 (byte); v0 = out.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x088D3E98u, set_start_grid_pose, Void, (Game &game, Ptr<Object_088D2F9C> out, Ptr<Object_088D2A74> obj, u32 arg2, u32 arg3)) {
    GT_FRAME(0x20u);
    clear_contact_record(game, out);
    const Ptr<Object_08865F04_2> header = obj->header;
    const u32 count = signed_of(arg3) < 0 ? arg2 : arg2 - arg3;
    const Ptr<Object_088C9544_1> owner = pointer_cast<Object_088C9544_1>(header->race_session.channel.tail);
    const Ptr<Object_088D2B34_result> record = get_value_with_override(game, obj);
    float spacing;
    float base_offset = std::bit_cast<float>(0xC3C80000u);
    if (record == 0u) {
        spacing = std::bit_cast<float>(0x41A00000u);
    } else {
        bool near_first = RaceParameter_race_type(game, obj->header + 4u) == 1u;
        if (!near_first) near_first = RaceParameter_race_type(game, obj->header + 4u) == 2u;
        if (near_first) {
            const u32 v = record->f19;
            spacing = 0.0f;
            base_offset = static_cast<float>(signed_of(0u - (v * 10u)));
        } else {
            const u32 v = record->f23;
            const u32 u = record->f25;
            spacing = static_cast<float>(signed_of(u));
            base_offset = static_cast<float>(signed_of(0u - (v * 10u)));
        }
        if (base_offset == 0.0f) base_offset = std::bit_cast<float>(0xC3C80000u);
        if (spacing == 0.0f) spacing = std::bit_cast<float>(0x41A00000u);
    }
    const float value = base_offset - hot::psp_mul(spacing, static_cast<float>(signed_of(count)));
    out->distance = value;
    const float w = wrap_by_selected_period(game, owner, value);
    compute_view_from_track(game, owner, out, address_of(out->fC), 6u, w, 0.0f);
    out->f1C = get_start_type_dependent_value(game, obj);
    out->f20 = 1u;
}

} // namespace gt::game
