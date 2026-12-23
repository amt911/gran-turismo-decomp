// Structured rewrites of functions from 088D5A8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D5A8C {

using namespace gt::game::structured;

// Stores the requested count (a1), capped at 4, byte-swapped inside its halfwords, as a halfword at the pointer in object a0 + 0x18; returns 4.
void func_088D5A8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 requested = argument(ctx, 1);
    const u32 count = requested < 5u ? requested : 4u;
    const u32 swapped = ((count & 0x00FF00FFu) << 8) | ((count >> 8) & 0x00FF00FFu);
    put16(rt, object + 0x18u, swapped);
    give(ctx, 4u);
}

// Returns the byte-swapped halfword at +0x66 of (the pointer in object a0) + 2 * index (a1), sign-extended.
void func_088D61C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0));
    const u32 entry = table + argument(ctx, 1) * 2u;
    const u32 halfword = u16_at(rt, entry + 0x66u);
    give(ctx, static_cast<u32>(static_cast<s32>(static_cast<s16>((halfword << 16) | (halfword >> 16)))));
}

// Forwards the object at self (a0) + 0x640 to 0x088E4694, or returns 0 when there is none.
void func_088D69B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x640u);
    give(ctx, object);
    if (object != 0u) tail_call(ctx, 0x088E4694u, {object});
}

// Forwards the object at self (a0) + 0x640 to 0x088E6648, or returns 0 when there is none.
void func_088D6FB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x640u);
    give(ctx, object);
    if (object != 0u) tail_call(ctx, 0x088E6648u, {object});
}

// Shuts down the service self (a0); wait (a1, low byte) enables the timed retry loops. Waits for the workers to drain,
// runs the three-phase shutdown and clears the state; returns 1 when it ran, 0 when a phase refused.
void func_088D7214(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 wait = argument(ctx, 1) & 0xFFu;
    call(rt, ctx, 0x088DC7C0u, {self, 0u});
    const u32 busy = word(rt, self + 0x640u);
    put8(rt, self + 0x5BCu, 0u);
    if (busy != 0u) {
        do {
            call(rt, ctx, 0x08B2E2B8u, {0x3E8u});
        } while (word(rt, self + 0x640u) != 0u);
    }
    if (u8_at(rt, self + 0x5B5u) == 0u) {
        give(ctx, 1u);
        return;
    }
    if (call(rt, ctx, 0x088DAA84u, {self}) != 0u) {
        if (wait != 0u) {
            for (;;) {
                if (call(rt, ctx, 0x088D6FD4u, {self, 0u, 0u, 0xFFFFFFFFu}) != 0u) break;
                if (call(rt, ctx, 0x08B1A844u) != 0u) break;
                call(rt, ctx, 0x08B2E2B8u, {0x7D0u});
            }
            while (call(rt, ctx, 0x088DAA84u, {self}) != 0u) {
                if (call(rt, ctx, 0x08B1A844u) != 0u) break;
                call(rt, ctx, 0x08B2E2B8u, {0x7D0u});
            }
        } else if (call(rt, ctx, 0x088D6FD4u, {self, 0u, 0u, 0xFFFFFFFFu}) == 0u) {
            give(ctx, 0u);
            return;
        }
    }
    if (call(rt, ctx, 0x088D9E58u, {self}) != 0u) call(rt, ctx, 0x088D6E9Cu, {self});
    const s32 pending = static_cast<s32>(call(rt, ctx, 0x088DA168u, {self}));
    if (pending > 0) {
        bool quiet;
        do {
            call(rt, ctx, 0x08B2E2B8u, {0x3E8u});
            quiet = true;
            for (s32 index = 0, stride = 0;; stride += 0x2F8) {
                const s32 total = static_cast<s32>(call(rt, ctx, 0x088D9F80u, {self}));
                const s32 at = index++;
                if (!(at < total)) break;
                if (word(rt, word(rt, self + 0xC0u) + static_cast<u32>(stride) + 4u) != 3u) {
                    if (call(rt, ctx, 0x088DE8D4u, {self, static_cast<u32>(at)}) == 0u) quiet = false;
                }
            }
        } while (!quiet);
        if (wait == 0u) {
            give(ctx, 0u);
            return;
        }
        s32 ticks = 0;
        for (;;) {
            if (static_cast<s32>(call(rt, ctx, 0x088DA168u, {self})) <= 0) break;
            ++ticks;
            if (ticks % 500 == 0) {
                for (s32 index = 0;; ++index) {
                    const s32 total = static_cast<s32>(call(rt, ctx, 0x088D9F80u, {self}));
                    if (!(index < total)) break;
                    call(rt, ctx, 0x088DE8D4u, {self, static_cast<u32>(index)});
                }
            }
            if (call(rt, ctx, 0x08B1A844u) != 0u) {
                put(rt, self + 0x11Cu, 0u);
                put(rt, self + 0x134u, 0u);
                call(rt, ctx, 0x08B2E2B8u, {0x3E80u});
                break;
            }
            call(rt, ctx, 0x08B2E2B8u, {0x7D0u});
        }
    }
    call(rt, ctx, 0x088D1E78u, {word(rt, self + 0x618u)});
    if (word(rt, self + 0x628u) != 0u) put(rt, self + 0x628u, 0u);
    if (word(rt, self + 0x630u) != 0u) put(rt, self + 0x630u, 0u);
    call(rt, ctx, 0x088E0C50u, {self});
    call(rt, ctx, 0x08B043D8u, {word(rt, self + 0x5D0u)});
    call(rt, ctx, 0x088D5AFCu, {self + 4u});
    call(rt, ctx, 0x088D5AFCu, {self + 0xCu});
    call(rt, ctx, 0x088D4D24u, {self + 4u});
    put8(rt, self + 0x5B5u, 0u);
    put(rt, self + 0x80u, 0u);
    put(rt, self + 0x84u, 0u);
    put(rt, self + 0x59Cu, 0u);
    put8(rt, self + 0x5C0u, 0u);
    give(ctx, 1u);
}

