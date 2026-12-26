// Structured rewrites of functions from 088E0B78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// self = object, value = a1, a2 passed on: when +0x5D0 or +0x5D4 is zero, locks and unlocks +0x5E8 and re-reads +0x5D4;
// then tail-calls 0x088F9C80(word at +0x5D4, value, a2).
GT_FUNCTION(0x088E0BE4u, func_088E0BE4, Word, (Game &game, u32 self, u32 value)) {
    const u32 member = self + 0x5E8u;
    u32 target = word(game, self + 0x5D4u);
    Frame frame(game, 0x10u);
    if (word(game, self + 0x5D0u) == 0u || target == 0u) {
        gt_libc_page_heap_heap_lock(game, member);
        gt_libc_page_heap_heap_unlock(game, member);
        target = word(game, self + 0x5D4u);
    }
    frame.close();
    return func_088F9C80(game, target, value);
}

} // namespace gt::game
