// Functions that share the helpers of this file.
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

GT_FUNCTION(0x088CFB14u, func_088CFB14, Float, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);

    const float rate_seed = float_at(game, self + 0x144u);
    const u32 row = func_088DA788(game, word(game, self), word(game, self + 0x10u));
    const float row_value = float_at(game, row);
    const float target = func_088CFA9C(game, self, rate_seed, row_value);
    const float ramp = func_088CF414(game, self, float_at(game, self + 0x140u));
    put_float(game, self + 0x114u, ramp);
    const float shaped = func_088CF4AC(game, self, target);
    put_float(game, self + 0x120u, shaped);
    const float answer = ask_source(game, source);
    const float scaled = func_088CF4F8(game, self, answer);
    put_float(game, self + 0x118u, scaled);
    const float last = func_088CF554(game, self);
    put_float(game, self + 0x11Cu, last);

    const float product = hot::psp_mul(hot::psp_mul(ramp, shaped), scaled);
    const float rate = hot::psp_mul(last, product);
    const float result_scaled = hot::psp_mul(hot::psp_mul(rate, 1000.0f), std::bit_cast<float>(0x3C88AB7Cu));
    float result = result_scaled;
    if (0.0f < result_scaled) {
        const float again = ask_source(game, source);
        func_088CF5F4(game, self, rate, target, again);
    } else {
        result = 0.0f;
        put(game, self + 0xBCu, 0u);
    }
    return result;
}

} // namespace gt::game
