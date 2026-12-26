// Structured rewrites of functions from 08B0A9F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Under the lock at +0x48, walks the 16-entry ring of words at +8 from the index at +4 up to the one at +0 and returns the
// last word read (0 when both indices are equal). The indices are not changed.
GT_FUNCTION(0x08B0A9F4u, func_08B0A9F4, Word, (Game &game, u32 ring)) {
    const u32 lock = ring + 0x48u;
    u32 last = 0u;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 index = word(game, ring + 4u);
    const u32 end = word(game, ring);
    if (index != end) {
        do {
            last = word(game, ring + index * 4u + 8u);
            index = (index + 1u) & 0xFu;
        } while (index != end);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return last;
}

} // namespace gt::game
