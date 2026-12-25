// Structured rewrites of functions from 088DFF0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DFF0C_r2145 {

using namespace gt::game::structured;

// Per-frame race update (self = race, a1 = second, a2/a3 = 64-bit "now", t0 = frame duration): recounts the entries into
// the state halfwords, normalises the marks, then runs the running update or starts/advances the run; every path ends in
// the callback slot-0x54 release and 0x088D9CCC(self).
void func_088DFF0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 duration = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x0u), argument(ctx, 2));
    put(rt, frame.at(0x4u), argument(ctx, 3));
    // The frame time lives in the frame and is read again at every use.
    const auto now_lo = [&]() { return word(rt, frame.at(0x0u)); };
    const auto now_hi = [&]() { return word(rt, frame.at(0x4u)); };

    u32 alive = 0u;
    u32 other_type = 0u;
    u32 flagged = 0u;
    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
        if (!(signed_of(index) < count)) break;
        const u32 entry = word(rt, self + 0xC0u) + offset;
        give(ctx, 1u);
        const u32 is_alive = call(rt, ctx, 0x088E85E8u, {entry}) != 0u ? 1u : 0u;
        alive += is_alive;
        give(ctx, is_alive);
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
    } else if (give(ctx, word(rt, self + 0x130u)), call(rt, ctx, 0x088E4AA8u, {word(rt, self + 0x640u)}) == 0u) {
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
    // `with_now`: the frame time is still in the third and fourth argument registers (after the entry loop).
    const auto finish_tail = [&](bool with_now) {
        const u32 pending = u8_at(rt, self + 0x28u);
        give(ctx, pending);
        if (pending != 0u) {
            const u32 callback = word(rt, self + 0x134u);
            if (callback != 0u) {
                if (with_now) {
                    call_virtual(rt, ctx, callback, 0x54u, {callback, argument(ctx, 1), now_lo(), now_hi()});
                    with_now = false;
                } else {
                    call_virtual(rt, ctx, callback, 0x54u, {callback});
                }
            }
            put8(rt, self + 0x28u, 0u);
        }
        const u32 stop = with_now ? call(rt, ctx, 0x088D9CCCu, {self, argument(ctx, 1), now_lo(), now_hi()})
                                  : call(rt, ctx, 0x088D9CCCu, {self});
        if (stop == 0u) {
            const u32 total = word(rt, self + 0x98u) + duration;
            put(rt, self + 0x98u, total);
            give(ctx, total);
        }
    };
    const auto finish = [&](bool with_now = false) {
        if (word(rt, self + 0x640u) == 0u) {
            finish_tail(with_now);
            return;
        }
        if (signed_of(flagged) > 0) {
            const u32 busy = with_now ? call(rt, ctx, 0x088DA0BCu, {self, 0u, now_lo(), now_hi()})
                                      : call(rt, ctx, 0x088DA0BCu, {self, 0u});
            call(rt, ctx, 0x088DFDA0u, {self, busy != 0u ? 1u : 0u});
        } else if (with_now) {
            call(rt, ctx, 0x088DFDA0u, {self, 0u, now_lo(), now_hi()});
        } else {
            call(rt, ctx, 0x088DFDA0u, {self, 0u});
        }
        finish_tail(false);
    };
    const auto after_reset = [&](u32 second) {
        const u32 busy_flag = u8_at(rt, self + 0x1Fu);
        give(ctx, busy_flag);
        if (busy_flag != 0u) {
            call(rt, ctx, 0x088DDB6Cu, {self, second});
            finish();
            return;
        }
        if (call(rt, ctx, 0x088DA0BCu, {self, second}) != 0u && call(rt, ctx, 0x088D4C18u, {self + 4u}) != 0u) {
            call(rt, ctx, 0x088DDB6Cu, {self});
            finish();
            return;
        }
        if (call(rt, ctx, 0x088DA0BCu, {self}) != 0u) call(rt, ctx, 0x088DC1B8u, {self, 2u});
        finish();
    };
    const auto invoke_callback = [&](u32 mode) {
        const u32 callback = word(rt, self + 0x134u);
        call_virtual(rt, ctx, callback, 0x4Cu, {callback, mode, word(rt, self + 0x2Cu)});
        after_reset(argument(ctx, 1));
    };
    const auto resume = [&]() {
        give(ctx, word(rt, self + 0x640u) != 0u ? u8_at(rt, self + 0x5BBu) : 0u);
        put(rt, self + 0x144u, call(rt, ctx, 0x088DA160u, {self, 0u}));
        for (u32 slot = 0u; slot != 4u; ++slot) {
            const u32 value = signed_of(slot) < s32_at(rt, self + 0x144u)
                                  ? u16_at(rt, word(rt, self + 0x138u) + slot * 2u)
                                  : 0xFFFFu;
            put16(rt, word(rt, self + 0x140u) + slot * 2u, value);
        }
        // The second and third arguments are what the slot loop leaves behind: its final index and byte offset.
        call(rt, ctx, 0x088D4D24u, {self + 4u, 4u, 8u, 4u, 0xFFFFFFFFu});
        u32 mode = word(rt, self + 0x144u) != 0u ? 1u : 0u;
        give(ctx, word(rt, self + 0x144u));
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
            call(rt, ctx, 0x088DBB10u, {self, argument(ctx, 1), now_lo(), now_hi()});
        }
        const u32 state = word(rt, self + 0x130u);
        const u32 done_lo = word(rt, state + 0x40u);
        const u32 done_hi = word(rt, state + 0x44u);
        const bool has_mark = (done_lo | done_hi) != 0u;
        const bool mark_ahead = now_hi() < done_hi || (now_hi() == done_hi && now_lo() < done_lo);
        if (has_mark && !mark_ahead) {
            reset(now_lo());
            return;
        }
        const u32 second = has_mark && now_hi() == done_hi ? now_lo() : argument(ctx, 1);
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
            give(ctx, 0u);
            if (call(rt, ctx, 0x088D62FCu, {self + 4u}) == 0u) {
                reset(argument(ctx, 1));
                return;
            }
            const u32 reloaded = word(rt, self + 0x130u);
            current_lo = u16_at(rt, reloaded + 4u);
            current_hi = u16_at(rt, reloaded + 6u);
        }
        if (current_hi < current_lo || current_hi == 0u) {
            give(ctx, current_hi < current_lo ? 1u : 0u);
            finish();
            return;
        }
        if ((done_lo | done_hi) == 0u) {
            reset(argument(ctx, 1));
            return;
        }
        if (word(rt, self + 0x640u) == 0u) {
            finish_tail(false);
            return;
        }
        give(ctx, done_lo | done_hi);
        if (call(rt, ctx, 0x088E511Cu, {word(rt, self + 0x640u)}) != 0u) {
            call(rt, ctx, 0x088D6FD4u, {self, word(rt, self + 0x648u), 1u, 0xFFFFFFFFu});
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
            give(ctx, 0u);
            finish();
            return;
        }
        call(rt, ctx, 0x088DC1B8u, {self, 1u});
        const u32 callback = word(rt, self + 0x134u);
        if (callback != 0u && u8_at(rt, self + 0x1Du) == 0u) {
            put8(rt, self + 0x1Du, 1u);
            call_virtual(rt, ctx, callback, 0x40u, {callback, self + 4u, mark_lo, mark_hi});
        }
        if (now_hi() < mark_hi) {
            give(ctx, 1u);
            finish();
            return;
        }
        if (now_hi() == mark_hi && now_lo() < mark_lo) {
            give(ctx, 1u);
            finish();
            return;
        }
        const u32 state = word(rt, self + 0x130u);
        put8(rt, self + 0x1Cu, 1u);
        put(rt, self + 0x88u, mark_lo);
        put(rt, self + 0x8Cu, mark_hi);
        put(rt, state + 0x30u, 0u);
        put(rt, state + 0x34u, 0u);
        const u32 listener = word(rt, self + 0x134u);
        u32 stamp = 0u;
        if (listener != 0u) {
            const u32 table = word(rt, listener);
            give(ctx, table);
            call(rt, ctx, word(rt, table + 0x48u), {listener, self + 4u, mark_lo, mark_hi});
            stamp = call(rt, ctx, 0x088D6358u, {self + 4u});
        } else {
            give(ctx, 1u);
            stamp = call(rt, ctx, 0x088D6358u, {self + 4u, 0u});
        }
        const u32 watcher = word(rt, self + 0x620u);
        u32 phase = 0u;
        if (call(rt, ctx, 0x088D2AB0u, {watcher, stamp}) != 0u) {
            call(rt, ctx, 0x088DBB10u, {self, argument(ctx, 1), now_lo(), now_hi()});
            phase = call(rt, ctx, 0x088D5D34u, {self + 4u});
        } else {
            phase = call(rt, ctx, 0x088D5D34u, {self + 4u, argument(ctx, 1), now_lo()});
        }
        if (phase == 0xFFFFFFFFu) {
            finish();
            return;
        }
        u32 step_index = 0u;
        u32 step_offset = 0u;
        for (;;) {
            const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
            if (!(signed_of(step_index) < count)) break;
            give(ctx, 1u);
            call(rt, ctx, 0x088E84B8u, {word(rt, self + 0xC0u) + step_offset, argument(ctx, 1), now_lo(), now_hi()});
            step_index += 1u;
            step_offset += 0x2F8u;
        }
        give(ctx, 0u);
        finish(true);
    };

    if (word(rt, self + 0x640u) == 0u) {
        start_run();
        return;
    }
    if (word(rt, self + 0x30u) == 2u) {
        give(ctx, 2u);
        finish();
        return;
    }
    if (u16_at(rt, start_state + 0xAu) < 2u) {
        start_run();
        return;
    }
    give(ctx, 0u);
    if (call(rt, ctx, 0x088E5218u, {word(rt, self + 0x640u)}) == 0u) {
        finish();
        return;
    }
    const u32 step = call(rt, ctx, 0x088D5E70u, {self + 4u});
    const u32 advance = call(rt, ctx, 0x088E672Cu, {word(rt, self + 0x640u), 1u});
    const u32 delta = mark_lo - step;
    const u32 target_hi = mark_hi - (mark_lo < delta ? 1u : 0u);
    if (advance != 0u) {
        if (now_hi() < target_hi || (now_hi() == target_hi && now_lo() < delta)) {
            const u32 state = word(rt, self + 0x130u);
            const u32 new_lo = now_lo() + step;
            const u32 new_hi = now_hi() + (new_lo < now_lo() ? 1u : 0u);
            put(rt, state + 0x38u, new_lo);
            const u32 high = now_hi();
            put(rt, state + 0x3Cu, new_hi);
            give(ctx, state);
            if (call(rt, ctx, 0x088D6358u, {self + 4u, new_hi, high}) != 2u) call(rt, ctx, 0x088DC7C0u, {self, 1u});
        }
        put16(rt, word(rt, self + 0x130u) + 0xAu, 1u);
        give(ctx, 1u);
    } else if (target_hi < now_hi() || (target_hi == now_hi() && delta < now_lo())) {
        put16(rt, word(rt, self + 0x130u) + 0xAu, 1u);
        give(ctx, 1u);
    } else {
        give(ctx, 0u);
    }
    finish();
}

