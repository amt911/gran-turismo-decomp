// Structured rewrites of functions from 088DF790 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DF790 {

using namespace gt::game::structured;

// Resets self's state: clears its flags, stores 0x088D5DF8(self + 4) at +0x59C, fills the -1 tables, calls
// 0x088DC1B8(self, 3), resets the object at +0x130 and each entry from 0x088D9F80, then ends with
// memset(*(self + 0x644), 0, 0x340) as a tail call.
void func_088DF790(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 sub = self + 4u;
    {
    GuestFrame frame(ctx, 0x30u);
    put8(rt, self + 0x5BDu, 0u);
    put(rt, self + 0xC4u, 0u);
    put8(rt, self + 0x5BEu, 0u);
    put8(rt, self + 0x5BFu, 0u);
    put(rt, self + 0x5C4u, 0u);
    const u32 created = call(rt, ctx, 0x088D5DF8u, {sub});
    put(rt, self + 0x59Cu, created);
    put(rt, self + 0xA8u, 0u);
    put(rt, self + 0xACu, 0u);
    put(rt, self + 0xA4u, 0u);
    put(rt, self + 0xA0u, 0x1Eu);
    put8(rt, self + 0x27u, 1u);
    put(rt, self + 0x5A0u, 0u);
    put8(rt, self + 0x5C0u, 0u);
    put(rt, self + 0x5A4u, 0u);
    put(rt, self + 0x5A8u, 0u);
    put(rt, self + 0x5ACu, 0u);
    put8(rt, self + 0x1Cu, 0u);
    put8(rt, self + 0x1Du, 0u);
    put8(rt, self + 0x22u, 0u);
    put8(rt, self + 0x23u, 0u);
    put(rt, self + 0x98u, 0u);
    put8(rt, self + 0x5C1u, 0u);
    put8(rt, self + 0x5BAu, 0u);
    put(rt, self + 0x144u, 0u);
    put8(rt, self + 0x1Fu, 0u);
    put8(rt, self + 0x5B9u, 0u);
    put8(rt, self + 0x5B6u, 0u);
    put8(rt, self + 0x5BBu, 0u);
    put(rt, self + 0x5B0u, 0u);
    put8(rt, self + 0x24u, 1u);
    put8(rt, self + 0x25u, 1u);
    put8(rt, self + 0x28u, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        put(rt, word(rt, self + 0x77Cu) + index * 0x38u + 0x20u, 0xFFFFFFFFu);
        put(rt, word(rt, self + 0x780u) + index * 8u, 0xFFFFFFFFu);
    }
    call(rt, ctx, 0x088DC1B8u, {self, 3u});

    put(rt, self + 0x38u, 0u);
    put(rt, self + 0x3Cu, 0u);
    put8(rt, self + 0x44u, 0u);
    put8(rt, self + 0x45u, 0u);
    put8(rt, self + 0x50u, 0u);
    call(rt, ctx, 0x088D1F30u, {word(rt, self + 0x618u)});

    const auto table = [&] { return word(rt, self + 0x130u); };  // re-read: the stores may change it
    const u32 first = table();
    put(rt, first + 0x2Cu, 0u);
    put(rt, first + 0x28u, 0u);
    const u32 second = table();
    put(rt, second + 0x3Cu, 0u);
    put(rt, second + 0x38u, 0u);
    const u32 third = table();
    put(rt, third + 0x44u, 0u);
    put(rt, third + 0x40u, 0u);
    put16(rt, table() + 0x8u, 1u);
    put16(rt, table() + 0xAu, 5u);
    const u32 fourth = table();
    put(rt, fourth + 0x48u, 0u);
    put(rt, fourth + 0x4Cu, 0u);
    put(rt, table() + 0x14u, 0u);
    put8(rt, table() + 0xFu, 0u);
    put8(rt, table() + 0x18u, 0u);
    put8(rt, table() + 0x19u, 0u);

    const u32 holder = word(rt, self + 0x130u);
    const u64 made = call_wide(rt, ctx, 0x088D5E80u, {sub});
    put(rt, holder + 0x20u, static_cast<u32>(made));
    put(rt, holder + 0x24u, static_cast<u32>(made >> 32));
    put8(rt, self + 0x624u, 0u);
    call(rt, ctx, 0x088DE24Cu, {self, 1u, 0u});

    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
        if (!(signed_of(index) < count)) break;
        const u32 entry = word(rt, self + 0xC0u) + offset;
        call(rt, ctx, 0x088E8184u, {entry});
        put(rt, entry + 0x2D0u, 0u);
        put(rt, entry + 0x2D4u, 0u);
        put8(rt, entry + 0x2B4u, 1u);
        call(rt, ctx, 0x088E8CC0u, {entry});
        const u32 slot = self + index * 8u;
        const u32 state = word(rt, self + 0x130u);  // read before the slot is cleared
        put(rt, slot + 0x50u, 0u);
        put(rt, slot + 0x54u, 0u);
        put8(rt, state + index + 0x50u, 0xFFu);
        put8(rt, word(rt, self + 0x130u) + index + 0x54u, index);
        put8(rt, word(rt, self + 0x130u) + index + 0x58u, 0u);
        put(rt, word(rt, self + 0x12Cu) + index * 4u, 0xFFFFFFFFu);
        offset += 0x2F8u;
        ++index;
    }

    if (word(rt, self + 0x14Cu) != 0u) call(rt, ctx, 0x088F89ACu, {word(rt, self + 0x14Cu)});
    call(rt, ctx, 0x088D9BBCu, {self, 0u, 0u});
    put(rt, self + 0x638u, 0u);
    }
    tail_call(ctx, 0x08B36018u, {word(rt, self + 0x644u), 0u, 0x340u});
}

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

GT_DECOMP(0x088DF790u, gt::game::st_088DF790::func_088DF790, gt::ReturnKind::Word);
GT_DECOMP(0x088E798Cu, gt::game::st_088DF790::func_088E798C, gt::ReturnKind::Word);
GT_DECOMP(0x088E8A84u, gt::game::st_088DF790::func_088E8A84, gt::ReturnKind::Word);
