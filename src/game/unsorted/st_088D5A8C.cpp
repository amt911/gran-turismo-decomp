// Structured rewrites of functions from 088D5A8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Stores the requested count (a1), capped at 4, byte-swapped inside its halfwords, as a halfword at the pointer in object a0 + 0x18; returns 4.
GT_FUNCTION(0x088D5A8Cu, RaceParameter_set_over_entry_max, Word, (Game &game, u32 a0, u32 requested)) {
    const u32 object = word(game, a0);
    const u32 count = requested < 5u ? requested : 4u;
    const u32 swapped = ((count & 0x00FF00FFu) << 8) | ((count >> 8) & 0x00FF00FFu);
    put16(game, object + 0x18u, swapped);
    return 4u;
}

// Forwards the object at self (a0) + 0x640 to 0x088E4694, or returns 0 when there is none.
GT_FUNCTION(0x088D69B4u, func_088D69B4, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 object = word(game, a0 + 0x640u);
    if (object != 0u) return func_088E4694(game, object, a1, a2, a3);
    return object;
}

// Forwards the object at self (a0) + 0x640 to 0x088E6648, or returns 0 when there is none.
GT_FUNCTION(0x088D6FB8u, func_088D6FB8, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 object = word(game, a0 + 0x640u);
    if (object != 0u) func_088E6648(game, object, a1, a2, a3);
}

// Shuts down the service self (a0); wait (a1, low byte) enables the timed retry loops. Waits for the workers to drain,
// runs the three-phase shutdown and clears the state; returns 1 when it ran, 0 when a phase refused.
GT_FUNCTION(0x088D7214u, func_088D7214, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 wait = a1 & 0xFFu;
    func_088DC7C0(game, self, 0u);
    const u32 busy = word(game, self + 0x640u);
    put8(game, self + 0x5BCu, 0u);
    if (busy != 0u) {
        do {
            func_08B2E2B8(game, 0x3E8u);
        } while (word(game, self + 0x640u) != 0u);
    }
    if (u8_at(game, self + 0x5B5u) == 0u) {
        return;
    }
    if (func_088DAA84(game, self) != 0u) {
        if (wait != 0u) {
            for (;;) {
                if (func_088D6FD4(game, self, 0u, 0u, 0xFFFFFFFFu) != 0u) break;
                if (func_08B1A844(game) != 0u) break;
                func_08B2E2B8(game, 0x7D0u);
            }
            while (func_088DAA84(game, self) != 0u) {
                if (func_08B1A844(game) != 0u) break;
                func_08B2E2B8(game, 0x7D0u);
            }
        } else if (func_088D6FD4(game, self, 0u, 0u, 0xFFFFFFFFu) == 0u) {
            return;
        }
    }
    if (func_088D9E58(game, self) != 0u) func_088D6E9C(game, self);
    const s32 pending = static_cast<s32>(func_088DA168(game, self));
    if (pending > 0) {
        bool quiet;
        do {
            func_08B2E2B8(game, 0x3E8u);
            quiet = true;
            for (s32 index = 0, stride = 0;; stride += 0x2F8) {
                const s32 total = static_cast<s32>(func_088D9F80(game, self));
                const s32 at = index++;
                if (!(at < total)) break;
                if (word(game, word(game, self + 0xC0u) + static_cast<u32>(stride) + 4u) != 3u) {
                    if (func_088DE8D4(game, self, static_cast<u32>(at)) == 0u) quiet = false;
                }
            }
        } while (!quiet);
        if (wait == 0u) {
            return;
        }
        s32 ticks = 0;
        for (;;) {
            if (static_cast<s32>(func_088DA168(game, self)) <= 0) break;
            ++ticks;
            if (ticks % 500 == 0) {
                for (s32 index = 0;; ++index) {
                    const s32 total = static_cast<s32>(func_088D9F80(game, self));
                    if (!(index < total)) break;
                    func_088DE8D4(game, self, static_cast<u32>(index));
                }
            }
            if (func_08B1A844(game) != 0u) {
                put(game, self + 0x11Cu, 0u);
                put(game, self + 0x134u, 0u);
                func_08B2E2B8(game, 0x3E80u);
                break;
            }
            func_08B2E2B8(game, 0x7D0u);
        }
    }
    func_088D1E78(game);
    if (word(game, self + 0x628u) != 0u) put(game, self + 0x628u, 0u);
    if (word(game, self + 0x630u) != 0u) put(game, self + 0x630u, 0u);
    func_088E0C50(game, self);
    func_08B043D8(game, word(game, self + 0x5D0u));
    func_088D5AFC(game, self + 4u);
    func_088D5AFC(game, self + 0xCu);
    func_088D4D24(game, self + 4u);
    put8(game, self + 0x5B5u, 0u);
    put(game, self + 0x80u, 0u);
    put(game, self + 0x84u, 0u);
    put(game, self + 0x59Cu, 0u);
    put8(game, self + 0x5C0u, 0u);
}

