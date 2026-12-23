// Structured rewrites of functions from 08B6E4FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6E4FC {

using namespace gt::game::structured;

namespace {

static void save_float_regs_870(AllegrexContext &ctx, Runtime &rt, u32 base) {
    for (u32 i = 0; i < 12u; ++i) put(rt, base + 0xEF0u + 4u * i, ctx.fpr_bits(20u + i));
}
static u32 saved_register_870(AllegrexContext &ctx, unsigned index) { return ctx.gpr[index]; }
static void restore_float_regs_870(AllegrexContext &ctx, Runtime &rt, u32 base) {
    for (u32 i = 0; i < 12u; ++i) ctx.set_fpr_bits(20u + i, word(rt, base + 0xEF0u + 4u * i));
}

} // namespace

// Tests the double (a0 low, a1 high): folds a0's non-zero-ness into bit 0 of the high word and clears the sign; returns
// (0x7FF00000 - that) >> 31 (1 for a finite non-negative value); the folded value is left in a0.
void func_08B6E4FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = argument(ctx, 0);
    const u32 folded = ((0u - low) | low) >> 31u;
    const u32 high = argument(ctx, 1) & 0x7FFFFFFFu;
    const u32 combined = folded | high;
    give(ctx, (0x7FF00000u - combined) >> 31u);
}

// Calls 0x08B71BD0(a0, a1, 0, 0); a non-negative result tail-calls 0x08B6F1B8(a0, a1), a negative one calls it with a1's sign bit flipped
// and returns the 64-bit negation of that result.
void func_08B6F300(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 sign = call(rt, ctx, 0x08B71BD0u, {first, second, 0u, 0u});
        if (signed_of(sign) >= 0) {
            tail = true;
        } else {
            const u32 flipped = second ^ 0x80000000u;
            call(rt, ctx, 0x08B6F1B8u, {first, flipped, 0u, flipped});
            const u32 low = 0u - given(ctx);
            const u32 high = 0u - given_high(ctx) - (low != 0u ? 1u : 0u);
            give_pair(ctx, low, high);
        }
    }
    if (tail) tail_call(ctx, 0x08B6F1B8u, {first, second});
}

// If a0 (float) is negative, negates it and calls 0x08B6F37C, returning the 64-bit negation of the result; otherwise tail-calls
// 0x08B6F37C with the float unchanged.
void func_08B6F4D0(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_argument(ctx, 0);
    give_float(ctx, 0.0f);
    {
        GuestFrame frame(ctx, 0x10u);
        if (!(value < 0.0f)) {
            tail_call(ctx, 0x08B6F37Cu, {});
            return;
        }
        call(rt, ctx, 0x08B6F37Cu, {}, {-value});
        const u32 low = 0u - given(ctx);
        const u32 high = 0u - given_high(ctx) - (low != 0u ? 1u : 0u);
        give_pair(ctx, low, high);
    }
}

