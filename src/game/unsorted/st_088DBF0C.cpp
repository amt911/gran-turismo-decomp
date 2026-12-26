// Structured rewrites of functions from 088DBF0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Per-frame step of the controller `self`: nothing while the byte at self+0x5BF is clear, else one step of the state
// machine at self+0x5C4 (0 switches it off and tail-calls 0x088E4380; 1-5 wait on callees and set the next state).
GT_FUNCTION(0x088DBF0Cu, func_088DBF0C, Void, (Game &game, u32 self)) {
    u32 player = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 enabled = u8_at(game, self + 0x5BFu);
        if (enabled == 0u) {
            return;
        }
        const u32 state = word(game, self + 0x5C4u);
        if (state >= 6u) {
            return;
        }
        switch (state) {
        case 0u: {
            const u32 inner = word(game, self + 0x130u);
            put8(game, self + 0x5BFu, 0u);
            put8(game, inner + 0x18u, 0u);
            const u32 timed = word(game, self + 0x130u);
            put(game, timed + 0x28u, 0u);
            put(game, timed + 0x2Cu, 0u);
            const u32 last = word(game, self + 0x130u);
            put8(game, last + 0x13u, 0u);
            player = word(game, self + 0x640u);
            break;
        }
        case 1u: {
            const u32 inner = word(game, self + 0x130u);
            if (u8_at(game, inner + 0x19u) == 0u) return;
            const u32 ready = func_088E48A4(game, word(game, self + 0x640u));
            if (ready == 0u) {
                put(game, self + 0x5C4u, 2u);
                return;
            }
            const u64 deadline = func_088E48E8(game, word(game, self + 0x640u));
            const u32 low = static_cast<u32>(deadline);
            const u32 high = static_cast<u32>(deadline >> 32);
            if ((low | high) == 0u) {
                return;
            }
            const u64 now = func_088D9C70(game, self);
            const u32 carried = low + 0x3E8u;
            const u32 limit_high = high + (carried < low ? 1u : 0u);
            if (limit_high < static_cast<u32>(now >> 32) || (limit_high == static_cast<u32>(now >> 32) && carried < static_cast<u32>(now))) {
                put(game, self + 0x5C4u, 2u);
                return;
            }
            return;
        }
        case 2u:
            func_088D7158(game, self, 0u);
            put(game, self + 0x5C4u, 3u);
            return;
        case 3u: {
            if (func_088DA0BC(game, self) != 0u) return;
            if (func_088DA3EC(game, self) == 0u) {
                return;
            }
            func_088DB4A8(game, self, 3u);
            const u32 inner = word(game, self + 0x130u);
            if (u8_at(game, inner + 0x1Au) != 3u) return;
            const u64 now = func_088D9C70(game, self);
            const u32 carried = static_cast<u32>(now) + 0x5DCu;
            put(game, inner + 0x28u, carried);
            put(game, inner + 0x2Cu, static_cast<u32>(now >> 32) + (carried < static_cast<u32>(now) ? 1u : 0u));
            put(game, self + 0x5C4u, 4u);
            return;
        }
        case 4u: {
            const u32 inner = word(game, self + 0x130u);
            put8(game, inner + 0x18u, 1u);
            const u32 started = func_088D78EC(game, self, 0u, 0u);
            if (started != 0u) put(game, self + 0x5C4u, 5u);
            return;
        }
        default: {
            if (func_088DA0BC(game, self) == 0u) {
                return;
            }
            if (func_088DA3EC(game, self) == 0u) {
                return;
            }
            func_088DB4A8(game, self, 1u);
            const u32 inner = word(game, self + 0x130u);
            if (u8_at(game, inner + 0x1Au) != 3u) put(game, self + 0x5C4u, 0u);
            return;
        }
        }
    }
    func_088E4380(game, player);
}

} // namespace gt::game
