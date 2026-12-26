// Structured rewrites of functions from 088E8920 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088E.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If the mirror (+0x2E4) of a0 exists: when word +0x1C is 1, copies the signed byte +0x3C of the mirror into word
// +0x2B8 of a0 and returns that byte; otherwise (or with no mirror) returns 1.
GT_FUNCTION(0x088E89A4u, func_088E89A4, Void, (Game &game, u32 self)) {
    const u32 mirror = word(game, self + 0x2E4u);
    if (mirror == 0u) {
        return;
    }
    if (word(game, self + 0x1Cu) != 1u) {
        return;
    }
    const s32 value = s8_at(game, mirror + 0x3Cu);
    put(game, self + 0x2B8u, static_cast<u32>(value));
}

} // namespace gt::game
