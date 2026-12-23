// Structured rewrites of functions from 088DFF0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DFF0C {

using namespace gt::game::structured;

// Per-frame race update (self = race, a2/a3 = 64-bit "now", t0 = frame duration): recounts the entries into the state
// halfwords, normalises the marks, then either runs the running update or starts/advances the run; both paths end in
// 0x088DFDA0(self, running), the callback slot-0x54 release and 0x088D9CCC(self).
void func_088DFF0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 now_lo = argument(ctx, 2);
    const u32 now_hi = argument(ctx, 3);
    const u32 duration = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x0u), now_lo);
    put(rt, frame.at(0x4u), now_hi);

    u32 alive = 0u;
    u32 other_type = 0u;
    u32 flagged = 0u;
    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const s32 count = static_cast<s32>(call(rt, ctx, 0x088D9F80u, {self}));
        if (!(static_cast<s32>(index) < count)) break;
        const u32 entry = word(rt, self + 0xC0u) + offset;
        alive += call(rt, ctx, 0x088E85E8u, {entry}) != 0u ? 1u : 0u;
        other_type += (word(rt, entry + 4u) ^ 3u) != 0u ? 1u : 0u;
        flagged += u8_at(rt, entry + 0x55u) != 0u ? 1u : 0u;
        offset += 0x2F8u;
        index += 1u;
    }
    put16(rt, word(rt, self + 0x130u) + 4u, alive);
    put16(rt, word(rt, self + 0x130u) + 2u, other_type);
    put16(rt, word(rt, self + 0x130u) + 6u, flagged);

    if (word(rt, self + 0x640u) == 0u) {
        put8(rt, word(rt, self + 0x130u) + 0x12u, 0u);
    } else if (call(rt, ctx, 0x088E4AA8u, {word(rt, self + 0x640u)}) == 0u) {
        put8(rt, word(rt, self + 0x130u) + 0x12u, 0u);
    } else {
        const u32 state = word(rt, self + 0x130u);
        const u32 value = call(rt, ctx, 0x088E6F94u, {word(rt, self + 0x640u), 0xFFFFFFFFu});
        put8(rt, state + 0x12u, value);
    }

    {
        const u32 state = word(rt, self + 0x130u);
        const u32 mark_hi = word(rt, state + 0x3Cu);
        const u32 next_hi = word(rt, state + 0x44u);
        if (next_hi < mark_hi || (next_hi == mark_hi && word(rt, state + 0x40u) < word(rt, state + 0x38u))) {
            put(rt, state + 0x40u, 0u);
            put(rt, state + 0x44u, 0u);
        }
    }

    const auto finish_tail = [&]() {
        if (u8_at(rt, self + 0x28u) != 0u) {
            const u32 callback = word(rt, self + 0x134u);
            if (callback != 0u) call_virtual(rt, ctx, callback, 0x54u, {callback});
            put8(rt, self + 0x28u, 0u);
        }
        if (call(rt, ctx, 0x088D9CCCu, {self}) == 0u) put(rt, self + 0x98u, word(rt, self + 0x98u) + duration);
    };
    const auto finish = [&]() {
        if (word(rt, self + 0x640u) != 0u) {
            u32 running = 0u;
            if (static_cast<s32>(flagged) > 0) {
                running = 1u;
                if (call(rt, ctx, 0x088DA0BCu, {self}) == 0u) running = 0u;
            }
            (void)call(rt, ctx, 0x088DFDA0u, {self, running});
        }
        finish_tail();
    };
    const auto after_reset = [&]() {
        if (u8_at(rt, self + 0x1Fu) != 0u) {
            (void)call(rt, ctx, 0x088DDB6Cu, {self});
            finish();
            return;
        }
        if (call(rt, ctx, 0x088DA0BCu, {self}) != 0u && call(rt, ctx, 0x088D4C18u, {self + 4u}) != 0u) {
            (void)call(rt, ctx, 0x088DDB6Cu, {self});
            finish();
            return;
        }
        if (call(rt, ctx, 0x088DA0BCu, {self}) != 0u) (void)call(rt, ctx, 0x088DC1B8u, {self, 2u});
        finish();
    };
    const auto invoke_callback = [&](u32 argument) {
        const u32 callback = word(rt, self + 0x134u);
        call_virtual(rt, ctx, callback, 0x4Cu, {callback, argument, word(rt, self + 0x2Cu)});
        after_reset();
    };
    const auto resume = [&]() {
        put(rt, self + 0x144u, call(rt, ctx, 0x088DA160u, {self}));
        for (u32 slot = 0u, slot_offset = 0u; slot != 4u; ++slot, slot_offset += 2u) {
            const u16 value = static_cast<s32>(slot) < static_cast<s32>(word(rt, self + 0x144u))
                                  ? u16_at(rt, word(rt, self + 0x138u) + slot_offset)
                                  : static_cast<u16>(0xFFFFFFFFu);
            put16(rt, word(rt, self + 0x140u) + slot_offset, value);
        }
        (void)call(rt, ctx, 0x088D4D24u, {self + 4u});
        u32 argument = word(rt, self + 0x144u) != 0u ? 1u : 0u;
        if (call(rt, ctx, 0x088D4C9Cu, {self + 4u}) != 0u && u8_at(rt, self + 0x5BCu) == 0u) {
            argument = 0u;
        }
        invoke_callback(argument);
    };
    const auto reset = [&]() {
        (void)call(rt, ctx, 0x088EA900u, {self});
        const u32 state = word(rt, self + 0x130u);
        put8(rt, self + 0x1Cu, 0u);
        put8(rt, self + 0x1Du, 0u);
        put(rt, state + 0x38u, 0u);
        put(rt, state + 0x3Cu, 0u);
        const u32 state2 = word(rt, self + 0x130u);
        put(rt, state2 + 0x40u, 0u);
        put(rt, state2 + 0x44u, 0u);
        const u32 state3 = word(rt, self + 0x130u);
        put8(rt, state3 + 0xFu, u8_at(rt, state3 + 0x13u) == 0u ? 1u : 0u);
        if (word(rt, self + 0x134u) == 0u) {
            after_reset();
            return;
        }
        if (u8_at(rt, word(rt, self + 0x130u) + 0x13u) != 0u) {
            after_reset();
            return;
        }
        if (word(rt, self + 0x640u) != 0u && u8_at(rt, self + 0x5BBu) == 0u) {
            resume();
            return;
        }
        if (u8_at(rt, self + 0x26u) == 0u) {
            invoke_callback(0u);
            return;
        }
        resume();
    };

    if (call(rt, ctx, 0x088DAA84u, {self}) != 0u) {
        const u32 watcher = word(rt, self + 0x620u);
        const u32 stamp = call(rt, ctx, 0x088D6358u, {self + 4u});
        if (call(rt, ctx, 0x088D2AB0u, {watcher, stamp}) != 0u) {
            (void)call(rt, ctx, 0x088DBB10u, {self, 0u, now_lo, now_hi});
        }
        const u32 state = word(rt, self + 0x130u);
        const u32 done_lo = word(rt, state + 0x40u);
        const u32 done_hi = word(rt, state + 0x44u);
        const bool has_mark = (done_lo | done_hi) != 0u;
        const bool mark_ahead = now_hi < done_hi || (now_hi == done_hi && now_lo < done_lo);
        if (has_mark && !mark_ahead) {
            reset();
            return;
        }
        if (u8_at(rt, self + 0x5B9u) != 0u) {
            reset();
            return;
        }
        if (static_cast<s32>(call(rt, ctx, 0x088DA168u, {self})) < static_cast<s32>(u16_at(rt, state + 8u))) {
            reset();
            return;
        }
        u32 current_lo = u16_at(rt, state + 4u);
        u32 current_hi = u16_at(rt, state + 6u);
        if (current_lo == 0u) {
            if (call(rt, ctx, 0x088D62FCu, {self + 4u}) == 0u) {
                reset();
                return;
            }
            const u32 reloaded = word(rt, self + 0x130u);
            current_lo = u16_at(rt, reloaded + 4u);
            current_hi = u16_at(rt, reloaded + 6u);
        }
        if (current_hi < current_lo || current_hi == 0u) {
            finish();
            return;
        }
        if ((done_lo | done_hi) == 0u) {
            reset();
            return;
        }
        if (word(rt, self + 0x640u) == 0u) {
            finish_tail();
            return;
        }
        if (call(rt, ctx, 0x088E511Cu, {word(rt, self + 0x640u)}) != 0u) {
            (void)call(rt, ctx, 0x088D6FD4u, {self, word(rt, self + 0x648u), 1u, 0xFFFFFFFFu});
        }
        finish();
        return;
    }

    if (call(rt, ctx, 0x088DA0BCu, {self}) == 0u) {
        finish();
        return;
    }
    const u32 start_state = word(rt, self + 0x130u);
    const u32 mark_lo = word(rt, start_state + 0x38u);
    const u32 mark_hi = word(rt, start_state + 0x3Cu);

    const auto start_run = [&]() {
        if (mark_lo == 0u && mark_hi == 0u) {
            finish();
            return;
        }
        (void)call(rt, ctx, 0x088DC1B8u, {self, 1u});
        const u32 callback = word(rt, self + 0x134u);
        if (callback != 0u && u8_at(rt, self + 0x1Du) == 0u) {
            put8(rt, self + 0x1Du, 1u);
            call_virtual(rt, ctx, callback, 0x40u, {callback, self + 4u, mark_lo, mark_hi});
        }
        if (now_hi < mark_hi || (now_hi == mark_hi && now_lo < mark_lo)) {
            finish();
            return;
        }
        const u32 state = word(rt, self + 0x130u);
        put8(rt, self + 0x1Cu, 1u);
        put(rt, self + 0x88u, mark_lo);
        put(rt, self + 0x8Cu, mark_hi);
        put(rt, state + 0x30u, 0u);
        put(rt, state + 0x34u, 0u);
        const u32 callback2 = word(rt, self + 0x134u);
        if (callback2 != 0u) {
            call_virtual(rt, ctx, callback2, 0x48u, {callback2, self + 4u, mark_lo, mark_hi});
        }
        const u32 watcher = word(rt, self + 0x620u);
        const u32 stamp = call(rt, ctx, 0x088D6358u, {self + 4u});
        if (call(rt, ctx, 0x088D2AB0u, {watcher, stamp}) != 0u) {
            (void)call(rt, ctx, 0x088DBB10u, {self, 0u, now_lo, now_hi});
        }
        if (call(rt, ctx, 0x088D5D34u, {self + 4u}) == 0xFFFFFFFFu) {
            finish();
            return;
        }
        u32 step_index = 0u;
        u32 step_offset = 0u;
        for (;;) {
            const s32 count = static_cast<s32>(call(rt, ctx, 0x088D9F80u, {self}));
            if (!(static_cast<s32>(step_index) < count)) break;
            step_index += 1u;
            (void)call(rt, ctx, 0x088E84B8u, {word(rt, self + 0xC0u) + step_offset, 0u, now_lo, now_hi});
            step_offset += 0x2F8u;
        }
        finish();
    };

    if (word(rt, self + 0x640u) == 0u) {
        start_run();
        return;
    }
    if (word(rt, self + 0x30u) == 2u) {
        finish();
        return;
    }
    if (u16_at(rt, start_state + 0xAu) < 2u) {
        start_run();
        return;
    }
    if (call(rt, ctx, 0x088E5218u, {word(rt, self + 0x640u)}) == 0u) {
        finish();
        return;
    }
    const u32 step = call(rt, ctx, 0x088D5E70u, {self + 4u});
    const u32 advance = call(rt, ctx, 0x088E672Cu, {word(rt, self + 0x640u), 1u});
    const u32 delta = mark_lo - step;
    const u32 target_hi = mark_hi - (mark_lo < delta ? 1u : 0u);
    if (advance != 0u) {
        if (now_hi < target_hi || (now_hi == target_hi && now_lo < delta)) {
            const u32 state = word(rt, self + 0x130u);
            const u32 new_lo = now_lo + step;
            const u32 carry = new_lo < now_lo ? 1u : 0u;
            const u32 new_hi = now_hi + carry;
            put(rt, state + 0x38u, new_lo);
            put(rt, state + 0x3Cu, new_hi);
            const u32 result = call(rt, ctx, 0x088D6358u, {self + 4u, new_hi});
            if (result != 2u) (void)call(rt, ctx, 0x088DC7C0u, {self, 1u});
        }
        put16(rt, word(rt, self + 0x130u) + 0xAu, 1u);
        finish();
        return;
    }
    if (target_hi < now_hi || (target_hi == now_hi && delta < now_lo)) {
        put16(rt, word(rt, self + 0x130u) + 0xAu, 1u);
    }
    finish();
}

