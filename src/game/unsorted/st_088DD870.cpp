// Structured rewrites of functions from 088DD870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DD870 {

using namespace gt::game::structured;

// Counts the records (0x2F8 bytes each, from word(self + 0xC0)) among the 0x088D9F80(self) entries whose word at +4 is 1
// and whose signed word at +0x1FC is at least -1; returns that count.
void func_088DD870(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
    u32 matched = 0u;
    for (s32 index = 0; index < count; ++index) {
        const u32 entry = word(rt, self + 0xC0u) + static_cast<u32>(index) * 0x2F8u;
        if (word(rt, entry + 4u) == 1u && s32_at(rt, entry + 0x1FCu) >= -1) ++matched;
    }
    give(ctx, matched);
}

// Tallies the records (0x2F8 bytes each, from word(block + 0xC0)) among the 0x088D9F80(block) entries by kind (+4) and
// zero flag (+0x1C): kind 1 adds to +0x5A4 and, with flag 0, to +0x5AC; every kind but 3 adds to +0x5A0 and, with flag 0,
// to +0x5A8. v0 is 0.
void func_088DD8E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {block}));
    u32 kind_one = 0u, kind_one_zero = 0u, not_three = 0u, not_three_zero = 0u;
    for (s32 index = 0; index < count; ++index) {
        const u32 entry = word(rt, block + 0xC0u) + static_cast<u32>(index) * 0x2F8u;
        const u32 kind = word(rt, entry + 4u);
        if (kind == 1u) {
            kind_one += 1u;
            if (word(rt, entry + 0x1Cu) == 0u) kind_one_zero += 1u;
        }
        if (kind != 3u) {
            not_three += 1u;
            if (word(rt, entry + 0x1Cu) == 0u) not_three_zero += 1u;
        }
    }
    put(rt, block + 0x5ACu, kind_one_zero);
    put(rt, block + 0x5A0u, not_three);
    put(rt, block + 0x5A4u, kind_one);
    put(rt, block + 0x5A8u, not_three_zero);
    give(ctx, 0u);
}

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
        const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
        if (!(signed_of(index) < count)) break;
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

    u32 stored_mark_hi = 0u;
    {
        const u32 state = word(rt, self + 0x130u);
        stored_mark_hi = word(rt, state + 0x3Cu);
        const u32 next_hi = word(rt, state + 0x44u);
        if (next_hi < stored_mark_hi || (next_hi == stored_mark_hi && word(rt, state + 0x40u) < word(rt, state + 0x38u))) {
            put(rt, state + 0x40u, 0u);
            put(rt, state + 0x44u, 0u);
        }
    }

    // The last steps: release the pending callback and, unless 0x088D9CCC says otherwise, add the frame to +0x98.
    // third and fourth are what a2 and a3 hold on the way in.
    const auto finish_tail = [&](u32 third, u32 fourth) {
        const u32 pending = u8_at(rt, self + 0x28u);
        give(ctx, pending);
        u32 callback = 0u;
        if (pending != 0u) {
            callback = word(rt, self + 0x134u);
            if (callback != 0u) call_virtual(rt, ctx, callback, 0x54u, {callback, argument(ctx, 1), third, fourth});
            put8(rt, self + 0x28u, 0u);
        }
        const u32 stop = callback != 0u ? call(rt, ctx, 0x088D9CCCu, {self})
                                        : call(rt, ctx, 0x088D9CCCu, {self, argument(ctx, 1), third, fourth});
        if (stop == 0u) {
            const u32 total = word(rt, self + 0x98u) + duration;
            put(rt, self + 0x98u, total);
            give(ctx, total);
        }
    };
    const auto finish = [&](u32 third, u32 fourth) {
        if (word(rt, self + 0x640u) == 0u) {
            finish_tail(third, fourth);
            return;
        }
        if (signed_of(flagged) > 0) {
            const u32 running = call(rt, ctx, 0x088DA0BCu, {self, 0u, third, fourth}) != 0u ? 1u : 0u;
            call(rt, ctx, 0x088DFDA0u, {self, running});
        } else {
            call(rt, ctx, 0x088DFDA0u, {self, 0u, third, fourth});
        }
        finish_tail(argument(ctx, 2), argument(ctx, 3));
    };
    const auto finish_now = [&]() { finish(argument(ctx, 2), argument(ctx, 3)); };
    const auto after_reset = [&](u32 second) {
        if (u8_at(rt, self + 0x1Fu) != 0u) {
            call(rt, ctx, 0x088DDB6Cu, {self, second});
            finish_now();
            return;
        }
        if (call(rt, ctx, 0x088DA0BCu, {self, second}) != 0u && call(rt, ctx, 0x088D4C18u, {self + 4u}) != 0u) {
            call(rt, ctx, 0x088DDB6Cu, {self});
            finish_now();
            return;
        }
        if (call(rt, ctx, 0x088DA0BCu, {self}) != 0u) call(rt, ctx, 0x088DC1B8u, {self, 2u});
        finish_now();
    };
    const auto invoke_callback = [&](u32 mode) {
        const u32 callback = word(rt, self + 0x134u);
        call_virtual(rt, ctx, callback, 0x4Cu, {callback, mode, word(rt, self + 0x2Cu)});
        after_reset(argument(ctx, 1));
    };
    const auto resume = [&]() {
        put(rt, self + 0x144u, call(rt, ctx, 0x088DA160u, {self, 0u}));
        for (u32 slot = 0u; slot != 4u; ++slot) {
            const u32 value = signed_of(slot) < s32_at(rt, self + 0x144u)
                                  ? u16_at(rt, word(rt, self + 0x138u) + slot * 2u)
                                  : 0xFFFFu;
            put16(rt, word(rt, self + 0x140u) + slot * 2u, value);
        }
        call(rt, ctx, 0x088D4D24u, {self + 4u, 4u, 8u, 4u, 0xFFFFFFFFu});
        u32 mode = word(rt, self + 0x144u) != 0u ? 1u : 0u;
        if (call(rt, ctx, 0x088D4C9Cu, {self + 4u}) != 0u && u8_at(rt, self + 0x5BCu) == 0u) {
            mode = 0u;
        }
        invoke_callback(mode);
    };
    const auto reset = [&](u32 second) {
        call(rt, ctx, 0x088EA900u, {self, second});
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
            after_reset(0u);
            return;
        }
        if (u8_at(rt, word(rt, self + 0x130u) + 0x13u) != 0u) {
            after_reset(0u);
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

    if (call(rt, ctx, 0x088DAA84u, {self, stored_mark_hi}) != 0u) {
        const u32 watcher = word(rt, self + 0x620u);
        const u32 stamp = call(rt, ctx, 0x088D6358u, {self + 4u});
        if (call(rt, ctx, 0x088D2AB0u, {watcher, stamp}) != 0u) {
            call(rt, ctx, 0x088DBB10u, {self, argument(ctx, 1), now_lo, now_hi});
        }
        const u32 state = word(rt, self + 0x130u);
        const u32 done_lo = word(rt, state + 0x40u);
        const u32 done_hi = word(rt, state + 0x44u);
        const bool has_mark = (done_lo | done_hi) != 0u;
        const bool mark_ahead = now_hi < done_hi || (now_hi == done_hi && now_lo < done_lo);
        if (has_mark && !mark_ahead) {
            reset(now_lo);
            return;
        }
        const u32 second = has_mark && now_hi == done_hi ? now_lo : argument(ctx, 1);
        if (u8_at(rt, self + 0x5B9u) != 0u) {
            reset(second);
            return;
        }
        if (signed_of(call(rt, ctx, 0x088DA168u, {self, second})) < signed_of(u16_at(rt, state + 8u))) {
            reset(argument(ctx, 1));
            return;
        }
        u32 current_lo = u16_at(rt, state + 4u);
        u32 current_hi = 0u;
        if (current_lo != 0u) {
            current_hi = u16_at(rt, state + 6u);
        } else {
            if (call(rt, ctx, 0x088D62FCu, {self + 4u}) == 0u) {
                reset(argument(ctx, 1));
                return;
            }
            const u32 reloaded = word(rt, self + 0x130u);
            current_lo = u16_at(rt, reloaded + 4u);
            current_hi = u16_at(rt, reloaded + 6u);
        }
        if (current_hi < current_lo || current_hi == 0u) {
            finish_now();
            return;
        }
        if ((done_lo | done_hi) == 0u) {
            reset(argument(ctx, 1));
            return;
        }
        if (word(rt, self + 0x640u) == 0u) {
            finish_tail(argument(ctx, 2), argument(ctx, 3));
            return;
        }
        if (call(rt, ctx, 0x088E511Cu, {word(rt, self + 0x640u)}) != 0u) {
            call(rt, ctx, 0x088D6FD4u, {self, word(rt, self + 0x648u), 1u, 0xFFFFFFFFu});
        }
        finish_now();
        return;
    }

    if (call(rt, ctx, 0x088DA0BCu, {self}) == 0u) {
        finish_now();
        return;
    }
    const u32 start_state = word(rt, self + 0x130u);
    const u32 mark_lo = word(rt, start_state + 0x38u);
    const u32 mark_hi = word(rt, start_state + 0x3Cu);

    const auto start_run = [&]() {
        if (mark_lo == 0u && mark_hi == 0u) {
            finish_now();
            return;
        }
        call(rt, ctx, 0x088DC1B8u, {self, 1u});
        const u32 callback = word(rt, self + 0x134u);
        if (callback != 0u && u8_at(rt, self + 0x1Du) == 0u) {
            put8(rt, self + 0x1Du, 1u);
            call_virtual(rt, ctx, callback, 0x40u, {callback, self + 4u, mark_lo, mark_hi});
        }
        if (now_hi < mark_hi) {
            finish_now();
            return;
        }
        if (now_hi == mark_hi && now_lo < mark_lo) {
            finish(now_lo, argument(ctx, 3));
            return;
        }
        const u32 state = word(rt, self + 0x130u);
        put8(rt, self + 0x1Cu, 1u);
        put(rt, self + 0x88u, mark_lo);
        put(rt, self + 0x8Cu, mark_hi);
        put(rt, state + 0x30u, 0u);
        put(rt, state + 0x34u, 0u);
        const u32 callback2 = word(rt, self + 0x134u);
        u32 stamp = 0u;
        if (callback2 != 0u) {
            call_virtual(rt, ctx, callback2, 0x48u, {callback2, self + 4u, mark_lo, mark_hi});
            stamp = call(rt, ctx, 0x088D6358u, {self + 4u});
        } else {
            const u32 third = now_hi == mark_hi ? now_lo : argument(ctx, 2);
            stamp = call(rt, ctx, 0x088D6358u, {self + 4u, 0u, third});
        }
        const u32 watcher = word(rt, self + 0x620u);
        u32 phase = 0u;
        if (call(rt, ctx, 0x088D2AB0u, {watcher, stamp}) != 0u) {
            call(rt, ctx, 0x088DBB10u, {self, argument(ctx, 1), now_lo, now_hi});
            phase = call(rt, ctx, 0x088D5D34u, {self + 4u});
        } else {
            phase = call(rt, ctx, 0x088D5D34u, {self + 4u, argument(ctx, 1), now_lo});
        }
        if (phase == 0xFFFFFFFFu) {
            finish_now();
            return;
        }
        u32 step_index = 0u;
        u32 step_offset = 0u;
        for (;;) {
            const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
            if (!(signed_of(step_index) < count)) break;
            step_index += 1u;
            call(rt, ctx, 0x088E84B8u, {word(rt, self + 0xC0u) + step_offset, argument(ctx, 1), now_lo, now_hi});
            step_offset += 0x2F8u;
        }
        finish(now_lo, now_hi);
    };

    if (word(rt, self + 0x640u) == 0u) {
        start_run();
        return;
    }
    if (word(rt, self + 0x30u) == 2u) {
        finish_now();
        return;
    }
    if (u16_at(rt, start_state + 0xAu) < 2u) {
        start_run();
        return;
    }
    if (call(rt, ctx, 0x088E5218u, {word(rt, self + 0x640u)}) == 0u) {
        finish_now();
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
            const u32 new_hi = now_hi + (new_lo < now_lo ? 1u : 0u);
            put(rt, state + 0x38u, new_lo);
            put(rt, state + 0x3Cu, new_hi);
            if (call(rt, ctx, 0x088D6358u, {self + 4u, new_hi, now_hi}) != 2u) call(rt, ctx, 0x088DC7C0u, {self, 1u});
            put16(rt, word(rt, self + 0x130u) + 0xAu, 1u);
            finish_now();
            return;
        }
        put16(rt, word(rt, self + 0x130u) + 0xAu, 1u);
        finish(now_hi, argument(ctx, 3));
        return;
    }
    if (target_hi < now_hi || (target_hi == now_hi && delta < now_lo)) {
        put16(rt, word(rt, self + 0x130u) + 0xAu, 1u);
    }
    finish(now_hi, argument(ctx, 3));
}

} // namespace st_088DD870
} // namespace gt::game

GT_DECOMP(0x088DD870u, gt::game::st_088DD870::func_088DD870, gt::ReturnKind::Word);
GT_DECOMP(0x088DD8E0u, gt::game::st_088DD870::func_088DD8E0, gt::ReturnKind::Word);
GT_DECOMP(0x088DFF0Cu, gt::game::st_088DD870::func_088DFF0C, gt::ReturnKind::Void);
