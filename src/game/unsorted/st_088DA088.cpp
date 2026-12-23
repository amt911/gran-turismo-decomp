// Structured rewrites of functions from 088DA088 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DA088 {

using namespace gt::game::structured;

// func_088DA088(self): if self->+0x5CC is null, answer it (0); otherwise tail-call its virtual slot +0x48 with the object.
void func_088DA088(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 inner = word(rt, self + 0x5CCu);
    give(ctx, inner);
    if (inner == 0u) return;
    tail_call(ctx, word(rt, word(rt, inner) + 0x48u), {inner});
}

// func_088DA288(self): compares the 64-bit pair at self+0xA8/+0xAC with 0x088D9C70(self); a non-zero pair that is smaller
// answers 1, anything else (or a zero pair) answers 0.
void func_088DA288(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 low = word(rt, self + 0xA8u);
    const u32 high = word(rt, self + 0xACu);
    if ((low | high) == 0u) {
        give(ctx, 0u);
        return;
    }
    const GuestResult now = call_full(rt, ctx, 0x088D9C70u, {self});
    const bool smaller = high < now.v1 || (high == now.v1 && low < now.v0);
    give(ctx, smaller ? 1u : 0u);
}

// func_088DA3EC(self): when self->+0x640 is set, answers 0x088E672C(inner, 0); otherwise 1.
void func_088DA3EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 inner = word(rt, self + 0x640u);
    if (inner == 0u) {
        give(ctx, 1u);
        return;
    }
    give(ctx, call(rt, ctx, 0x088E672Cu, {inner, 0u}));
}

// func_088DA460(self) -> float: 0 unless self->+0x14 is set and the byte at self+0x1E is zero; then 0x088FE518(inner),
// and when that is non-zero its result is tail-called into 0x088FB028 (otherwise 0 in f0 and v0).
void func_088DA460(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 inner = word(rt, self + 0x14u);
    give(ctx, self);
    if (inner == 0u) {
        give_float(ctx, 0.0f);
        return;
    }
    give_float(ctx, 0.0f);
    if (u8_at(rt, self + 0x1Eu) == 0u) return;
    const u32 object = call(rt, ctx, 0x088FE518u, {inner});
    if (object == 0u) {
        give_float(ctx, 0.0f);
        return;
    }
    tail_call(ctx, 0x088FB028u, {object});
}

// func_088DA4B8(self) -> 64-bit pair: the words at self->+0x130 + 0x20 and +0x24.
void func_088DA4B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 inner = word(rt, self + 0x130u);
    give_pair(ctx, word(rt, inner + 0x20u), word(rt, inner + 0x24u));
}

// func_088DAF90(self): -1 unless self->+0x14 is set and the byte at self+0x1E is non-zero; then 0x088FE620(inner).
void func_088DAF90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 inner = word(rt, self + 0x14u);
    if (inner == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if (u8_at(rt, self + 0x1Eu) == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    tail_call(ctx, 0x088FE620u, {inner});
}

// func_088DB09C(self) -> 64-bit pair: the words at self->+0x130 + 0x40 and +0x44.
void func_088DB09C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 inner = word(rt, self + 0x130u);
    give_pair(ctx, word(rt, inner + 0x40u), word(rt, inner + 0x44u));
}

// func_088DB958(self): when self->+0x640 is set, tail-calls 0x088E6548(inner); otherwise answers the field (0).
void func_088DB958(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 inner = word(rt, self + 0x640u);
    give(ctx, inner);
    if (inner == 0u) return;
    tail_call(ctx, 0x088E6548u, {inner});
}

// func_088DB974(self): when self->+0x640 is set, tail-calls 0x088E4380(inner); otherwise answers the field (0).
void func_088DB974(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 inner = word(rt, self + 0x640u);
    give(ctx, inner);
    if (inner == 0u) return;
    tail_call(ctx, 0x088E4380u, {inner});
}

// func_088DBF0C(self): nothing when the byte at self+0x5BF is clear; a state at self+0x5C4 of 6 or more answers 0.
// State 0 clears the flags and tail-calls 0x088E4380(inner); 1 checks 0x088E48A4 / the deadline from 0x088E48E8 against
// 0x088D9C70 and moves to state 2 (answering 2) or answers 0; 2 starts 0x088D7158 and enters state 3; 3 runs 0x088DA0BC,
// 0x088DA3EC and 0x088DB4A8(self, 3) and sets the inner deadline +0x28/+0x2C = clock + 1500 when the inner byte +0x1A is
// 3, entering state 4 (answering 4); 4 sets inner +0x18 = 1, runs 0x088D78EC and enters state 5 (answering 5); 5 runs
// 0x088DA0BC, 0x088DA3EC and 0x088DB4A8(self, 1), clears the state when the inner byte +0x1A is not 3, and answers the
// inner object (or 0 when a step failed).
void func_088DBF0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 enabled = u8_at(rt, self + 0x5BFu);
    give(ctx, enabled);
    if (enabled == 0u) return;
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
        put(rt, inner + 0x28u, 0u);
        put(rt, inner + 0x2Cu, 0u);
        put8(rt, word(rt, self + 0x130u) + 0x13u, 0u);
        tail_call(ctx, 0x088E4380u, {word(rt, self + 0x640u), 0u});
        return;
    }
    case 1u: {
        const u32 inner = word(rt, self + 0x130u);
        if (u8_at(rt, inner + 0x19u) == 0u) {
            give(ctx, inner);
            return;
        }
        if (call(rt, ctx, 0x088E48A4u, {word(rt, self + 0x640u)}) == 0u) {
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
        if (limit_high < now.v1) {
            put(rt, self + 0x5C4u, 2u);
            give(ctx, 2u);
            return;
        }
        if (limit_high != now.v1) {
            give(ctx, 2u);
            return;
        }
        if (carried < now.v0) {
            put(rt, self + 0x5C4u, 2u);
            give(ctx, 2u);
            return;
        }
        give(ctx, 0u);
        return;
    }
    case 2u: {
        call(rt, ctx, 0x088D7158u, {self, 0u});
        put(rt, self + 0x5C4u, 3u);
        give(ctx, 3u);
        return;
    }
    case 3u: {
        if (call(rt, ctx, 0x088DA0BCu, {self}) != 0u) return;
        if (call(rt, ctx, 0x088DA3ECu, {self}) == 0u) {
            give(ctx, 0u);
            return;
        }
        call(rt, ctx, 0x088DB4A8u, {self, 3u});
        const u32 inner = word(rt, self + 0x130u);
        if (u8_at(rt, inner + 0x1Au) != 3u) {
            give(ctx, 3u);
            return;
        }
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
        if (call(rt, ctx, 0x088D78ECu, {self, 0u, 0u}) != 0u) put(rt, self + 0x5C4u, 5u);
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
        if (u8_at(rt, inner + 0x1Au) != 3u) put(rt, self + 0x5C4u, 0u);
        give(ctx, inner);
        return;
    }
    }
}

