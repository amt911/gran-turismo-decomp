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

GT_FUNCTION(0x088CFB14u, func_088CFB14, Float, (Game &game, Ptr<Object_088CEA34> self, Ptr<Object_088CF168_1> source)) {
    Frame frame(game, 0x20u);

    const float rate_seed = self->f144;
    const Ptr<float> row = func_088DA788(game, self->f0, self->f10);
    const float row_value = *row;
    const float target = func_088CFA9C(game, self, rate_seed, row_value);
    const float ramp = func_088CF414(game, self, self->f140);
    self->f114 = ramp;
    const float shaped = func_088CF4AC(game, self, target);
    self->f120 = shaped;
    const float answer = ask_source(game, source);
    const float scaled = func_088CF4F8(game, self, answer);
    self->f118 = scaled;
    const float last = func_088CF554(game, self);
    self->f11C = last;

    const float product = hot::psp_mul(hot::psp_mul(ramp, shaped), scaled);
    const float rate = hot::psp_mul(last, product);
    const float result_scaled = hot::psp_mul(hot::psp_mul(rate, 1000.0f), std::bit_cast<float>(0x3C88AB7Cu));
    float result = result_scaled;
    if (0.0f < result_scaled) {
        const float again = ask_source(game, source);
        func_088CF5F4(game, self, rate, target, again);
    } else {
        result = 0.0f;
        self->fBC = 0u;
    }
    return result;
}

} // namespace gt::game
