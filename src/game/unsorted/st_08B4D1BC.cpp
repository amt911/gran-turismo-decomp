// Structured rewrites of functions from 08B4D1BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// In the float array `values`: values[to] += scale * values[from], and the same two places further on. Gives &values[to].
GT_FUNCTION(0x08B4D1BCu, func_08B4D1BC, Void, (Game &game, u32 values, u32 to, u32 a2, float scale)) {
    const u32 source = values + a2 * 4u;
    const u32 target = values + to * 4u;
    const float first = psp_mul(float_at(game, source), scale);
    put_float(game, target, float_at(game, target) + first);
    const u32 second_target = values + (to + 2u) * 4u;
    const float second_source = float_at(game, source + 8u);
    const float second_value = float_at(game, second_target);
    put_float(game, second_target, second_value + psp_mul(scale, second_source));
}

} // namespace gt::game