// func_088DC32C(self, flag, force): a clear flag or a null self->+0x640 answers 1. Otherwise waits while 0x088E4AA8(inner)
// is 0, delivering 0x088E4A20's answer (when it succeeds, through the virtual +0x70 of the object at self+0x148 and
// 0x088E49D0) or yielding to 0x08B1A844 / 0x08B2E2B8(1000); a failed wait answers 0. Stores 0x088D9C70(self)'s pair at
// self->+0x130 + 0x48/+0x4C; unless `force` is set, waits until the inner byte +0 is 0xFF. Then sends the pair from
// 0x088D5E80(self+4) to 0x088E6A9C(inner, 0, pair), sets the byte at self+0x5B5 and answers 1.
void func_088DC32C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    const bool force = (argument(ctx, 2) & 0xFFu) != 0u;
    GuestFrame frame(ctx, 0x10u);
    if (flag == 0u) {
        give(ctx, 1u);
        return;
    }
    if (word(rt, self + 0x640u) == 0u) {
        give(ctx, 1u);
        return;
    }
    while (call(rt, ctx, 0x088E4AA8u, {word(rt, self + 0x640u)}) == 0u) {
        if (call(rt, ctx, 0x088E4A20u, {word(rt, self + 0x640u)}) == 0u) {
            const u32 object = word(rt, self + 0x148u);
            const u32 queue = word(rt, self + 0x640u);
            const u32 blocker = call_pointer(rt, ctx, word(rt, word(rt, object) + 0x70u), {object});
            call(rt, ctx, 0x088E49D0u, {queue, blocker});
            put8(rt, self + 0x5BCu, 0u);
            give(ctx, 0u);
            return;
        }
        if (call(rt, ctx, 0x08B1A844u) != 0u) {
            give(ctx, 0u);
            return;
        }
        call(rt, ctx, 0x08B2E2B8u, {0x3E8u});
    }
    const u32 target = word(rt, self + 0x130u);
    const GuestResult done = call_full(rt, ctx, 0x088D9C70u, {self});
    put(rt, target + 0x48u, done.v0);
    put(rt, target + 0x4Cu, done.v1);
    if (!force) {
        while (u8_at(rt, word(rt, self + 0x130u)) == 0xFFu) {
            if (call(rt, ctx, 0x088E4A20u, {word(rt, self + 0x640u)}) == 0u) {
                give(ctx, 0u);
                return;
            }
            if (call(rt, ctx, 0x08B1A844u) != 0u) {
                give(ctx, 0u);
                return;
            }
            call(rt, ctx, 0x08B2E2B8u, {0x3E8u});
        }
    }
    const u32 queue = word(rt, self + 0x640u);
    const GuestResult view = call_full(rt, ctx, 0x088D5E80u, {self + 4u});
    call(rt, ctx, 0x088E6A9Cu, {queue, 0u, view.v0, view.v1});
    put8(rt, self + 0x5B5u, 1u);
    give(ctx, 1u);
}

} // namespace st_088DA088
} // namespace gt::game

GT_DECOMP(0x088DA088u, gt::game::st_088DA088::func_088DA088, gt::ReturnKind::Word);
GT_DECOMP(0x088DA288u, gt::game::st_088DA088::func_088DA288, gt::ReturnKind::Word);
GT_DECOMP(0x088DA3ECu, gt::game::st_088DA088::func_088DA3EC, gt::ReturnKind::Word);
GT_DECOMP(0x088DA460u, gt::game::st_088DA088::func_088DA460, gt::ReturnKind::Float);
GT_DECOMP(0x088DA4B8u, gt::game::st_088DA088::func_088DA4B8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x088DAF90u, gt::game::st_088DA088::func_088DAF90, gt::ReturnKind::Word);
GT_DECOMP(0x088DB09Cu, gt::game::st_088DA088::func_088DB09C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x088DB958u, gt::game::st_088DA088::func_088DB958, gt::ReturnKind::Word);
GT_DECOMP(0x088DB974u, gt::game::st_088DA088::func_088DB974, gt::ReturnKind::Word);
GT_DECOMP(0x088DBF0Cu, gt::game::st_088DA088::func_088DBF0C, gt::ReturnKind::Word);
GT_DECOMP(0x088DC32Cu, gt::game::st_088DA088::func_088DC32C, gt::ReturnKind::Word);
