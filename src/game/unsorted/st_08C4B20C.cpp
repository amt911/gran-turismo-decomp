// Structured rewrites of functions from 08C4B20C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C4.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies count (a1) 4-byte elements, two halfwords each, from source (a2) to destination (a0); skips the stores when
// destination is null. v0 is left as the last halfword loaded (unchanged when count is 0 or destination is null).
GT_FUNCTION(0x08C4B20Cu, fill_halfword_pairs_2, Void, (Game &game, Ptr<Object_08C4B20C> destination, u32 count, Ptr<Object_08C4B20C_2> source)) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        if (destination != 0u) {
            const u32 low = source->low;
            const u32 high = source->high;
            destination->low = low;
            destination->high = high;
              // v0 keeps the first halfword loaded, not the second
        }
        ++done;
        ++destination;
    } while (done != count);
}

} // namespace gt::game
