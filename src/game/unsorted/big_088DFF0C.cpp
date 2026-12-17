// 0x088DFF0C: the race object's per-frame update (see the comment on the function). Written against the asm
// (tools.disasm); verified by synthetic cases that need a hand-built corpus (config/synth_corpus/088DFF0C.txt): the
// object is larger than the 1 KiB a shape can lay out.
// Two things the earlier draft got wrong, both found against the asm: the reset path resumes the run when the byte at
// +0x5BB is CLEAR (the draft tested it set), and the step loop's call to 0x088E84B8 passes the "now" pair in a2/a3,
// which the callee stores into the entry (+0x2D8/+0x2DC); a callee on a copy of the caller's context reads those from
// the caller's own a2/a3, so the gate could not see the omission (tools.call_audit did).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088DFF0C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x088DFF0C (a0 = race object, a2/a3 = the new "now" as a 64-bit value, t0 = the frame duration; a1 is unused): the
// race's per-frame update. Pass 1 counts the entries at +0xC0 (0x2F8 bytes each) into the three halfwords of the state at
// +0x130, then the state's "now" (+0x38/+0x3C) and "next" (+0x40/+0x44) marks are normalised. 0x088DAA84(self) picks the
// branch: while the byte at +0x1C is set the update runs against the marks and the +0x134 callback's vtable slots 0x40 /
// 0x48 / 0x4C / 0x54; otherwise it starts or advances the run (the helper at +0x620 counts the objects under +0xC0). Both
// branches end in the same tail: 0x088DFDA0(self, running), the +0x134 slot-0x54 release, and 0x088D9CCC(self), which
// when it answers 0 adds the frame duration to +0x98.
void func_088DFF0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 now_lo = ctx.gpr[6];
    const u32 now_hi = ctx.gpr[7];
    const u32 duration = ctx.gpr[8];
    GuestFrame frame(ctx, 0x40u);

    // Pass 1: count entries (0x2F8 bytes each) that are alive, that are not type 3, and that have the byte at +0x55 set.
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
        flagged += rt.memory().load8(entry + 0x55u) != 0u ? 1u : 0u;
        offset += 0x2F8u;
        index += 1u;
    }
    rt.memory().store16(word(rt, self + 0x130u) + 4u, static_cast<std::uint16_t>(alive));
    rt.memory().store16(word(rt, self + 0x130u) + 2u, static_cast<std::uint16_t>(other_type));
    rt.memory().store16(word(rt, self + 0x130u) + 6u, static_cast<std::uint16_t>(flagged));

    // The byte at +0x12 of the state: the +0x640 helper's sign, or 0 when it is absent or answers 0.
    if (word(rt, self + 0x640u) == 0u) {
        rt.memory().store8(word(rt, self + 0x130u) + 0x12u, 0u);
    } else if (call(rt, ctx, 0x088E4AA8u, {word(rt, self + 0x640u)}) == 0u) {
        rt.memory().store8(word(rt, self + 0x130u) + 0x12u, 0u);
    } else {
        const u32 state = word(rt, self + 0x130u);
        const u32 value = call(rt, ctx, 0x088E6F94u, {word(rt, self + 0x640u), 0xFFFFFFFFu});
        rt.memory().store8(state + 0x12u, static_cast<std::uint8_t>(value));
    }

    // Normalise the "next" mark: when it has run past the "now" mark, both halves of it are cleared.
    {
        const u32 state = word(rt, self + 0x130u);
        const u32 mark_lo = word(rt, state + 0x38u);
        const u32 mark_hi = word(rt, state + 0x3Cu);
        const u32 next_lo = word(rt, state + 0x40u);
        const u32 next_hi = word(rt, state + 0x44u);
        if (next_hi < mark_hi || (next_hi == mark_hi && next_lo < mark_lo)) {
            put(rt, state + 0x40u, 0u);
            put(rt, state + 0x44u, 0u);
        }
    }

    // The tail every path ends in. L_0510 when the +0x640 object exists also refreshes the running flag.
    const auto finish_tail = [&]() {
        if (rt.memory().load8(self + 0x28u) != 0u) {
            const u32 callback = word(rt, self + 0x134u);
            if (callback != 0u) call_indirect(rt, ctx, word(rt, word(rt, callback) + 0x54u), {callback});
            rt.memory().store8(self + 0x28u, 0u);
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

    // After the state was cleared (L_0588): with the +0x134 callback absent or the state's byte at +0x13 set, go straight
    // to the callback below; otherwise rebuild the four halfword marks (state +0x138 -> +0x140) and resume.
    const auto after_reset = [&]() {  // 0x088E0234
        if (rt.memory().load8(self + 0x1Fu) != 0u) {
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
    const auto invoke_callback = [&](u32 argument) {  // 0x088E0220 (slot 0x4C of the +0x134 object)
        const u32 callback = word(rt, self + 0x134u);
        call_indirect(rt, ctx, word(rt, word(rt, callback) + 0x4Cu), {callback, argument, word(rt, self + 0x2Cu)});
        after_reset();
    };
    const auto resume = [&]() {  // 0x088E018C
        put(rt, self + 0x144u, call(rt, ctx, 0x088DA160u, {self}));
        for (u32 slot = 0u, slot_offset = 0u; slot != 4u; ++slot, slot_offset += 2u) {
            const u16 value = static_cast<s32>(slot) < static_cast<s32>(word(rt, self + 0x144u))
                                  ? rt.memory().load16(word(rt, self + 0x138u) + slot_offset)
                                  : static_cast<u16>(0xFFFFFFFFu);  // the asm's `addiu $t0, $zero, -1`
            rt.memory().store16(word(rt, self + 0x140u) + slot_offset, value);
        }
        (void)call(rt, ctx, 0x088D4D24u, {self + 4u});
        u32 argument = word(rt, self + 0x144u) != 0u ? 1u : 0u;
        if (call(rt, ctx, 0x088D4C9Cu, {self + 4u}) != 0u &&
            rt.memory().load8(self + 0x5BCu) == 0u) {
            argument = 0u;
        }
        invoke_callback(argument);
    };
    const auto reset = [&]() {  // 0x088E0588
        (void)call(rt, ctx, 0x088EA900u, {self});
        const u32 state = word(rt, self + 0x130u);
        rt.memory().store8(self + 0x1Cu, 0u);
        rt.memory().store8(self + 0x1Du, 0u);
        put(rt, state + 0x38u, 0u);
        put(rt, state + 0x3Cu, 0u);
        const u32 state2 = word(rt, self + 0x130u);
        put(rt, state2 + 0x40u, 0u);
        put(rt, state2 + 0x44u, 0u);
        const u32 state3 = word(rt, self + 0x130u);
        rt.memory().store8(state3 + 0xFu, rt.memory().load8(state3 + 0x13u) == 0u ? 1u : 0u);
        if (word(rt, self + 0x134u) == 0u) {
            after_reset();
            return;
        }
        if (rt.memory().load8(word(rt, self + 0x130u) + 0x13u) != 0u) {
            after_reset();
            return;
        }
        if (word(rt, self + 0x640u) != 0u && rt.memory().load8(self + 0x5BBu) == 0u) {
            resume();
            return;
        }
        if (rt.memory().load8(self + 0x26u) == 0u) {
            invoke_callback(0u);
            return;
        }
        resume();
    };

    // 0x088DAA84 answers the byte at +0x1C: a running update, or the start / advance of the run.
    if (call(rt, ctx, 0x088DAA84u, {self}) != 0u) {
        const u32 watcher = word(rt, self + 0x620u);
        const u32 stamp = call(rt, ctx, 0x088D6358u, {self + 4u});
        if (call(rt, ctx, 0x088D2AB0u, {watcher, stamp}) != 0u) {
            (void)call(rt, ctx, 0x088DBB10u, {self, 0u, now_lo, now_hi});
        }
        const u32 state = word(rt, self + 0x130u);
        const u32 done_lo = word(rt, state + 0x40u);
        const u32 done_hi = word(rt, state + 0x44u);
        // A mark at or past "now" means the frame is not the next one: clear the run.
        const bool has_mark = (done_lo | done_hi) != 0u;
        const bool mark_ahead = now_hi < done_hi || (now_hi == done_hi && now_lo < done_lo);
        if (has_mark && !mark_ahead) {
            reset();
            return;
        }
        if (rt.memory().load8(self + 0x5B9u) != 0u) {
            reset();
            return;
        }
        if (static_cast<s32>(call(rt, ctx, 0x088DA168u, {self})) <
            static_cast<s32>(rt.memory().load16(state + 8u))) {
            reset();
            return;
        }
        u32 current_lo = rt.memory().load16(state + 4u);
        u32 current_hi = rt.memory().load16(state + 6u);
        if (current_lo == 0u) {
            if (call(rt, ctx, 0x088D62FCu, {self + 4u}) == 0u) {
                reset();
                return;
            }
            const u32 reloaded = word(rt, self + 0x130u);
            current_lo = rt.memory().load16(reloaded + 4u);
            current_hi = rt.memory().load16(reloaded + 6u);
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

    // The body shared by "start the run" (0x088E03DC): with no marks and no +0x640 object it just clears the run.
    const auto start_run = [&]() {
        if (mark_lo == 0u && mark_hi == 0u) {
            finish();
            return;
        }
        (void)call(rt, ctx, 0x088DC1B8u, {self, 1u});
        const u32 callback = word(rt, self + 0x134u);
        if (callback != 0u && rt.memory().load8(self + 0x1Du) == 0u) {
            rt.memory().store8(self + 0x1Du, 1u);
            call_indirect(rt, ctx, word(rt, word(rt, callback) + 0x40u), {callback, self + 4u, mark_lo, mark_hi});
        }
        // Only a mark strictly past the marks already taken starts a run.
        if (now_hi < mark_hi || (now_hi == mark_hi && now_lo < mark_lo)) {
            finish();
            return;
        }
        const u32 state = word(rt, self + 0x130u);
        rt.memory().store8(self + 0x1Cu, 1u);
        put(rt, self + 0x88u, mark_lo);
        put(rt, self + 0x8Cu, mark_hi);
        put(rt, state + 0x30u, 0u);
        put(rt, state + 0x34u, 0u);
        const u32 callback2 = word(rt, self + 0x134u);
        if (callback2 != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, callback2) + 0x48u), {callback2, self + 4u, mark_lo, mark_hi});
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
            (void)call(rt, ctx, 0x088E84B8u, {word(rt, self + 0xC0u) + step_offset, 0u, now_lo, now_hi});  // a2/a3 = "now", stored by the callee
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
    if (rt.memory().load16(start_state + 0xAu) < 2u) {
        start_run();
        return;
    }
    if (call(rt, ctx, 0x088E5218u, {word(rt, self + 0x640u)}) == 0u) {
        finish();
        return;
    }
    // Advance the marks by the +0x620's step when "now" is still ahead of them; the mark at +0xA is set either way once
    // the step exists, and only when "now" is ahead when it does not.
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
        rt.memory().store16(word(rt, self + 0x130u) + 0xAu, 1u);
        finish();
        return;
    }
    if (target_hi < now_hi || (target_hi == now_hi && delta < now_lo)) {
        rt.memory().store16(word(rt, self + 0x130u) + 0xAu, 1u);
    }
    finish();
}

} // namespace
} // namespace big_088DFF0C
} // namespace gt::game

GT_DECOMP(0x088DFF0Cu, gt::game::big_088DFF0C::func_088DFF0C, gt::ReturnKind::Void);
