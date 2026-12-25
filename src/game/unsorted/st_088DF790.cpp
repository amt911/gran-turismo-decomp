// Structured rewrites of functions from 088DF790 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DF790 {

using namespace gt::game::structured;

// Calls 0x088D390C(owner->+0x61C, &first, &second, 6) with floats f12 = the f12 argument and f13 = 0, then
// 0x088E7894(self, a1, &first, &second) with float f12 = the f13 argument.
void func_088E798C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const float weight = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 owner = word(rt, self);
    give(ctx, owner);
    call(rt, ctx, 0x088D390Cu, {word(rt, owner + 0x61Cu), frame.at(0u), frame.at(0xCu), 6u}, {float_argument(ctx, 0), 0.0f});
    call(rt, ctx, 0x088E7894u, {self, value, frame.at(0u), frame.at(0xCu)}, {weight});
}

// Attaches (`owner` (a1) nonzero: waits while +0x11 is set, sets +0x2C4 and +0xC; 0 when busy) or detaches
// (`owner` zero: clears +0x2C4 / +0xC, calls the old owner's virtual +0xD0, resets through 0x088E7EBC and 0x088E8A44),
// then resets the state block and the record at +0x2E4; returns 1 (0 when attach finds it busy).
void func_088E8A84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 attached;
    if (owner != 0u) {
        if (u8_at(rt, self + 0x11u) != 0u) {
            u32 tries = 1u;
            do {
                call(rt, ctx, 0x08B2E2B8u, {0x7D0u});
                ++tries;
            } while (u8_at(rt, self + 0x11u) != 0u && tries != 0x1389u);
        }
        if (word(rt, self + 4u) != 0u && word(rt, self + 0x2C4u) != 0u) {
            give(ctx, 0u);
            return;
        }
        attached = 1u;
        put(rt, self + 0x2C4u, 1u);
        put(rt, self + 0xCu, owner);
    } else {
        const u32 old = word(rt, self + 0xCu);
        put(rt, self + 0x2C4u, 0u);
        put(rt, self + 0xCu, 0u);
        if (old != 0u) call_virtual(rt, ctx, old, 0xD0u, {old});
        put8(rt, self + 0x10u, 0u);
        call(rt, ctx, 0x088E7EBCu, {self, 0xFFFFFFFFu});
        put8(rt, self + 0x12u, 0u);
        call(rt, ctx, 0x088E8A44u, {self, 9u});
        put(rt, self + 0x1FCu, 0xFFFFFFFFu);
        attached = 0u;
    }
    put8(rt, self + 0x15u, 1u);
    put(rt, self + 0x2D8u, 0xFFFFFFFFu);
    put(rt, self + 0x2DCu, 0xFFFFFFFFu);
    put8(rt, self + 0x13u, 0u);
    put8(rt, self + 0x14u, 0u);
    put8(rt, self + 0x2B7u, 0u);
    put8(rt, self + 0x22u, 0u);
    put8(rt, self + 0x2A2u, 0u);
    put16(rt, self + 0x20u, 0xFFFFu);
    call(rt, ctx, 0x088D1A90u, {self + 0x30u});
    put(rt, self + 0x2BCu, 0xFFFFFFFFu);
    put8(rt, self + 0x2A0u, 0xFFu);
    put8(rt, self + 0x18u, 0u);
    put(rt, self + 0x2C0u, 0u);
    put8(rt, self + 0x2A1u, 0u);
    for (u32 i = 0u; i != 3u; ++i) put(rt, self + 0x2A4u + i * 4u, 0u);
    const u32 first_record = word(rt, self + 0x2E4u);
    if (first_record != 0u) {
        const u32 slot = call(rt, ctx, 0x088E7EA0u, {self});
        if (word(rt, self + 0x1Cu) == 0u) {
            put8(rt, first_record + 3u, 0u);  // the pointer read before the call
            put8(rt, word(rt, self + 0x2E4u) + 0x36u, 0u);
            put8(rt, word(rt, self + 0x2E4u) + 1u, 0u);
            put8(rt, word(rt, self + 0x2E4u) + 0x3Du, 0xFFu);
            put8(rt, word(rt, self + 0x2E4u) + 0x3Eu, 0u);
            if (word(rt, self + 0xCu) == 0u) {
                put(rt, slot, attached);
            } else {
                const u32 counter = word(rt, self + 0x2E4u) + 0x3Fu;
                put8(rt, counter, u8_at(rt, counter) + 1u);
                put8(rt, slot + 4u, u8_at(rt, word(rt, self + 0x2E4u) + 0x3Fu));
                put(rt, slot, attached);
            }
            put(rt, word(rt, self + 0x2E4u) + 0x14u, attached);
        }
    }
    put8(rt, self + 0x2B4u, 1u);
    put(rt, self + 0x2D0u, 0u);
    put(rt, self + 0x2D4u, 0u);
    give(ctx, 1u);
}

} // namespace st_088DF790
} // namespace gt::game

GT_DECOMP(0x088E798Cu, gt::game::st_088DF790::func_088E798C, gt::ReturnKind::Word);
GT_DECOMP(0x088E8A84u, gt::game::st_088DF790::func_088E8A84, gt::ReturnKind::Word);