// One-time start of self (a0) with handle a1 and mode a2. Returns 0 when 0x088D9E58(self) is 0 or a1 fails 0x088D4C9C,
// 1 when already started or after starting; returns the previous v0 (0) when the 0x088D6FD4 check refuses.
void func_088D78EC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = argument(ctx, 0);
    u32 handle = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    if (call(rt, ctx, 0x088D9E58u, {self}) == 0u) {
        give(ctx, 0u);
        return;
    }
    if (word(rt, self + 0x30u) != 3u || u8_at(rt, self + 0x22u) != 0u) {
        give(ctx, 1u);
        return;
    }
    const u32 counter = word(rt, self + 0x640u);
    if (counter != 0u) {
        if (call(rt, ctx, 0x088E66C0u, {counter}) != 0u) handle = 0u;
    } else if (handle != 0u && call(rt, ctx, 0x088D4C9Cu, {handle}) != 0u) {
        give(ctx, 0u);
        return;
    }
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 known = call(rt, ctx, 0x088DB2C8u, {self, i});
        for (u32 j = 0u; j != 2u; ++j) {
            const u32 object = call(rt, ctx, 0x088F8CC0u, {word(rt, self + 0x14Cu), i, j});
            if (object != 0u) call_virtual(rt, ctx, object, 0x5Cu, {object, (mode == 1u && known != 0u) ? 1u : 0u});
        }
    }
    const u32 inner = self + 4u;
    if (handle != 0u) {
        call(rt, ctx, 0x088D4988u, {inner, handle});
        const u32 value = call(rt, ctx, 0x088D4CDCu, {inner});
        call(rt, ctx, 0x088DC974u, {self, value});
        call(rt, ctx, 0x088D5028u, {inner, word(rt, self + 0x130u) + 0x5Cu});
    } else if (word(rt, self + 0x640u) != 0u) {
        call(rt, ctx, 0x088D5108u, {inner, word(rt, self + 0x130u) + 0x5Cu});
    }
    call(rt, ctx, 0x088D5ED0u, {inner, 0u, word(rt, self + 0x6C0u), word(rt, self + 0x6C4u), 0u});
    const u32 handler = word(rt, self + 0x134u);
    if (handler != 0u) call_virtual(rt, ctx, handler, 0x28u, {handler, inner});
    call(rt, ctx, 0x088D7744u, {self, 0u});
    call(rt, ctx, 0x088D776Cu, {self, 1u});
    call(rt, ctx, 0x088D78D8u, {self, 1u});
    give(ctx, 1u);
    put8(rt, self + 0x22u, 1u);
}

