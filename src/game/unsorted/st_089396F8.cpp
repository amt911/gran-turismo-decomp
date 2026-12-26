// Structured rewrites of functions from 089396F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (object, index): float at the record (word(object+0xC)) for half-index index>>1: -f(+0x10) - (f(+0x318) - f(+0x330)) + f(+0xC).
GT_FUNCTION(0x0893C91Cu, func_0893C91C, Float, (Game &game, u32 a0, u32 a1)) {
    const s32 index = static_cast<s32>(a1) >> 1;
    const u32 base = word(game, a0 + 0xCu);
    const u32 scaled = static_cast<u32>(index) * 4u;
    const u32 row = base + scaled;
    const u32 offset = static_cast<u32>(index) * 0x74u + 0x360u;
    const u32 record = base + offset;
    const float first = -float_at(game, record + 0x10u);
    const float second = float_at(game, row + 0x318u) - float_at(game, row + 0x330u);
    return (first - second) + float_at(game, record + 0xCu);
}

} // namespace gt::game
