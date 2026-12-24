// Structured rewrites of functions from 08871614 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08871614 {

using namespace gt::game::structured;

// Object method (a0 = self): unless bit 30 of +0x24 is set, copies +0x18/+0x1C/+0x20 to +0xC/+0x10/+0x14 and, for a
// positive count at +0xC, fills each 0x38-byte record at +0x2C with 0x0887B980 and sets the bit. With a positive
// count and no object at +0, builds one (0x08B62344(0x64), 0x088A31B4) and calls its virtual +8 and +0x68. Without
// an object at +4, builds one (0x08B62344(0x44), 0x088982C4, 0x08898664) and tail-calls its virtual +0x14.
void func_0887BB3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 count;
    u32 table = 0u;
    u32 target = 0u;
    u32 last = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {31u, 0xCu}});
        if (bit_field(word(rt, self + 0x24u), 30u, 1u) == 0u) {
            const u32 low = word(rt, self + 0x1Cu);
            const u32 high = word(rt, self + 0x20u);
            count = word(rt, self + 0x18u);
            put(rt, self + 0x10u, low);
            put(rt, self + 0x14u, high);
            put(rt, self + 0xCu, count);
            if (signed_of(count) > 0) {
                u32 slot = self + 0x2Cu;
                for (u32 index = 0u; signed_of(index) < signed_of(count); ++index) {
                    call(rt, ctx, 0x0887B980u, {slot, word(rt, self + 0x10u), word(rt, self + 0x14u)});
                    count = word(rt, self + 0xCu);
                    slot += 0x38u;
                }
                put(rt, self + 0x24u, word(rt, self + 0x24u) | 0x40000000u);
            }
        } else {
            count = word(rt, self + 0xCu);
        }
        if (signed_of(count) > 0 && word(rt, self) == 0u) {
            const u32 made = call(rt, ctx, 0x08B62344u, {0x64u});
            call(rt, ctx, 0x088A31B4u, {made, word(rt, self + 0xCu)});
            put(rt, self, made);
            call_virtual(rt, ctx, made, 8u, {made});
            const u32 owner = word(rt, self);
            call_virtual(rt, ctx, owner, 0x68u, {owner, 0u, 0u});
        }
        const u32 pending = word(rt, self + 4u);
        if (pending != 0u) {
            give(ctx, pending);
            return;
        }
        const u32 made = call(rt, ctx, 0x08B62344u, {0x44u});
        call(rt, ctx, 0x088982C4u, {made});
        const u32 owner = word(rt, self);
        put(rt, self + 4u, made);
        call(rt, ctx, 0x08898664u, {made, word(rt, owner + 0x54u)});
        last = word(rt, self + 4u);
        table = word(rt, last);
        target = word(rt, table + 0x14u);
        give(ctx, table);
    }
    tail_call(ctx, target, {last, 0u, 0u, 0u});
}

} // namespace st_08871614
} // namespace gt::game

GT_DECOMP(0x0887BB3Cu, gt::game::st_08871614::func_0887BB3C, gt::ReturnKind::Word);
