// Structured rewrites of functions from 08ACCB50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08ACD1F8u, set_all_entry_rates_negative, Void, (Game &game, Ptr<Object_08ACCB50> self)) {
    GT_FRAME(0x30u);
    const s32 count = signed_of(self->audio_count);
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
        const s32 remaining = signed_of(self->audio_count);
        if (index + 1 >= remaining) {
              // the failed `index < count` test
            return;
        }
    }
}

// Releases the object at owner+0x14+8 (clearing the slot) and tail-calls 0x08AD6398 with a0 = self->0x29C, a1 = the object;
// returns the slot's value (0 when empty) in v0 when there is nothing to release.
GT_FUNCTION(0x08AD203Cu, release_slot_item, Void, (Game &game, Ptr<Object_08AD1518> self, Ptr<Object_08AD1BE4> owner, u32)) {
    const Ptr<Object_08AD1F9C_2> slot = address_of(owner->voice_data);
    const Ptr<Object_08AD5ED8_1> object = bits(slot->f8);
    if (object == 0u) {
        return;
    }
    slot->f8 = 0.0f;
    shut_down_and_release_item(game, self->sync.f0, pointer_cast<Object_08AD6334_1>(object));
}

} // namespace gt::game
