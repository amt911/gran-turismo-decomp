// Structured rewrites of functions from 08B7CABC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7CABC {

using namespace gt::game::structured;

namespace {

struct DoubleWords_zr923 {
    u32 low;
    u32 high;
};
// A software double operation: both operands and the result as (low, high) word pairs.
static DoubleWords_zr923 double_call_zr923(Runtime &rt, AllegrexContext &ctx, u32 function, u32 left_low, u32 left_high,
                                           u32 right_low, u32 right_high) {
    const auto result = call_full(rt, ctx, function, {left_low, left_high, right_low, right_high});
    return {result.v0, result.v1};
}

} // namespace

// strtod: a0 is the reentrancy structure, a1 the text, a2 where to store the end of the number (or null). The double is
// returned in v0:v1; an out of range value sets ERANGE (0x22) in the structure.
void func_08B7CABC(Runtime &rt, AllegrexContext &ctx) {
    const u32 reent = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 end_pointer = argument(ctx, 2);
    GuestFrame frame(ctx, 0x80u);
    Saved saved(rt, ctx, frame,
                {{16u, 0x50u}, {17u, 0x54u}, {18u, 0x58u}, {19u, 0x5Cu}, {20u, 0x60u},
                 {21u, 0x64u}, {22u, 0x68u}, {23u, 0x6Cu}, {30u, 0x70u}, {31u, 0x74u}});
    const u32 cursor_slot = frame.at(0x2Cu);
    const u32 exponent_slot = frame.at(0x30u);
    const u32 sign_slot = frame.at(0x34u);
    const u32 original_slot = frame.at(0x20u);
    const u32 copy_slot = frame.at(0x44u);
    const u32 scratch_low = frame.at(0u), scratch_high = frame.at(4u);
    const u32 reent_16 = frame.at(0x10u), reent_20 = frame.at(0x14u);
    const u32 delta_slot = frame.at(0x18u), bs_slot = frame.at(0x1Cu), bd_slot = frame.at(0x24u), bb_slot = frame.at(0x28u);
    const auto load_value = [&]() -> DoubleWords_zr923 { return {word(rt, frame.at(0x38u)), word(rt, frame.at(0x3Cu))}; };
    const auto store_value = [&](DoubleWords_zr923 value) {
        put(rt, frame.at(0x38u), value.low);
        put(rt, frame.at(0x3Cu), value.high);
    };
    const auto store_cursor = [&](u32 value) { put(rt, cursor_slot, value); };
    const auto add_value = [&](u32 left_low, u32 left_high, u32 right_low, u32 right_high) {
        store_value(double_call_zr923(rt, ctx, 0x08B71328u, left_low, left_high, right_low, right_high));
    };
    const auto multiply_value = [&](u32 left_low, u32 left_high, u32 right_low, u32 right_high) {
        store_value(double_call_zr923(rt, ctx, 0x08B71394u, left_low, left_high, right_low, right_high));
    };
    const auto divide_value = [&](u32 left_low, u32 left_high, u32 right_low, u32 right_high) {
        store_value(double_call_zr923(rt, ctx, 0x08B71720u, left_low, left_high, right_low, right_high));
    };
    const auto itod = [&](u32 value) -> DoubleWords_zr923 {
        call(rt, ctx, 0x08B71CE0u, {value});
        DoubleWords_zr923 result{given(ctx), given_high(ctx)};
        if (signed_of(value) < 0) result = double_call_zr923(rt, ctx, 0x08B71328u, result.low, result.high,
                                                             word(rt, 0x08CB6950u), word(rt, 0x08CB6954u));
        return result;
    };
    // The tables hold (low, high) double pairs; index 0 is at the table address.
    const auto table_low = [&](u32 table, u32 index) { return word(rt, table + index * 8u); };
    const auto table_high = [&](u32 table, u32 index) { return word(rt, table + index * 8u + 4u); };
    const auto compare = [&](u32 function, DoubleWords_zr923 left, DoubleWords_zr923 right) {
        return signed_of(call(rt, ctx, function, {left.low, left.high, right.low, right.high}));
    };
    const auto constant = [&](u32 pair) -> DoubleWords_zr923 { return {word(rt, pair), word(rt, pair + 4u)}; };
    // Every way out: the end of the number goes to the end pointer and the sign is applied, also to zero.
    const auto finish = [&]() {
        const u32 target = word(rt, frame.at(0x40u));
        if (target != 0u) put(rt, target, word(rt, cursor_slot));
        const bool negative = word(rt, sign_slot) != 0u;
        const DoubleWords_zr923 result = load_value();
        give_pair(ctx, result.low, negative ? result.high ^ 0x80000000u : result.high);
    };
    const auto nothing_read = [&]() {
        store_cursor(text);
        finish();
    };
    put(rt, frame.at(0x40u), end_pointer);
    store_value({0u, 0u});
    store_cursor(text);
    u32 cursor = text;

    // Leading blanks, then at most one sign.
    for (;;) {
        const s32 letter = s8_at(rt, cursor);
        if (letter == 0) {
            store_cursor(text);
            put(rt, sign_slot, 0u);
            finish();
            return;
        }
        if ((letter >= 9 && letter <= 13) || letter == ' ') {
            ++cursor;
            store_cursor(cursor);
            continue;
        }
        if (letter == '+' || letter == '-') {
            put(rt, sign_slot, letter == '-' ? 1u : 0u);
            ++cursor;
            store_cursor(cursor);
            if (u8_at(rt, cursor) == 0u) {
                nothing_read();
                return;
            }
        } else {
            put(rt, sign_slot, 0u);
        }
        break;
    }

    u32 leading_zero = 0u;
    if (s8_at(rt, cursor) == '0') {
        do {
            ++cursor;
            store_cursor(cursor);
        } while (s8_at(rt, cursor) == '0');
        if (s8_at(rt, cursor) == 0) {
            finish();
            return;
        }
        leading_zero = 1u;
    }

    // The first 9 significant digits and the next 7 are kept as two integers.
    u32 head = 0u, tail = 0u;
    s32 digits = 0;
    const auto add_digit = [&](u32 digit) {
        if (digits < 9) head = head * 10u + digit;
        else if (digits < 16) tail = tail * 10u + digit;
        ++digits;
    };

    u32 scan = cursor;
    s32 letter = s8_at(rt, scan);
    while (letter >= '0' && letter <= '9') {
        add_digit(static_cast<u32>(letter - '0'));
        letter = s8_at(rt, ++scan);
    }
    const s32 integer_digits = digits;
    u32 digits_start = cursor;
    u32 zeros = 0u;
    u32 fraction_digits = 0u;
    if (letter == '.') {
        letter = s8_at(rt, ++scan);
        if (integer_digits == 0) {
            while (letter == '0') {
                ++zeros;
                letter = s8_at(rt, ++scan);
            }
            if (letter >= '1' && letter <= '9') {
                // Zeros ahead of the first significant digit only move the point.
                fraction_digits = zeros;
                zeros = 0u;
                digits_start = scan;
            }
        }
        while (letter >= '0' && letter <= '9') {
            const u32 digit = static_cast<u32>(letter - '0');
            ++zeros;
            if (digit != 0u) {
                fraction_digits += zeros;
                for (u32 i = 1u; i < zeros; ++i) add_digit(0u);
                add_digit(digit);
                zeros = 0u;
            }
            letter = s8_at(rt, ++scan);
        }
    }

    s32 parsed_exponent = 0;
    if (letter == 'e' || letter == 'E') {
        if (digits == 0 && zeros == 0u && leading_zero == 0u) {
            nothing_read();
            return;
        }
        s32 next = s8_at(rt, scan + 1u);
        u32 first = scan + 1u;
        bool negative_exponent = false;
        if (next == '+' || next == '-') {
            negative_exponent = next == '-';
            next = s8_at(rt, scan + 2u);
            first = scan + 2u;
        }
        if (static_cast<u32>(next - '0') < 10u) {
            while (s8_at(rt, first) == '0') ++first;
            const s32 lead = s8_at(rt, first);
            if (lead >= '1' && lead <= '9') {
                s32 figure = s8_at(rt, first + 1u);
                cursor = first + 1u;
                store_cursor(cursor);
                u32 number = static_cast<u32>(lead - '0');
                while (figure >= '0' && figure <= '9') {
                    number = number * 10u + static_cast<u32>(figure - '0');
                    ++cursor;
                    store_cursor(cursor);
                    figure = s8_at(rt, cursor);
                }
                if (!(signed_of(cursor - first) < 9)) number = 0x98967Fu;
                parsed_exponent = signed_of(negative_exponent ? 0u - number : number);
            } else {
                cursor = first;
                store_cursor(cursor);
            }
        } else {
            cursor = scan;
            store_cursor(cursor);
        }
    } else {
        cursor = scan;
        store_cursor(cursor);
    }

    if (digits == 0) {
        if (zeros == 0u && leading_zero == 0u) store_cursor(text);
        finish();
        return;
    }

    put(rt, exponent_slot, static_cast<u32>(parsed_exponent) - fraction_digits);
    const s32 all_digits = integer_digits != 0 ? integer_digits : digits;
    const s32 kept = digits < 16 ? digits : 16;
    const DoubleWords_zr923 leading = itod(head);
    store_value(leading);
    if (!(kept < 10)) {
        const DoubleWords_zr923 shifted = double_call_zr923(rt, ctx, 0x08B71394u, leading.low, leading.high,
                                                            table_low(0x08C97640u, static_cast<u32>(kept - 9)),
                                                            table_high(0x08C97640u, static_cast<u32>(kept - 9)));
        const DoubleWords_zr923 rest = itod(tail);
        add_value(shifted.low, shifted.high, rest.low, rest.high);
    }

    // Few digits and a small exponent: one or two exact operations.
    if (digits < 16) {
        const s32 exponent = s32_at(rt, exponent_slot);
        if (exponent == 0) {
            finish();
            return;
        }
        if (exponent > 0) {
            if (exponent < 23) {
                const u32 index = static_cast<u32>(exponent);
                const DoubleWords_zr923 value = load_value();
                multiply_value(table_low(0x08C97640u, index), table_high(0x08C97640u, index), value.low, value.high);
                finish();
                return;
            }
            const s32 spare = 15 - digits;
            if (!(spare + 22 < s32_at(rt, exponent_slot))) {
                const DoubleWords_zr923 value = load_value();
                const DoubleWords_zr923 widened = double_call_zr923(rt, ctx, 0x08B71394u,
                                                                    table_low(0x08C97640u, static_cast<u32>(spare)),
                                                                    table_high(0x08C97640u, static_cast<u32>(spare)),
                                                                    value.low, value.high);
                const u32 remaining = static_cast<u32>(s32_at(rt, exponent_slot) - spare);
                multiply_value(widened.low, widened.high, table_low(0x08C97640u, remaining),
                               table_high(0x08C97640u, remaining));
                finish();
                return;
            }
        } else if (!(exponent < -22)) {
            const u32 index = static_cast<u32>(-exponent);
            const DoubleWords_zr923 value = load_value();
            divide_value(value.low, value.high, table_low(0x08C97640u, index), table_high(0x08C97640u, index));
            finish();
            return;
        }
    }

    // Otherwise scale by the powers of ten, then correct the estimate.
    const s32 scale = signed_of(static_cast<u32>(s32_at(rt, exponent_slot)) + static_cast<u32>(digits - kept));
    if (scale > 0) {
        if ((scale & 15) != 0) {
            const u32 index = static_cast<u32>(scale & 15);
            const DoubleWords_zr923 value = load_value();
            multiply_value(table_low(0x08C97640u, index), table_high(0x08C97640u, index), value.low, value.high);
        }
        const s32 sixteens = scale & ~15;
        if (sixteens != 0) {
            if (!(sixteens < 0x135)) {
                put(rt, original_slot, 0u);
                store_value(constant(0x08C96690u));
                put(rt, reent, 0x22u);
                finish();
                return;
            }
            s32 bits = sixteens >> 4;
            u32 index = 0u;
            if (bits >= 2) {
                DoubleWords_zr923 product = load_value();
                for (; bits >= 2; bits >>= 1, ++index) {
                    if ((bits & 1) != 0) {
                        product = double_call_zr923(rt, ctx, 0x08B71394u, product.low, product.high,
                                                    table_low(0x08C97618u, index), table_high(0x08C97618u, index));
                    }
                }
                store_value(product);
            }
            put(rt, frame.at(0x3Cu), load_value().high + 0xFCB00000u);
            const DoubleWords_zr923 value = load_value();
            multiply_value(table_low(0x08C97618u, index), table_high(0x08C97618u, index), value.low, value.high);
            const u32 high = load_value().high;
            const u32 binary_range = high & 0x7FF00000u;
            if (0x7CA00000u < binary_range) {
                put(rt, original_slot, 0u);
                store_value(constant(0x08C96690u));
                put(rt, reent, 0x22u);
                finish();
                return;
            }
            if (0x7C900000u < binary_range) {
                put(rt, frame.at(0x3Cu), 0x7FEFFFFFu);
                put(rt, frame.at(0x38u), 0xFFFFFFFFu);
            } else {
                put(rt, frame.at(0x3Cu), high + 0x03500000u);
            }
        }
    } else if (scale < 0) {
        const s32 down = signed_of(0u - static_cast<u32>(scale));
        if ((down & 15) != 0) {
            const u32 index = static_cast<u32>(down & 15);
            const DoubleWords_zr923 value = load_value();
            divide_value(value.low, value.high, table_low(0x08C97640u, index), table_high(0x08C97640u, index));
        }
        const s32 sixteens = down & ~15;
        if (sixteens != 0) {
            s32 bits = sixteens >> 4;
            if (!(bits < 0x20)) {
                put(rt, original_slot, 0u);
                store_value({0u, 0u});
                put(rt, reent, 0x22u);
                finish();
                return;
            }
            u32 index = 0u;
            if (bits >= 2) {
                DoubleWords_zr923 product = load_value();
                for (; bits >= 2; bits >>= 1, ++index) {
                    if ((bits & 1) != 0) {
                        product = double_call_zr923(rt, ctx, 0x08B71394u, product.low, product.high,
                                                    table_low(0x08C975F0u, index), table_high(0x08C975F0u, index));
                    }
                }
                store_value(product);
            }
            const DoubleWords_zr923 before = load_value();
            const DoubleWords_zr923 tiny{table_low(0x08C975F0u, index), table_high(0x08C975F0u, index)};
            DoubleWords_zr923 result = double_call_zr923(rt, ctx, 0x08B71394u, before.low, before.high, tiny.low, tiny.high);
            store_value(result);
            if (compare(0x08B71A08u, result, {0u, 0u}) == 0) {
                // Rounded to zero: try again with twice the value.
                const DoubleWords_zr923 twice = double_call_zr923(rt, ctx, 0x08B71328u, before.low, before.high,
                                                                  before.low, before.high);
                result = double_call_zr923(rt, ctx, 0x08B71394u, tiny.low, tiny.high, twice.low, twice.high);
                store_value(result);
                const s32 nonzero = compare(0x08B71A08u, result, {0u, 0u});
                // The smallest double, still to be corrected.
                store_value({1u, 0u});
                if (nonzero == 0) {
                    store_value({0u, 0u});
                    put(rt, original_slot, 0u);
                    put(rt, reent, 0x22u);
                    finish();
                    return;
                }
            }
        }
    }

    const u32 original = call(rt, ctx, 0x08B81488u,
                              {reent, digits_start, static_cast<u32>(all_digits), static_cast<u32>(digits), head});
    put(rt, original_slot, original);
    put(rt, copy_slot, original + 0xCu);

    // The correction. `bb` is the value's bignum, `bs` the unit of its last place (also the one the value is compared
    // with), `delta` the difference of the value's bignum and `bs`. A path that decides the value frees the bignums and
    // finishes; a retry frees the four working bignums and goes back to the split.
    const auto release_four = [&]() {
        call(rt, ctx, 0x08B82318u, {reent, word(rt, bb_slot)});
        call(rt, ctx, 0x08B82318u, {reent, word(rt, bd_slot)});
        call(rt, ctx, 0x08B82318u, {reent, word(rt, bs_slot)});
        call(rt, ctx, 0x08B82318u, {reent, word(rt, delta_slot)});
    };
    const auto release_five = [&]() {
        call(rt, ctx, 0x08B82318u, {reent, word(rt, bb_slot)});
        call(rt, ctx, 0x08B82318u, {reent, word(rt, bd_slot)});
        call(rt, ctx, 0x08B82318u, {reent, word(rt, bs_slot)});
        call(rt, ctx, 0x08B82318u, {reent, word(rt, original_slot)});
        call(rt, ctx, 0x08B82318u, {reent, word(rt, delta_slot)});
    };
    // Round the adjusted value: the adjustment is truncated to whole units and compared with the value.
    const auto finish_round = [&](DoubleWords_zr923 scaled, DoubleWords_zr923 adjustment, u32 delta_sign) -> bool {
        call(rt, ctx, 0x08B71DC8u, {adjustment.low, adjustment.high});
        call(rt, ctx, 0x08B71CE0u, {given(ctx)});
        const DoubleWords_zr923 rounded = double_call_zr923(rt, ctx, 0x08B712B0u, adjustment.low, adjustment.high,
                                                            given(ctx), given_high(ctx));
        if (delta_sign == 0u && load_value().low == 0u && (scaled.high & 0xFFFFFu) == 0u) {
            if (compare(0x08B71BD0u, rounded, constant(0x08CB6990u)) >= 0) return true;
            release_five();
            finish();
            return false;
        }
        if (compare(0x08B71BD0u, rounded, constant(0x08CB6980u)) < 0) {
            release_five();
            finish();
            return false;
        }
        if (compare(0x08B71A90u, rounded, constant(0x08CB6988u)) > 0) {
            release_five();
            finish();
            return false;
        }
        return true;
    };
    for (;;) {
        const DoubleWords_zr923 value = load_value();
        // Copy the estimate's bignum and split the value into a bignum; `bs` is one unit of its last place.
        put(rt, reent_16, value.low);
        put(rt, reent_20, value.high);
        const u32 allocated =
            call(rt, ctx, 0x08B82260u, {reent, word(rt, word(rt, original_slot) + 4u), value.low, value.high});
        const u32 original_again = word(rt, original_slot);
        const u32 copy_again = word(rt, copy_slot);
        put(rt, bd_slot, allocated);
        call(rt, ctx, guest::memcpy, {allocated + 0xCu, copy_again,
                                      word(rt, original_again + 0x10u) * 4u + 8u, original_again});
        const u32 split = call(rt, ctx, 0x08B81F40u, {reent, 0u, word(rt, reent_16), word(rt, reent_20),
                                                      scratch_low, scratch_high});
        put(rt, bb_slot, split);
        const u32 bs = call(rt, ctx, 0x08B815FCu, {reent, 1u});
        put(rt, bs_slot, bs);
        const s32 exponent = s32_at(rt, exponent_slot);
        const s32 binary_exponent = signed_of(word(rt, scratch_low));
        const u32 binary_digits = word(rt, scratch_high);
        // All of this wraps as 32-bit arithmetic; only the comparisons are signed.
        const u32 power = static_cast<u32>(exponent);
        const u32 binary = static_cast<u32>(binary_exponent);
        const s32 exp_neg = exponent < 0 ? signed_of(0u - power) : 0;
        const s32 exp_pos = exponent > 0 ? exponent : 0;
        const u32 exp_minus = static_cast<u32>(exp_pos) + (binary_exponent < 0 ? 0u - binary : 0u);
        const u32 exp_plus = static_cast<u32>(exp_neg) + (binary_exponent < 0 ? 0u : binary);
        u32 jj = binary + 0x433u;
        if (!(signed_of(binary + binary_digits - 1u) < -0x3FE)) jj = 0x36u - binary_digits;
        s32 scaled_bd = signed_of(jj + exp_minus);
        s32 scaled_bb = signed_of(jj + exp_plus);
        s32 remaining = signed_of(exp_plus);
        s32 common = scaled_bb < scaled_bd ? scaled_bb : scaled_bd;
        if (common > signed_of(exp_plus)) common = signed_of(exp_plus);
        if (common > 0) {
            const u32 shared = static_cast<u32>(common);
            remaining = signed_of(exp_plus - shared);
            scaled_bb = signed_of(static_cast<u32>(scaled_bb) - shared);
            scaled_bd = signed_of(static_cast<u32>(scaled_bd) - shared);
        }
        if (exp_neg > 0) {
            const u32 pow = call(rt, ctx, 0x08B81874u, {reent, word(rt, bs_slot), static_cast<u32>(exp_neg)});
            const u32 factor = word(rt, bb_slot);
            put(rt, bs_slot, pow);
            call(rt, ctx, 0x08B81630u, {reent, pow, factor});
            const u32 product = given(ctx);
            call(rt, ctx, 0x08B82318u, {reent, word(rt, bb_slot)});
            put(rt, bb_slot, product);
        }
        if (scaled_bb > 0) put(rt, bb_slot, call(rt, ctx, 0x08B819B4u, {reent, word(rt, bb_slot), static_cast<u32>(scaled_bb)}));
        if (exp_pos > 0) put(rt, bd_slot, call(rt, ctx, 0x08B81874u, {reent, word(rt, bd_slot), static_cast<u32>(exp_pos)}));
        if (scaled_bd > 0) put(rt, bd_slot, call(rt, ctx, 0x08B819B4u, {reent, word(rt, bd_slot), static_cast<u32>(scaled_bd)}));
        if (remaining > 0) put(rt, bs_slot, call(rt, ctx, 0x08B819B4u, {reent, word(rt, bs_slot), static_cast<u32>(remaining)}));
        const u32 delta = call(rt, ctx, 0x08B81B70u, {reent, word(rt, bb_slot), word(rt, bd_slot)});
        const u32 delta_sign = word(rt, delta + 0xCu);
        put(rt, delta + 0xCu, 0u);
        put(rt, delta_slot, delta);
        const s32 relation = signed_of(call(rt, ctx, 0x08B81B0Cu, {delta, word(rt, bs_slot)}));
        const DoubleWords_zr923 current = load_value();
        if (relation < 0) {
            if (delta_sign == 0u && current.low == 0u && (current.high & 0xFFFFFu) == 0u) {
                call(rt, ctx, 0x08B819B4u, {reent, word(rt, delta_slot), 1u});
                const u32 doubled = given(ctx);
                put(rt, delta_slot, doubled);
                if (signed_of(call(rt, ctx, 0x08B81B0Cu, {doubled, word(rt, bs_slot)})) > 0) {
                    put(rt, frame.at(0x3Cu), ((load_value().high & 0x7FF00000u) + 0xFFF00000u) | 0xFFFFFu);
                    put(rt, frame.at(0x38u), 0xFFFFFFFFu);
                }
            }
            release_five();
            finish();
            return;
        }
        if (relation == 0) {
            if (delta_sign == 0u) {
                if ((current.high & 0xFFFFFu) == 0u && current.low == 0u) {
                    put(rt, frame.at(0x3Cu), ((current.high & 0x7FF00000u) + 0xFFF00000u) | 0xFFFFFu);
                    put(rt, frame.at(0x38u), 0xFFFFFFFFu);
                } else if ((current.low & 1u) != 0u) {
                    call(rt, ctx, 0x08B81D1Cu, {word(rt, reent_16), word(rt, reent_20)});
                    const DoubleWords_zr923 unit{given(ctx), given_high(ctx)};
                    store_value(double_call_zr923(rt, ctx, 0x08B712B0u, word(rt, reent_16), word(rt, reent_20),
                                                  unit.low, unit.high));
                    if (compare(0x08B71A08u, load_value(), {0u, 0u}) == 0) {
                        store_value({0u, 0u});
                        put(rt, reent, 0x22u);
                        if (word(rt, original_slot) != 0u) release_five();
                        finish();
                        return;
                    }
                }
            } else {
                if ((current.high & 0xFFFFFu) == 0xFFFFFu && current.low == 0xFFFFFFFFu) {
                    put(rt, frame.at(0x3Cu), (current.high & 0x7FF00000u) + 0x00100000u);
                    put(rt, frame.at(0x38u), 0u);
                } else if ((current.low & 1u) != 0u) {
                    call(rt, ctx, 0x08B81D1Cu, {word(rt, reent_16), word(rt, reent_20)});
                    const DoubleWords_zr923 unit{given(ctx), given_high(ctx)};
                    store_value(double_call_zr923(rt, ctx, 0x08B71328u, unit.low, unit.high,
                                                  word(rt, reent_16), word(rt, reent_20)));
                }
            }
            release_five();
            finish();
            return;
        }
        // `delta` is above `bs`: correct by half the ratio (a quarter when the value is a power of two).
        call(rt, ctx, 0x08B820E0u, {word(rt, delta_slot), word(rt, bs_slot)});
        const DoubleWords_zr923 ratio{given(ctx), given_high(ctx)};
        DoubleWords_zr923 adjustment{0u, 0u}, step{0u, 0u};
        if (compare(0x08B71C58u, ratio, constant(0x08CB6958u)) <= 0) {
            if (delta_sign == 0u) {
                if (load_value().low == 0u && (load_value().high & 0xFFFFFu) == 0u) {
                    if (compare(0x08B71BD0u, ratio, constant(0x08CB6960u)) < 0) {
                        step = constant(0x08CB6970u);
                        adjustment = constant(0x08CB6968u);
                    } else {
                        const DoubleWords_zr923 half = constant(0x08CB6968u);
                        adjustment = double_call_zr923(rt, ctx, 0x08B71394u, ratio.low, ratio.high, half.low, half.high);
                        step = {adjustment.low, adjustment.high ^ 0x80000000u};
                    }
                } else if (load_value().low == 1u && load_value().high == 0u) {
                    // The smallest subnormal: nothing to add.
                    store_value({0u, 0u});
                    put(rt, reent, 0x22u);
                    release_five();
                    finish();
                    return;
                } else {
                    step = constant(0x08CB6978u);
                    adjustment = constant(0x08CB6960u);
                }
            } else {
                step = constant(0x08CB6960u);
                adjustment = constant(0x08CB6960u);
            }
        } else {
            const DoubleWords_zr923 half = constant(0x08CB6968u);
            adjustment = double_call_zr923(rt, ctx, 0x08B71394u, ratio.low, ratio.high, half.low, half.high);
            step = adjustment;
            if (delta_sign == 0u) step.high ^= 0x80000000u;
        }
        const u32 scaled_exponent = load_value().high & 0x7FF00000u;
        if (scaled_exponent == 0x7FE00000u) {
            // At the top of the binade: scale the value down one binade first.
            put(rt, frame.at(0x3Cu), load_value().high + 0xFCB00000u);
            const DoubleWords_zr923 scaled = load_value();
            call(rt, ctx, 0x08B81D1Cu, {scaled.low, scaled.high});
            const DoubleWords_zr923 unit{given(ctx), given_high(ctx)};
            const DoubleWords_zr923 product = double_call_zr923(rt, ctx, 0x08B71394u, step.low, step.high,
                                                                unit.low, unit.high);
            const DoubleWords_zr923 adjusted = double_call_zr923(rt, ctx, 0x08B71328u, scaled.low, scaled.high,
                                                                 product.low, product.high);
            store_value(adjusted);
            const u32 range = adjusted.high & 0x7FF00000u;
            if (0x7C9FFFFFu < range) {
                if (word(rt, reent_16) == 0xFFFFFFFFu && word(rt, reent_20) == 0x7FEFFFFFu) {
                    store_value(constant(0x08C96690u));
                    put(rt, reent, 0x22u);
                    if (word(rt, original_slot) != 0u) release_five();
                    finish();
                    return;
                }
                put(rt, frame.at(0x38u), 0xFFFFFFFFu);
                put(rt, frame.at(0x3Cu), word(rt, 0x08CB65CCu));
                release_four();
                continue;
            }
            put(rt, frame.at(0x3Cu), adjusted.high + 0x03500000u);
            const DoubleWords_zr923 rescaled = load_value();
            if (scaled_exponent != (rescaled.high & 0x7FF00000u)) {
                release_four();
                continue;
            }
            if (!finish_round(rescaled, adjustment, delta_sign)) return;
            release_four();
            continue;
        }
        if (!(0x03400000u < scaled_exponent) && compare(0x08B71B30u, adjustment, constant(0x08CB6960u)) >= 0) {
            // Small exponent and a tiny adjustment: round the adjustment to a whole number of units first.
            const DoubleWords_zr923 half = constant(0x08CB6968u);
            const DoubleWords_zr923 whole = double_call_zr923(rt, ctx, 0x08B71328u, adjustment.low, adjustment.high,
                                                              half.low, half.high);
            call(rt, ctx, 0x08B71DC8u, {whole.low, whole.high});
            call(rt, ctx, 0x08B71CE0u, {given(ctx)});
            step = {given(ctx), given_high(ctx)};
            if (delta_sign == 0u) step.high ^= 0x80000000u;
        }
        // Add `step` units of the last place; a carry into the next binade goes back to the split.
        call(rt, ctx, 0x08B81D1Cu, {word(rt, reent_16), word(rt, reent_20)});
        const DoubleWords_zr923 unit{given(ctx), given_high(ctx)};
        const DoubleWords_zr923 product = double_call_zr923(rt, ctx, 0x08B71394u, step.low, step.high,
                                                            unit.low, unit.high);
        const DoubleWords_zr923 adjusted = double_call_zr923(rt, ctx, 0x08B71328u, product.low, product.high,
                                                             word(rt, reent_16), word(rt, reent_20));
        store_value(adjusted);
        if (scaled_exponent != (adjusted.high & 0x7FF00000u)) {
            release_four();
            continue;
        }
        if (!finish_round(adjusted, adjustment, delta_sign)) return;
        release_four();
    }
}

} // namespace st_08B7CABC
} // namespace gt::game

GT_DECOMP(0x08B7CABCu, gt::game::st_08B7CABC::func_08B7CABC, gt::ReturnKind::DoubleWord);
