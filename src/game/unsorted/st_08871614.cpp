// Structured rewrites of functions from 08871614 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0887.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Object method (a0 = self): unless bit 30 of +0x24 is set, copies +0x18/+0x1C/+0x20 to +0xC/+0x10/+0x14 and, for a
// positive count at +0xC, fills each 0x38-byte record at +0x2C with 0x0887B980 and sets the bit. With a positive
// count and no object at +0, builds one (0x08B62344(0x64), 0x088A31B4) and calls its virtual +8 and +0x68. Without
// an object at +4, builds one (0x08B62344(0x44), 0x088982C4, 0x08898664) and tail-calls its virtual +0x14.
GT_FUNCTION(0x0887BB3Cu, func_0887BB3C, Word, (Game &game, u32 self)) {
    u32 count;
    u32 table = 0u;
    u32 target = 0u;
    u32 last = 0u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {31u, 0xCu}});
        if (bit_field(word(game, self + 0x24u), 30u, 1u) == 0u) {
            const u32 low = word(game, self + 0x1Cu);
            const u32 high = word(game, self + 0x20u);
            count = word(game, self + 0x18u);
            put(game, self + 0x10u, low);
            put(game, self + 0x14u, high);
            put(game, self + 0xCu, count);
            if (signed_of(count) > 0) {
                u32 slot = self + 0x2Cu;
                for (u32 index = 0u; signed_of(index) < signed_of(count); ++index) {
                    func_0887B980(game, slot, word(game, self + 0x10u), word(game, self + 0x14u));
                    count = word(game, self + 0xCu);
                    slot += 0x38u;
                }
                put(game, self + 0x24u, word(game, self + 0x24u) | 0x40000000u);
            }
        } else {
            count = word(game, self + 0xCu);
        }
        if (signed_of(count) > 0 && word(game, self) == 0u) {
            const u32 made = static_cast<u32>(func_08B62344(game, 0x64u));
            func_088A31B4(game, made, word(game, self + 0xCu));
            put(game, self, made);
            call_virtual(game, made, 8u, {made});
            const u32 owner = word(game, self);
            call_virtual(game, owner, 0x68u, {owner, 0u, 0u});
        }
        const u32 pending = word(game, self + 4u);
        if (pending != 0u) {
            return pending;
        }
        const u32 made = static_cast<u32>(func_08B62344(game, 0x44u));
        func_088982C4(game, made);
        const u32 owner = word(game, self);
        put(game, self + 4u, made);
        func_08898664(game, made, word(game, owner + 0x54u));
        last = word(game, self + 4u);
        table = word(game, last);
        target = word(game, table + 0x14u);
        low_word_before(game, table);
    }
    low_word_before(game, table);
    return call_address(game, target, {last, 0u, 0u, 0u}).v0;
}

} // namespace gt::game