// Address of slot index (a1) in the table at self (a0) + 0xC0 (0x2F8 bytes each).
void func_088D9B9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 1);
    const u32 table = word(rt, argument(ctx, 0) + 0xC0u);
    give(ctx, table + ((index << 7) - (index << 5) - index) * 8u);
}

// 64-bit add: low (a2) + 5 plus the high word (a3) with carry, returned in v0/v1.
void func_088D9C24(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 low = argument(ctx, 2);
    const u32 sum = low + 5u;
    give_pair(ctx, sum, argument(ctx, 3) + (sum < low ? 1u : 0u));
}

// Calls 0x088E5DC4 on the object at self (a0) + 0x640; returns 0 without one.
void func_088D9C50(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x640u);
    give(ctx, 0u);
    if (object != 0u) tail_call(ctx, 0x088E5DC4u, {object});
}

// Stores a2/a3 at self (a0) + 0x80/+0x84 and forwards to 0x088E642C on the object at self + 0x640 (or returns 0).
void func_088D9F88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    const u32 object = word(rt, self + 0x640u);
    give(ctx, object);
    put(rt, self + 0x80u, third);
    put(rt, self + 0x84u, fourth);
    if (object != 0u) tail_call(ctx, 0x088E642Cu, {object, argument(ctx, 1), third, fourth});
}

// Forwards to 0x088E49E4 on the object at self (a0) + 0x640, with a1 defaulting to self + 4; returns 0 without one.
void func_088D9FB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 0x640u);
    const u32 second = argument(ctx, 1) == 0u ? self + 4u : argument(ctx, 1);
    give(ctx, object);
    if (object != 0u) tail_call(ctx, 0x088E49E4u, {object, second});
}

} // namespace st_088D5A8C
} // namespace gt::game

GT_DECOMP(0x088D5A8Cu, gt::game::st_088D5A8C::func_088D5A8C, gt::ReturnKind::Word);
GT_DECOMP(0x088D61C4u, gt::game::st_088D5A8C::func_088D61C4, gt::ReturnKind::Word);
GT_DECOMP(0x088D69B4u, gt::game::st_088D5A8C::func_088D69B4, gt::ReturnKind::Word);
GT_DECOMP(0x088D6FB8u, gt::game::st_088D5A8C::func_088D6FB8, gt::ReturnKind::Word);
GT_DECOMP(0x088D7214u, gt::game::st_088D5A8C::func_088D7214, gt::ReturnKind::Word);
GT_DECOMP(0x088D78ECu, gt::game::st_088D5A8C::func_088D78EC, gt::ReturnKind::Word);
GT_DECOMP(0x088D9B9Cu, gt::game::st_088D5A8C::func_088D9B9C, gt::ReturnKind::Word);
GT_DECOMP(0x088D9C24u, gt::game::st_088D5A8C::func_088D9C24, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x088D9C50u, gt::game::st_088D5A8C::func_088D9C50, gt::ReturnKind::Word);
GT_DECOMP(0x088D9F88u, gt::game::st_088D5A8C::func_088D9F88, gt::ReturnKind::Word);
GT_DECOMP(0x088D9FB4u, gt::game::st_088D5A8C::func_088D9FB4, gt::ReturnKind::Word);
