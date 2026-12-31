// Structured rewrites of functions from 08B6E4FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6E4FC {

using namespace gt::game::structured;

namespace {


} // namespace

} // namespace st_08B6E4FC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B6E4FC;

// Tests the double (a0 low, high_word high): folds a0's non-zero-ness into bit 0 of the high word and clears the sign; returns
// (0x7FF00000 - that) >> 31 (1 for a finite non-negative value); the folded value is left in a0.
GT_FUNCTION(0x08B6E4FCu, is_double_nan, Word, (Game &, u32 low, u32 high_word)) {
    const u32 folded = ((0u - low) | low) >> 31u;
    const u32 high = high_word & 0x7FFFFFFFu;
    const u32 combined = folded | high;
    return (0x7FF00000u - combined) >> 31u;
}

// If a0 (float) is negative, negates it and calls 0x08B6F37C, returning the 64-bit negation of the result; otherwise tail-calls
// 0x08B6F37C with the float unchanged.
GT_FUNCTION(0x08B6F4D0u, convert_float_to_int64, DoubleWord, (Game &game, float value)) {
    {
        GT_FRAME(0x10u);
        if (!(value < 0.0f)) {
            frame.close();
            return convert_float_to_uint64(game, value);
        }
        const u64 both = convert_float_to_uint64(game, -value);
        const u32 low = 0u - static_cast<u32>(both);
        const u32 high = 0u - static_cast<u32>(both >> 32) - (low != 0u ? 1u : 0u);
        return pair(low, high);
    }
}

// Soft-float double add over 0x18-byte records {class +0, sign +4, exponent +8, +0xC, mantissa low +0x10, high +0x14}: a0 lhs,
// a1 rhs, a2 out. Returns the NaN/infinity/zero operand record or 0x08C966B0 (inf - inf), else `out` with the normalized sum.
GT_FUNCTION(0x08B70F70u, add_unpacked_doubles, Word, (Game &game, Ptr<Object_08B70F70> lhs, Ptr<Object_08B70F70> rhs, Ptr<Object_08B70F70> out)) {
    const u32 lhs_class = lhs->f0;
    if (lhs_class < 2u) {
        return lhs;
    }
    const u32 rhs_class = rhs->f0;
    if (rhs_class < 2u) {
        return rhs;
    }
    if (lhs_class == 4u) {
        if (rhs_class != 4u) {
            return lhs;
        }
        return lhs->sign == rhs->sign ? lhs.address : (&g_double_fallback_result).address;
    }
    if (rhs_class == 4u) {
        return rhs;
    }
    if (rhs_class == 2u) {
        if (lhs_class != 2u) {
            return lhs;
        }
        // Both zero: copy lhs, class 2, and the sign both share.
        out->f0 = 2u;
        out->sign = lhs->sign & rhs->sign;
        out->exponent = lhs->exponent;
        out->fC = lhs->fC;
        out->low = lhs->low;
        out->high = lhs->high;
        return out;
    }
    if (lhs_class == 2u) {
        return rhs;
    }
    u32 exponent = lhs->exponent;
    u32 rhs_exponent = rhs->exponent;
    u32 lhs_low = lhs->low;
    u32 lhs_high = lhs->high;
    u32 rhs_low = rhs->low;
    u32 rhs_high = rhs->high;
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
    const u32 lhs_sign = lhs->sign;
    const u32 rhs_sign = rhs->sign;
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
        out->exponent = exponent;
        out->low = low;
        out->high = high;
        out->sign = sign;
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
            out->low = low;
            out->high = high;
            out->exponent = exponent;
            if (kLimit < (high - 1u) + borrow) break;
            if ((high - 1u) + borrow == kLimit && low == 0u) break;
        }
        if (0x1FFFFFFFu < high) {
            const u32 keep = low & 1u;
            const u32 shifted_low = (high << 31u) | (low >> 1u);
            high >>= 1u;
            low = keep | shifted_low;
            ++exponent;
            out->low = low;
            out->high = high;
            out->exponent = exponent;
        }
        out->f0 = 3u;
        return out;
    }
    out->sign = sign;
    out->exponent = exponent;
    out->low = low;
    out->high = high;
    if (0x1FFFFFFFu < high) {
        const u32 keep = low & 1u;
        const u32 shifted_low = (high << 31u) | (low >> 1u);
        high >>= 1u;
        low = keep | shifted_low;
        ++exponent;
        out->low = low;
        out->high = high;
        out->exponent = exponent;
    }
    out->f0 = 3u;
    return out;
}

// Copies the four words into the 0x20-byte frame and calls 0x08B72564(frame).
GT_FUNCTION(0x08B72004u, pack_float_from_fields, Float, (Game &game, u32 first, u32 second, u32 third, u32 fourth)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B72564, local_0, 0u);
    local_0.first_part = first;
    local_0.second_part = second;
    local_0.third_part = third;
    local_0.fourth_part = fourth;
    return pack_float(game, &local_0);
}

// Tail call 0x08B767D0(object, record, 0, 0).
GT_FUNCTION(0x08B7684Cu, func_08B7684C, Void, (Game &game, Ptr<u32> object, Ptr<Object_08B5F174> record)) {
    register_object_record(game, pointer_cast<Object_08B5F174>(object), record, 0u, 0u);
}

// Fills the record at a1 (-1, a2, a3, a0 at +0xC, flags 0x7FA at +0x10), stores platform::cpu_suspend_intr(a0) at 0x08D72CEC, pushes the record on
// the list head 0x08D72CF8 (old head at +0x14) and tail-calls platform::cpu_resume_intr(value).
GT_FUNCTION(0x08B768A4u, push_interrupt_handler_record, Void, (Game &game, u32 arg, Ptr<Object_08B768A4_1> record, u32 arg2, u32 arg3)) {
    u32 answer_2 = 0u;
    {
        GT_FRAME(0x10u);
        record->fC = arg;
        record->f0 = 0xFFFFFFFFu;
        record->f4 = arg2;
        record->f8 = arg3;
        record->f10 = 0x7FAu;
        const u32 answer = platform::cpu_suspend_intr(game);
        const u32 value = answer;
        const u32 old_head = g_record_list_head;
        record->f14 = old_head;
        g_record_list_head = record;
        g_lock_word->token = value;
        answer_2 = value;
    }
    platform::cpu_resume_intr(game, answer_2);
}

// Tail call 0x08B7DC1C(a0, 0).
GT_FUNCTION(0x08B77BF4u, func_08B77BF4, DoubleWord, (Game &game, Ptr<u8> a0)) {
    return parse_double_current_thread(game, a0, 0u);
}

// Tail call 0x08B7DD9C with a2 = 0, a3 = 10 (errno_cell, text unchanged).
GT_FUNCTION(0x08B77C08u, func_08B77C08, Word, (Game &game, Ptr<u32> errno_cell, Ptr<s8> text)) {
    return parse_signed_integer(game, errno_cell, text, 0u, 0xAu);
}

// Returns 0x08CE0000 in v0 and tail-calls 0x08B785A4 with a0 = word at 0x08CE0E60.
GT_FUNCTION(0x08B785B0u, func_08B785B0, Word, (Game &game)) {
    return func_08B785A4(game, g_default_thread_data);
}

} // namespace gt::game

