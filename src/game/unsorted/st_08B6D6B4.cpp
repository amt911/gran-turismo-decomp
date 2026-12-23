// Structured rewrites of functions from 08B6D6B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6D6B4 {

using namespace gt::game::structured;

// Rolling-digit value: (weights, out, bit, count, table_index, values). Convolves the `count` weights against the int
// values ending at bit / 8 into rows + 1 sums (rows = table 0x08C9664C[table_index]), carries them down in base 256 into
// digits, scales by 2^bit, splits off the wheel position, carries the fraction back, applies 2^exponent and the series at
// 0x08C96620, and the table index picks the output floats written to out. v0 = wheel position & 7.
void func_08B6D6B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 weights = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const s32 bit = signed_of(argument(ctx, 2));
    const s32 count = signed_of(argument(ctx, 3));
    const u32 table_index = argument(ctx, 4);
    const u32 values = argument(ctx, 5);
    GuestFrame frame(ctx, 0x190u);
    const s32 terms = count - 1;
    s32 index = (bit < 3 ? bit + 4 : bit - 3) >> 3;
    const s32 rows = s32_at(rt, 0x08C9664Cu + table_index * 4u);
    const s32 offset = index < 0 ? bit : bit - index * 8;
    if (index < 0) index = 0;
    const s32 scale_bits = offset - 8;
    const s32 columns = rows + terms;

    // The int values ending at `index` as floats, one past `columns`.
    if (columns >= 0) {
        s32 source = index - terms;
        for (s32 column = 0; column <= columns; ++column, ++source) {
            const float value = source >= 0 ? static_cast<float>(s32_at(rt, values + static_cast<u32>(source) * 4u)) : 0.0f;
            put_float(rt, frame.at(0x50u) + static_cast<u32>(column) * 4u, value);
        }
    }
    for (s32 row = 0; row <= rows; ++row) {
        float sum = 0.0f;
        for (s32 k = 0; k <= terms; ++k) {
            sum = sum + psp_mul(float_at(rt, weights + static_cast<u32>(k) * 4u),
                                float_at(rt, frame.at(0x50u) + static_cast<u32>(row + terms - k) * 4u));
        }
        put_float(rt, frame.at(0xF0u) + static_cast<u32>(row) * 4u, sum);
    }

    s32 elements = rows;
    s32 wheel = 0;
    const auto publish = [&](s32 exponent, s32 sign) -> u32 {
        float factor = call_float(rt, ctx, 0x08B6ECC4u, {static_cast<u32>(exponent)}, {1.0f});
        for (s32 k = 0; k <= elements; ++k) {
            const u32 slot = frame.at(0xF0u) + static_cast<u32>(elements - k) * 4u;
            const float digit = static_cast<float>(s32_at(rt, frame.at(0u) + static_cast<u32>(elements - k) * 4u));
            put_float(rt, slot, psp_mul(factor, digit));
            factor = psp_mul(factor, 1.0f / 256.0f);
        }
        for (s32 row = 0; row <= elements; ++row) {
            float sum = 0.0f;
            for (s32 k = 0; k <= rows && k <= row; ++k) {
                const u32 at = frame.at(0xF0u) + static_cast<u32>(elements - row + k) * 4u;
                sum = sum + psp_mul(float_at(rt, 0x08C96620u + static_cast<u32>(k) * 4u), float_at(rt, at));
            }
            put_float(rt, frame.at(0xA0u) + static_cast<u32>(row) * 4u, sum);
        }
        const s32 kind = signed_of(table_index);
        if (kind >= 3) {
            if (kind != 3) return static_cast<u32>(wheel) & 7u;
            for (s32 k = 0; k < elements; ++k) {
                const u32 low = frame.at(0xA0u) + static_cast<u32>(elements - 1 - k) * 4u;
                const u32 high = frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u;
                const float a = float_at(rt, low);
                const float b = float_at(rt, high);
                const float sum = a + b;
                const float rest = b + (a - sum);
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
            if (kind != 0) return static_cast<u32>(wheel) & 7u;
            float sum = 0.0f;
            for (s32 k = 0; k <= elements; ++k)
                sum = sum + float_at(rt, frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u);
            put_float(rt, out, sign == 0 ? sum : -sum);
            return static_cast<u32>(wheel) & 7u;
        }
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
        float carry = float_at(rt, frame.at(0xF0u) + static_cast<u32>(elements) * 4u);
        for (s32 k = 0; k < elements; ++k) {
            const float quotient = static_cast<float>(gt::trunc_word(psp_mul(carry, 1.0f / 256.0f)));
            const float below = float_at(rt, frame.at(0xF0u) + static_cast<u32>(elements - 1 - k) * 4u);
            put(rt, frame.at(0u) + static_cast<u32>(k) * 4u,
                static_cast<u32>(gt::trunc_word(carry + psp_mul(quotient, -256.0f))));
            carry = quotient + below;
        }
        float value = call_float(rt, ctx, 0x08B6ECC4u, {static_cast<u32>(scale_bits)}, {carry});
        const float eighths = call_float(rt, ctx, 0x08B663B4u, {0u}, {psp_mul(value, 0.125f)});
        value = value + psp_mul(eighths, -8.0f);
        wheel = gt::trunc_word(value);
        float fraction = value - static_cast<float>(wheel);

        s32 flag = 0;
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
            flag = s32_at(rt, frame.at(0u) + static_cast<u32>(elements - 1) * 4u) >> 8;
        } else {
            flag = 0.5f <= fraction ? 2 : 0;
        }
        s32 carry_flag = 0;
        if (flag > 0) {
            wheel += 1;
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
            if (scale_bits == 1 || scale_bits == 2) {
                const u32 slot = frame.at(0u) + static_cast<u32>(elements - 1) * 4u;
                put(rt, slot, word(rt, slot) & (scale_bits == 1 ? 0x7Fu : 0x3Fu));
            }
        }
        if (flag == 2) {
            const float one_minus = 1.0f - fraction;
            fraction = carry_flag == 0 ? one_minus
                                       : one_minus - call_float(rt, ctx, 0x08B6ECC4u, {static_cast<u32>(scale_bits)}, {1.0f});
        }
        if (fraction != 0.0f) {
            const float scaled = call_float(rt, ctx, 0x08B6ECC4u, {static_cast<u32>(-scale_bits)}, {fraction});
            s32 exponent = scale_bits;
            if (256.0f <= scaled) {
                const s32 quotient = gt::trunc_word(psp_mul(scaled, 1.0f / 256.0f));
                put(rt, frame.at(0u) + static_cast<u32>(elements) * 4u,
                    static_cast<u32>(gt::trunc_word(scaled + psp_mul(static_cast<float>(quotient), -256.0f))));
                elements += 1;
                put(rt, frame.at(0u) + static_cast<u32>(elements) * 4u, static_cast<u32>(quotient));
                exponent = offset;
            } else {
                put(rt, frame.at(0u) + static_cast<u32>(elements) * 4u, static_cast<u32>(gt::trunc_word(scaled)));
            }
            give(ctx, publish(exponent, flag));
            return;
        }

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
            give(ctx, publish(exponent, flag));
            return;
        }
        s32 added = 1;
        for (s32 probe = rows - 1; word(rt, frame.at(0u) + static_cast<u32>(probe) * 4u) == 0u; --probe) ++added;
        const s32 first_new_row = elements + 1;
        elements += added;
        s32 column = terms + first_new_row;
        for (s32 row = first_new_row; row <= elements; ++row, ++column) {
            const u32 value_slot = values + static_cast<u32>(index + row) * 4u;
            put_float(rt, frame.at(0x50u) + static_cast<u32>(column) * 4u, static_cast<float>(s32_at(rt, value_slot)));
            float sum = 0.0f;
            for (s32 k = 0; k <= terms; ++k) {
                sum = sum + psp_mul(float_at(rt, weights + static_cast<u32>(k) * 4u),
                                    float_at(rt, frame.at(0x50u) + static_cast<u32>(column - k) * 4u));
            }
            put_float(rt, frame.at(0xF0u) + static_cast<u32>(row) * 4u, sum);
        }
    }
}

