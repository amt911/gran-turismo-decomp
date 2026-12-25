// Structured rewrites of functions from 08B0A6E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0A6E0 {

using namespace gt::game::structured;

namespace {

// The epilogue: registers come back from their frame slots, which a callee or an array overrun may have changed.
static void reload_saved_r2278(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame,
                               std::initializer_list<std::pair<unsigned, u32>> slots) {
    for (const auto &[reg, offset] : slots) ctx.gpr[reg] = word(rt, frame.at(offset));
}
static void save_f20_r2278(Runtime &rt, const AllegrexContext &ctx, u32 slot) { put_float(rt, slot, ctx.fpr[20]); }
static void reload_f20_r2278(Runtime &rt, AllegrexContext &ctx, u32 slot) { ctx.fpr[20] = float_at(rt, slot); }

} // namespace

// Gets an object from 0x08B0A5F0(self, mode ^ 2) and returns its virtual +0xF0(object, mode == 2 ? a2 : -1, a3),
// or 0 when there is no object; the result is also left in v1.
void func_08B0A6E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1) ^ 2u;
    const u32 middle = mode == 0u ? argument(ctx, 2) : 0xFFFFFFFFu;
    const u32 third = argument(ctx, 3);
    // s0, s1 and ra: the stack is live during the calls.
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 object = call(rt, ctx, 0x08B0A5F0u, {self, mode});
    u32 answer = 0u;
    if (object != 0u) answer = call_virtual(rt, ctx, object, 0xF0u, {object, middle, third});
    give_pair(ctx, answer, answer);
    // s0, s1 and ra come back from their slots, whatever the callees left there.
    reload_saved_r2278(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
}

