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

GT_FUNCTION(0x088BC574u, func_088BC574, Void, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Object_088BC574_1> from, Ptr<Object_088BC574_2> out, float scale)) {
    Frame frame(game, 0x40u);
    const Ptr<Object_088BB57C> state = self->f24;
    const u32 mode = state->f10;
    if (mode != 6u) return;
    const Ptr<Object_088B8F38_1> source = self->f2C;
    float f20 = source->f20;
    float f22 = source->f24;
    const bool narrow = f20 < f22;
    const float turn = func_088BB63C(game, state, narrow ? -0.5f : -1.0f, narrow ? 1.0f : 0.5f);
    const float f25 = hot::psp_mul(turn, scale);
    const float limit_low = state->f98 - 5.0f;
    const float bounded = func_088BB63C(game, state, -30.0f, 30.0f);
    const s32 index = trunc_w_s(bounded) + 0x78;
    const float step_gain = float_at(game, self->f4.f4 + 0x4F4u);
    const float limit = state->f9C;
    const s32 first_byte = state->fA0;
    const bool first_path = first_byte != -1 && !(limit <= limit_low);
    bool use_lookup = first_path;
    u32 lookup_byte = static_cast<u32>(first_byte);
    if (!first_path) {
        const s32 second_byte = state->fA1;
        if (second_byte != -1 && index < static_cast<s32>(state->fA2)) {
            use_lookup = true;
            lookup_byte = static_cast<u32>(second_byte);
        }
    }
    float f2 = 0.0f;
    if (use_lookup) {
        const Ptr<Object_088BC574_found> found = func_088B29FC(game, self->f0, lookup_byte);
        if (found == 0u) {
            f2 = state->f90;
            f20 = source->f20;
            f22 = source->f24;
        } else {
            const Ptr<Object_088BC574_record> record = found->fC;
            const float dy = record->f14 - from->f4;
            const float dx = record->f10 - from->f0;
            const Ptr<Object_088BC000_result> parameters = pointer_cast<Object_088BC000_result>(self->f4.f4);
            const float mx = hot::psp_mul(dx, parameters->f28);
            const float my = hot::psp_mul(dy, parameters->f2C);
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
            f2 = state->f90;
            if (apply) {
                f2 = f2 + hot::psp_mul(step, step_gain);
                state->f90 = f2;
            }
            f22 = source->f24;
            f20 = source->f20;
        }
    } else {
        // The hold path: the accumulator moves toward zero by half of the hold rate times the gain.
        f2 = state->f90;
        if (f2 != 0.0f) {
            float f3 = f2;
            const float rate = hot::psp_mul(self->f14->f78, 0.5f);
            if (0.0f < f2) {
                const float drop = hot::psp_mul(step_gain, rate);
                f3 = f2 < drop ? 0.0f : f2 - drop;
            } else if (f2 < 0.0f) {
                const float rise = hot::psp_mul(step_gain, -rate);
                f3 = rise < f2 ? 0.0f : f2 + hot::psp_mul(step_gain, rate);
            }
            state->f90 = f3;
            f2 = f3;
            f22 = source->f24;
            f20 = source->f20;
        }
    }
    const Ptr<CarRecord> holder = self->f4.f0;
    const float span = hot::psp_mul(scale, holder->width);
    float total = f25 + f2;
    if (total < -span) {
        total = -span;
    } else if (span < total) {
        total = span;
    }
    const float excess_x = f20 - 1.0f;
    float excess_y = f22 - 1.0f;
    float step = -0.0f;
    if (!(excess_x < 0.0f)) step = -excess_x;
    if (excess_y < 0.0f) excess_y = 0.0f;
    if (!(total < step)) step = excess_y < total ? excess_y : total;
    const Ptr<Object_088BC000_result> parameters = pointer_cast<Object_088BC000_result>(self->f4.f4);
    out->f0 += hot::psp_mul(step, parameters->f28);
    const float applied_y = hot::psp_mul(step, float_at(game, self->f4.f4 + 0x2Cu));
    out->f4 += applied_y;
}

} // namespace gt::game
