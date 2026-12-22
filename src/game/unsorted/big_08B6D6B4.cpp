// Big function 0x08B6D6B4 (2,116 B): the single-float __kernel_rem_pio2f-style argument reduction (weights = the input floats, out = the three
// results, bit = the exponent, count = the input length, table index = the precision, values = the 2/pi digit table). Written from the asm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B6D6B4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call with a float argument in $f12 that answers in $f0: the PSP's `x * 2^n` (0x08B6ECC4) and its floor
// (0x08B663B4), both decompiled already. The integer argument rides in a0.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, s32 argument, float value) {
    const GuestResult result = call_guest(rt, ctx, target, {static_cast<u32>(argument)}, {value});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
// 0x08B6D6B4 (a0 = weights, a1 = out, a2 = bit, a3 = count, t0 = table index, t1 = values): a rolling-digit value. The
// `count` weights against the `count` int values ending at bit / 8 are convolved into rows + 1 sums
// (rows = the table's 0x08C9664C entry); the top row is carried down in base 256 into a digit array; the value is
// scaled by 2^bit, split into a wheel position (0..7) and a fraction, the fraction is carried back into the digits, the
// digits go through the 2^exponent scaling and the coefficient series at 0x08C96620, and the table index picks the three
// output floats: 0 leaves only out[0] (the sum of the series), 3 the accumulated wheel, 1, 2 and above 3 the pairs.
// v0 = the wheel position's low three bits.
void func_08B6D6B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 weights = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const s32 bit = static_cast<s32>(ctx.gpr[6]);
    const s32 count = static_cast<s32>(ctx.gpr[7]);
    const u32 table_index = ctx.gpr[8];
    const u32 values = ctx.gpr[9];
    GuestFrame frame(ctx, 0x190u);
    // The frame's arrays, at the offsets the original uses (they overlap for large counts, as they do there): the digit
    // words at sp + 0, the columns at sp + 0x50, the series at sp + 0xA0, the rows at sp + 0xF0.
    const s32 terms = count - 1;
    // bit / 8, rounded up: (bit - 3) / 8, or (bit + 4) / 8 when that would be negative.
    s32 index = (bit < 3 ? bit + 4 : bit - 3) >> 3;
    const s32 rows = static_cast<s32>(word(rt, 0x08C9664Cu + table_index * 4u));
    s32 offset;  // fp: the bit inside the value's byte
    // A negative index (a bit below -4) goes through 0x08B6DE88, which zeroes both the index slot and v0: the offset is then the bit itself.
    if (index < 0) {
        index = 0;
        offset = bit;
    } else {
        offset = bit - index * 8;
    }
    const s32 scale_bits = offset - 8;  // s3
    const s32 columns = rows + terms;   // a3

    // Columns: the int values ending at `index`, as floats, zero before the first one. The loop runs one past
    // `columns` (a do-while in the asm), which is exactly the top index the rows read.
    if (columns >= 0) {
        s32 source = index - terms;
        for (s32 column = 0; column <= columns; ++column) {
            const float value = source >= 0
                                    ? static_cast<float>(static_cast<s32>(word(rt, values + static_cast<u32>(source) * 4u)))
                                    : 0.0f;
            put_float(rt, frame.at(0x50u) + static_cast<u32>(column) * 4u, value);
            ++source;
        }
    }
    // Rows: row[r] = sum over the `count` columns of weights[k] * column[r + terms - k].
    for (s32 row = 0; row <= rows; ++row) {
        float sum = 0.0f;
        for (s32 k = 0; k <= terms; ++k) {
            const u32 column = static_cast<u32>(row + terms - k);
            sum = sum + psp_mul(float_at(rt, weights + static_cast<u32>(k) * 4u),
                                float_at(rt, frame.at(0x50u) + column * 4u));
        }
        put_float(rt, frame.at(0xF0u) + static_cast<u32>(row) * 4u, sum);
    }

    s32 elements = rows;  // s0: the digit count
    s32 wheel = 0;        // s5: the wheel position

    // L_08B6DB4C: the digit words scaled by 2^exponent into the row array feed the coefficient series, and the table
    // index picks how the three output floats are built (`sign` is s6, which reverses them). Every path that reaches it
    // ends the function; v0 = wheel & 7.
    const auto publish = [&](s32 exponent, s32 sign) -> u32 {
        float factor = call_float(rt, ctx, 0x08B6ECC4u, exponent, 1.0f);
        if (elements >= 0) {
            for (s32 k = 0; k <= elements; ++k) {
                const u32 slot = frame.at(0xF0u) + static_cast<u32>(elements - k) * 4u;
                // `cvt.s.w` of the word: the digit words hold an integer's bits, not a float.
                const float digit = static_cast<float>(static_cast<s32>(word(rt, frame.at(0u) + static_cast<u32>(elements - k) * 4u)));
                put_float(rt, slot, psp_mul(factor, digit));
                factor = psp_mul(factor, 1.0f / 256.0f);
            }
        }
        for (s32 row = 0; row <= elements; ++row) {
            float sum = 0.0f;
            if (rows >= 0) {
                for (s32 k = 0; k <= rows && k <= row; ++k) {
                    const u32 at = frame.at(0xF0u) + static_cast<u32>(elements - row + k) * 4u;
                    sum = sum + psp_mul(float_at(rt, 0x08C96620u + static_cast<u32>(k) * 4u), float_at(rt, at));
                }
            }
            put_float(rt, frame.at(0xA0u) + static_cast<u32>(row) * 4u, sum);
        }
        const s32 kind = static_cast<s32>(table_index);
        if (kind >= 3) {
            if (kind != 3) return static_cast<u32>(wheel) & 7u;  // 0x08B6DD48: no table for it, nothing is written
            // 0x08B6DD50: the wheels accumulate into the slot above: y[k-1] += y[k] with y[k] cleared (the subtract
            // pair is the asm's, not a swap), once over every pair and once more over all but the last; the total of
            // y[elements] down to y[2] is out[2], y[0] and y[1] the first two slots.
            for (s32 k = 0; k < elements; ++k) {
                const u32 low = frame.at(0xA0u) + static_cast<u32>(elements - 1 - k) * 4u;
                const u32 high = frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u;
                const float a = float_at(rt, low);
                const float b = float_at(rt, high);
                const float sum = a + b;
                const float rest = b + (a - sum);  // = 0, as the asm's subtract leaves it
                put_float(rt, high, rest);
                put_float(rt, low, sum);
            }
            float sum = 0.0f;
            if (elements >= 2) {
                for (s32 k = 0; k < elements - 1; ++k) {
                    const u32 low = frame.at(0xA0u) + static_cast<u32>(elements - 1 - k) * 4u;
                    const u32 high = frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u;
                    const float a = float_at(rt, low);
                    const float b = float_at(rt, high);
                    const float pair_sum = a + b;
                    const float rest = b + (a - pair_sum);
                    put_float(rt, high, rest);
                    put_float(rt, low, pair_sum);
                }
                for (s32 k = 0; k < elements - 1; ++k)
                    sum = sum + float_at(rt, frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u);
            }
            const float head = float_at(rt, frame.at(0xA0u));
            const float second = float_at(rt, frame.at(0xA0u) + 4u);
            if (sign == 0) {
                put_float(rt, out, head);
                put_float(rt, out + 4u, second);
                put_float(rt, out + 8u, sum);
            } else {
                put_float(rt, out, -head);
                put_float(rt, out + 4u, -second);
                put_float(rt, out + 8u, -sum);
            }
            return static_cast<u32>(wheel) & 7u;
        }
        if (kind <= 0) {
            if (kind != 0) return static_cast<u32>(wheel) & 7u;  // 0x08B6DE94: a negative index writes nothing
            // 0x08B6DE9C: the series' total alone, signed.
            float sum = 0.0f;
            for (s32 k = 0; k <= elements; ++k)
                sum = sum + float_at(rt, frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u);
            put_float(rt, out, sign == 0 ? sum : -sum);
            return static_cast<u32>(wheel) & 7u;
        }
        // The table indexes 1 and 2 (0x08B6DBEC): the sum goes out first, then the head's remainder.
        float sum = 0.0f;
        for (s32 k = 0; k <= elements; ++k)
            sum = sum + float_at(rt, frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u);
        put_float(rt, out, sign == 0 ? sum : -sum);
        float second = float_at(rt, frame.at(0xA0u)) - sum;
        for (s32 k = 1; k <= elements; ++k) second = second + float_at(rt, frame.at(0xA0u) + static_cast<u32>(k) * 4u);
        put_float(rt, out + 4u, sign == 0 ? second : -second);
        return static_cast<u32>(wheel) & 7u;
    };

    for (;;) {
        // L_08B6D800: the top row carries down in base 256 into the digit words; the leftover is the value's carry.
        float carry = float_at(rt, frame.at(0xF0u) + static_cast<u32>(elements) * 4u);
        if (elements > 0) {
            for (s32 k = 0; k < elements; ++k) {
                const float quotient = static_cast<float>(trunc_w_s(psp_mul(carry, 1.0f / 256.0f)));
                const float below = float_at(rt, frame.at(0xF0u) + static_cast<u32>(elements - 1 - k) * 4u);
                put(rt, frame.at(0u) + static_cast<u32>(k) * 4u,
                    static_cast<u32>(trunc_w_s(carry + psp_mul(quotient, -256.0f))));
                carry = quotient + below;
            }
        }
        // 0x08B6D860: the value times 2^scale_bits, its whole part as the wheel position and the rest as the fraction.
        float value = call_float(rt, ctx, 0x08B6ECC4u, scale_bits, carry);
        const float eighths = call_float(rt, ctx, 0x08B663B4u, 0, psp_mul(value, 0.125f));
        value = value + psp_mul(eighths, -8.0f);
        wheel = trunc_w_s(value);
        float fraction = value - static_cast<float>(wheel);

        // 0x08B6D8A0 (scale_bits > 0), 0x08B6DCAC (= 0) or 0x08B6DCF0 (< 0): the carry into the digit words' top.
        s32 flag = 0;  // s6
        if (scale_bits > 0) {
            const u32 top_slot = frame.at(0u) + static_cast<u32>(elements - 1) * 4u;
            const u32 top = word(rt, top_slot);
            const u32 shift = static_cast<u32>(8 - scale_bits) & 31u;
            const u32 high = static_cast<u32>(static_cast<s32>(top) >> shift);
            const u32 rest = top - (high << shift);
            wheel += static_cast<s32>(high);
            put(rt, top_slot, rest);
            flag = static_cast<s32>(rest) >> (static_cast<u32>(7 - scale_bits) & 31u);
        } else if (scale_bits == 0) {
            flag = static_cast<s32>(word(rt, frame.at(0u) + static_cast<u32>(elements - 1) * 4u)) >> 8;
        } else {
            flag = 0.5f <= fraction ? 2 : 0;
        }
        s32 carry_flag = 0;  // t0: 1 once the digit complement found its first non-zero word
        if (flag > 0) {
            wheel += 1;
            if (elements > 0) {
                // L_08B6D8EC: the digits become 1 - x in base 256: the first non-zero word as 256 - x, the rest 255 - x.
                for (s32 k = 0; k < elements; ++k) {
                    const u32 slot = frame.at(0u) + static_cast<u32>(k) * 4u;
                    const u32 digit = word(rt, slot);
                    if (carry_flag == 0) {
                        if (digit != 0) {
                            carry_flag = 1;
                            put(rt, slot, 256u - digit);
                        }
                    } else {
                        put(rt, slot, 255u - digit);
                    }
                }
            }
            // L_08B6D938: the top word keeps only the bits below the byte boundary.
            if (scale_bits == 1 || scale_bits == 2) {
                const u32 slot = frame.at(0u) + static_cast<u32>(elements - 1) * 4u;
                put(rt, slot, word(rt, slot) & (scale_bits == 1 ? 0x7Fu : 0x3Fu));
            }
        }
        if (flag == 2) {
            // 0x08B6DA8C: the fraction's complement, less 2^scale_bits when the digits carried.
            const float one_minus = 1.0f - fraction;
            fraction = carry_flag == 0 ? one_minus : one_minus - call_float(rt, ctx, 0x08B6ECC4u, scale_bits, 1.0f);
        }
        if (fraction != 0.0f) {
            // 0x08B6DABC: the fraction as a fixed-point value; 256 or more needs one more digit on top.
            const float scaled = call_float(rt, ctx, 0x08B6ECC4u, -scale_bits, fraction);
            s32 exponent = scale_bits;
            if (256.0f <= scaled) {
                const s32 quotient = trunc_w_s(psp_mul(scaled, 1.0f / 256.0f));
                put(rt, frame.at(0u) + static_cast<u32>(elements) * 4u,
                    static_cast<u32>(trunc_w_s(scaled + psp_mul(static_cast<float>(quotient), -256.0f))));
                elements += 1;
                // 0x08B6DE7C..0x08B6DE84: the quotient goes into the NEW top digit (s0 was incremented before the store).
                put(rt, frame.at(0u) + static_cast<u32>(elements) * 4u, static_cast<u32>(quotient));
                exponent = offset;
            } else {
                put(rt, frame.at(0u) + static_cast<u32>(elements) * 4u, static_cast<u32>(trunc_w_s(scaled)));
            }
            ctx.gpr[2] = publish(exponent, flag);
            return;
        }

        // L_08B6D970: no fraction left. A non-zero word at or above `rows` is published from the digit that holds it
        // (0x08B6DD0C); otherwise the array grows by the run of zero words at `rows` (L_08B6D9B0) and the new rows are
        // convolved from the value array again (L_08B6D9EC).
        const s32 top_digit = elements - 1;
        bool republish = false;
        s32 exponent = 0;
        if (top_digit >= rows) {
            u32 found = 0u;
            for (s32 k = top_digit; k >= rows; --k) found |= word(rt, frame.at(0u) + static_cast<u32>(k) * 4u);
            if (found != 0u) {
                s32 element = top_digit;
                exponent = offset - 0x10;
                if (word(rt, frame.at(0u) + static_cast<u32>(top_digit) * 4u) == 0u) {
                    for (s32 k = top_digit - 1;; --k) {
                        const bool non_zero = word(rt, frame.at(0u) + static_cast<u32>(k) * 4u) != 0u;
                        --element;
                        exponent -= 8;
                        if (non_zero) break;
                    }
                }
                elements = element;
                republish = true;
            }
        }
        if (republish) {
            ctx.gpr[2] = publish(exponent, flag);
            return;
        }
        s32 added = 1;
        for (s32 probe = rows - 1; word(rt, frame.at(0u) + static_cast<u32>(probe) * 4u) == 0u; --probe) ++added;
        const s32 first_new_row = elements + 1;
        elements += added;
        s32 column = terms + first_new_row;
        for (s32 row = first_new_row; row <= elements; ++row, ++column) {
            const u32 value_slot = values + static_cast<u32>(index + row) * 4u;
            put_float(rt, frame.at(0x50u) + static_cast<u32>(column) * 4u,
                      static_cast<float>(static_cast<s32>(word(rt, value_slot))));
            float sum = 0.0f;
            for (s32 k = 0; k <= terms; ++k) {
                sum = sum + psp_mul(float_at(rt, weights + static_cast<u32>(k) * 4u),
                                    float_at(rt, frame.at(0x50u) + static_cast<u32>(column - k) * 4u));
            }
            put_float(rt, frame.at(0xF0u) + static_cast<u32>(row) * 4u, sum);
        }
    }
}

} // namespace
} // namespace big_08B6D6B4
} // namespace gt::game

#define BIG08B6D6B4(address, name, kind) GT_DECOMP(address, gt::game::big_08B6D6B4::name, gt::ReturnKind::kind)
BIG08B6D6B4(0x08B6D6B4u, func_08B6D6B4, Word);
