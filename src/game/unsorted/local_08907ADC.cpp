// Functions that share the helpers of this file.
#include "gt/types/0890.hpp"
#include "gt/functions/0890.hpp"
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

// Wraps x into one period of the object's length (asks 08907A60 for the period when x is past the end).
GT_FUNCTION(0x08907ADCu, wrap_into_period, Float, (Game &game, Ptr<Object_08907A60> self, float x)) {
    GT_FRAME(0x20u);
    float wrapped = x;
    if (!(x < 0.0f) && !(x < self->period)) {
        const float period = get_inner_step_span(game, self);
        const float turns = static_cast<float>(trunc_w_s(period / x));
        wrapped = x - hot::psp_mul(period, turns);
    }
    return wrapped;
}

} // namespace gt::game
