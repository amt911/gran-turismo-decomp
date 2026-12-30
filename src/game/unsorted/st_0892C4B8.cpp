// Structured rewrites of functions from 0892C4B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Computes 0x0893656C(this, a, b) and 0x08936578(this, a, b) for a2/a3 and tail-calls 0x08936544(this, second, first, c) with c = t0.
GT_FUNCTION(0x08936584u, load_record_by_key, Word, (Game &game, Ptr<Object_089364AC> self, u32 a1, u32 a, u32 b, Ptr<Object_0880D054_2> c)) {
    u32 first;
    u32 second;
    {
        GT_FRAME(0x20u);
        const Saved saved(game.rt, game.ctx, frame,
                          {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}});
        first = func_0893656C(game, self, a1, a, b);
        second = func_08936578(game, self, a1, a, b);
    }
    return load_resource_from_indexed_table(game, self, second, first, c);
}

} // namespace gt::game