// Single-float argument reduction (__kernel_rem_pio2f style): a0 = weights, a1 = out, a2 = bit, a3 = count, t0 = table
// index, t1 = values. Convolves the weights against the int values ending at bit / 8 into rows + 1 sums, carries the top
// row down in base 256, scales by 2^bit, splits off the wheel position and the fraction, carries the fraction back,
// scales by 2^exponent and applies the coefficient series at 0x08C96620; the table index picks the out floats written.
// v0 = wheel position & 7.
void func_08B6D6B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 weights = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const s32 bit = signed_of(argument(ctx, 2));
    const s32 count = signed_of(argument(ctx, 3));
    const u32 table_index = argument(ctx, 4);
    const u32 values = argument(ctx, 5);
    GuestFrame frame(ctx, 0x190u);
    // s0-s7, fp, ra and f20. The arrays below run over these and the argument slots when the table index is out of range,
    // and the original then carries on with what they hold.
    const Saved saved(rt, ctx, frame, {{16u, 0x150u}, {17u, 0x154u}, {18u, 0x158u}, {19u, 0x15Cu}, {20u, 0x160u}, {21u, 0x164u},
                                       {22u, 0x168u}, {23u, 0x16Cu}, {30u, 0x170u}, {31u, 0x174u}});
    save_f20_r2278(rt, ctx, frame.at(0x180u));
    const auto restore = [&] {
        reload_saved_r2278(rt, ctx, frame,
                           {{16u, 0x150u}, {17u, 0x154u}, {18u, 0x158u}, {19u, 0x15Cu}, {20u, 0x160u}, {21u, 0x164u}, {22u, 0x168u},
                            {23u, 0x16Cu}, {30u, 0x170u}, {31u, 0x174u}});
        reload_f20_r2278(rt, ctx, frame.at(0x180u));
    };
    const s32 terms = count - 1;
    // bit / 8 rounded up: (bit - 3) / 8, or 0 when negative.
    s32 index = bit < 3 ? (bit + 4) >> 3 : (bit - 3) >> 3;
    // The original keeps the index and these arguments in its frame.
    put(rt, frame.at(0x140u), static_cast<u32>(index));
    const s32 rows = s32_at(rt, 0x08C9664Cu + table_index * 4u);
    const s32 columns = rows + terms;
    put(rt, frame.at(0x148u), table_index);
    put(rt, frame.at(0x144u), out);
    put(rt, frame.at(0x14Cu), values);
    if (index < 0) {
        index = 0;
        put(rt, frame.at(0x140u), 0u);
    }
    const s32 offset = bit - index * 8;
    const s32 scale_bits = offset - 8;

    // The int values ending at `index` as floats, zero before the first one, one past `columns`.
    if (columns >= 0) {
        s32 source = index - terms;
        for (s32 column = 0; column <= columns; ++column, ++source) {
            const float value = source >= 0 ? static_cast<float>(s32_at(rt, values + static_cast<u32>(source) * 4u)) : 0.0f;
            put_float(rt, frame.at(0x50u) + static_cast<u32>(column) * 4u, value);
        }
    }
    // Rows: row[r] = sum over the `count` weights of weights[k] * column[r + terms - k].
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

    // The digit words scaled by 2^exponent into the row array feed the coefficient series; the table index picks how the
    // output floats are built (`sign` reverses them). Every path that reaches it ends the function; v0 = wheel & 7.
    const auto publish = [&](s32 exponent, s32 sign) -> u32 {
        float factor = call_float(rt, ctx, 0x08B6ECC4u, {static_cast<u32>(exponent)}, {float_at(rt, 0x08CB64FCu)});
        for (s32 k = 0; k <= elements; ++k) {
            const u32 slot = frame.at(0xF0u) + static_cast<u32>(elements - k) * 4u;
            const float digit = static_cast<float>(s32_at(rt, frame.at(0u) + static_cast<u32>(elements - k) * 4u));
            put_float(rt, slot, psp_mul(factor, digit));
            factor = psp_mul(factor, float_at(rt, 0x08CB64E8u));
        }
        for (s32 row = 0; row <= elements; ++row) {
            float sum = 0.0f;
            for (s32 k = 0; k <= rows && k <= row; ++k) {
                const u32 at = frame.at(0xF0u) + static_cast<u32>(elements - row + k) * 4u;
                sum = sum + psp_mul(float_at(rt, 0x08C96620u + static_cast<u32>(k) * 4u), float_at(rt, at));
            }
            put_float(rt, frame.at(0xA0u) + static_cast<u32>(row) * 4u, sum);
        }
        const s32 kind = s32_at(rt, frame.at(0x148u));
        if (kind >= 3) {
            if (kind != 3) return static_cast<u32>(wheel) & 7u;
            // The pairs accumulate upward: y[k-1] += y[k], y[k] cleared (the subtract pair is the asm's).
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
            const u32 target = word(rt, frame.at(0x144u));
            put_float(rt, target + 8u, sign == 0 ? sum : -sum);
            put_float(rt, target, sign == 0 ? head : -head);
            put_float(rt, target + 4u, sign == 0 ? second : -second);
            return static_cast<u32>(wheel) & 7u;
        }
        if (kind <= 0) {
            if (kind != 0) return static_cast<u32>(wheel) & 7u;
            float sum = 0.0f;
            for (s32 k = 0; k <= elements; ++k)
                sum = sum + float_at(rt, frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u);
            put_float(rt, word(rt, frame.at(0x144u)), sign == 0 ? sum : -sum);
            return static_cast<u32>(wheel) & 7u;
        }
        // Table index 1 or 2: the total, then the head's remainder.
        float sum = 0.0f;
        for (s32 k = 0; k <= elements; ++k)
            sum = sum + float_at(rt, frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u);
        const float head = float_at(rt, frame.at(0xA0u));
        put_float(rt, word(rt, frame.at(0x144u)), sign == 0 ? sum : -sum);
        float second = head - sum;
        for (s32 k = 1; k <= elements; ++k) second = second + float_at(rt, frame.at(0xA0u) + static_cast<u32>(k) * 4u);
        put_float(rt, word(rt, frame.at(0x144u)) + 4u, sign == 0 ? second : -second);
        return static_cast<u32>(wheel) & 7u;
    };

    for (;;) {
        // The top row carries down in base 256 into the digit words; the leftover is the value's carry.
        float carry = float_at(rt, frame.at(0xF0u) + static_cast<u32>(elements) * 4u);
        if (elements > 0) {
            for (s32 k = 0; k < elements; ++k) {
                const float quotient = static_cast<float>(gt::trunc_word(psp_mul(carry, float_at(rt, 0x08CB64E8u))));
                const float below = float_at(rt, frame.at(0xF0u) + static_cast<u32>(elements - 1 - k) * 4u);
                put(rt, frame.at(0u) + static_cast<u32>(k) * 4u,
                    static_cast<u32>(gt::trunc_word(carry + psp_mul(quotient, float_at(rt, 0x08CB64ECu)))));
                carry = quotient + below;
            }
        }
        // The value times 2^scale_bits, its whole part as the wheel position and the rest as the fraction.
        float value = call_float(rt, ctx, 0x08B6ECC4u, {static_cast<u32>(scale_bits)}, {carry});
        const float eighths = call_float(rt, ctx, 0x08B663B4u, {0u}, {psp_mul(value, float_at(rt, 0x08CB64F0u))});
        value = value + psp_mul(eighths, float_at(rt, 0x08CB64F4u));
        wheel = gt::trunc_word(value);
        float fraction = value - static_cast<float>(wheel);

        // The carry into the digit words' top, from the byte boundary (scale_bits > 0), the word itself (== 0) or the
        // fraction's half (< 0).
        s32 flag = 0;
        if (scale_bits > 0) {
            const u32 top_slot = frame.at(0u) + static_cast<u32>(elements - 1) * 4u;
            const u32 top = word(rt, top_slot);
            const u32 shift = static_cast<u32>(8 - scale_bits) & 31u;
            const u32 high = static_cast<u32>(signed_of(top) >> shift);
            const u32 rest = top - (high << shift);
            wheel += signed_of(high);
            put(rt, top_slot, rest);
            flag = signed_of(rest) >> (static_cast<u32>(7 - scale_bits) & 31u);
        } else if (scale_bits == 0) {
            flag = s32_at(rt, frame.at(0u) + static_cast<u32>(elements - 1) * 4u) >> 8;
        } else {
            flag = float_at(rt, 0x08CB64F8u) <= fraction ? 2 : 0;
        }
        s32 carry_flag = 0;
        if (flag > 0) {
            wheel += 1;
            if (elements > 0) {
                // The digits become 1 - x in base 256: the first non-zero word as 256 - x, the rest 255 - x.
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
            // The top word keeps only the bits below the byte boundary.
            if (scale_bits == 1 || scale_bits == 2) {
                const u32 slot = frame.at(0u) + static_cast<u32>(elements - 1) * 4u;
                put(rt, slot, word(rt, slot) & (scale_bits == 1 ? 0x7Fu : 0x3Fu));
            }
        }
        if (flag == 2) {
            // The fraction's complement, less 2^scale_bits when the digits carried.
            fraction = float_at(rt, 0x08CB64FCu) - fraction;
            if (carry_flag != 0)
                fraction = fraction - call_float(rt, ctx, 0x08B6ECC4u, {static_cast<u32>(scale_bits)}, {float_at(rt, 0x08CB64FCu)});
        }
        if (fraction != 0.0f) {
            // The fraction as a fixed-point value; 256 or more needs one more digit on top.
            const float scaled = call_float(rt, ctx, 0x08B6ECC4u, {static_cast<u32>(-scale_bits)}, {fraction});
            s32 exponent = scale_bits;
            if (float_at(rt, 0x08CB6500u) <= scaled) {
                const float quotient = static_cast<float>(gt::trunc_word(psp_mul(scaled, float_at(rt, 0x08CB64E8u))));
                put(rt, frame.at(0u) + static_cast<u32>(elements) * 4u,
                    static_cast<u32>(gt::trunc_word(scaled + psp_mul(quotient, float_at(rt, 0x08CB64ECu)))));
                elements += 1;
                put(rt, frame.at(0u) + static_cast<u32>(elements) * 4u, static_cast<u32>(gt::trunc_word(quotient)));
                exponent = offset;
            } else {
                put(rt, frame.at(0u) + static_cast<u32>(elements) * 4u, static_cast<u32>(gt::trunc_word(scaled)));
            }
            give(ctx, publish(exponent, flag));
            restore();
            return;
        }

        // No fraction left. A non-zero word at or above `rows` is published from the digit that holds it; otherwise the
        // array grows by the run of zero words below `rows` and the new rows are convolved from the values again.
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
            restore();
            return;
        }
        s32 added = 1;
        for (s32 probe = rows - 1; word(rt, frame.at(0u) + static_cast<u32>(probe) * 4u) == 0u; --probe) ++added;
        const s32 first_new_row = elements + 1;
        elements += added;
        s32 column = terms + first_new_row;
        // Index and values are read back from the frame.
        const u32 first_index = word(rt, frame.at(0x140u));
        const u32 source_values = word(rt, frame.at(0x14Cu));
        for (s32 row = first_new_row; row <= elements; ++row, ++column) {
            const u32 value_slot = source_values + (first_index + static_cast<u32>(row)) * 4u;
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

} // namespace st_08B0A6E0
} // namespace gt::game

GT_DECOMP(0x08B0A6E0u, gt::game::st_08B0A6E0::func_08B0A6E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B6D6B4u, gt::game::st_08B0A6E0::func_08B6D6B4, gt::ReturnKind::Word);
