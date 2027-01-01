// Structured rewrites of functions from 088E77D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// When word(self + 0x10) equals wanted (a1): sets self+0x14 = 0xB4, calls 0x08917E80(owner->+0x5C8, 0xB, 2, 0) and
// 0x088DA788(owner, word(self + 0x10)), records a delta in a table and tail-calls the virtual +0x78 of word(self + 8)
// with (a1 = index, a2 = delta, a3 = 0). Else returns word(self + 0x10).
GT_FUNCTION(0x088E77D0u, record_delta_at_key, Void, (Game &game, Ptr<Object_088E7790> self, u32 wanted, u32 index)) {
    u32 next;
    u32 difference;
    {
        GT_FRAME(0x10u);
        if (self->entry_index != wanted) {
            return;
        }
        self->countdown = 0xB4u;
        const Ptr<Object_08865F04_2> owner = self->owner;
        func_08917E80(game, pointer_cast<Object_08917E80>(owner->observer), 0xBu, 2u, 0u);
        const Ptr<Object_088E77D0_found> found = get_slot_subobject(game, self->owner, self->entry_index);
        const u32 slot_index = self->slot_index;
        const u32 mark = found->mark;
        difference = mark - self->previous_mark;
        self->delta = difference;
        self->slot_deltas[slot_index] = difference;
        self->slot_index = slot_index + 1u;
        self->previous_mark = found->mark;
        put8(game, self->owner->race_session.channel.head, 0u);
        next = self->next;
        difference = self->delta;
    }
    const Ptr<Object_088DB0AC_table> table = Ptr<Object_0888B208>(next)->method_table;
    call_address(game, table->delta_callback, {next, index, difference, 0u});
}

// Increments the signed counter at self+0x53C modulo 32; returns the new value.
GT_FUNCTION(0x088ECAA4u, advance_current_index, Void, (Game &game, Ptr<Object_088EC56C_2> self)) {
    const s32 next = signed_of(self->current_index) + 1;
    const u32 count = static_cast<u32>(next % 32);
    self->current_index = count;
}

} // namespace gt::game
