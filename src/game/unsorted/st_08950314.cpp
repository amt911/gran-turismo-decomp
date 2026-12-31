// Structured rewrites of functions from 08950314 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08950314 {

using namespace gt::game::structured;

namespace {

// `a + b` and `a * b` as the FPU does them when both are NaN: the first operand's NaN wins, whatever order the compiler picks.
static float ordered_add_r524(float a, float b) {
    return std::isnan(a) ? a + a : a + b;
}
static float ordered_mul_r524(float a, float b) {
    return std::isnan(a) ? a + a : psp_mul(a, b);
}
// Copies `words` words as the compiler's block copy does: four loads then four stores, the remainder one by one.
static void copy_words_r524(Runtime &rt, u32 to, u32 from, u32 words) {
    u32 i = 0u;
    for (; i + 4u <= words; i += 4u) {
        const u32 first = word(rt, from + i * 4u);
        const u32 second = word(rt, from + i * 4u + 4u);
        const u32 third = word(rt, from + i * 4u + 8u);
        const u32 fourth = word(rt, from + i * 4u + 12u);
        put(rt, to + i * 4u, first);
        put(rt, to + i * 4u + 4u, second);
        put(rt, to + i * 4u + 8u, third);
        put(rt, to + i * 4u + 12u, fourth);
    }
    for (; i < words; ++i) put(rt, to + i * 4u, word(rt, from + i * 4u));
}
// Tail call with float arguments (tail_call passes only the integer argument registers; a tail callee reads its floats from f12+).
static void tail_call_float_r524(AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                                 std::initializer_list<float> floats) {
    unsigned reg = 12u;
    for (const float value : floats) {
        if (reg <= 19u) ctx.fpr[reg++] = value;
    }
    tail_call(ctx, address, arguments);
}

} // namespace

} // namespace st_08950314
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08950314;

// Gives the object's sub-object (+8) a damped step: its blend is scale (+0x520) times the +0x80 float of the object's
// +0xC part when the +0x50C byte is 3, else 11.25 times scale, divided by 0x08958AA0(a0) when 0x08958904(a0) is
// non-zero. Moves +0x758 / +0x75C toward the blend, stores the velocity at +0x760; f0 = velocity.
GT_FUNCTION(0x08950314u, step_damped_value, Void, (Game &game, Ptr<Car> owner)) {
    GT_FRAME(0x20u);
    const Ptr<CarState> sub = owner->state;
    const u32 mode = sub->gear_state;
    const float scale = sub->steering_angle;
    float blend = 0.0f;
    if (mode == 3u) {
        const Ptr<CarRecord> part = owner->record;
        blend = ordered_mul_r524(part->f80, scale);
    } else {
        blend = ordered_mul_r524(scale, 11.25f);
    }
    if (is_feedback_flag_set(game, owner) != 0u) {
        blend = blend / get_feedback_scale(game, owner);
    }
    const float step = float_of(0x3C88AB7Cu);  // the frame time, about 1 / 59.94
    const float old_x = sub->damped_x;
    const float old_y = sub->damped_y;
    const float error = blend - old_x;
    const float velocity = ordered_add_r524(ordered_mul_r524(error, 200.0f), ordered_mul_r524(old_y, -20.0f));
    const float y = ordered_add_r524(old_y, ordered_mul_r524(velocity, step));
    const float x = ordered_add_r524(old_x, ordered_mul_r524(y, step));
    sub->f760 = velocity;
    sub->damped_y = y;
    sub->damped_x = x;
}

// For the four wheels of `object`, writes a float pair into the block from 0x08955300: the size pair (+0x28/+0x2C of the data at
// +8) scaled by the axle's factor, mirrored for even wheels, then moved by the offset pair (+0x1C/+0x20), added in front.
GT_FUNCTION(0x0895469Cu, compute_wheel_offsets_xy, Void, (Game &game, Ptr<Car> object)) {
    GT_FRAME(0x20u);
    const Ptr<CarState> data = object->state;
    const Ptr<CarRecord> table = object->record;
    for (u32 wheel = 0u; wheel != 4u; ++wheel) {
        const Ptr<Object_0895469C_point> point = get_indexed_state_member(game, object, wheel);
        const float width = table->half_track_widths[wheel >> 1];
        float x = ordered_mul_r524(data->right.x, width);
        float y = ordered_mul_r524(width, data->right.y);
        if ((wheel & 1u) == 0u) {
            x = -x;
            y = -y;
        }
        point->f0 = x;
        point->f4 = y;
        const float reach = table->f10[wheel >> 1];
        const float shift_x = ordered_mul_r524(data->forward.x, reach);
        const float shift_y = ordered_mul_r524(reach, data->forward.y);
        const float old_x = point->f0;
        const float old_y = point->f4;
        if (wheel < 2u) {
            point->f0 = ordered_add_r524(shift_x, old_x);
            point->f4 = ordered_add_r524(shift_y, old_y);
        } else {
            point->f0 = old_x - shift_x;
            point->f4 = old_y - shift_y;
        }
    }
      // the rear axle's address, left from the last wheel
}

