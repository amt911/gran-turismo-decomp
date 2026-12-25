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

// When the flag byte at 0x08D6916C is set, runs the per-object cleanup (0x08B324CC, 0x08B322A0) and
// unregisters the three entries 0x08D690FC, 0x08D69110 and 0x08D69124 through 0x08B2EE2C.
// The last call is a tail call; the `lui` that builds the flag address leaves 0x08D70000 in v0 when it is clear.
void func_08B3252C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 enabled = u8_at(rt, 0x08D6916Cu);
    give(ctx, 0x08D70000u);
    {
        GuestFrame frame(ctx, 0x10u);
        if (enabled == 0u) return;
        call(rt, ctx, 0x08B324CCu, {self});
        call(rt, ctx, 0x08B322A0u, {self});
        call(rt, ctx, 0x08B2EE2Cu, {0x08D690FCu});
        call(rt, ctx, 0x08B2EE2Cu, {0x08D69110u});
    }
    tail_call(ctx, 0x08B2EE2Cu, {0x08D69124u});
}

} // namespace st_08B1ED7C
} // namespace gt::game

GT_DECOMP(0x08B1ED7Cu, gt::game::st_08B1ED7C::func_08B1ED7C, gt::ReturnKind::Word);
GT_DECOMP(0x08B3252Cu, gt::game::st_08B1ED7C::func_08B3252C, gt::ReturnKind::Word);
