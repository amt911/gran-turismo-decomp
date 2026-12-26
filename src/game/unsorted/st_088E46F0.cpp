// Structured rewrites of functions from 088E46F0 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x088E7ABCu, func_088E7ABC, Void, (Game &game, u32 self)) {
    const u32 fill = 0x481907FFu;
    Frame frame(game, 0x10u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x20u, fill);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, fill);
    put(game, self + 0x2Cu, fill);
    for (u32 k = 0u; k < 20u; ++k) put(game, self + 0x30u + 4u * k, fill);
    u32 index = 0u;
    for (;;) {
        const u32 count = func_088D9F80(game, word(game, self));
        if (!(static_cast<s32>(index) < static_cast<s32>(count))) {
            return;
        }
        const u32 node = func_088DCD28(game, word(game, self), index);
        if (node != 0u) {
            if (static_cast<s32>(index) < 2) {
                call_virtual(game, node, 0x50u, {node, 0u});
                call_virtual(game, node, 0x74u, {node, 1u});
                call_virtual(game, node, 0x5Cu, {node});
            } else {
                call_virtual(game, node, 0x50u, {node, 1u});
                call_virtual(game, node, 0x74u, {node, 0u});
                call_virtual(game, node, 0x60u, {node});
                func_088E7A04(game, self, index);
            }
        }
        ++index;
    }
}

} // namespace gt::game
