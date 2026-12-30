// Structured rewrites of functions from 089A50A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/089A.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Moves current toward target by at most step: returns target when |target - current| < snap, otherwise adds or
// subtracts step depending on which side current is (small differences of the wrong side snap to target).
GT_FUNCTION(0x089A94ECu, approach_target_value_2, Float, (Game &, float target, float initial, float snap, float step)) {
    float current = initial;
    const float diff = target - initial;
    const float delta = diff * step;
    if (!(std::fabs(diff) < snap)) {
        const float small = float_of(0x3C23D70Au);
        const float magnitude = std::fabs(delta);
        if (!(magnitude < small)) current = current + delta;
        else current = target;
        return current;
    }
    const float grown = snap * step;
    if (0.0f < diff)
        current = current + grown;
    else
        current = current - grown;
    if (std::fabs(target - current) <= grown) current = target;
    return current;
}

} // namespace gt::game
