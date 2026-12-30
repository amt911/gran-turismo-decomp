// Functions that share the helpers of this file.
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x088BC574u, apply_lateral_steering_offset, Void, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Object_088BC574_1> from, Ptr<Object_088BC574_2> out, float scale)) {
    GT_FRAME(0x40u);
    const Ptr<Object_088BB57C> state = self->state;
    const u32 mode = state->phase;
    if (mode != 6u) return;
    const Ptr<Object_088B8F38_1> source = self->f2C;
    float source_first = source->limit_low;
    float source_second = source->limit_high;
    const bool narrow = source_first < source_second;
    const float turn = lerp_by_second_random_value(game, state, narrow ? -0.5f : -1.0f, narrow ? 1.0f : 0.5f);
    const float scaled_turn = hot::psp_mul(turn, scale);
    const float limit_low = state->f98 - 5.0f;
    const float bounded = lerp_by_second_random_value(game, state, -30.0f, 30.0f);
    const s32 index = trunc_w_s(bounded) + 0x78;
    const float step_gain = float_at(game, self->f4.scale_object + 0x4F4u);
    const float limit = state->f9C;
    const s32 first_byte = state->fA0;
    const bool first_path = first_byte != -1 && !(limit <= limit_low);
    bool use_lookup = first_path;
    u32 lookup_byte = static_cast<u32>(first_byte);
    if (!first_path) {
        const s32 second_byte = state->fA1;
        if (second_byte != -1 && index < static_cast<s32>(state->entry_count)) {
            use_lookup = true;
            lookup_byte = static_cast<u32>(second_byte);
        }
    }
    float accumulator = 0.0f;
    if (use_lookup) {
        const Ptr<Object_088BC574_found> found = func_088B29FC(game, self->f0, lookup_byte);
        if (found == 0u) {
            accumulator = state->accumulator;
            source_first = source->limit_low;
            source_second = source->limit_high;
        } else {
            const Ptr<Object_088BC574_record> record = found->fC;
            const float dy = record->f14 - from->f4;
            const float dx = record->f10 - from->f0;
            const Ptr<Object_088BC000_result> parameters = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
            const float mx = hot::psp_mul(dx, parameters->lateral_x_factor);
            const float my = hot::psp_mul(dy, parameters->lateral_y_factor);
            const float dot = mx + my;
            float step = 0.0f;
            bool apply = false;
            if (first_path) {
                if (dot < -0.3f || 0.3f < dot) {
                    apply = true;
                    step = dot <= 0.0f ? -1.5f : 1.5f;
                }
            } else if (-1.0f <= dot && dot <= 1.0f) {
                apply = true;
                step = 0.0f <= dot ? -0.3f : 0.3f;
            }
            accumulator = state->accumulator;
            if (apply) {
                accumulator = accumulator + hot::psp_mul(step, step_gain);
                state->accumulator = accumulator;
            }
            source_second = source->limit_high;
            source_first = source->limit_low;
        }
    } else {
        // The hold path: the accumulator moves toward zero by half of the hold rate times the gain.
        accumulator = state->accumulator;
        if (accumulator != 0.0f) {
            float decayed = accumulator;
            const float rate = hot::psp_mul(self->settings->range, 0.5f);
            if (0.0f < accumulator) {
                const float drop = hot::psp_mul(step_gain, rate);
                decayed = accumulator < drop ? 0.0f : accumulator - drop;
            } else if (accumulator < 0.0f) {
                const float rise = hot::psp_mul(step_gain, -rate);
                decayed = rise < accumulator ? 0.0f : accumulator + hot::psp_mul(step_gain, rate);
            }
            state->accumulator = decayed;
            accumulator = decayed;
            source_second = source->limit_high;
            source_first = source->limit_low;
        }
    }
    const Ptr<CarRecord> holder = self->f4.car_record;
    const float span = hot::psp_mul(scale, holder->width);
    float total = scaled_turn + accumulator;
    if (total < -span) {
        total = -span;
    } else if (span < total) {
        total = span;
    }
    const float excess_first = source_first - 1.0f;
    float upper = source_second - 1.0f;
    float shift = -0.0f;
    if (!(excess_first < 0.0f)) shift = -excess_first;
    if (upper < 0.0f) upper = 0.0f;
    if (!(total < shift)) shift = upper < total ? upper : total;
    const Ptr<Object_088BC000_result> parameters = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
    out->x += hot::psp_mul(shift, parameters->lateral_x_factor);
    const float applied_y = hot::psp_mul(shift, float_at(game, self->f4.scale_object + 0x2Cu));
    out->y += applied_y;
}

} // namespace gt::game
