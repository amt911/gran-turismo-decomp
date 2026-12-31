// Structured rewrites of functions from 088B4938 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Resets the object: caches 0x088B4384(object[0x14]) at +0x38, zeroes the words +0x1B8..+0x227 and sets three halfwords to -1,
// hands the answer of the virtual +0x5C of object[4] to 0x088BB44C, then updates the parts and tail-calls 0x088B4894(object).
GT_FUNCTION(0x088B4938u, reset_car_tracking_dimensions, Word, (Game &game, Ptr<Object_088B4894> self)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_088B4384_result> value = func_088B4384(game);
        self->listener = value;
        for (u32 offset = 0x1B8u; offset <= 0x224u; offset += 4u) put(game, self + offset, 0u);
        self->tail.mode = 0xFFFFu;
        self->tail.f74 = 0xFFFFu;
        self->tail.f72 = 0xFFFFu;
        const Ptr<Object_088B199C> object = word(game, self + 4u);
        // The addresses of the blocks just zeroed are still in a2..t3 when the virtual function starts.
        const Ptr<u8> answer = call_virtual(game, object, 0x5Cu, {object, self->f3FC, self + 0x1E0u, self + 0x1ECu, self + 0x1F8u, self + 0x204u, self + 0x210u, self + 0x21Cu}).v0;
        if (answer != 0u) {
            decode_and_adjust_parameters(game, address_of(self->lists), answer, self + 8u, word(game, self + 0x18u), self->f3FC);
        }
        set_dimensions_from_car_record(game, address_of(self->tail), self + 8u);
        reset_and_clear_fields(game, address_of(self->sink));
    }
    return reset_tracking_record(game, self);
}

// Fills the object (a0) with the float parameters decoded from the bytes of a record (a1); a2 holds a scale at +0xFC and a3 is a
// mode that also indexes the percentage table returned by 0x088BA61C.
GT_FUNCTION(0x088BAE08u, decode_record_parameters, Void, (Game &game, Ptr<Object_088BAE08> object, Ptr<u8> record, Ptr<Object_088BA628> aux, u32 mode)) {
    GT_FRAME(0x10u);
    const float degree_step = float_of(0x3E8E38E4u);
    const float hundredth = float_of(0x3C23D70Au);
    const float radians_per_degree = float_of(0x3C8EFA35u);

    object->f14 = static_cast<float>(record[3u] * 5u) * hundredth;
    object->f24 = static_cast<float>(record[7u]);
    object->f28 = static_cast<float>(record[8u]);
    const u32 divisor = record[6u];
    object->f40 = 1.0f;
    object->inverse_step = 1.0f / (static_cast<float>(divisor * 2u) * degree_step);
    object->f94 = record[30u];
    if (mode == 3u) object->f94 = 1u;
    object->f95 = record[42u];

    // A zero byte takes the default of the table at 0x08C89DC0.
    for (u32 i = 0u; i < 3u; ++i) {
        u32 value = record[i + 39u];
        if (value == 0u) value = table_record_parameter_defaults[i];
        object->value_vector[i] = static_cast<float>(value);
    }

    const u32 first = *record;
    object->f4 = 1.0f;
    object->f0 = static_cast<float>(first) * hundredth;
    const u32 second = record[1u];
    object->fC = 1.0f;
    object->f8 = static_cast<float>(second) * hundredth;
    object->angle_offset = static_cast<float>(signed_of(record[2u]) - 100) * degree_step;
    object->f18 = static_cast<float>(record[4u]) * hundredth;
    object->f1C = static_cast<float>(record[5u]) * hundredth;
    object->f2C = static_cast<float>(record[14u]) * hundredth;
    object->f30 = static_cast<float>(record[15u]) * degree_step;
    object->angle_radians = static_cast<float>(record[16u] * 10u) * radians_per_degree;
    object->f3C = record[17u] * 10u;

    float range = 80.0f;
    const u32 range_byte = record[18u];
    if (range_byte != 0u) range = static_cast<float>(range_byte);
    const float unscaled = object->f0;
    object->angle_range = range * degree_step;
    const float scale = aux->scale;
    object->f4C = 0u;
    const float scaled = psp_mul(unscaled, scale);
    object->f50 = 0.0f;
    object->f0 = scaled;
    object->f54 = 0.0f;
    if (record[29u] != 0u && record[28u] != 0u) {
        object->f4C = 1u;
        object->f50 = static_cast<float>(record[28u]) * radians_per_degree;
        object->f54 = static_cast<float>(record[29u]) * degree_step;
    }

    const Ptr<Object_088BAE08_table> table = func_088BA61C(game);
    const u32 percent = table->mode_percent[mode];
    if (percent != 0u && percent != 100u) {
        const float ratio = static_cast<float>(percent) / 100.0f;
        object->f54 *= ratio;
    }

    // Three percentages for the entries of type 0x20; 1.0 otherwise.
    for (u32 i = 0u; i < 3u; ++i) {
        object->f7C[i] = 1.0f;
        u32 last = record[27u];
        if (last != 0x20u) continue;
        last = record[i + 32u];
        if (last != 0u && last != 100u) object->f7C[i] = static_cast<float>(last) / 100.0f;
    }
    object->f99 = 0u;
    object->f96 = 0u;
    object->f97 = 0u;
    object->f98 = 0u;
}

