// Structured rewrites of functions from 08935640 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08935640 {

using namespace gt::game::structured;

namespace {

// One FPU operation each, kept out of line so the original's `fs op ft` order decides which NaN comes out.
[[gnu::noinline]] static float mul_r157(float fs, float ft) { return psp_mul(fs, ft); }
[[gnu::noinline]] static float add_r157(float fs, float ft) { return fs + ft; }
[[gnu::noinline]] static float sub_r157(float fs, float ft) { return fs - ft; }
[[gnu::noinline]] static float div_r157(float fs, float ft) { return fs / ft; }

} // namespace

} // namespace st_08935640
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08935640;

// Writes the text a2 into entry a1 of the table at owner (a0): the entry's word +0x10 (or -1 when out of range) is tried
// under the owner's lock (0x08B344E0) with 0x0893A61C; a zero answer copies the text and commits with 0x0893A4AC.
// Returns the table's writer handle at +0xC, or 0 when the index is past the count.
GT_FUNCTION(0x08938984u, read_row_through_cache, Void, (Game &game, Ptr<Object_089382B0> owner, u32 index, Ptr<Object_0880D054_2> text)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08938AA4_1> table = owner->f4;
    const u32 count = table->entry_count;
    if (index >= count) {
        return;
    }
    const u32 writer = table->data_size;
    u32 record = 0xFFFFFFFFu;
    if (signed_of(index) >= 0 && signed_of(index) < signed_of(count)) record = table->entries[index].f0;
    const u32 lock = owner + 0x3Cu;
    const Ptr<Object_08939F4C> slot = address_of(owner->f28);
    gt_libc_page_heap_heap_lock(game, lock);
    if (copy_entry_by_two_keys(game, slot, record, index, text) == 0u) {
        const Ptr<Object_08938AA4_1> table_now = owner->f4;
        const Ptr<u8> target = owner->resource_base + table_now->entries[index].f4;
        if ((table_now->flags & 1u) != 0u) {
            read_and_decode_row(game, owner, target, text);
        } else {
            gt_libc_memcpy(game, text, target, writer);
        }
        replace_least_used_entry(game, slot, record, index, address_of(text->buffer[0u]));
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Sets up the state (self+8) from the parameter table (self+0xC) at a scale (f12) capped by the table's float +0x1360:
// scaled vectors, a clamped rate and its angle, the four records of 0x08955300 and two more scaled floats.
GT_FUNCTION(0x08940610u, reset_state_at_speed, Void, (Game &game, Ptr<Car> self, float requested)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_0, 0u);
    const Ptr<CarRecord> table = self->record;
    float scale = table->target_speed;
    const Ptr<CarState> state = self->state;
    if (!(scale < requested)) scale = requested;
    state->body_yaw_rate = 0.0f;
    state->body_pitch_rate = 0.0f;
    state->roll_rate = 0.0f;
    state->pitch_rate = 0.0f;
    state->euler_roll_rate = 0.0f;
    state->yaw_rate = 0u;
    for (u32 axis = 0u; axis < 3u; ++axis) {
        state->velocity.velocity[axis] = mul_r157(scale, float_at(game, state + 0x1Cu + axis * 4u));
    }
    bits(state->f6D8) = bits(state->euler[2u]);
    const Ptr<Object_0893EB08> group = address_of(table->vehicle_state);
    state->planar_speed = scale;
    func_0894020C(game, self, scale);
    const u32 handle = get_gear_for_engine_speed(game, self, 0u, scale);
    func_0895DCAC(game, self, handle);

    const u32 kind = state->gear;
    const float ratio = table->vehicle_state.gear_speeds[kind];
    state->drive_factor = 1.0f;
    state->engine_speed = mul_r157(scale, ratio);
    scale_value_to_floor(game, group, address_of(state->engine_speed), address_of(state->drive_factor));

    // Keep the rate between the table's two limits (rpm, turned into radians per second).
    const float per_rpm = float_of(0x3DD67750u);
    const u32 lower_rpm = table->engine.fCE;
    float rate = state->engine_speed;
    const float lower = static_cast<float>(signed_of(lower_rpm)) * per_rpm;
    if (rate < lower) {
        rate = lower;
        state->engine_speed = lower;
    } else {
        const float upper = static_cast<float>(signed_of(table->engine.limit)) * per_rpm;
        if (upper < rate) {
            rate = upper;
            state->engine_speed = upper;
        }
    }
    state->f57A = 0u;
    const u32 rpm = static_cast<u32>(gt::trunc_word(mul_r157(rate, 60.0f) / float_of(0x40C90FDBu)));
    state->rpm_limit = rpm;
    if (!(table->engine.multiplier_limit == 0.0f)) {
        state->rpm_history[0u] = rpm;
        if (0.0f < table->engine.base_values[1u]) state->rpm_history[1u] = rpm;
        const u32 current = static_cast<u32>(state->rpm_limit);
        const float curve = get_capped_curve_multiplier(game, address_of(table->engine), current, current, &local_0);
        const u32 current_half = u16(state->rpm_limit);
        state->curve_average = curve;
        state->f584 = 1.0f;
        state->rpm_display = current_half;
        state->f5A0 = 0.0f;
        state->f59C = 1.0f;
        state->gauge_mode = 0u;
    }
    state->f5F9 = 1u;
    state->f5EC = 1.0f;
    state->f732 = 0xFFFFFFFFu;
    state->speed = scale;
    state->lateral_speed = 0.0f;
    state->f733 = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_08940610_record> record = get_indexed_state_member(game, self, index);
        record->f30 = scale;
        record->f34 = scale;
    }
    for (u32 index = 0u; index < 2u; ++index) {
        const u32 overridden = group->override_flag;
        float value = group->inverse_spring[index];
        if (overridden != 0u) value = group->inverse_spring[group->driven_axle];
        state->driven_wheel_speeds[index] = mul_r157(scale, value);
    }
    const u32 layout = table->layout;
    if (layout == 8u) init_state_from_speed(game, self);
    set_aid_state_by_speed(game, self);
    reset_position_history(game, self);
}

} // namespace gt::game
