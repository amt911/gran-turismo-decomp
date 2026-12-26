// Structured rewrites of functions from 08C0C0E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Appends the float at *a2 to the vector at a0 (begin +0, end +4, capacity +8) when the element at a1 is the end
// and there is room, otherwise 0x08C13880 grows it. Returns the element at index (a1 - begin) / 4 of the begin.
GT_FUNCTION(0x08C139E8u, func_08C139E8, Void, (Game &game, u32 self, u32 position, u32 source)) {
    Frame frame(game, 0x10u);
    u32 end = word(game, self + 4u);
    const u32 capacity = word(game, self + 8u);
    if (end == capacity || end != position) {
        func_08C13880(game, self, position, source);
    } else if (end == 0u) {
        put(game, self + 4u, 4u);
    } else {
        put_float(game, end, float_at(game, source));
        end = word(game, self + 4u);
        put(game, self + 4u, end + 4u);
    }
}

} // namespace gt::game
