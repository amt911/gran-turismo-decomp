// Structured rewrites of functions from 089A50A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A50A0 {

using namespace gt::game::structured;

// Moves current toward target by at most step: returns target when |target - current| < snap, otherwise adds or
// subtracts step depending on which side current is (small differences of the wrong side snap to target).
void func_089A94EC(Runtime &rt, AllegrexContext &ctx) {
    const float target = float_argument(ctx, 0);
    const float initial = float_argument(ctx, 1);
    float current = initial;
    const float snap = float_argument(ctx, 2);
    const float step = float_argument(ctx, 3);
    const float diff = target - initial;
    const float delta = diff * step;
    if (!(std::fabs(diff) < snap)) {
        const float small = float_of(0x3C23D70Au);
        const float magnitude = std::fabs(delta);
        if (!(magnitude < small)) current = current + delta;
        else current = target;
        give_float(ctx, current);
        return;
    }
    const float grown = snap * step;
    if (0.0f < diff)
        current = current + grown;
    else
        current = current - grown;
    if (std::fabs(target - current) <= grown) current = target;
    give_float(ctx, current);
}

} // namespace st_089A50A0
} // namespace gt::game

GT_DECOMP(0x089A94ECu, gt::game::st_089A50A0::func_089A94EC, gt::ReturnKind::Float);
