// Structured rewrites of functions from 088E46F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088E.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Resets the fields of self and, for each item below the count from 0x088D9F80(owner) that
// 0x088DCD28(owner, index) returns, configures its virtuals (+0x50, +0x74, +0x5C or +0x60, and 0x088E7A04 for index >= 2). v0 ends as the
// comparison `index < count` that leaves the loop.
GT_FUNCTION(0x088E7ABCu, reset_and_configure_entries, Void, (Game &game, Ptr<Object_088E7790> self)) {
    const u32 fill = 0x481907FFu;
    GT_FRAME(0x10u);
    self->countdown = 0u;
    self->f18 = 0u;
    self->slot_index = 0u;
    self->f20 = fill;
    self->previous_mark = 0u;
    self->delta = fill;
    self->f2C = fill;
    for (u32 k = 0u; k < 20u; ++k) self->slot_deltas[k] = fill;
    u32 index = 0u;
    for (;;) {
        const u32 count = func_088D9F80(game, self->owner);
        if (!(static_cast<s32>(index) < static_cast<s32>(count))) {
            return;
        }
        const u32 node = get_entry_vehicle(game, self->owner, index);
        if (node != 0u) {
            if (static_cast<s32>(index) < 2) {
                call_virtual(game, node, 0x50u, {node, 0u});
                call_virtual(game, node, 0x74u, {node, 1u});
                call_virtual(game, node, 0x5Cu, {node});
            } else {
                call_virtual(game, node, 0x50u, {node, 1u});
                call_virtual(game, node, 0x74u, {node, 0u});
                call_virtual(game, node, 0x60u, {node});
                place_entry_at_start_pose(game, self, index);
            }
        }
        ++index;
    }
}

} // namespace gt::game