// Soft-float double add over 0x18-byte records {class +0, sign +4, exponent +8, +0xC, mantissa low +0x10, high +0x14}: a0 lhs,
// a1 rhs, a2 out. Returns the NaN/infinity/zero operand record or 0x08C966B0 (inf - inf), else `out` with the normalized sum.
void func_08B70F70(Runtime &rt, AllegrexContext &ctx) {
    const u32 lhs = argument(ctx, 0);
    const u32 rhs = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    const u32 lhs_class = word(rt, lhs);
    if (lhs_class < 2u) {
        give(ctx, lhs);
        return;
    }
    const u32 rhs_class = word(rt, rhs);
    if (rhs_class < 2u) {
        give(ctx, rhs);
        return;
    }
    if (lhs_class == 4u) {
        if (rhs_class != 4u) {
            give(ctx, lhs);
            return;
        }
        give(ctx, word(rt, lhs + 4u) == word(rt, rhs + 4u) ? lhs : 0x08C966B0u);
        return;
    }
    if (rhs_class == 4u) {
        give(ctx, rhs);
        return;
    }
    if (rhs_class == 2u) {
        if (lhs_class != 2u) {
            give(ctx, lhs);
            return;
        }
        // Both zero: copy lhs, class 2, and the sign both share.
        put(rt, out + 0x0u, 2u);
        put(rt, out + 0x4u, word(rt, lhs + 4u) & word(rt, rhs + 4u));
        put(rt, out + 0x8u, word(rt, lhs + 8u));
        put(rt, out + 0xCu, word(rt, lhs + 0xCu));
        put(rt, out + 0x10u, word(rt, lhs + 0x10u));
        put(rt, out + 0x14u, word(rt, lhs + 0x14u));
        give(ctx, out);
        return;
    }
    if (lhs_class == 2u) {
        give(ctx, rhs);
        return;
    }
    u32 exponent = word(rt, lhs + 8u);
    u32 rhs_exponent = word(rt, rhs + 8u);
    u32 lhs_low = word(rt, lhs + 0x10u);
    u32 lhs_high = word(rt, lhs + 0x14u);
    u32 rhs_low = word(rt, rhs + 0x10u);
    u32 rhs_high = word(rt, rhs + 0x14u);
    const u32 distance = exponent - rhs_exponent;
    const s32 signed_distance = signed_of(distance);
    const s32 magnitude = signed_distance > -signed_distance ? signed_distance : -signed_distance;
    if (magnitude < 0x40) {
        if (signed_of(rhs_exponent) < signed_of(exponent)) {
            for (u32 count = 0u; count != distance; ++count) {
                const u32 next_low = (rhs_high << 31u) | (rhs_low >> 1u);
                rhs_high >>= 1u;
                rhs_low = (rhs_low & 1u) | next_low;
            }
            rhs_exponent += distance;
        }
        if (signed_of(exponent) < signed_of(rhs_exponent)) {
            const u32 shift = rhs_exponent - exponent;
            u32 count = 0u;
            do {
                const u32 next_low = (lhs_high << 31u) | (lhs_low >> 1u);
                lhs_high >>= 1u;
                lhs_low = (lhs_low & 1u) | next_low;
                ++count;
            } while (shift != count);
            exponent += count;
        }
    } else if (!(signed_of(rhs_exponent) < signed_of(exponent))) {
        exponent = rhs_exponent;
        lhs_low = 0u;
        lhs_high = 0u;
    } else {
        rhs_low = 0u;
        rhs_high = 0u;
    }
    const u32 lhs_sign = word(rt, lhs + 4u);
    const u32 rhs_sign = word(rt, rhs + 4u);
    u32 low = 0u;
    u32 high = 0u;
    u32 sign = 0u;
    if (lhs_sign == rhs_sign) {
        low = lhs_low + rhs_low;
        high = lhs_high + rhs_high + (low < lhs_low ? 1u : 0u);
        sign = lhs_sign;
    } else {
        if (lhs_sign == 0u) {
            low = lhs_low - rhs_low;
            high = (lhs_high - rhs_high) - (lhs_low < rhs_low ? 1u : 0u);
        } else {
            low = rhs_low - lhs_low;
            high = (rhs_high - lhs_high) - (rhs_low < lhs_low ? 1u : 0u);
        }
        sign = 0u;
        if (signed_of(high) < 0) {
            const u32 borrow = low != 0u ? 1u : 0u;
            low = 0u - low;
            high = (0u - high) - borrow;
            sign = 1u;
        }
        put(rt, out + 8u, exponent);
        put(rt, out + 0x10u, low);
        put(rt, out + 0x14u, high);
        put(rt, out + 4u, sign);
        // Left normalization: the loop runs while high-1 plus the low-word borrow is below 0x0FFFFFFF (and at the limit only
        // while the low word is non-zero); each pass stores the shifted mantissa and the decremented exponent.
        constexpr u32 kLimit = 0x0FFFFFFFu;
        for (;;) {
            const u32 before_shift = (high - 1u) + (low != 0u ? 1u : 0u);
            if (kLimit < before_shift) break;
            if (before_shift == kLimit && low == 0u) break;
            const u32 next_low = low << 1u;
            const u32 borrow = next_low != 0u ? 1u : 0u;
            high = (high << 1u) | (low >> 31u);
            low = next_low;
            --exponent;
            put(rt, out + 0x10u, low);
            put(rt, out + 0x14u, high);
            put(rt, out + 8u, exponent);
            if (kLimit < (high - 1u) + borrow) break;
            if ((high - 1u) + borrow == kLimit && low == 0u) break;
        }
        if (0x1FFFFFFFu < high) {
            const u32 keep = low & 1u;
            const u32 shifted_low = (high << 31u) | (low >> 1u);
            high >>= 1u;
            low = keep | shifted_low;
            ++exponent;
            put(rt, out + 0x10u, low);
            put(rt, out + 0x14u, high);
            put(rt, out + 8u, exponent);
        }
        put(rt, out + 0x0u, 3u);
        give(ctx, out);
        return;
    }
    put(rt, out + 4u, sign);
    put(rt, out + 8u, exponent);
    put(rt, out + 0x10u, low);
    put(rt, out + 0x14u, high);
    if (0x1FFFFFFFu < high) {
        const u32 keep = low & 1u;
        const u32 shifted_low = (high << 31u) | (low >> 1u);
        high >>= 1u;
        low = keep | shifted_low;
        ++exponent;
        put(rt, out + 0x10u, low);
        put(rt, out + 0x14u, high);
        put(rt, out + 8u, exponent);
    }
    put(rt, out + 0x0u, 3u);
    give(ctx, out);
}

