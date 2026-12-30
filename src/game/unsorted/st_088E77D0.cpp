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
        if (self->f10 != wanted) {
            return;
        }
        self->f14 = 0xB4u;
        const Ptr<Object_08865F04_2> owner = self->f0;
        func_08917E80(game, pointer_cast<Object_08917E80>(owner->f5C8), 0xBu, 2u, 0u);
        const Ptr<Object_088E77D0_found> found = get_slot_subobject(game, self->f0, self->f10);
        const u32 slot_index = self->f1C;
        const u32 mark = found->f74;
        difference = mark - self->f24;
        self->f28 = difference;
        self->f30[slot_index] = difference;
        self->f1C = slot_index + 1u;
        self->f24 = found->f74;
        put8(game, self->f0->f5E8.f28.f8, 0u);
        next = self->f8;
        difference = self->f28;
    }
    const Ptr<Object_088DB0AC_table> table = Ptr<Object_0888B208>(next)->f0;
    call_address(game, table->f78, {next, index, difference, 0u});
}

// Increments the signed counter at self+0x53C modulo 32; returns the new value.
GT_FUNCTION(0x088ECAA4u, advance_current_index, Void, (Game &game, Ptr<Object_088EC56C_2> self)) {
    const s32 next = signed_of(self->f53C) + 1;
    const u32 count = static_cast<u32>(next % 32);
    self->f53C = count;
}

} // namespace gt::game
