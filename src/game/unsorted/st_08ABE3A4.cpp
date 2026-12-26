// Structured rewrites of functions from 08ABE3A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Decrements the global counter at 0x08D404D0; when it reaches zero, frees the pointer at 0x08D404CC and clears it.
GT_FUNCTION(0x08AD3B00u, func_08AD3B00, Void, (Game &game)) {
    const u32 count = word(game, 0x08D404D0u) - 1u;
    put(game, 0x08D404D0u, count);
    if (count == 0u) {
        Frame frame(game, 0x10u);
        const u32 pointer = word(game, 0x08D404CCu);
        gt_libc_free(game, pointer);
        put(game, 0x08D404CCu, 0u);
        return;  // v0 is the result of the free call
    }
}

} // namespace gt::game