// Copies a0-a3 into the 0x20-byte frame and calls 0x08B72564(frame).
void func_08B72004(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), argument(ctx, 0));
    put(rt, frame.at(0x4u), argument(ctx, 1));
    put(rt, frame.at(0x8u), argument(ctx, 2));
    put(rt, frame.at(0xCu), argument(ctx, 3));
    call(rt, ctx, 0x08B72564u, {frame.at(0x0u)});
}

// Runs a pass over the 0xF20-byte block at sp: a0 = callback, a1 = callback argument. Calls 0x08B7470C(sp, sp+0xF20, ra) once, then
// loops 0x08B7394C(sp, sp+0x4E8); a status other than 0/5 returns 3, otherwise calls the callback(sp, a1) (non-zero returns 3),
// returns the stored status when it is 5, else 0x08B75204(sp, sp+0x4E8) and again.
void func_08B7527C(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry_callback = argument(ctx, 0);
    const u32 entry_argument = argument(ctx, 1);
    const u32 return_address = saved_register_870(ctx, 31u);
    GuestFrame frame(ctx, 0xF20u);
    const u32 state = frame.at(0u);
    put(rt, state + 0xEB4u, entry_callback);
    put(rt, state + 0xEB8u, entry_argument);
    put(rt, state + 0xEE4u, return_address);
    {
        Saved keep(rt, ctx, frame, {{30u, 0xEE0u}, {23u, 0xEDCu}, {22u, 0xED8u}, {21u, 0xED4u}, {20u, 0xED0u},
                                    {19u, 0xECCu}, {18u, 0xEC8u}, {17u, 0xEC4u}, {16u, 0xEC0u}});
        save_float_regs_870(ctx, rt, state);
    }
    const auto restore_saved = [&] {
        restore_float_regs_870(ctx, rt, state);
    };
    call(rt, ctx, 0x08B7470Cu, {state, state + 0xF20u, return_address});
    for (;;) {
        const u32 status = call(rt, ctx, 0x08B7394Cu, {state, state + 0x4E8u});
        put(rt, state + 0xEB0u, status);
        if (status != 0u && status != 5u) {
            put(rt, state + 0xEB0u, 3u);
            give(ctx, word(rt, state + 0xEB0u));
            restore_saved();
            return;
        }
        const u32 argument = word(rt, state + 0xEB8u);
        const u32 callback = word(rt, state + 0xEB4u);
        const u32 result = call(rt, ctx, callback, {state, argument});
        if (result != 0u) {
            put(rt, state + 0xEB0u, 3u);
            give(ctx, word(rt, state + 0xEB0u));
            restore_saved();
            return;
        }
        const u32 answer = word(rt, state + 0xEB0u);
        give(ctx, answer);
        if (answer == 5u) {
            restore_saved();
            return;
        }
        call(rt, ctx, 0x08B75204u, {state, state + 0x4E8u});
    }
}

// Tail call 0x08B767D0(a0, a1, 0, 0).
void func_08B7684C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B767D0u, {argument(ctx, 0), argument(ctx, 1), 0u, 0u});
}

