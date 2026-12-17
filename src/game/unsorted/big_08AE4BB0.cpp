// Big function 0x08AE4BB0 (2,592 B): the SGX sequencer's SESQ message evaluator (`sgxseq.c`, the file name logged by its own
// default arm). a0 is the interpreter context handed to the handlers, a1 the message object (a byte stream: +0x2C peek, +0x34
// next byte, +0x38 bytes left, +0x40 start, +0x44 length, +0x48 cursor, +0x4C, +0x55 the "unknown message" flag byte, +0x10 the
// owner case 0xF9 asks), a2 a nonzero flag. The token is the byte fn_34 answers once its high nibble is >= 0xA0 (below that
// the object is expanded through fn_38 and re-asked); the table at 0x08C91574 maps token - 0xB0 (< 0x50) to the arms below,
// the inner table 0x08C916B4 maps 0xE0..0xE8 to the arithmetic/bit operators. Every arm ends in the shared epilogue that
// returns v1: 1 "handled", 0 "the handler took the message object over" (the arms that store +0x48/+0x4C).
// Written from the asm; the draft's switch was on token - 0xB0 with token labels (every arm unreachable), fixed here.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AE4BB0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// func_08AE3DB4(self, default): evaluates the next value of the message object.
u32 evaluate(Runtime &rt, AllegrexContext &ctx, u32 self, u32 deflt) {
    return call(rt, ctx, 0x08AE3DB4u, {self, deflt});
}
// The shared epilogue: `addu v0, v1, zero` returns v1 in v0.
void finish(AllegrexContext &ctx, u32 value) {
    ctx.gpr[3] = value;
    ctx.gpr[2] = value;
}
// The three arms that gave the message object to a handler store the word read from +0x48 at entry back and clear +0x4C.
void keep_message(Runtime &rt, u32 self, u32 saved) {
    put(rt, self + 0x48u, saved);
    put(rt, self + 0x4Cu, 0u);
}
// The PSP's `div` in LO: a zero divisor (impossible here, func_08AE4BA4 replaces it) leaves the dividend, and the
// overflow INT_MIN / -1 leaves INT_MIN as the ALU and the recompiler do.
u32 div_lo(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(dividend) / static_cast<s32>(divisor));
}
// The same in HI: the remainder.
u32 div_hi(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0u;
    return static_cast<u32>(static_cast<s32>(dividend) % static_cast<s32>(divisor));
}