// Under the lock at self + 0x5E8: 0 unless entry = 0x088FE5B4(self->+0x14, key) and the words at +0x5D0 and +0x5D4 are
// all set; then 0x088F9CE4(self->+0x5D4, entry, key, a2, a3, t0, t1, 1). Returns that result.
void func_088E0984(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    const u32 fifth = argument(ctx, 4);
    const u32 sixth = argument(ctx, 5);
    const u32 lock = self + 0x5E8u;
    GuestFrame frame(ctx, 0x30u);
    (void)call(rt, ctx, 0x08B344E0u, {lock});
    u32 result = 0u;
    const u32 entry = call(rt, ctx, 0x088FE5B4u, {word(rt, self + 0x14u), key});
    if (entry != 0u && word(rt, self + 0x5D0u) != 0u && word(rt, self + 0x5D4u) != 0u) {
        result = call(rt, ctx, 0x088F9CE4u,
                      {word(rt, self + 0x5D4u), entry, key, third, fourth, fifth, sixth, 1u});
    }
    (void)call(rt, ctx, 0x08B3457Cu, {lock});
    give(ctx, result);
}

// self = object, value = a1: when +0x5D0 or +0x5D4 is zero, locks and unlocks +0x5E8 and re-reads +0x5D4; then tail-calls
// 0x088F9E38(word at +0x5D4, value) with that word also in v0.
void func_088E0B78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 member = self + 0x5E8u;
    u32 target = word(rt, self + 0x5D4u);
    if (word(rt, self + 0x5D0u) == 0u || target == 0u) {
        (void)call(rt, ctx, 0x08B344E0u, {member});
        (void)call(rt, ctx, 0x08B3457Cu, {member});
        target = word(rt, self + 0x5D4u);
    }
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, target);
        tail_call(ctx, 0x088F9E38u, {target, value});
    }
}