// ldexp / scalbn on the soft-float library: (a0:a1 = a double x, a2 = n). Returns the 64-bit result in v0:v1.
void func_08B6E74C(Runtime &rt, AllegrexContext &ctx) {
    const u32 n = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 lo = argument(ctx, 0);
    u32 hi = argument(ctx, 1);
    // 0x08B71394: lo:hi = a * b.
    const auto multiply = [&](u32 a_lo, u32 a_hi, u32 b_lo, u32 b_hi) {
        const u64 product = call_wide(rt, ctx, 0x08B71394u, {a_lo, a_hi, b_lo, b_hi});
        lo = static_cast<u32>(product);
        hi = static_cast<u32>(product >> 32);
    };
    // copysign(c, x) * c, result in v0:v1.
    const auto scaled = [&](u32 c_lo, u32 c_hi) {
        const u64 signed_c = call_wide(rt, ctx, 0x08B6EE10u, {c_lo, c_hi, lo, hi});
        multiply(static_cast<u32>(signed_c), static_cast<u32>(signed_c >> 32), c_lo, c_hi);
        give_pair(ctx, lo, hi);
    };
    s32 exponent = static_cast<s32>((hi >> 20) & 0x7FFu);
    if (exponent == 0) {
        if (((hi & 0x7FFFFFFFu) | lo) == 0u) {
            give_pair(ctx, lo, hi);
            return;
        }
        multiply(lo, hi, word(rt, 0x08CB68E0u), word(rt, 0x08CB68E4u));
        exponent = static_cast<s32>((hi >> 20) & 0x7FFu) - 54;
        if (signed_of(n) < static_cast<s32>(0xFFFF3CB0u)) {
            multiply(lo, hi, word(rt, 0x08CB68E8u), word(rt, 0x08CB68ECu));
            give_pair(ctx, lo, hi);
            return;
        }
    }
    if (exponent == 0x7FF) {
        const u64 sum = call_wide(rt, ctx, 0x08B71328u, {lo, hi, lo, hi});
        give_pair(ctx, static_cast<u32>(sum), static_cast<u32>(sum >> 32));
        return;
    }
    exponent += signed_of(n);
    if (!(exponent < 2047)) {
        scaled(word(rt, 0x08CB68F0u), word(rt, 0x08CB68F4u));
        return;
    }
    if (exponent > 0) {
        give_pair(ctx, lo, (hi & ~0x7FF00000u) | (static_cast<u32>(exponent) << 20));
        return;
    }
    if (exponent < -53) {
        if (static_cast<s32>(0xC350u) < signed_of(n)) scaled(word(rt, 0x08CB68F0u), word(rt, 0x08CB68F4u));
        else scaled(word(rt, 0x08CB68E8u), word(rt, 0x08CB68ECu));
        return;
    }
    multiply(lo, (hi & ~0x7FF00000u) | (static_cast<u32>(exponent + 54) << 20), word(rt, 0x08CB68F8u),
             word(rt, 0x08CB68FCu));
    give_pair(ctx, lo, hi);
}

