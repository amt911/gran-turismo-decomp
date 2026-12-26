// Functions that share the helpers of this file.
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 mt_twist(u32 upper, u32 lower, u32 far, u32 seed0, u32 seed1) {
    const u32 y = (upper & 0x80000000u) | (lower & 0x7FFFFFFFu);
    const u32 mag = (y & 1u) ? seed1 : seed0;
    return far ^ (y >> 1) ^ mag;
}

} // namespace

GT_FUNCTION(0x08B1EDE8u, func_08B1EDE8, Void, (Game &game, u32 state)) {
    Frame frame(game, 0x10u);
    const u32 seed0 = word(game, 0x08C93344u);
    const u32 seed1 = word(game, 0x08C93348u);
    put(game, frame.at(0u), seed0);
    put(game, frame.at(4u), seed1);
    for (u32 k = 0; k < 0xE3u; ++k) {
        const u32 at = state + 4u * k;
        put(game, at, mt_twist(word(game, at), word(game, at + 4u), word(game, at + 0x634u), seed0, seed1));
    }
    for (u32 k = 0; k < 0x18Cu; ++k) {
        const u32 at = state + 0x38Cu + 4u * k;
        put(game, at, mt_twist(word(game, at), word(game, at + 4u), word(game, state + 4u * k), seed0, seed1));
    }
    const u32 upper = word(game, state + 0x9BCu);
    const u32 lower = word(game, state);
    put(game, state + 0x9BCu, mt_twist(upper, lower, word(game, state + 0x630u), seed0, seed1));
    put(game, state + 0x9C0u, 0u);
}

} // namespace gt::game