// Adds `sample` to the ring of 12 words at +0x2C of `object` (position +0x5C, negative while still filling) and stores at +0x24
// three times the sum divided by the number of samples, plus 25 per sample, minus 25.
GT_FUNCTION(0x08958C18u, update_rolling_average, Word, (Game &game, Ptr<World> object, u32 sample)) {
    GT_FRAME(0x10u);
    const s32 position = signed_of(object->position);
    u32 sum = 0u;
    s32 samples;
    u32 base;
    if (position < 0) {
        samples = position + 12;
        object->sample_buffer[samples] = sample;
        for (s32 i = 0; i < samples; ++i) sum += object->sample_buffer[i + 1u];
        base = static_cast<u32>(samples) * 25u;
        object->position = static_cast<u32>(position) + 1u;
    } else {
        object->sample_buffer[position] = sample;
        for (u32 i = 0u; i != 12u; ++i) sum += object->sample_buffer[i];
        const u32 next = static_cast<u32>(position) + 1u;  // wraps, as `addiu` does
        object->position = next;
        if (signed_of(next) >= 12) object->position = 0u;
        samples = 12;
        base = 300u;
    }
    const u64 tripled = static_cast<u64>(sum) * 3u;
    const u32 average = static_cast<u32>(divide_unsigned_int64(game, static_cast<u32>(tripled), static_cast<u32>(tripled >> 32), static_cast<u32>(samples), static_cast<u32>(samples >> 31)));
    const u32 result = base + average - 25u;
    object->rolling_average = result;
    return result;
}

// Updates the record 0x08959180 returns for owner a0 with packet a1 (its first word an id) and new id a2: moves the
// record's 0x34 bytes at +4 to +0x3C, sets the new id at +0x38, copies the packet's 0x34 bytes to +4, then advances the
// state at +0xA0 and its counters; returns 1 for an id of 0 or -1, the packet's id when unchanged, -1/1/2 by state,
// else the new +0xA4 count.
GT_FUNCTION(0x08959C9Cu, record_entry_event, Void, (Game &game, Ptr<Car> owner, Ptr<Object_08959C9C_1> packet, u32 id)) {
    GT_FRAME(0x10u);
    if (packet->f0 + 1u < 2u) {
        return;
    }
    const Ptr<Object_089593B8> record = get_indexed_entry_block(game, owner->world, owner->state->slot_state[0u]);
    const u32 previous_id = record->first_sample.sample_time;
    const u32 packet_id = packet->f0;
    if (previous_id == packet_id) {
        return;
    }
    record->start_time = record->second_timestamp;
    copy_words_r524(game, record + 0x3Cu, record + 4u, 13u);
    record->second_timestamp = id;
    copy_words_r524(game, record + 4u, packet, 13u);
    if (record->start_id == 0xFFFFFFFFu) record->start_id = id;
    const u32 state = record->state;
    if (state == 0u) {
        return;
    }
    if (state == 3u) {
        return;
    }
    if (state == 1u) {
        record->state = 2u;
        return;
    }
    const s32 first = signed_of(record->first_sample.sample_time);
    const s32 limit = signed_of(record->second_sample.sample_time);
    const s32 available = signed_of(record->second_timestamp);
    const s32 previous = signed_of(record->start_time);
    if (first < limit && available > 0 && previous > 0 && first > 0 && limit > 0)
        record->record_count += 1u;
    s32 left = signed_of(static_cast<u32>(available) - static_cast<u32>(previous));
    if (left < 0) left = 0;
    record->total_left += static_cast<u32>(left);
    if (signed_of(record->max_left) < left) record->max_left = static_cast<u32>(left);
    if (left >= 0x258) record->large_left_count += 1u;
    s32 moved = signed_of(id - static_cast<u32>(first));
    if (moved < 0) moved = 0;
    record->total_moved += static_cast<u32>(moved);
    if (signed_of(record->max_moved) < moved) record->max_moved = static_cast<u32>(moved);
    if (moved >= 0x5DC) record->large_moved_count += 1u;
    const u32 count = record->count;
    const u32 next = count + 1u;
    if (count != 0u) {
        const s32 earlier = signed_of(record->since_first);
        record->total_earlier += static_cast<u32>(earlier);
        if (signed_of(record->max_earlier) < earlier) record->max_earlier = static_cast<u32>(earlier);
        if (earlier >= 0x708) record->large_earlier_count += 1u;
    }
    record->count = next;
    record->since_first = static_cast<u32>(moved);
}

} // namespace gt::game

