// Structured rewrites of functions from 08B1ED7C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B1ED7C {

using namespace gt::game::structured;

// Seeds the 624-word Mersenne Twister state at a0 with seed a1, stores the seed at +0x9C4 and 624 at +0x9C0, and
// returns the last state word computed.
void func_08B1ED7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 seed = argument(ctx, 1);
    put(rt, state, seed);
    put(rt, state + 0x9C4u, seed);
    put(rt, state + 0x9C0u, 1u);
    u32 mixed = 0u;
    for (u32 index = 1u; index < 624u; ++index) {
        const u32 previous = word(rt, state + index * 4u - 4u);
        mixed = previous ^ (previous >> 30);
        put(rt, state + index * 4u, index + 0x6C078965u * mixed);
    }
    put(rt, state + 0x9C0u, 624u);
    give(ctx, mixed);
}

} // namespace st_08B1ED7C
} // namespace gt::game

GT_DECOMP(0x08B1ED7Cu, gt::game::st_08B1ED7C::func_08B1ED7C, gt::ReturnKind::Word);
