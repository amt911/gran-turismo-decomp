// Structured rewrites of functions from 088B859C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088B.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Leaf: a1 points to a state pointer; with the state it stores (at+0x1404 + at+0x1408) / at+0x13CC into a0+0x44 and, when
// the byte at+0x140F is 7, (at+0x141C * 0.8) / at+0x13CC into a0+0x48, else 0.
GT_FUNCTION(0x088BB3F8u, func_088BB3F8, Void, (Game &game, u32 self, u32 a1)) {
    const u32 state = word(game, a1);
    const float scale = float_at(game, state + 0x13CCu);
    put_float(game, self + 0x44u, (float_at(game, state + 0x1404u) + float_at(game, state + 0x1408u)) / scale);
    float value = 0.0f;
    if (u8_at(game, state + 0x140Fu) == 7u) {
        value = (float_at(game, state + 0x141Cu) * float_of(0x3F4CCCCDu)) / float_at(game, state + 0x13CCu);
    }
    put_float(game, self + 0x48u, value);
}

} // namespace gt::game
