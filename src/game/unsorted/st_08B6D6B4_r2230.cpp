// Structured rewrites of functions from 08B6D6B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6D6B4_r2230 {

using namespace gt::game::structured;

// Rolling-digit value (a0 = weights, a1 = out, a2 = bit, a3 = count, t0 = table index, t1 = values): convolves the count weights
// against the int values ending at bit / 8 into rows + 1 sums, carries them down in base 256, scales by 2^bit and splits off
// the wheel position and the fraction, carries the fraction back, applies 2^exponent and the series at 0x08C96620; the table
// index picks the output floats written to out. v0 = wheel position & 7.
void func_08B6D6B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 weights = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const s32 bit = signed_of(argument(ctx, 2));
    const s32 count = signed_of(argument(ctx, 3));
    const u32 table_index = argument(ctx, 4);
    const u32 values = argument(ctx, 5);
    GuestFrame frame(ctx, 0x190u);
    const Saved callers(rt, ctx, frame,
                        {{16u, 0x150u}, {17u, 0x154u}, {18u, 0x158u}, {19u, 0x15Cu}, {20u, 0x160u}, {21u, 0x164u}, {22u, 0x168u},
                         {23u, 0x16Cu}, {30u, 0x170u}, {31u, 0x174u}});
    put_float(rt, frame.at(0x180u), float_argument(ctx, 8u));  // the caller's f20, saved by the prologue
    const s32 terms = count - 1;
    const s32 rows = s32_at(rt, 0x08C9664Cu + table_index * 4u);
    const s32 columns = rows + terms;
    s32 index = bit < 3 ? 0 : (bit - 3) >> 3;
    const s32 offset = bit - index * 8;
    const s32 scale_bits = offset - 8;
    put(rt, frame.at(0x140u), static_cast<u32>(index));
    put(rt, frame.at(0x144u), out);
    put(rt, frame.at(0x148u), table_index);
    put(rt, frame.at(0x14Cu), values);
    // The float constants are read from memory at 0x08CB64E8..0x08CB6500 (1/256, -256, 0.125, -8, 0.5, 1, 256).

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
        float factor = call_float(rt, ctx, 0x08B6ECC4u, {static_cast<u32>(exponent)}, {float_at(rt, 0x08CB64FCu)});
        const float step = elements >= 0 ? float_at(rt, 0x08CB64E8u) : 0.0f;
        for (s32 k = 0; k <= elements; ++k) {
            const u32 slot = frame.at(0xF0u) + static_cast<u32>(elements - k) * 4u;
            const float digit = static_cast<float>(s32_at(rt, frame.at(0u) + static_cast<u32>(elements - k) * 4u));
            put_float(rt, slot, psp_mul(factor, digit));
            factor = psp_mul(factor, step);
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
            const u32 results = word(rt, frame.at(0x144u));
            put_float(rt, results + 8u, sign == 0 ? sum : -sum);
            put_float(rt, results, sign == 0 ? head : -head);
            put_float(rt, results + 4u, sign == 0 ? second : -second);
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
        float sum = 0.0f;
        for (s32 k = 0; k <= elements; ++k)
            sum = sum + float_at(rt, frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u);
        float second = float_at(rt, frame.at(0xA0u)) - sum;
        put_float(rt, word(rt, frame.at(0x144u)), sign == 0 ? sum : -sum);
        for (s32 k = 1; k <= elements; ++k) second = second + float_at(rt, frame.at(0xA0u) + static_cast<u32>(k) * 4u);
        put_float(rt, word(rt, frame.at(0x144u)) + 4u, sign == 0 ? second : -second);
        return static_cast<u32>(wheel) & 7u;
    };

    for (;;) {
        float carry = float_at(rt, frame.at(0xF0u) + static_cast<u32>(elements) * 4u);
        const float down = elements > 0 ? float_at(rt, 0x08CB64E8u) : 0.0f;
        const float base = elements > 0 ? float_at(rt, 0x08CB64ECu) : 0.0f;
        for (s32 k = 0; k < elements; ++k) {
            const float high = static_cast<float>(gt::trunc_word(psp_mul(carry, down)));
            const float below = float_at(rt, frame.at(0xF0u) + static_cast<u32>(elements - 1 - k) * 4u);
            put(rt, frame.at(0u) + static_cast<u32>(k) * 4u,
                static_cast<u32>(gt::trunc_word(carry + psp_mul(high, base))));
            carry = high + below;
        }
        float value = call_float(rt, ctx, 0x08B6ECC4u, {static_cast<u32>(scale_bits)}, {carry});
        const float eighths = call_float(rt, ctx, 0x08B663B4u, {0u}, {psp_mul(value, float_at(rt, 0x08CB64F0u))});
        value = value + psp_mul(eighths, float_at(rt, 0x08CB64F4u));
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
            flag = float_at(rt, 0x08CB64F8u) <= fraction ? 2 : 0;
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
            const float one = float_at(rt, 0x08CB64FCu);
            fraction = one - fraction;
            if (carry_flag != 0)
                fraction = fraction - call_float(rt, ctx, 0x08B6ECC4u, {static_cast<u32>(scale_bits)}, {one});
        }
        if (fraction != 0.0f) {
            const float scaled = call_float(rt, ctx, 0x08B6ECC4u, {static_cast<u32>(-scale_bits)}, {fraction});
            s32 exponent = scale_bits;
            if (float_at(rt, 0x08CB6500u) <= scaled) {
                const float high = static_cast<float>(gt::trunc_word(psp_mul(scaled, float_at(rt, 0x08CB64E8u))));
                const float base = float_at(rt, 0x08CB64ECu);
                put(rt, frame.at(0u) + static_cast<u32>(elements) * 4u,
                    static_cast<u32>(gt::trunc_word(scaled + psp_mul(high, base))));
                elements += 1;
                put(rt, frame.at(0u) + static_cast<u32>(elements) * 4u, static_cast<u32>(gt::trunc_word(high)));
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
        const s32 base_index = s32_at(rt, frame.at(0x140u));
        const u32 table = word(rt, frame.at(0x14Cu));
        for (s32 row = first_new_row; row <= elements; ++row, ++column) {
            const u32 value_slot = table + static_cast<u32>(base_index + row) * 4u;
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

// Copies each non-null, different field of the holder's block table (306 entries, sizes in the byte table 0x08D72BB4)
// into the scene's. a0 = scene, a1 = holder. If the holder's +0x74 is null, it is set up first (unless the kind byte is
// not 4, in which case 0x08B77B04 is called and 4 returned). Returns 0 if the scene's +0x74 is set, else
// *holder+0x74 - scene+0x4CC + holder+0x4E4.
void func_08B73D9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 scene = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 sizes = 0x08D72BB4u;
    const u32 sizes_end = 0x08D72CE6u;
    if (word(rt, holder + 0x74u) == 0u) {
        if (u8_at(rt, sizes + 0x1Du) != 4u) {
            call(rt, ctx, 0x08B77B04u, {word(rt, holder + 0x4CCu)});
            give(ctx, 4u);
            return;
        }
        put(rt, frame.at(0u), word(rt, holder + 0x4CCu));
        put(rt, holder + 0x74u, frame.at(0u));
    }
    u32 target = scene;
    u32 source = holder;
    for (u32 size = sizes; size != sizes_end; ++size) {
        const u32 from = word(rt, source);
        const u32 to = word(rt, target);
        if (from != 0u && to != 0u && to != from) call(rt, ctx, guest::memcpy, {to, from, u8_at(rt, size)});
        target += 4u;
        source += 4u;
    }
    if (word(rt, scene + 0x74u) != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 field = word(rt, holder + 0x74u);
    if (u8_at(rt, sizes + 0x1Du) != 4u) {
        call(rt, ctx, 0x08B77B04u, {field});
        give(ctx, 4u);
        return;
    }
    give(ctx, word(rt, field) - word(rt, scene + 0x4CCu) + word(rt, holder + 0x4E4u));
}

} // namespace st_08B6D6B4_r2230
} // namespace gt::game

GT_DECOMP(0x08B6D6B4u, gt::game::st_08B6D6B4_r2230::func_08B6D6B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B73D9Cu, gt::game::st_08B6D6B4_r2230::func_08B73D9C, gt::ReturnKind::Word);