// 0x08AE4BB0 (a0 = interpreter context, a1 = SESQ message object, a2 = flag): dispatch the object's message opcode.
void func_08AE4BB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = ctx.gpr[4];
    const u32 self = ctx.gpr[5];
    const u32 flag = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    const u32 saved = word(rt, self + 0x48u);  // s4: restored by the arms that keep the message

    u32 token;
    for (;;) {
        token = call_indirect(rt, ctx, word(rt, self + 0x34u), {self});
        if ((token & 0xF0u) >= 0xA0u) break;
        // Below 0xA0 the object is a compound message: expand it through fn_38 while it reports progress, else give up.
        if (static_cast<s32>(call_indirect(rt, ctx, word(rt, self + 0x38u), {self})) <= 0) {
            finish(ctx, 0u);
            return;
        }
    }

    switch (token) {  // the original indexes the table at 0x08C91574 by token - 0xB0 (< 0x50); anything else is the default arm
    case 0xB0u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 r2 = evaluate(rt, ctx, self, 0u);
        const u32 r3 = evaluate(rt, ctx, self, 0u);
        const u32 r4 = evaluate(rt, ctx, self, 0u);
        call(rt, ctx, 0x08AE4A90u, {context, self, r1, r2, r3, r4});
        finish(ctx, 1u);
        return;
    }
    case 0xB1u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        call(rt, ctx, 0x08AE4AFCu, {context, self, r1, 0u});
        finish(ctx, 1u);
        return;
    }
    case 0xB2u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        call(rt, ctx, 0x08AE4AFCu, {context, self, r1, 1u});
        finish(ctx, 1u);
        return;
    }
    case 0xB3u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        if (call(rt, ctx, 0x08AE4B68u, {context, self, r1}) == 0u) {
            finish(ctx, 1u);
            return;
        }
        keep_message(rt, self, saved);
        finish(ctx, 0u);
        return;
    }
    case 0xC0u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 r2 = evaluate(rt, ctx, self, 0u);
        const u32 r3 = evaluate(rt, ctx, self, 0u);
        const u32 r4 = evaluate(rt, ctx, self, 0u);
        const u32 r5 = evaluate(rt, ctx, self, 0u);
        const u32 r6 = evaluate(rt, ctx, self, 0u);
        call(rt, ctx, 0x08AE4688u, {self, r1, r2, r3, r4, r5, r6});
        finish(ctx, 1u);
        return;
    }
    case 0xC1u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 r2 = evaluate(rt, ctx, self, 0u);
        const u32 r3 = evaluate(rt, ctx, self, 0u);
        call(rt, ctx, 0x08AE4778u, {self, r1, r2, r3});
        finish(ctx, 1u);
        return;
    }
    case 0xC2u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 r2 = evaluate(rt, ctx, self, 0xCu);
        const u32 r3 = evaluate(rt, ctx, self, 0xCu);
        const u32 r4 = evaluate(rt, ctx, self, 0u);
        call(rt, ctx, 0x08AE47C4u, {self, r1, r2, r3, r4});
        finish(ctx, 1u);
        return;
    }
    case 0xC3u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 r2 = evaluate(rt, ctx, self, 0u);
        const u32 r3 = evaluate(rt, ctx, self, 0u);
        const u32 r4 = evaluate(rt, ctx, self, 0u);
        const u32 r5 = evaluate(rt, ctx, self, 0u);
        const u32 r6 = evaluate(rt, ctx, self, 0u);
        const u32 r7 = evaluate(rt, ctx, self, 0u);
        const u32 r8 = evaluate(rt, ctx, self, 0u);
        const u32 r9 = evaluate(rt, ctx, self, 0u);
        const u32 r10 = evaluate(rt, ctx, self, 0u);
        const u32 r11 = evaluate(rt, ctx, self, 0u);
        put(rt, frame.at(0u), r8);
        put(rt, frame.at(4u), r9);
        put(rt, frame.at(8u), r10);
        put(rt, frame.at(0xCu), r11);
        call(rt, ctx, 0x08AE493Cu, {self, r1, r2, r3, r4, r5, r6, r7});
        finish(ctx, 1u);
        return;
    }
    case 0xD0u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 r2 = evaluate(rt, ctx, self, 0u);
        const u32 r3 = evaluate(rt, ctx, self, 0u);
        const u32 r4 = evaluate(rt, ctx, self, 0x1000u);
        call(rt, ctx, 0x08AE4488u, {self, r1, r2, r3, r4});
        finish(ctx, 1u);
        return;
    }
    case 0xD1u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 r2 = evaluate(rt, ctx, self, 0u);
        call(rt, ctx, 0x08AE4634u, {self, r1, 0u, r2});
        finish(ctx, 1u);
        return;
    }
    case 0xD2u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 r2 = evaluate(rt, ctx, self, 0u);
        call(rt, ctx, 0x08AE4634u, {self, r1, 1u, r2});
        finish(ctx, 1u);
        return;
    }
    case 0xD3u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 r2 = evaluate(rt, ctx, self, 0u);
        if (r2 == 0u) {
            // a0 is the signed halfword at +0x1A of the message object.
            const u32 half = static_cast<u32>(
                static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(self + 0x1Au))));
            if ((call(rt, ctx, 0x08AE8684u, {half, r1}) & 1u) != 0u) {
                keep_message(rt, self, saved);
                finish(ctx, 0u);
                return;
            }
            finish(ctx, 1u);
            return;
        }
        if (r2 != 1u) {
            finish(ctx, 1u);
            return;
        }
        if (call(rt, ctx, 0x08AE4994u, {self, r1}) == 0u) {
            finish(ctx, 1u);
            return;
        }
        keep_message(rt, self, saved);
        finish(ctx, 0u);
        return;
    }
    case 0xD4u:
    case 0xD5u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 r2 = evaluate(rt, ctx, self, 0u);
        const u32 r3 = evaluate(rt, ctx, self, 0x1000u);
        const u32 r4 = evaluate(rt, ctx, self, 0x80u);
        const u32 r5 = evaluate(rt, ctx, self, 0u);
        const u32 r6 = evaluate(rt, ctx, self, 0u);
        const u32 r7 = evaluate(rt, ctx, self, 0u);
        call(rt, ctx, token == 0xD4u ? 0x08AE44C8u : 0x08AE4518u, {self, r1, r2, r3, r4, r5, r6, r7});
        finish(ctx, 1u);
        return;
    }
    case 0xE0u:
    case 0xE1u:
    case 0xE2u:
    case 0xE3u:
    case 0xE4u:
    case 0xE5u:
    case 0xE6u:
    case 0xE7u:
    case 0xE8u: {
        // The arithmetical message: fn_34 answer t, fn_08AE3D30(self, t & 0xF) picks the destination, and the two
        // operands come from the evaluations that follow.
        const u32 t = call_indirect(rt, ctx, word(rt, self + 0x34u), {self});
        (void)call(rt, ctx, 0x08AE3D30u, {self, t & 0xFu});
        const u32 destination = ctx.gpr[2];
        const u32 left = evaluate(rt, ctx, self, 0u);
        const u32 right = evaluate(rt, ctx, self, 0u);
        const u32 kind = t & 0xF0u;
        if (kind != 0x30u && kind != 0x40u) {  // a target that is neither the sequence nor a data register
            finish(ctx, 1u);
            return;
        }
        u32 value = left;
        switch (token - 0xE0u) {
        case 0x0u: break;                                        // s5 alone
        case 0x1u: value = left + right; break;
        case 0x2u: value = left - right; break;
        case 0x3u: value = left * right; break;                  // mult: the low word
        case 0x4u: value = div_lo(left, call(rt, ctx, 0x08AE4BA4u, {right, 1u})); break;  // the divisor is func_08AE4BA4(s6, 1)
        case 0x5u: value = div_hi(left, call(rt, ctx, 0x08AE4BA4u, {right, 1u})); break;
        case 0x6u: value = left & right; break;
        case 0x7u: value = left | right; break;
        default: value = left ^ right; break;
        }
        if (kind == 0x30u) {
            call(rt, ctx, 0x08ADEA5Cu, {destination, value});
        } else {
            call(rt, ctx, 0x08AE3C84u, {self, destination, value});
        }
        finish(ctx, 1u);
        return;
    }
    case 0xF0u:
        finish(ctx, 1u);
        return;
    case 0xF1u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        call(rt, ctx, 0x08AE4144u, {self, r1});
        finish(ctx, 1u);
        return;
    }
    case 0xF2u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        if (call(rt, ctx, 0x08AE417Cu, {self, r1, saved}) != 0u) {
            finish(ctx, 0u);
            return;
        }
        finish(ctx, 1u);
        return;
    }
    case 0xF3u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        call(rt, ctx, 0x08AE3678u, {self, r1});
        finish(ctx, 1u);
        return;
    }
    case 0xF4u: {
        if (call(rt, ctx, 0x08AE3708u, {self}) != 0u) {
            finish(ctx, 1u);
            return;
        }
        keep_message(rt, self, saved);
        finish(ctx, 0u);
        return;
    }
    case 0xF5u:
    case 0xF6u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 r2 = evaluate(rt, ctx, self, 0u);
        const u32 r3 = evaluate(rt, ctx, self, 0u);
        // 0xF5 returns when the two differ; 0xF6 when they are equal.
        const bool same = r1 == r2;
        if (token == 0xF5u ? !same : same) {
            finish(ctx, 1u);
            return;
        }
        if (call(rt, ctx, 0x08AE417Cu, {self, r3, saved}) != 0u) {
            finish(ctx, 0u);
            return;
        }
        finish(ctx, 1u);
        return;
    }
    case 0xF7u:
    case 0xF8u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 r2 = evaluate(rt, ctx, self, 0u);
        const u32 r3 = evaluate(rt, ctx, self, 0u);
        // 0xF7 leaves when !(r1 < r2); 0xF8 leaves when r2 < r1. Both signed (`slt`).
        const bool ordered = token == 0xF7u ? static_cast<s32>(r1) < static_cast<s32>(r2)
                                         : static_cast<s32>(r2) < static_cast<s32>(r1);
        if (token == 0xF7u ? !ordered : ordered) {
            finish(ctx, 1u);
            return;
        }
        if (call(rt, ctx, 0x08AE417Cu, {self, r3, saved}) != 0u) {
            finish(ctx, 0u);
            return;
        }
        finish(ctx, 1u);
        return;
    }
    case 0xF9u: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 owner = word(rt, self + 0x10u);
        call(rt, ctx, 0x08AE0CD8u, {word(rt, word(rt, owner + 0x10u) + 8u), r1});
        finish(ctx, 1u);
        return;
    }
    case 0xFAu: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 r2 = evaluate(rt, ctx, self, 0u);
        call(rt, ctx, 0x08AE4230u, {self, r1, r2});
        finish(ctx, 1u);
        return;
    }
    case 0xFBu: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        const u32 r2 = evaluate(rt, ctx, self, 0u);
        const u32 r3 = evaluate(rt, ctx, self, 0u);
        call(rt, ctx, 0x08AE430Cu, {self, r1, r2, r3});
        finish(ctx, 1u);
        return;
    }
    case 0xFEu: {
        const u32 r1 = evaluate(rt, ctx, self, 0u);
        if ((word(rt, 0x08CDFB3Cu) & 4u) != 0u) {  // the debug flag's bit 2 traces the message
            call(rt, ctx, 0x08AD8464u, {0x08C9156Cu, r1, r1});
        }
        finish(ctx, 1u);
        return;
    }
    case 0xFFu:
        put8(rt, self + 0x55u, 1u);
        finish(ctx, 1u);
        return;
    default: {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {  // the debug flag's bit 0 logs the unknown message
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C9145Cu, 0x7FFu, 0x08C91550u, token});
        }
        if (flag != 0u) put8(rt, self + 0x55u, 1u);
        finish(ctx, 1u);
        return;
    }
    }
}

} // namespace
} // namespace big_08AE4BB0
} // namespace gt::game

#define BIG08AE4BB0(address, name, kind) GT_DECOMP(address, gt::game::big_08AE4BB0::name, gt::ReturnKind::kind)
BIG08AE4BB0(0x08AE4BB0u, func_08AE4BB0, Word);
