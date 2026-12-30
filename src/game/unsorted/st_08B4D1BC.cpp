// Structured rewrites of functions from 08B4D1BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// In the float array `values`: values[to] += scale * values[from], and the same two places further on. Gives &values[to].
GT_FUNCTION(0x08B4D1BCu, add_scaled_matrix2_column, Void, (Game &game, Ptr<float> values, u32 to, u32 step, float scale)) {
    const Ptr<float> target = address_of(values[to]);
    const float first = psp_mul(values[step], scale);
    *target += first;
    const Ptr<float> second_target = address_of(values[to + 2u]);
    const float second_source = values[step + 2u];
    const float second_value = *second_target;
    *second_target = second_value + psp_mul(scale, second_source);
}

} // namespace gt::game
