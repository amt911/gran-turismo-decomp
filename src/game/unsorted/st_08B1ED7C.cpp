// Structured rewrites of functions from 08B1ED7C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D69.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Seeds the 624-word Mersenne Twister state at a0 with seed a1, stores the seed at +0x9C4 and 624 at +0x9C0, and
// returns the last state word computed.
GT_FUNCTION(0x08B1ED7Cu, seed_mersenne_twister, Word, (Game &game, Ptr<Object_08B1ED7C> state, u32 seed)) {
    state->state[0u] = seed;
    state->f9C4 = seed;
    state->f9C0 = 1u;
    u32 mixed = 0u;
    for (u32 index = 1u; index < 624u; ++index) {
        const u32 previous = word(game, state + index * 4u - 4u);
        mixed = previous ^ (previous >> 30);
        state->state[index] = index + 0x6C078965u * mixed;
    }
    state->f9C0 = 624u;
    return mixed;
}

// When the flag byte at 0x08D6916C is set, runs the per-object cleanup (0x08B324CC, 0x08B322A0) and
// unregisters the three entries 0x08D690FC, 0x08D69110 and 0x08D69124 through 0x08B2EE2C.
// The last call is a tail call; the `lui` that builds the flag address leaves 0x08D70000 in v0 when it is clear.
GT_FUNCTION(0x08B3252Cu, Class_08CDA730_shut_down_network, Word, (Game &game, Ptr<Object_08B31950> self)) {
    const u32 enabled = g_network_initialized;
    {
        GT_FRAME(0x10u);
        if (enabled == 0u) return 0x08D70000u;
        terminate_by_network_state(game, self);
        terminate_network(game);
        unload_module_2(game, &g_network_module_entry_102);
        unload_module_2(game, &g_network_module_entry_101);
    }
    return unload_module_2(game, &g_network_module_entry_100);
}

} // namespace gt::game
