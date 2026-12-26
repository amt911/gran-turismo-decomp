// Structured rewrites of functions from 088DF790 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x088D390C(owner->+0x61C, &first, &second, 6) with floats f12 = the f12 argument and f13 = 0, then
// 0x088E7894(self, a1, &first, &second) with float f12 = the f13 argument.
GT_FUNCTION(0x088E798Cu, func_088E798C, Void, (Game &game, u32 self, u32 value, float f0, float weight)) {
    Frame frame(game, 0x40u);
    const u32 owner = word(game, self);
    func_088D390C(game, word(game, owner + 0x61Cu), frame.at(0u), frame.at(0xCu), 6u, f0, 0.0f);
    func_088E7894(game, self, value, frame.at(0u), frame.at(0xCu), weight);
}

// Attaches (`owner` (a1) nonzero: waits while +0x11 is set, sets +0x2C4 and +0xC; 0 when busy) or detaches
// (`owner` zero: clears +0x2C4 / +0xC, calls the old owner's virtual +0xD0, resets through 0x088E7EBC and 0x088E8A44),
// then resets the state block and the record at +0x2E4; returns 1 (0 when attach finds it busy).
GT_FUNCTION(0x088E8A84u, func_088E8A84, Word, (Game &game, u32 self, u32 owner)) {
    Frame frame(game, 0x20u);
    u32 attached;
    if (owner != 0u) {
        if (u8_at(game, self + 0x11u) != 0u) {
            u32 tries = 1u;
            do {
                func_08B2E2B8(game, 0x7D0u);
                ++tries;
            } while (u8_at(game, self + 0x11u) != 0u && tries != 0x1389u);
        }
        if (word(game, self + 4u) != 0u && word(game, self + 0x2C4u) != 0u) {
            return 0u;
        }
        attached = 1u;
        put(game, self + 0x2C4u, 1u);
        put(game, self + 0xCu, owner);
    } else {
        const u32 old = word(game, self + 0xCu);
        put(game, self + 0x2C4u, 0u);
        put(game, self + 0xCu, 0u);
        if (old != 0u) call_virtual(game, old, 0xD0u, {old});
        put8(game, self + 0x10u, 0u);
        func_088E7EBC(game, self, 0xFFFFFFFFu);
        put8(game, self + 0x12u, 0u);
        func_088E8A44(game, self, 9u);
        put(game, self + 0x1FCu, 0xFFFFFFFFu);
        attached = 0u;
    }
    put8(game, self + 0x15u, 1u);
    put(game, self + 0x2D8u, 0xFFFFFFFFu);
    put(game, self + 0x2DCu, 0xFFFFFFFFu);
    put8(game, self + 0x13u, 0u);
    put8(game, self + 0x14u, 0u);
    put8(game, self + 0x2B7u, 0u);
    put8(game, self + 0x22u, 0u);
    put8(game, self + 0x2A2u, 0u);
    put16(game, self + 0x20u, 0xFFFFu);
    func_088D1A90(game, self + 0x30u);
    put(game, self + 0x2BCu, 0xFFFFFFFFu);
    put8(game, self + 0x2A0u, 0xFFu);
    put8(game, self + 0x18u, 0u);
    put(game, self + 0x2C0u, 0u);
    put8(game, self + 0x2A1u, 0u);
    for (u32 i = 0u; i != 3u; ++i) put(game, self + 0x2A4u + i * 4u, 0u);
    const u32 first_record = word(game, self + 0x2E4u);
    if (first_record != 0u) {
        const u32 slot = func_088E7EA0(game, self);
        if (word(game, self + 0x1Cu) == 0u) {
            put8(game, first_record + 3u, 0u);  // the pointer read before the call
            put8(game, word(game, self + 0x2E4u) + 0x36u, 0u);
            put8(game, word(game, self + 0x2E4u) + 1u, 0u);
            put8(game, word(game, self + 0x2E4u) + 0x3Du, 0xFFu);
            put8(game, word(game, self + 0x2E4u) + 0x3Eu, 0u);
            if (word(game, self + 0xCu) == 0u) {
                put(game, slot, attached);
            } else {
                const u32 counter = word(game, self + 0x2E4u) + 0x3Fu;
                put8(game, counter, u8_at(game, counter) + 1u);
                put8(game, slot + 4u, u8_at(game, word(game, self + 0x2E4u) + 0x3Fu));
                put(game, slot, attached);
            }
            put(game, word(game, self + 0x2E4u) + 0x14u, attached);
        }
    }
    put8(game, self + 0x2B4u, 1u);
    put(game, self + 0x2D0u, 0u);
    put(game, self + 0x2D4u, 0u);
    return 1u;
}

} // namespace gt::game
