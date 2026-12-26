// Structured rewrites of functions from 088E77D0 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x088E77D0u, func_088E77D0, Void, (Game &game, u32 self, u32 wanted, u32 index)) {
    u32 next;
    u32 difference;
    {
        Frame frame(game, 0x10u);
        if (word(game, self + 0x10u) != wanted) {
            return;
        }
        put(game, self + 0x14u, 0xB4u);
        const u32 owner = word(game, self);
        func_08917E80(game, word(game, owner + 0x5C8u), 0xBu, 2u, 0u);
        const u32 found = func_088DA788(game, word(game, self), word(game, self + 0x10u));
        const u32 slot_index = word(game, self + 0x1Cu);
        const u32 slot = self + 4u * slot_index;
        const u32 mark = word(game, found + 0x74u);
        difference = mark - word(game, self + 0x24u);
        put(game, self + 0x28u, difference);
        put(game, slot + 0x30u, difference);
        put(game, self + 0x1Cu, slot_index + 1u);
        put(game, self + 0x24u, word(game, found + 0x74u));
        put8(game, word(game, word(game, self) + 0x618u), 0u);
        next = word(game, self + 8u);
        difference = word(game, self + 0x28u);
    }
    const u32 table = word(game, next);
    call_address(game, word(game, table + 0x78u), {next, index, difference, 0u});
}

// Increments the signed counter at self+0x53C modulo 32; returns the new value.
GT_FUNCTION(0x088ECAA4u, func_088ECAA4, Void, (Game &game, u32 self)) {
    const s32 next = s32_at(game, self + 0x53Cu) + 1;
    const u32 count = static_cast<u32>(next % 32);
    put(game, self + 0x53Cu, count);
}

} // namespace gt::game
