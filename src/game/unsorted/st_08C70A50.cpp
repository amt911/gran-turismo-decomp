// Structured rewrites of functions from 08C70A50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C70A50 {

using namespace gt::game::structured;

// a0 = self, a1 = value: builds a temporary at sp+0x20 (0x08C70314) and, through the virtual slot 3 (or slot 4 for
// flag values 0x40 and 8) of the holder at +0x80 of the sub-object, asks it to accept the value; a non-zero answer
// sets bit 0 of the sub-object's +0x14 through 0x08C54CFC. The tail clears the +0x2000 flag path via 0x08B62318.
// v0 = a0.
void func_08C70A50(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const Saved callers(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {31u, 0x4Cu}});
    call(rt, ctx, 0x08C70314u, {frame.at(0x20u), self});
    u32 handle = word(rt, frame.at(0x24u));
    if (u8_at(rt, frame.at(0x20u)) != 0u) {
        const u32 vtable = word(rt, self);
        const u32 offset = word(rt, vtable - 0xCu);
        const u32 object = self + offset;
        if (u8_at(rt, object + 0x75u) == 0u) {
            put8(rt, object + 0x74u, call(rt, ctx, 0x08C5477Cu, {object, 0x20u}));
            put8(rt, object + 0x75u, 1u);
        }
        const u32 selector = static_cast<u32>(s8_at(rt, object + 0x74u));
        const u32 flags = word(rt, object + 0xCu) & 0x4Au;
        const u32 holder = word(rt, object + 0x80u);
        if (holder == 0u) {
            call(rt, ctx, 0x08B5A9FCu);
            call(rt, ctx, 0x08B62198u);
            const u32 sub = self + word(rt, word(rt, self) - 0xCu);
            const u32 field = word(rt, sub + 0x14u) | 1u;
            if ((word(rt, sub + 0x10u) & 1u) == 0u) call(rt, ctx, 0x08B62260u, {sub});
            put(rt, sub + 0x14u, field);
            handle = word(rt, frame.at(0x24u));
        } else {
            const u32 position = word(rt, object + 0x78u);
            const bool high_slot = flags == 0x40u || flags == 0x08u;
            const u32 scratch = high_slot ? frame.at(0x18u) : frame.at(0x08u);
            put8(rt, scratch + 4u, position < 1u ? 1u : 0u);
            put(rt, scratch, position);
            const u32 table = word(rt, holder);
            const u32 method = word(rt, table + (high_slot ? 0x10u : 0x0Cu));
            give_pair(ctx, method, position);  // a method that leaves v1 alone answers with the position
            const u32 answer = call_pointer(rt, ctx, method, {holder, scratch, object, selector, value, table});
            const u32 flag = given_high(ctx);
            const u32 copy = high_slot ? frame.at(0x10u) : frame.at(0x00u);
            put(rt, frame.at(0x34u), flag);
            put(rt, copy, answer);
            put(rt, frame.at(0x30u), answer);
            put8(rt, copy + 4u, flag);
            if ((flag & 0xFFu) != 0u) {
                const u32 sub = self + word(rt, word(rt, self) - 0xCu);
                call(rt, ctx, 0x08C54CFCu, {sub, word(rt, sub + 0x14u) | 1u});
            }
            handle = word(rt, frame.at(0x24u));
        }
    }
    const u32 head = handle + word(rt, word(rt, handle) - 0xCu);
    if ((word(rt, head + 0xCu) & 0x2000u) != 0u && call(rt, ctx, 0x08B62318u) == 0u) {
        const u32 base = word(rt, frame.at(0x24u));
        const u32 sub = base + word(rt, word(rt, base) - 0xCu);
        const u32 slot_object = word(rt, sub + 0x78u);
        if (slot_object != 0u && call_virtual(rt, ctx, slot_object, 0x18u, {slot_object}) == 0xFFFFFFFFu) {
            const u32 again = word(rt, frame.at(0x24u));
            const u32 ios = again + word(rt, word(rt, again) - 0xCu);
            call(rt, ctx, 0x08C54CFCu, {ios, word(rt, ios + 0x14u) | 1u});
        }
    }
    give(ctx, self);
}

} // namespace st_08C70A50
} // namespace gt::game

GT_DECOMP(0x08C70A50u, gt::game::st_08C70A50::func_08C70A50, gt::ReturnKind::Word);
