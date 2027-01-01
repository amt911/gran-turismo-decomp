// Structured rewrites of functions from 08A61780 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructs the base at self+8 from `other`, then tail-calls 0x08AA6404(other, self+0x14) to read the member there.
GT_FUNCTION(0x08A61780u, func_08A61780, Word, (Game &game, u32 self, u32 other)) {
    const std::uint64_t turns = psprecomp::runtime_thread_switch_generation();
    {
        Frame frame(game, 0x10u);
        Saved prologue(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        VisibleRegisters registers(game);
        registers.set(0, other);
        registers.set(1, self);
        read_symbol_vector(game, self + 0x8u, other);
    }
    if (!psprecomp::runtime_thread_switch_generation_matches(turns)) gt::count_call(game.rt, game.ctx);  // TRY
    return func_08AA6404(game, other, self + 0x14u);
}

// The same as 0x08A61780: constructs the base at self+8 from `other`, then tail-calls 0x08AA6404(other, self+0x14).
GT_FUNCTION(0x08A617C4u, func_08A617C4, Word, (Game &game, u32 self, u32 other)) {
    const std::uint64_t turns = psprecomp::runtime_thread_switch_generation();
    {
        Frame frame(game, 0x10u);
        Saved prologue(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        VisibleRegisters registers(game);
        registers.set(0, other);
        registers.set(1, self);
        read_symbol_vector(game, self + 0x8u, other);
    }
    if (!psprecomp::runtime_thread_switch_generation_matches(turns)) gt::count_call(game.rt, game.ctx);  // TRY
    return func_08AA6404(game, other, self + 0x14u);
}

} // namespace gt::game
