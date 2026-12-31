// Structured rewrites of functions from 08946130 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08946130 {

using namespace gt::game::structured;

namespace {

// add.s / mul.s with the first operand's NaN winning, as the original: the host compiler may swap the operands of + and *.
static float add_r285(float a, float b) { return std::isnan(a) ? a + 0.0f : a + b; }
static float mul_r285(float a, float b) { return std::isnan(a) ? a + 0.0f : psp_mul(a, b); }

} // namespace

} // namespace st_08946130
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08946130;

// Scaled ratio of the sub-record's (+8 of argument 0) +57C/+580 fields, times what 0x08947BA4 returns (called with f0 = 1 - ratio), less 1.
// -1 when the limit at +530/+534 is not above the ratio or the byte at +5F8 is not above the one at 0x08CDE05B; 0 by the other two bytes.
GT_FUNCTION(0x08947E60u, get_scaled_ratio_minus_one, Float, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x20u);
    const Ptr<CarState> record = self->state;
    const float scale = static_cast<float>(record->rpm_limit);
    const float unit = float_of(0x38DBC304u);
    const float pad = g_08CF2EA4;
    float sum = add_r285(record->engine_torque, record->extra_torque);
    sum = mul_r285(sum, scale);
    sum = mul_r285(sum, unit);
    const float mid = sum + pad;
    const float total = pad + mid;
    const float ratio = sum / total;
    float limit = record->f5F9 == 2u ? float(record->throttle) : float(record->throttle_input);
    if (limit <= ratio) {
        return -1.0f;
    }
    const float complement = 1.0f - ratio;
    const float arg = (limit - ratio + (limit - ratio)) / complement;
    // f12 is still the function's own; f0 holds the complement, which a callee that leaves f0 alone hands back.
    const float response = get_normalized_value_in_range(game, self);
    const float scaled = mul_r285(arg, response);
    const s32 byte_at_5f8 = static_cast<s32>(record->gear);
    if (!(g_scaled_ratio_threshold < byte_at_5f8)) {
        return -1.0f;
    }
    if (1.0f < scaled) {
        const bool low = byte_at_5f8 < g_scaled_ratio_low_threshold;
        const bool high = g_scaled_ratio_high_threshold < byte_at_5f8;
        return (low || high) ? 0.0f : scaled - 1.0f;
    }
    return scaled - 1.0f;
}

// A signed limit for the object (a0): a magnitude from the state's (+8) speed, capped by twice a curve value of the record
// that 0x0894268C picks, with the sign of the state's float +0x520.
GT_FUNCTION(0x089481FCu, get_limited_lateral_acceleration, Float, (Game &game, Ptr<Car> object)) {
    GT_FRAME(0x30u);
    const Ptr<CarState> state = object->state;
    const Ptr<CarRecord> table = object->record;
    const float input = state->steering_angle;
    const float speed = state->speed;
    const float response = compute_tangent(game, input);
    float magnitude = mul_r285(speed, response);
    magnitude = magnitude / table->wheel_base;
    magnitude = mul_r285(magnitude, state->speed);
    if (magnitude < 0.0f) magnitude = -magnitude;

    const u32 side = 0.0f < state->steering_angle ? 1u : 0u;
    const Ptr<Object_089481FC_wheel> wheel = get_indexed_state_member(game, object, side);
    const Ptr<Object_089481FC_target> target = get_slot_by_row_and_column(game, table, side, wheel->column_index);
    float slip = state->steering_angle * 1.5f;
    if (slip < 0.0f) slip = -slip;
    const float curve = evaluate_curve_at(game, address_of(target->curve), slip);
    float bound = mul_r285(curve, target->limit);
    bound = bound + bound;
    if (bound < 0.0f) bound = -bound;
    if (bound < magnitude) magnitude = bound;
    if (state->steering_angle < 0.0f) magnitude = -magnitude;
    return magnitude;
}

} // namespace gt::game
