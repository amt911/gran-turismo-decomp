// Functions that share the helpers of this file.
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

GT_FUNCTION(0x088D4D88u, func_088D4D88, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, a0);
    kept_v1 = sext(u8_at(game, answer + 0x4Eu), 8u);
    return kept_v1 != 0u ? answer + 0x40u : 0u;
}

} // namespace gt::game
