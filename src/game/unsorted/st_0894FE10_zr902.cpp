// Structured rewrites of functions from 0894FE10 on, in address order (each was a register-style body before; same address, same behaviour).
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
namespace st_0894FE10_zr902 {

using namespace gt::game::structured;

namespace {

static float magnitude_zr902(float value) { return value < 0.0f ? -value : value; }

// Gain for an extent past the table's limit: 1 up to the limit, then a ramp towards the upper bound that goes down to 0
// (mode word set) or up to 2 (mode word clear).
static float gain_curve_zr902(Game &game, float extent, u32 limit_offset, u32 mode_offset, u32 high_offset) {
    const u32 table = &g_yaw_ratio_target;
    const float limit = float_at(game, table + limit_offset);
    if (!(limit < extent)) return 1.0f;
    const u32 falling = word(game, table + mode_offset);
    const float high = float_at(game, table + high_offset);
    if (falling != 0u) {
        const float ramp = 1.0f - (extent - limit) / (high - limit);
        return ramp < 0.0f ? 0.0f : ramp;
    }
    const float ramp = (extent - limit) / (high - limit) + 1.0f;
    return 2.0f < ramp ? 2.0f : ramp;
}

} // namespace

} // namespace st_0894FE10_zr902
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0894FE10_zr902;

// Per-car ratio and gain: (object, float *ratio, u8 *flag, float *span, float *angle, float input, float gain kept by some paths).
// Stores the clamped gain in the data object, passes the ratio to 0x0895B8C4 and returns 0 when there is nothing to compute, else 1.
GT_FUNCTION(0x0894FE10u, compute_yaw_ratio_and_gain, Void,
            (Game &game, Ptr<Car> self, Ptr<float> out_ratio, Ptr<u8> out_flag, u32 out_span, Ptr<float> out_angle, float input)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);

    const Ptr<CarRecord> car = self->record;
    const Ptr<CarState> data = self->state;
    const u32 kind = car->vehicle_state.drivetrain_type;
    bool limited = g_yaw_ratio_target->f0 != 0u;
    const float scale = data->speed;
    if (kind == 0xBu) limited = true;
    local_0 = out_span;

    float sum = 0.0f;
    for (u32 i = 0u; i < 4u; ++i)
        sum = sum + Ptr<Object_0894FE10_given_v2>(get_indexed_state_member(game, self, i))->f54;

    float gain;
    if (sum == 0.0f || !(float_of(0x4031C71Du) < scale)) {
        *out_ratio = 0.0f;
        gain = 1.0f;
        *out_flag = 0u;
        *out_angle = data->steering_angle;
    } else {
        float total = 0.0f;
        const Ptr<CarRecord> record = self->record;
        for (u32 i = 0u; i < 4u; ++i) {
            const Ptr<Object_0894FE10_slot> slot = get_indexed_state_member(game, self, i);
            const u32 index = slot->fE9;
            total = total + *Ptr<float>{get_slot_by_row_and_column(game, record, i, index)};
        }

        float current = data->steering_range;
        const u32 boosted = is_feedback_switch_on(game, self);
        if (boosted != 0u) {
            if (0.0f < current * input) current = current + psp_mul(input, g_yaw_gain_positive);
            else current = current + psp_mul(input, g_yaw_gain_negative);
        }

        const float sine = compute_tangent(game, current * 0.5f);
        float ratio = psp_mul(scale, sine) / record->x_position;
        const float span = total / (scale * 4.0f);
        *out_flag = 0u;
        put_float(game, local_0, span);
        *out_angle = data->steering_angle;
        if (span < ratio) {
            *out_flag = 1u;
            const float base = record->x_position;
            const float angle = compute_arctangent2(game, psp_mul(span, base), data->speed);
            *out_angle = angle + angle;
            if (limited) ratio = span;
        } else if (ratio < -span) {
            *out_flag = 1u;
            const float base = record->x_position;
            const float angle = compute_arctangent2(game, psp_mul(span, base), data->speed);
            *out_angle = angle * -2.0f;
            if (limited) ratio = -span;
        }

        const float limit_span = data->body_yaw_rate;
        if (ratio * limit_span <= 0.0f) {
            const float extent = magnitude_zr902(scale * limit_span * 4.0f / total);
            gain = gain_curve_zr902(game, extent, 0x10u, 0xCu, 0x14u);
        } else {
            bool saturates;
            if (!(ratio <= 0.0f)) saturates = ratio < limit_span;
            else saturates = !(0.0f <= ratio) && limit_span < ratio;

            if (saturates) {
                const float extent = magnitude_zr902(scale * (limit_span - ratio) * 4.0f / total);
                gain = gain_curve_zr902(game, extent, 0x1Cu, 0x18u, 0x20u);
            } else {
                const u32 mode = g_yaw_ratio_mode;
                gain = limit_span / ratio;
                if (mode != 0u) {
                    const float raw = magnitude_zr902(ratio * scale * 4.0f / total);
                    const float low = g_yaw_ratio_low;
                    float curve = 0.0f;
                    if (!(raw < low)) {
                        const float high = g_yaw_ratio_high;
                        if (high < raw) curve = 1.0f;
                        else curve = (raw - low) / (high - low);
                    }
                    if (mode == 2u) curve = curve * curve;
                    float weight;
                    if (1.0f <= gain) weight = 0.0f;
                    else if (gain <= 0.0f) weight = 1.0f;
                    else weight = 1.0f - gain;
                    gain = 1.0f - curve * weight;
                }
            }
        }
        *out_ratio = ratio;
    }

    data->f564 = gain;
    compute_two_ramp_weights(game, self, *out_ratio);
}

} // namespace gt::game
