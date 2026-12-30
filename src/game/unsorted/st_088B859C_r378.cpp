// Structured rewrites of functions from 088B859C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Leaf: list points to a state pointer; with the state it stores (at+0x1404 + at+0x1408) / at+0x13CC into a0+0x44 and, when
// the byte at+0x140F is 7, (at+0x141C * 0.8) / at+0x13CC into a0+0x48, else 0.
GT_FUNCTION(0x088BB3F8u, compute_car_record_ratios, Void, (Game &game, Ptr<Object_088BB178> self, Ptr<Object_088B5534_1> list)) {
    const Ptr<CarRecord> state = list->car_record;
    const float scale = state->weight;
    self->f44 = (state->axle_drag[0u] + state->axle_drag[1u]) / scale;
    float value = 0.0f;
    if (state->aid_mode == 7u) {
        value = (state->ride_force * float_of(0x3F4CCCCDu)) / state->weight;
    }
    self->f48 = value;
}

} // namespace gt::game
