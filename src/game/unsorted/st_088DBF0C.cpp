// Structured rewrites of functions from 088DBF0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DBF0C {

using namespace gt::game::structured;

// Per-frame step of the controller `self`: nothing while the byte at self+0x5BF is clear, else one step of the state
// machine at self+0x5C4 (0 switches it off and tail-calls 0x088E4380; 1-5 wait on callees and set the next state).
void func_088DBF0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 player = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 enabled = u8_at(rt, self + 0x5BFu);
        if (enabled == 0u) {
            give(ctx, enabled);
            return;
        }
        const u32 state = word(rt, self + 0x5C4u);
        if (state >= 6u) {
            give(ctx, 0u);
            return;
        }
        switch (state) {
        case 0u: {
            const u32 inner = word(rt, self + 0x130u);
            put8(rt, self + 0x5BFu, 0u);
            put8(rt, inner + 0x18u, 0u);
            const u32 timed = word(rt, self + 0x130u);
            put(rt, timed + 0x28u, 0u);
            put(rt, timed + 0x2Cu, 0u);
            const u32 last = word(rt, self + 0x130u);
            put8(rt, last + 0x13u, 0u);
            player = word(rt, self + 0x640u);
            break;
        }
        case 1u: {
            const u32 inner = word(rt, self + 0x130u);
            give(ctx, inner);
            if (u8_at(rt, inner + 0x19u) == 0u) return;
            const u32 ready = call(rt, ctx, 0x088E48A4u, {word(rt, self + 0x640u)});
            if (ready == 0u) {
                put(rt, self + 0x5C4u, 2u);
                give(ctx, 2u);
                return;
            }
            const GuestResult deadline = call_full(rt, ctx, 0x088E48E8u, {word(rt, self + 0x640u)});
            const u32 low = deadline.v0;
            const u32 high = deadline.v1;
            if ((low | high) == 0u) {
                give(ctx, 0u);
                return;
            }
            const GuestResult now = call_full(rt, ctx, 0x088D9C70u, {self});
            const u32 carried = low + 0x3E8u;
            const u32 limit_high = high + (carried < low ? 1u : 0u);
            if (limit_high < now.v1 || (limit_high == now.v1 && carried < now.v0)) {
                put(rt, self + 0x5C4u, 2u);
                give(ctx, 2u);
                return;
            }
            give(ctx, limit_high != now.v1 ? 2u : 0u);
            return;
        }
        case 2u:
            call(rt, ctx, 0x088D7158u, {self, 0u});
            put(rt, self + 0x5C4u, 3u);
            return;
        case 3u: {
            if (call(rt, ctx, 0x088DA0BCu, {self}) != 0u) return;
            if (call(rt, ctx, 0x088DA3ECu, {self}) == 0u) {
                give(ctx, 0u);
                return;
            }
            call(rt, ctx, 0x088DB4A8u, {self, 3u});
            const u32 inner = word(rt, self + 0x130u);
            give(ctx, 3u);
            if (u8_at(rt, inner + 0x1Au) != 3u) return;
            const GuestResult now = call_full(rt, ctx, 0x088D9C70u, {self});
            const u32 carried = now.v0 + 0x5DCu;
            put(rt, inner + 0x28u, carried);
            put(rt, inner + 0x2Cu, now.v1 + (carried < now.v0 ? 1u : 0u));
            put(rt, self + 0x5C4u, 4u);
            give(ctx, 4u);
            return;
        }
        case 4u: {
            const u32 inner = word(rt, self + 0x130u);
            put8(rt, inner + 0x18u, 1u);
            const u32 started = call(rt, ctx, 0x088D78ECu, {self, 0u, 0u});
            if (started != 0u) put(rt, self + 0x5C4u, 5u);
            give(ctx, 5u);
            return;
        }
        default: {
            if (call(rt, ctx, 0x088DA0BCu, {self}) == 0u) {
                give(ctx, 0u);
                return;
            }
            if (call(rt, ctx, 0x088DA3ECu, {self}) == 0u) {
                give(ctx, 0u);
                return;
            }
            call(rt, ctx, 0x088DB4A8u, {self, 1u});
            const u32 inner = word(rt, self + 0x130u);
            give(ctx, inner);
            if (u8_at(rt, inner + 0x1Au) != 3u) put(rt, self + 0x5C4u, 0u);
            return;
        }
        }
    }
    tail_call(ctx, 0x088E4380u, {player, 0u});
}

} // namespace st_088DBF0C
} // namespace gt::game

GT_DECOMP(0x088DBF0Cu, gt::game::st_088DBF0C::func_088DBF0C, gt::ReturnKind::Word);
