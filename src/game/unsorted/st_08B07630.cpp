// Structured rewrites of functions from 08B07630 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D69.hpp"
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08B31AB4 with 0x08D69170 and stores whether it answered non-zero as the byte at self (a0)+0x11D; v0 is 0 or 1.
GT_FUNCTION(0x08B09360u, update_network_up_flag, Void, (Game &game, Ptr<Object_08B09360> self)) {
    GT_FRAME(0x10u);
    const u32 result = Class_08CDA730_is_network_up(game, &g_network_manager);
    const u32 found = result != 0u ? 1u : 0u;
    self->is_network_up = found;
}

} // namespace gt::game