// Advances the small state machine at object[0x24]: moves its sequence to the next entry, keeps the previous value when the
// current entry allows it, and reloads the float at state+0x1C from object[4]+0x1360 or from 0x088BDEE0(object, key).
GT_FUNCTION(0x088BE160u, advance_target_speed_sequence, Void, (Game &game, Ptr<Object_088BBA00_1> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088BB57C> state = self->state;
    GT_LOCAL(Object_088C50B8, sequence, 0u);
    func_088C50B8(game, &sequence, self->f1C, state->phase);
    const u32 length = sequence.count;
    advance_random_seed(game, state);
    s32 previous_index = signed_of(state->index) - 1;
    if (previous_index < 0) previous_index = signed_of(static_cast<u32>(previous_index) + length);
    const Ptr<Object_088BE160_entry> entry = func_088C50C4(game, pointer_cast<Object_088C50C4>(&sequence), static_cast<u32>(previous_index));
    if (entry->f2 >= -0x7E) {
        const u32 kind_now = state->kind;
        const float value = state->target_value;
        state->action = kind_now;
        state->base_value = value;
    }
    u32 position = state->index;
    if (position == length) position = 0u;
    const u32 key = skip_marked_records_forward(game, &sequence.count, position);
    const Ptr<u8> code = func_088C50C4(game, pointer_cast<Object_088C50C4>(&sequence), key);
    const u32 kind = *code;
    state->kind = kind;
    if (kind == 0u) {
        const Ptr<CarRecord> owner = self->f4.car_record;
        state->target_value = owner->target_speed;
    } else if (kind < 3u) {
        state->target_value = compute_target_speed_at_index(game, self, key);
    }
}

// Whether the value for the object (a0) is available: returns 1 or 0, and when the float pointer a1 is not null stores the value
// there, built from the lap counts, the object's rate virtual and the tuning curves.
GT_FUNCTION(0x088BE9C4u, get_lap_based_factor, Word, (Game &game, Ptr<Object_088BBA00_1> object, Ptr<float> out)) {
    GT_FRAME(0x30u);
    const Ptr<Object_088BC9A8> key = address_of(object->f4);
    const Ptr<Object_08865F04_2> race = key->data_table;
    const Ptr<Object_088BB664_1> settings = object->point;
    const s32 laps = signed_of(RaceParameter_complete_laps(game, race + 4u));
    const Ptr<Object_088BE9C4_record> record = get_entry_data(game, key->data_table, key->index);
    const u32 enabled = settings->enabled;
    const s32 needed = record->needed;
    if (enabled == 0u || laps <= 0 || needed <= 0 || laps < needed) {
        return 0u;
    }
    if (out == 0u) {
        return 1u;
    }
    const Ptr<Object_088BBED4> clock = object->f1C;
    const float rate = call_pointer(game, clock->method_table->f14, {clock}).f0;
    const s32 remaining = needed - 1;
    const Ptr<Object_08865F04_2> key_first = key->data_table;
    const u32 key_second = key->index;
    const float total = rate * static_cast<float>(laps);
    const Ptr<float> base = get_entry_data(game, key_first, key_second);
    const float sum = psp_mul(rate, static_cast<float>(remaining)) + *base;
    float offset = 0.0f;
    if (0.0f < total) offset = sum / total;
    const Ptr<Object_088BB4B8_1> tuning = object->settings;
    float result = evaluate_curve_by_bisection(game, address_of(tuning->lap_curve), offset);
    const u32 second = key->index;
    const s32 variants = signed_of(find_position_of_id(game, key->data_table, second) + 1u);
    if (variants >= 2) result = psp_mul(result, tuning->f288 / static_cast<float>(variants));
    const u32 level = settings->level;
    if (level != 0u) {
        const float percent = static_cast<float>(signed_of(level - 1u)) / 100.0f;
        result = psp_mul(result, evaluate_curve_by_bisection(game, address_of(tuning->percent_curve), percent));
    }
    *out = result;
    return 1u;
}

// Selects entry `index` (a0) through the virtual +0x24 of the proxy at owner[0x1C] (owner = a2); returns 0 when it answers -1,
// else 1. Without the flag (flag_word) the state at owner[0x24] records the choice and blinks; with it only 0x088BF94C runs.
GT_FUNCTION(0x088BF978u, select_entry_by_index, Void, (Game &game, u32 index, u32 flag_word, Ptr<Object_088BBA00_1> owner)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_088BBED4> proxy = owner->f1C;
    const Ptr<Object_088BB57C> state = owner->state;
    const u32 answer = call_virtual(game, proxy, 0x24u, {proxy, index, owner}).v0;
    if (answer == 0xFFFFFFFFu) {
        return;
    }
    if (flag == 0u) {
        if (index == state->selected_index) {
            state->blend = 1.0f - state->blend;
        } else {
            state->blend = 1.0f;
        }
        const u32 previous = state->phase;
        state->phase = answer;
        state->selected_index = previous;
        select_next_target_point(game, owner);
    } else {
        reset_and_select_target_point(game, answer, owner);
    }
}

// One state step of the object (a0): when the state record at +0x24 has nothing pending and the mode byte is 2 it is cleared and
// restarted; then states 7 and 9 run 0x088BD0C4, any other updates, drops bit 0 of the flags at +0x2C and calls 0x088BFE70.
GT_FUNCTION(0x088C066Cu, step_driving_record_and_steer, Void, (Game &game, Ptr<Object_088BBA00_1> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088BC574_2, local_0, 0u);
    const Ptr<Object_088BB57C> record = self->state;
    const float saved_value = record->level;
    reset_record_state(game, self);
    if (signed_of(record->distance) <= 0) {
        const Ptr<Object_088BC000_result> block = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
        const s32 mode = block->mode;
        if (mode == 2) {
            record->level = saved_value;
            record->direction = 0.0f;
            record->approach_target = 0.0f;
            update_position_based_ratio(game, self);
        }
    }
    const u32 state = record->fA5;
    if (state == 7u || state == 9u) {
        update_record_fade_levels(game, self, 0.0f);
    } else {
        compute_path_speed_limit(game, self);
        const Ptr<Object_088B8F38_1> flags = self->f2C;
        const u32 value = flags->flags & ~1u;
        flags->flags = value;
        steer_position_around_obstacles(game, self, &local_0);
    }
}

// Refreshes the record at object[0x24] (a0 = object): its counters and values from the members, then asks the follower at +0x1C
// for the next entry and raises the flag byte +0xE when that entry's span or the turn towards its target calls for it.
GT_FUNCTION(0x088C2724u, refresh_target_point_record, Void, (Game &game, Ptr<Object_088BBA00_1> self)) {
    const Ptr<Object_088BC9A8> members = address_of(self->f4);
    GT_FRAME(0x90u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const Ptr<Object_088BB57C> record = self->state;
    record->random_seed = 1u;
    Ptr<CarRecord> first = self->f4.car_record;
    s32 mode;
    if (first == 0u || members->scale_object == 0u || members->data_table == 0u) {
        mode = 6;
        record->target_value = 78.0f;
        record->base_value = 78.0f;
    } else {
        if (members->scale_object->category == 2) {
            record->random_seed = members->index + 1u;
            first = self->f4.car_record;
        }
        const float level = first->target_speed;
        mode = 7;
        record->target_value = level;
        record->base_value = level;
        if (members->scale_object->category != 0) mode = -1;
    }

    const Ptr<Object_088984E4> owner = self->f0;
    if (owner != 0u) record->fE = func_088B1A18(game, owner);
    if (record->fE == 0u) {
        const u32 kind = func_088B1A0C(game, self->f0);
        if (kind - 2u < 2u) record->fE = 1u;
    }
    record->amount = 1.0f;
    record->f70 = 1.0f;
    record->f74 = 1.0f;
    advance_random_seed(game, record);
    record->second_random_seed = record->random_seed | 1u;
    advance_second_random_seed(game, record);
    func_088C4D20(game, self);

    const Ptr<Object_088BBED4> follower = self->f1C;
    if (follower == 0u) return;
    if (call_virtual(game, follower, 8u, {follower}).v0 == 0u) {
        return;
    }
    if (mode == -1 && members->car_record != 0u && members->scale_object != 0u && members->data_table != 0u) {
        mode = signed_of(choose_path_point_id(game, follower, members));
    }
    mode = signed_of(call_virtual(game, follower, 0x24u, {follower, static_cast<u32>(mode)}).v0);
    reset_and_select_target_point(game, static_cast<u32>(mode), self);
    if (mode == 3) record->fE = 1u;
    if (record->fE != 0u) return;

    GT_LOCAL(Object_088C50B8, sequence, 8u);
    func_088C50B8(game, &sequence, follower, record->phase);
    const s32 length = s32_at(game, address_of(sequence));
    s32 index = length + signed_of(record->index) - 1;
    while (index >= length) index -= length;
    const Ptr<Object_088C2724_step> step = func_088C50C4(game, pointer_cast<Object_088C50C4>(&sequence), static_cast<u32>(index));
    float span = step->span;
    if (span < 0.0f) span = -span;
    if (span != 0.0f && !(1200.0f <= span)) {
        record->fE = 1u;
        return;
    }

    // The request handed to the follower's handler (frame +0x10) and the position it is asked about (frame +0x38).
    put(game, frame.at(0x18u), static_cast<u32>(mode));
    put(game, frame.at(0x10u), 1u);
    put(game, frame.at(0x14u), 1u);
    const u32 from = members->index;
    const Ptr<Object_08865F04_2> to = members->data_table;
    put(game, frame.at(0x1Cu), record->index);
    const Ptr<float> position = get_entry_data(game, to, from);
    const float target = *position;
    const Ptr<Object_088BC31C_scale_object> anchor = members->scale_object;
    put_float(game, frame.at(0x24u), 200.0f);
    put_float(game, frame.at(0x20u), target);
    put_float(game, frame.at(0x38u), anchor->x_coordinate);
    put_float(game, frame.at(0x3Cu), anchor->z_coordinate);
    put_float(game, frame.at(0x40u), anchor->y_coordinate);
    const u32 holder = call_virtual(game, follower, 0x1Cu, {follower}).v0;
    call_virtual(game, holder, 8u, {holder, follower, frame.at(0x10u)});

    const Ptr<Object_088BC31C_scale_object> anchor_now = members->scale_object;
    const float dx = float_at(game, frame.at(0x38u)) - anchor_now->x_coordinate;
    const float dy = float_at(game, frame.at(0x3Cu)) - anchor_now->z_coordinate;
    const float angle = compute_arctangent2(game, -dx, dy);
    const Ptr<Object_088BC31C_scale_object> anchor_last = members->scale_object;
    local_4 = angle;
    local_0 = anchor_last->angle;
    float turn = get_angle_difference(game, &local_4, &local_0);
    if (turn < 0.0f) turn = -turn;
    if (float_of(0x3DD67750u) < turn) record->fE = 1u;
}

} // namespace gt::game