// (a, b, c, d): stores the four words in the frame, converts (a, b) into sp + 0x10 and (c, d) into sp + 0x28 with
// 0x08B72314, flips sp + 0x2C, combines the two with 0x08B70F70 into sp + 0x40 and hands the result to 0x08B72030.
void func_08B712B0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    put(rt, frame.at(0u), argument(ctx, 0));
    put(rt, frame.at(4u), argument(ctx, 1));
    put(rt, frame.at(8u), argument(ctx, 2));
    put(rt, frame.at(0xCu), argument(ctx, 3));
    call(rt, ctx, 0x08B72314u, {frame.at(0u), frame.at(0x10u)});
    call(rt, ctx, 0x08B72314u, {frame.at(8u), frame.at(0x28u)});
    put(rt, frame.at(0x2Cu), word(rt, frame.at(0x2Cu)) ^ 1u);
    const u32 result = call(rt, ctx, 0x08B70F70u, {frame.at(0x10u), frame.at(0x28u), frame.at(0x40u)});
    call(rt, ctx, 0x08B72030u, {result});
}

// Builds a 0x20-byte record at sp (a0, a1, a2, t0, t1 in the words at +0, +4, +8, +0x10, +0x14) and passes it to 0x08B72030.
void func_08B71E98(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0u), argument(ctx, 0));
    put(rt, frame.at(4u), argument(ctx, 1));
    put(rt, frame.at(8u), argument(ctx, 2));
    put(rt, frame.at(0x10u), argument(ctx, 4));
    put(rt, frame.at(0x14u), argument(ctx, 5));
    call(rt, ctx, 0x08B72030u, {frame.at(0u)});
}

// (record, out): clears a 0x4E8-byte frame buffer with memset, sets the buffer's +0x4D0 to record + 1, runs 0x08B7394C on
// the buffer and its 0x4E8 record; returns 0 when that fails or the record kind is 2; else walks the 8-byte entries from
// sp + 0x4EC to sp + 0xE84 into out (bytes at +0x4E0, words at +0x10) and copies the record's fields into out; returns out.
void func_08B73CB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0xEC0u);
    call(rt, ctx, guest::memset, {frame.at(0u), 0u, 0x4E8u});
    put(rt, frame.at(0x4D0u), record + 1u);
    const u32 failed = call(rt, ctx, 0x08B7394Cu, {frame.at(0u), frame.at(0x4E8u)});
    const u32 kind = word(rt, frame.at(0xE90u));
    give(ctx, kind);  // v1
    if (failed != 0u || kind == 2u) {
        give(ctx, 0u);
        return;
    }
    const u32 end = frame.at(0xE84u);
    u32 source = frame.at(0x4ECu);
    u32 cell = out;
    u32 slot = out;
    do {
        const u32 flag = u8_at(rt, source);
        put8(rt, cell + 0x4E0u, flag);
        if (flag == 1u || flag == 2u) put(rt, slot + 0x10u, word(rt, source - 4u));
        else put(rt, slot + 0x10u, 0u);
        source += 8u;
        cell += 1u;
        slot += 4u;
    } while (source != end);
    put(rt, out + 8u, word(rt, frame.at(0xE84u)));
    put16(rt, out + 0x4DCu, word(rt, frame.at(0xE88u)));
    put16(rt, out + 0x4DEu, word(rt, frame.at(0xEA4u)));
    put(rt, out + 0xCu, word(rt, frame.at(0x4E4u)));
    put(rt, out + 4u, word(rt, frame.at(0xEACu)));
    give(ctx, out);
}

} // namespace st_08B6D6B4
} // namespace gt::game

GT_DECOMP(0x08B6D6B4u, gt::game::st_08B6D6B4::func_08B6D6B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B6E74Cu, gt::game::st_08B6D6B4::func_08B6E74C, gt::ReturnKind::Word);
GT_DECOMP(0x08B712B0u, gt::game::st_08B6D6B4::func_08B712B0, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B71E98u, gt::game::st_08B6D6B4::func_08B71E98, gt::ReturnKind::Word);
GT_DECOMP(0x08B73CB8u, gt::game::st_08B6D6B4::func_08B73CB8, gt::ReturnKind::Word);
