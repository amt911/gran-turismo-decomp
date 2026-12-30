// Structured rewrites of functions from 0893B6EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0893B6EC {

using namespace gt::game::structured;

namespace {

// The FPU's add / subtract / divide with the PSP's default NaN for the infinities that meet.
static float psp_add_557(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return float_of(0x7FC00000u);
    return a + b;
}
static float psp_sub_557(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return float_of(0x7FC00000u);
    return a - b;
}
static float psp_div_557(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return float_of(0x7FC00000u);
    return a / b;
}

} // namespace

} // namespace st_0893B6EC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0893B6EC;

// Weighted sum of two angles: each goes through 0x0893C54C, they are brought within pi of each other, and the sum goes
// through 0x0893C54C again.
GT_FUNCTION(0x0893C6A8u, blend_two_angles, Float, (Game &game, Ptr<float> first_weight, Ptr<float> first_source, Ptr<float> second_weight, Ptr<float> second_source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    Saved saved(game.rt, game.ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}, {52u, 0x20u}});
    float first = normalize_angle_2(game, first_source);
    float second = normalize_angle_2(game, second_source);
    const float difference = first - second;
    if (float_of(0x40490FDBu) <= difference) {
        second = second + float_of(0x40C90FDBu);
    } else if (difference < float_of(0xC0490FDBu)) {
        first = first + float_of(0x40C90FDBu);
    }
    local_0 = first * *first_weight + second * *second_weight;
    return normalize_angle_2(game, &local_0);
}

// Resets the record at word(self + 8) + 0x778 when 0x0893ECA4(self) is non-zero, and when it still is and the class byte
// [word(self + 0xC) + 0x282] is 3 fills the global tables once (n = min(halfword +0x170 + 1, 12) entries from +0x17C).
GT_FUNCTION(0x0893EEC4u, reset_and_build_power_table, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (forward_to_embedded_object(game, self) == 0u) return;
    const Ptr<Object_0893EEC4_record> record = self->state + 0x778u;
    record->f0 = 0u;
    record->f4 = 1.0f;
    record->f9 = 0u;
    record->f8 = 0u;
    if (forward_to_embedded_object(game, self) == 0u) return;
    constexpr u32 kDone = &g_power_table_done_marker;
    if (u8_at(game, kDone) != 0u) {  return; }
    const Ptr<CarRecord> owner = self->record;
    if (owner->vehicle_state.profile_type != 3u) {  return; }
    const Ptr<Object_0894BFA0> table = address_of(owner->engine);
    s32 count = table->f0.key_count + 1;
    if (count >= 13) count = 12;
    g_slide_rate_table = static_cast<u32>(count);
    g_08CF2A7C = 0u;
    g_08CF2A4C = 0u;
    for (s32 i = 0; i < count - 1; ++i) {
        const u32 offset = static_cast<u32>(i) * 4u;
        const float speed = float_at(game, table + 0xCu + offset);
        const float load = float_at(game, table + 0x6Cu + offset) / float_of(0x411CCCCDu);
        float value = psp_mul(speed, float_of(0x42700000u)) / float_of(0x40C90FDBu);
        value = psp_mul(value, load);
        value = value / float_of(0x44330CCDu);
        value = psp_mul(value, float_of(0x3F3C49BAu));
        put_float(game, data_power_speed_table + offset, speed);
        put_float(game, data_power_value_table + offset, value);
    }
    put8(game, kDone, 1u);
}

// Runs 0x0894052C, 0x08940328 and 0x08940290 on the car with `source`, then 0x08940218 with 1.
GT_FUNCTION(0x089405ACu, apply_car_mode_balance_feedback, Void, (Game &game, Ptr<Car> car, Ptr<Object_08940218_1> source, Ptr<Object_088A6068_1> owner)) {
    {
        GT_FRAME(0x10u);
        apply_mode_from_record(game, car, source);
        configure_balance_values(game, car, source, owner);
        apply_request_modes(game, car, source);
    }
    apply_feedback_request(game, car, source, 1u);
}

// Resets the car `self`: clears the flags, runs the start state 0x0894106C (mode 2 for modes 0 / 8), the component
// resets, the boost from setup + 0x1474, then tail-calls 0x08949DC4.
GT_FUNCTION(0x08941510u, reset_at_pose, Void, (Game &game, Ptr<Car> self, u32 second, u32 first_word, u32 second_word, u32 mode, float x, float y, float z, float angle)) {
    const Ptr<CarState> state = self->state;
    const Ptr<CarRecord> setup = self->record;
    {
        GT_FRAME(0x10u);
        state->state_flags = 0u;
        state->f578 = 0u;
        state->grounded_count = 0u;
        state->flagged_count = 0u;
        place_at_pose(game, self, second, first_word, second_word, mode == 0u || mode == 8u ? 2u : 0u, x, y, z, angle);
        reset_car_race_state_records(game, self);
        reset_wheel_records(game, self);
        func_08957B18(game, self);
        reset_boost(game, self, 0u);
        state->f5BC = 0.0f < setup->f1470 ? float(setup->reset_value) : 0.0f;
        state->f5C0 = 0u;
        state->f5B8 = 0u;
        func_08957148(game, self);
        reset_feedback_record(game, self);
        update_rate_factors(game, self);
        state->engine_stopped = 0u;
        state->angle_reset_flag = 0u;
        func_08945654(game, state);
        reset_and_build_power_table(game, self);
        if (setup->layout == 8u) init_state_from_speed(game, self);
        apply_wheel_load_offsets(game, self);
    }
    reset_smoothed_engine_speed(game, self);
}

} // namespace gt::game
