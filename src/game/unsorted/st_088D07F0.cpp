// Structured rewrites of functions from 088D07F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0884.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Splits the float argument against the period 0x088FB028(source) returns: a count (index, +1 above the period, -1 below zero) goes
// to +0x10..+0x1C of the object (a0) and the wrapped value to the floats at +0 and +4. a1 = index, a2 = source, f12 = value.
GT_FUNCTION(0x088D07F0u, set_wrapped_value_and_lap, Void, (Game &game, Ptr<Object_0888C228_1> self, u32 index, u32 source, float value)) {
    GT_FRAME(0x30u);
    u32 count = index;
    float wrapped = value;
    if (get_first_header_float(game, source) < value) {
        count = index + 1u;
        wrapped = value - get_first_header_float(game, source);
    }
    if (value < 0.0f) {
        count -= 1u;
        wrapped = value + get_first_header_float(game, source);
    }
    self->f10 = count;
    self->current_position = wrapped;
    self->previous_position = wrapped;
    self->lap_count = count;
    self->f18 = count;
    self->current_lap = count;
}

// Sets the byte at +0x25 of the object (a0); when the low byte of the flag (flag_word) is 1, also +0x27 = 1 and copies +0x78 to +0x74.
GT_FUNCTION(0x088D08B8u, initialize_timestamp_flags, Void, (Game &game, Ptr<Object_0888C228_1> object, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    object->f25 = 1u;
    if (flag != 1u) {
        return;
    }
    const u32 field_78 = object->time;
    object->is_flagged = flag;
    object->accumulated_value = field_78;
}

// Sets the byte at +0x25 of the object (a0) and stores the value (a1) at +0x74; when the low byte of flag_word is 1, also stores it at +0x27,
// the value at +0x194, and at +0x7C when it is below what is there (unsigned).
GT_FUNCTION(0x088D08E0u, set_value_and_track_lowest, Void, (Game &game, Ptr<Object_0888C228_1> object, u32 value, u32 flag_word)) {
    object->f25 = 1u;
    const u32 flag = flag_word & 0xFFu;
    object->accumulated_value = value;
    if (flag != 1u) {
        return;
    }
    const u32 lowest = object->lowest_value;
    object->is_flagged = flag;
    const bool below = value < lowest;
    object->total_time = value;
    if (below) object->lowest_value = value;
}

// Returns 1 when the words at +0x78 and +0x7C of the object (a0) are equal and are not 0x481907FF.
GT_FUNCTION(0x088D09E8u, has_matching_valid_time, Word, (Game &game, Ptr<Object_088D09E8> object)) {
    const u32 field_7C = object->f7C;
    const u32 field_78 = object->f78;
    return field_78 == field_7C && field_78 != 0x481907FFu ? 1u : 0u;
}

// Counts down the positive counter at +0x4C of the object (a0); returns 1 on the step that reaches zero.
GT_FUNCTION(0x088D0AB4u, tick_countdown, Word, (Game &game, Ptr<Object_0888C228_1> object)) {
    const s32 count = signed_of(object->countdown);
    u32 expired = 0u;
    if (count > 0) {
        object->countdown = static_cast<u32>(count - 1);
        if (count == 1) expired = 1u;
    }
    return expired;
}

// Returns 0x088D201C(a1) plus the float argument, in sixtieths, converted to thousandths (truncated).
GT_FUNCTION(0x088D0C80u, add_ticks_to_time, Word, (Game &game, Ptr<Object_0888C228_1>, u32 a1, float ticks)) {
    GT_FRAME(0x20u);
    const u32 base = get_time_in_minute_thousandths(game, a1);
    const float thousandths = ticks / 60.0f * 1000.0f;
    return base + static_cast<u32>(gt::trunc_word(thousandths));
}

// When the record (a0) is enabled (+0x34) and has entries (+0x2C): samples the last one of the object a2 (0x088FAE64, 0x088FB17C),
// converts it with 0x088D0C80, runs 0x088D0934 with a3 if the byte at a1 is set, and stores the result at +0x140.
GT_FUNCTION(0x088D1034u, record_last_row_crossing_time, Void, (Game &game, Ptr<Object_0888C228_1> record, Ptr<u8> pointer, Ptr<Object_08898918_1> source, u32 extra)) {
    GT_FRAME(0x20u);
    if (record->mode == 0u) {
        return;
    }
    const u32 count = record->slot_index;
    if (count == 0u) {
        return;
    }
    const float sample = get_row_value_3(game, source, count - 1u, 0u);
    const float upper = record->previous_position;
    const float lower = record->current_position;
    const float mapped = get_crossing_ratio_3(game, source, sample, upper, lower);
    const u32 converted = add_ticks_to_time(game, record, pointer, mapped);
    const u32 enabled = *pointer;
    if (enabled != 0u) record_sample_and_best_delta(game, record, extra, converted);
    record->last_row_crossing_time = converted;
}

// Per-object state machine on holder->+0x54 (a0 = holder, a1 = passed on to 0x088D0F38, a2 = context, a3 = object used by the
// angle helpers): counts the scene's active indices, turns three values of the list into angles and moves to the next state.
GT_FUNCTION(0x088D13E0u, update_passage_state_machine, Void, (Game &game, Ptr<Object_0888C228_1> holder, u32 param, Ptr<Object_08865F04_2> context, Ptr<Object_08898918_1> object)) {
    GT_FRAME(0x80u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);

    const Ptr<Object_088D13E0_scene> scene = get_entry_vehicle(game, context, param);
    const s32 count = signed_of(call_virtual(game, scene, 0x8Cu, {scene}).v0);
    const Ptr<Object_08865F04_2> inner = word(game, context + 0x14Cu);
    bits(local_0) = 0u;
    bits(local_4) = 0u;
    bits(local_8) = 0u;
    const u32 list = call_virtual(game, inner, 0x2Cu, {inner}).v0;
    put(game, frame.at(0x30u), context->race_session.channel.tail);

    s32 inside = 0;
    for (s32 index = 0; index < count; ++index) {
        if (call_virtual(game, scene, 0x94u, {scene, static_cast<u32>(index)}).v0 != 0u) ++inside;
    }

    call_virtual(game, list, 0x34u, {list, address_of(local_0)});
    call_virtual(game, list, 0x3Cu, {list, address_of(local_4)});
    call_virtual(game, list, 0x40u, {list, address_of(local_8)});

    const float raw0 = local_0;
    const float angle0 = wrap_by_period_3(game, object, raw0);
    const float raw1 = local_4;
    local_0 = angle0;
    const float angle1 = wrap_by_period_3(game, object, raw1);
    const float raw2 = local_8;
    local_4 = angle1;
    const float angle2 = wrap_by_period_3(game, object, raw2);
    const float start = local_0;
    const float heading = holder->current_position;
    local_8 = angle2;
    const float first_delta = get_wrapped_difference_2(game, pointer_cast<Object_088FB100>(object), 0u, start, heading);
    const float second_delta =
        get_wrapped_difference_2(game, pointer_cast<Object_088FB100>(object), 0u, local_8, holder->current_position);

    const u32 state = holder->passage_state;
    // What the jump through the table at 0x08C89E94 leaves as the return value: the entry's address.

    switch (state) {
    case 1u:
        holder->passage_state = 2u;
        return;
    case 2u: {
        if (call_nested_object_query(game, holder, param, context) != 0u) {
            holder->passage_state = 3u;
        }
        const u32 crossed = get_turn_orientation_2(game, pointer_cast<Object_088FB144>(object), local_8, holder->previous_position, holder->current_position);
        if (crossed != 0u) {
            holder->passage_state = 5u;
            return;
        }
        if (inside != 0) return;
        holder->passage_state = 5u;
        if (std::fabs(first_delta) < std::fabs(second_delta)) {
            holder->passage_state = 6u;
        }
        return;
    }
    case 3u:
        holder->passage_state = 4u;
        return;
    case 4u:
        if (call_nested_object_query(game, holder, param, context) != 0u) return;
        holder->passage_state = 2u;
        return;
    case 5u:
    case 6u:
        holder->passage_state = 0u;
        return;
    default:
        break;
    }

    // State 0, and any state above 6.
    if (inside == 0) return;
    const s32 past_first = signed_of(get_turn_orientation_2(game, pointer_cast<Object_088FB144>(object), local_0, holder->previous_position, holder->current_position));
    if (past_first > 0) {
        holder->passage_state = 1u;
        return;
    }
    const s32 past_second = signed_of(get_turn_orientation_2(game, pointer_cast<Object_088FB144>(object), local_4, holder->previous_position, holder->current_position));
    if (past_second < 0) {
        holder->passage_state = 1u;
        return;
    }
    if (count == inside) {
        const float range =
            get_wrapped_difference_2(game, pointer_cast<Object_088FB100>(object), 0u, local_4, local_0);
        const float offset =
            get_wrapped_difference_2(game, pointer_cast<Object_088FB100>(object), 0u, holder->current_position, local_0);
        if (offset < range) {
            if (0.0f < offset) {
                holder->passage_state = 1u;
                return;
            }
        }
    }

    if (inside <= 0) return;
    compute_view_from_track(game, word(game, frame.at(0x30u)), frame.at(0xCu), frame.at(0x18u), 6u, holder->current_position, 0.0f);
    const Ptr<Object_088D13E0_vtable> vtable = scene->method_table;
    const u32 method = vtable->method;
    low_word_before(game, method);
    const Ptr<Object_088D13E0_bounds> bounds = call_address(game, method, {scene}).v0;
    const float span = bounds->bound - float_at(game, frame.at(0x1Cu));
    // a1 goes on to 0x088D2DE0 as the virtual call left it.
    const float movement = normalize_angle(game, span);
    if (!(std::fabs(first_delta) < std::fabs(second_delta))) return;
    if (float_of(0x3FB2B8C3u) < std::fabs(movement)) holder->passage_state = 1u;
}

// Copies three words from the source (a1) to the destination (a0) and returns the destination.
GT_FUNCTION(0x088D1DACu, copy_three_words, Void, (Game &game, Ptr<Object_088D1D90> destination, Ptr<Object_088D1D90> source)) {
    const u32 first = source->key;
    const u32 third = source->f8;
    const u32 second = source->f4;
    destination->key = first;
    destination->f4 = second;
    destination->f8 = third;
}

// Gathers the first word of the sixteen 12-byte entries at +0x23C of the object (holder) into the array at a1.
GT_FUNCTION(0x088D2674u, gather_entry_first_words, Void, (Game &game, Ptr<Object_088D1858_2> holder, Ptr<u32> out)) {
    const Ptr<Object_088D2674_entries> entries = holder + 0x23Cu;
    for (u32 i = 0u; i < 16u; ++i) {
        const u32 value = entries[i].f0;
        out[i] = value;
    }
}

// Clears the four bytes at +0x58 of the block the holder (a0) points to.
GT_FUNCTION(0x088D4D24u, clear_delay_start_seconds, Word, (Game &game, Ptr<Object_08861CB0_1> holder)) {
    Ptr<Object_08847958_result> address = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        address = holder->inner + i;
        address->delay_start_seconds = 0u;
    }
    return address;
}

// Sets the byte at +0x4E of the table the holder (a0) points to and copies four halfwords from a1 to its +0x40.
GT_FUNCTION(0x088D4D48u, set_grid_list, Void, (Game &game, Ptr<Object_08861CB0_1> holder, Ptr<u16> source)) {
    holder->inner->f4E = 1u;
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_088D5AA8_result> table = holder->inner;
        const u32 value = source[i];
        table->grid_list[i] = value;
    }
}

} // namespace gt::game
