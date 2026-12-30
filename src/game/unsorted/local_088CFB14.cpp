// Functions that share the helpers of this file.
#include "gt/types/088C.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

float ask_source(Game &game, u32 source) {
    return call_pointer(game, word(game, word(game, source) + 0x1Cu), {source}).f0;
}

} // namespace

GT_FUNCTION(0x088CFB14u, compute_track_view_angle_rate, Float, (Game &game, Ptr<Object_088CEA34> self, Ptr<Object_088CF168_1> source)) {
    GT_FRAME(0x20u);

    const float rate_seed = self->rate_seed;
    const Ptr<float> row = get_slot_subobject(game, self->context_object, self->slot_key);
    const float row_value = *row;
    const float target = get_track_view_angle_error(game, self, rate_seed, row_value);
    const float ramp = evaluate_trapezoid_curve(game, self, self->progress_measure);
    self->ramp_value = ramp;
    const float shaped = get_descending_ramp_fraction(game, self, target);
    self->shaped_value = shaped;
    const float answer = ask_source(game, source);
    const float scaled = normalize_by_scale_clamped(game, self, answer);
    self->scaled_value = scaled;
    const float last = interpolate_difference_curve(game, self);
    self->last_value = last;

    const float product = hot::psp_mul(hot::psp_mul(ramp, shaped), scaled);
    const float rate = hot::psp_mul(last, product);
    const float result_scaled = hot::psp_mul(hot::psp_mul(rate, 1000.0f), std::bit_cast<float>(0x3C88AB7Cu));
    float result = result_scaled;
    if (0.0f < result_scaled) {
        const float again = ask_source(game, source);
        accumulate_rate_statistics(game, self, rate, target, again);
    } else {
        result = 0.0f;
        self->rate_level = 0u;
    }
    return result;
}

} // namespace gt::game