// self = object, value = a1, a2 passed on: when +0x5D0 or +0x5D4 is zero, locks and unlocks +0x5E8 and re-reads +0x5D4;
// then tail-calls 0x088F9C80(word at +0x5D4, value, a2).
void func_088E0BE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 member = self + 0x5E8u;
    u32 target = word(rt, self + 0x5D4u);
    if (word(rt, self + 0x5D0u) == 0u || target == 0u) {
        (void)call(rt, ctx, 0x08B344E0u, {member});
        (void)call(rt, ctx, 0x08B3457Cu, {member});
        target = word(rt, self + 0x5D4u);
    }
    {
        GuestFrame frame(ctx, 0x10u);
        tail_call(ctx, 0x088F9C80u, {target, value, third});
    }
}

// object = a0: when +0x5D0 and +0x5D4 are both set, locks +0x5E8, runs 0x088F9F00(word at +0x5D4), then tail-calls
// 0x08B3457C(+0x5E8); otherwise returns 0 with the first zero word in v0.
void func_088E0C50(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = argument(ctx, 0);
    const u32 first = word(rt, object + 0x5D0u);
    if (first == 0u) {
        give(ctx, first);
        return;
    }
    const u32 second = word(rt, object + 0x5D4u);
    if (second == 0u) {
        give(ctx, second);
        return;
    }
    const u32 part = object + 0x5E8u;
    (void)call(rt, ctx, 0x08B344E0u, {part});
    (void)call(rt, ctx, 0x088F9F00u, {word(rt, object + 0x5D4u)});
    tail_call(ctx, 0x08B3457Cu, {part});
}

