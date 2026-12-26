// Structured rewrites of functions from 08ACCB50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// For each of the signed count (+0x32C) entries of 0xF0 bytes starting at self (a0): locks the object at entry + 0x4A0
// with 0x08B344E0, stores -0.05 at entry + 0x4FC and unlocks the object with 0x08B3457C. The count is read again after
// each unlock; returns the count test's v0.
GT_FUNCTION(0x08ACD1F8u, func_08ACD1F8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const s32 count = s32_at(game, self + 0x32Cu);
    if (count <= 0) {
        return;
    }
    const float rate = float_of(0xBD4CCCCDu);
    u32 entry = self;
    for (s32 index = 0;; ++index) {
        const u32 object = entry + 0x4A0u;
        gt_libc_page_heap_heap_lock(game, object);
        put_float(game, entry + 0x4FCu, rate);
        gt_libc_page_heap_heap_unlock(game, object);
        entry += 0xF0u;
        const s32 remaining = s32_at(game, self + 0x32Cu);
        if (index + 1 >= remaining) {
              // the failed `index < count` test
            return;
        }
    }
}

// Releases the object at owner+0x14+8 (clearing the slot) and tail-calls 0x08AD6398 with a0 = self->0x29C, a1 = the object;
// returns the slot's value (0 when empty) in v0 when there is nothing to release.
GT_FUNCTION(0x08AD203Cu, func_08AD203C, Void, (Game &game, u32 self, u32 owner, u32)) {
    const u32 slot = owner + 0x14u;
    const u32 object = word(game, slot + 8u);
    if (object == 0u) {
        return;
    }
    put(game, slot + 8u, 0u);
    func_08AD6398(game, word(game, self + 0x29Cu), object);
}

} // namespace gt::game
