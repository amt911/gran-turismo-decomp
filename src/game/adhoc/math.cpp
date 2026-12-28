// Math: the Adhoc math module (initializer 0x29F0EC: "Math", "PI"; abs, sin, ..., clamp, lerp).
#include "gt/globals/08CB2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/natives.hpp"

#include <algorithm>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

using namespace gt::game::natives;

// The float value of the Adhoc object at `slot` of the argument vector. A null object is reported first, and then used all the same.
float float_value_at(Game &game, u32 slot) {
    const u32 object = word(game, slot);
    if (object == 0u) call_address(game, gt_core_null_object_check_address, {text_08CB2BB8});
    return to_float(game, object);
}

} // namespace

// Math.clamp(x, lo, hi) -> float, written to *result. Three arguments are assumed (argc isn't checked). With ordered
// operands this is min(max(x, lo), hi); the two `<` tests are kept as written because NaNs fall
// through them differently than std::clamp would.
GT_FUNCTION(0x08AA39FCu, Math_clamp, Void, (Game &game, u32 result, u32, Ptr<Object_08AA39FC_2> argv)) {
    GT_FRAME(0x30u);
    float x = float_value_at(game, argv);
    const float lo = float_value_at(game, argv + 4u);
    float clamped = float_value_at(game, argv + 8u);  // hi
    if (x < lo) x = lo;
    if (x < clamped) clamped = x;
    return_float(game, result, frame.at(0u), clamped);
}

// Math.sqrt(x) -> float, written to *result, from argv[0]'s float value (sqrt.s).
GT_FUNCTION(0x08AA3BE8u, Math_sqrt, Void, (Game &game, u32 result, u32, Ptr<Object_08AA34F0_2> argv)) {
    GT_FRAME(0x20u);
    const float x = float_value_at(game, argv);
    return_float(game, result, frame.at(0u), std::sqrt(x));
}

// Math.abs(x) -> float, written to *result, from argv[0]'s float value (abs.s clears the sign bit, NaNs included).
GT_FUNCTION(0x08AA34F0u, Math_abs, Void, (Game &game, u32 result, u32, Ptr<Object_08AA34F0_2> argv)) {
    GT_FRAME(0x20u);
    const float x = float_value_at(game, argv);
    return_float(game, result, frame.at(0u), float_of(bits_of(x) & 0x7FFFFFFFu));
}

} // namespace gt::game