// object = a0: when word +0x640 is set runs 0x088DBF0C, 0x088DBE80 and 0x088DBC40 on it; then one of the byte flags at
// +0x20 / +0x22 / +0x23 (or word +0x30 == 2 with byte +0x1F) picks a handler, else loops over 0x088D636C(object+4) into
// 0x088DD144(object, index, value, 0, 0); every path runs 0x088E06E8(object) and tail-calls 0x088DF63C(object).
void func_088E1310(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, object + 0x640u) != 0u) {
        (void)call(rt, ctx, 0x088DBF0Cu, {object});
        (void)call(rt, ctx, 0x088DBE80u, {object});
        (void)call(rt, ctx, 0x088DBC40u, {object});
    }
    const auto finish = [&]() {
        (void)call(rt, ctx, 0x088E06E8u, {object});
        tail_call(ctx, 0x088DF63Cu, {object});
    };
    if (u8_at(rt, object + 0x20u) != 0u) {
        (void)call(rt, ctx, 0x088DD7D8u, {object});
        put8(rt, object + 0x20u, 0u);
        finish();
        return;
    }
    if (u8_at(rt, object + 0x22u) != 0u) {
        (void)call(rt, ctx, 0x088E0CB8u, {object});
        finish();
        return;
    }
    if (u8_at(rt, object + 0x23u) != 0u || (word(rt, object + 0x30u) == 2u && u8_at(rt, object + 0x1Fu) != 0u)) {
        (void)call(rt, ctx, 0x088DDB6Cu, {object});
        finish();
        return;
    }
    for (u32 index = 0u;; ++index) {
        const s32 count = static_cast<s32>(call(rt, ctx, 0x088D9F80u, {object}));
        if (!(static_cast<s32>(index) < count)) break;
        const u32 value = call(rt, ctx, 0x088D636Cu, {object + 4u});
        (void)call(rt, ctx, 0x088DD144u, {object, index, value, 0u, 0u});
    }
    finish();
}

} // namespace st_088DFF0C
} // namespace gt::game

GT_DECOMP(0x088DFF0Cu, gt::game::st_088DFF0C::func_088DFF0C, gt::ReturnKind::Void);
GT_DECOMP(0x088E0984u, gt::game::st_088DFF0C::func_088E0984, gt::ReturnKind::Word);
GT_DECOMP(0x088E0B78u, gt::game::st_088DFF0C::func_088E0B78, gt::ReturnKind::Word);
GT_DECOMP(0x088E0BE4u, gt::game::st_088DFF0C::func_088E0BE4, gt::ReturnKind::Word);
GT_DECOMP(0x088E0C50u, gt::game::st_088DFF0C::func_088E0C50, gt::ReturnKind::Word);
GT_DECOMP(0x088E1310u, gt::game::st_088DFF0C::func_088E1310, gt::ReturnKind::Word);