// Builds a node at frame+4 through 0x08B85EB8, runs the virtual +0x108(self, frame+4), releases the node (0x08B60804 and
// maybe 0x08B8542C) unless it is the empty marker, calls 0x08A719AC, keeps the result in self+0x38 after 0x08A5BA08 on
// it and 0x08A5B930 on the old one, then registers two callbacks (0x08B8850C, 0x08B87108).
void func_08A8964C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 node = frame.at(4u);
    // The virtual method is looked up before the node is built.
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x108u);
    give(ctx, table);
    call(rt, ctx, 0x08B85EB8u, {node, 0x08CB1A40u, frame.at(1u)});
    call(rt, ctx, method, {self, node});
    const u32 head = word(rt, node);
    const u32 base = head - 0xCu;
    // 0x08A719AC gets whatever the release left in the first two argument registers.
    u32 result = 0u;
    if (base == 0x08D74FD0u) {
        give(ctx, base);
        result = call(rt, ctx, 0x08A719ACu, {head - 4u, 0xFFFFFFFFu});
    } else if (signed_of(call(rt, ctx, 0x08B60804u, {head - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {base, frame.at(0u)});
        result = call(rt, ctx, 0x08A719ACu);
    } else {
        result = call(rt, ctx, 0x08A719ACu, {base, frame.at(0u)});
    }
    if (result != 0u) call(rt, ctx, guest::object_retain_weak, {result});
    const u32 old = word(rt, self + 0x38u);
    give(ctx, old);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, result);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A89528u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB1A4Cu, 0x08A89750u});
}

} // namespace st_088DFF0C_r2145
} // namespace gt::game

GT_DECOMP(0x088DFF0Cu, gt::game::st_088DFF0C_r2145::func_088DFF0C, gt::ReturnKind::Void);
GT_DECOMP(0x08A8964Cu, gt::game::st_088DFF0C_r2145::func_08A8964C, gt::ReturnKind::Word);