// One-time start of self (a0) with handle a1 and mode a2. Returns 0 when 0x088D9E58(self) is 0 or a1 fails 0x088D4C9C,
// 1 when already started or after starting; returns the previous v0 (0) when the 0x088D6FD4 check refuses.
GT_FUNCTION(0x088D78ECu, func_088D78EC, Word, (Game &game, u32 self, u32 handle, u32 mode)) {
    Frame frame(game, 0x30u);
    if (func_088D9E58(game, self) == 0u) {
        return 0u;
    }
    if (word(game, self + 0x30u) != 3u || u8_at(game, self + 0x22u) != 0u) {
        return 1u;
    }
    const u32 counter = word(game, self + 0x640u);
    if (counter != 0u) {
        if (func_088E66C0(game, counter) != 0u) handle = 0u;
    } else if (handle != 0u && RaceParameter_online_on(game, handle) != 0u) {
        return 0u;
    }
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 known = func_088DB2C8(game, self, i);
        for (u32 j = 0u; j != 2u; ++j) {
            const u32 object = func_088F8CC0(game, word(game, self + 0x14Cu), i, j);
            if (object != 0u) call_virtual(game, object, 0x5Cu, {object, (mode == 1u && known != 0u) ? 1u : 0u});
        }
    }
    const u32 inner = self + 4u;
    if (handle != 0u) {
        func_088D4988(game, inner, handle);
        const u32 value = RaceParameter_grid_sort_type(game, inner);
        func_088DC974(game, self, value);
        func_088D5028(game, inner, word(game, self + 0x130u) + 0x5Cu);
    } else if (word(game, self + 0x640u) != 0u) {
        func_088D5108(game, inner, word(game, self + 0x130u) + 0x5Cu);
    }
    func_088D5ED0(game, inner, 0u, word(game, self + 0x6C0u), word(game, self + 0x6C4u), 0u);
    const u32 handler = word(game, self + 0x134u);
    if (handler != 0u) call_virtual(game, handler, 0x28u, {handler, inner});
    func_088D7744(game, self, 0u);
    func_088D776C(game, self, 1u);
    func_088D78D8(game, self, 1u);
    put8(game, self + 0x22u, 1u);
    return 1u;
}

// Address of slot index (a1) in the table at self (a0) + 0xC0 (0x2F8 bytes each).
GT_FUNCTION(0x088D9B9Cu, func_088D9B9C, Word, (Game &game, u32 a0, u32 index)) {
    const u32 table = word(game, a0 + 0xC0u);
    return table + ((index << 7) - (index << 5) - index) * 8u;
}

// 64-bit add: low (a2) + 5 plus the high word (a3) with carry, returned in v0/v1.
GT_FUNCTION(0x088D9C24u, func_088D9C24, DoubleWord, (Game &, u32, u32, u32 low, u32 a3)) {
    const u32 sum = low + 5u;
    return pair(sum, a3 + (sum < low ? 1u : 0u));
}

// Calls 0x088E5DC4 on the object at self (a0) + 0x640; returns 0 without one.
GT_FUNCTION(0x088D9C50u, func_088D9C50, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x640u);
    if (object != 0u) return func_088E5DC4(game, object);
    return 0u;
}

// Stores a2/a3 at self (a0) + 0x80/+0x84 and forwards to 0x088E642C on the object at self + 0x640 (or returns 0).
GT_FUNCTION(0x088D9F88u, func_088D9F88, Word, (Game &game, u32 self, u32 a1, u32 third, u32 fourth)) {
    const u32 object = word(game, self + 0x640u);
    put(game, self + 0x80u, third);
    put(game, self + 0x84u, fourth);
    if (object != 0u) return func_088E642C(game, object, a1, third, fourth);
    return object;
}

// Forwards to 0x088E49E4 on the object at self (a0) + 0x640, with a1 defaulting to self + 4; returns 0 without one.
GT_FUNCTION(0x088D9FB4u, func_088D9FB4, Void, (Game &game, u32 self, u32 a1)) {
    const u32 object = word(game, self + 0x640u);
    const u32 second = a1 == 0u ? self + 4u : a1;
    if (object != 0u) func_088E49E4(game, object, second);
}

} // namespace gt::game
