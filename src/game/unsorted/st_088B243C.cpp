// Structured rewrites of functions from 088B243C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088E.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Marks the object word(a0) when it is not yet marked (byte +0x52D): locks its mutex +0xEC, asks its vtable slot 0x50
// for (object, -1), stores the answer's byte +6 and the object's +0x52D when non-zero; always unlocks the mutex.
GT_FUNCTION(0x088E6B0Cu, func_088E6B0C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, self);
    const s32 marked = s8_at(game, object + 0x52Du);
    if (marked != 0) {
        return;
    }
    gt_libc_page_heap_heap_lock(game, object + 0xECu);
    const u32 owner = word(game, self);
    const u32 answer = call_virtual(game, owner, 0x50u, {owner, 0xFFFFFFFFu}).v0;
    if (answer != 0u) {
        put8(game, answer + 6u, 1u);
        put8(game, word(game, self) + 0x52Du, 1u);
    }
    frame.close();
    gt_libc_page_heap_heap_unlock(game, word(game, self) + 0xECu);
}

} // namespace gt::game