// Fills the record at a1 (-1, a2, a3, a0 at +0xC, flags 0x7FA at +0x10), stores 0x08C7A888(a0) at 0x08D72CEC, pushes the record on
// the list head 0x08D72CF8 (old head at +0x14) and tail-calls 0x08C7A8A8(value).
void func_08B768A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, record + 0xCu, arg);
        put(rt, record, 0xFFFFFFFFu);
        put(rt, record + 4u, arg2);
        put(rt, record + 8u, arg3);
        put(rt, record + 0x10u, 0x7FAu);
        call(rt, ctx, 0x08C7A888u, {arg});
        const u32 value = given(ctx);
        const u32 old_head = word(rt, 0x08D72CF8u);
        put(rt, record + 0x14u, old_head);
        put(rt, 0x08D72CF8u, record);
        put(rt, 0x08D72CECu, value);
        give(ctx, value);
    }
    tail_call(ctx, 0x08C7A8A8u, {given(ctx)});
}

// Tail call 0x08B7DC1C(a0, 0).
void func_08B77BF4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B7DC1Cu, {argument(ctx, 0), 0u});
}

// Tail call 0x08B7DD9C with a2 = 0, a3 = 10 (a0, a1 unchanged).
void func_08B77C08(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B7DD9Cu, {argument(ctx, 0), argument(ctx, 1), 0u, 0xAu});
}

// Calls 0x08B79E68, walks the list at result+0x148: each block has a count at +4 and count handlers at +8+4i with their argument
// words at +0x88+4i and an argument-present bitmask at +0x108; handler i is called (status, word) when its bit (from the top,
// index count-1 down) is set, else (status) alone, with v0 = index. Then calls 0x08B77654(status).
void func_08B77D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 status = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 reent = call(rt, ctx, 0x08B79E68u);
    for (u32 block = word(rt, reent + 0x148u); block != 0u; block = word(rt, block)) {
        const s32 count = signed_of(word(rt, block + 4u));
        s32 index = count - 1;
        if (index < 0) continue;
        const u32 arguments = block + 0x88u;
        u32 slot = block + 8u + static_cast<u32>(index) * 4u;
        u32 argument_slot = arguments + static_cast<u32>(index) * 4u;
        s32 bit = 1 << (static_cast<u32>(index) & 31u);
        for (s32 done = 0; done != count;) {
            if ((word(rt, arguments + 0x80u) & static_cast<u32>(bit)) != 0u) {
                const u32 handler = word(rt, slot);
                (void)call(rt, ctx, handler, {status, word(rt, argument_slot)});
            } else {
                const u32 handler = word(rt, slot);
                (void)call(rt, ctx, handler);
            }
            ++done;
            bit >>= 1;
            slot -= 4u;
            argument_slot -= 4u;
        }
    }
    (void)call(rt, ctx, 0x08B77654u, {status});
}

// Returns 0x08CE0000 in v0 and tail-calls 0x08B785A4 with a0 = word at 0x08CE0E60.
void func_08B785B0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x08B785A4u, {word(rt, 0x08CE0E60u)});
}

} // namespace st_08B6E4FC
} // namespace gt::game

GT_DECOMP(0x08B6E4FCu, gt::game::st_08B6E4FC::func_08B6E4FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B6F300u, gt::game::st_08B6E4FC::func_08B6F300, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B6F4D0u, gt::game::st_08B6E4FC::func_08B6F4D0, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B70F70u, gt::game::st_08B6E4FC::func_08B70F70, gt::ReturnKind::Word);
GT_DECOMP(0x08B72004u, gt::game::st_08B6E4FC::func_08B72004, gt::ReturnKind::Word);
GT_DECOMP(0x08B7527Cu, gt::game::st_08B6E4FC::func_08B7527C, gt::ReturnKind::Word);
GT_DECOMP(0x08B7684Cu, gt::game::st_08B6E4FC::func_08B7684C, gt::ReturnKind::Word);
GT_DECOMP(0x08B768A4u, gt::game::st_08B6E4FC::func_08B768A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B77BF4u, gt::game::st_08B6E4FC::func_08B77BF4, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B77C08u, gt::game::st_08B6E4FC::func_08B77C08, gt::ReturnKind::Word);
GT_DECOMP(0x08B77D5Cu, gt::game::st_08B6E4FC::func_08B77D5C, gt::ReturnKind::Void);
GT_DECOMP(0x08B785B0u, gt::game::st_08B6E4FC::func_08B785B0, gt::ReturnKind::Word);
