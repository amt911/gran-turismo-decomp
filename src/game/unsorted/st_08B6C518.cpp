// Structured rewrites of functions from 08B6C518 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6C518 {

using namespace gt::game::structured;

namespace {

static u64 load_double_zr918(Runtime &rt, u32 address) {
    const u32 low = word(rt, address);
    const u32 high = word(rt, address + 4u);
    return static_cast<u64>(high) << 32 | low;
}
static void store_double_zr918(Runtime &rt, u32 address, u64 value) {
    put(rt, address, static_cast<u32>(value));
    put(rt, address + 4u, static_cast<u32>(value >> 32));
}

} // namespace

// fdlibm __kernel_rem_pio2(x, y, e0, nx, prec, two_over_pi): reduces the nx 24-bit pieces x[] (doubles, exponent e0) by pi/2,
// writes the remainder to y[] (1 to 3 doubles, by prec) and returns the quadrant n & 7.
void func_08B6C518(Runtime &rt, AllegrexContext &ctx) {
    const u32 x_table = argument(ctx, 0);
    const u32 y_table = argument(ctx, 1);
    const s32 input_exponent = signed_of(argument(ctx, 2));
    const s32 input_count = signed_of(argument(ctx, 3));
    const s32 input_precision = signed_of(argument(ctx, 4));
    const u32 two_over_pi = argument(ctx, 5);
    GuestFrame frame(ctx, 0x2B0u);
    const SavedAndReloaded callers(rt, ctx, frame,
                                   {{31u, 0x2A4u}, {30u, 0x2A0u}, {23u, 0x29Cu}, {22u, 0x298u}, {21u, 0x294u}, {20u, 0x290u},
                                    {19u, 0x28Cu}, {18u, 0x288u}, {17u, 0x284u}, {16u, 0x280u}});

    // The arrays and variables stay in the frame: with a wild jk or jz the arrays run over the variables.
    const u32 iq = frame.at(0u);
    const u32 f = frame.at(0x50u);
    const u32 fq = frame.at(0xF0u);
    const u32 q = frame.at(0x190u);
    const u32 q0_slot = frame.at(0x230u);
    const u32 index_slot = frame.at(0x234u);
    const u32 counter_slot = frame.at(0x238u);
    const u32 upper_slot = frame.at(0x23Cu);
    const u32 half_slot = frame.at(0x240u);
    const u32 scale_exponent_slot = frame.at(0x244u);
    const u32 quadrant_slot = frame.at(0x248u);
    const u32 jk_slot = frame.at(0x24Cu);
    const u32 jv_slot = frame.at(0x250u);
    const u32 jx_slot = frame.at(0x254u);
    const u32 jz_slot = frame.at(0x258u);
    const u32 x_slot = frame.at(0x25Cu);
    const u32 y_slot = frame.at(0x260u);
    const u32 precision_slot = frame.at(0x264u);
    const u32 table_slot = frame.at(0x268u);
    const u32 distance_slot = frame.at(0x26Cu);
    const u32 step_slot = frame.at(0x270u);
    const u32 last_slot = frame.at(0x274u);

    const auto at4 = [](u32 base, s32 index) { return base + static_cast<u32>(index) * 4u; };
    const auto at8 = [](u32 base, s32 index) { return base + static_cast<u32>(index) * 8u; };
    const auto get = [&](u32 address) { return s32_at(rt, address); };
    const auto set = [&](u32 address, s32 value) { put(rt, address, static_cast<u32>(value)); };
    const auto binary = [&](u32 function, u64 left, u64 right) {
        return call_wide(rt, ctx, function,
                         {static_cast<u32>(left), static_cast<u32>(left >> 32), static_cast<u32>(right),
                          static_cast<u32>(right >> 32)});
    };
    const auto add = [&](u64 left, u64 right) { return binary(0x08B71328u, left, right); };
    const auto subtract = [&](u64 left, u64 right) { return binary(0x08B712B0u, left, right); };
    const auto multiply = [&](u64 left, u64 right) { return binary(0x08B71394u, left, right); };
    const auto compare = [&](u32 function, u64 left, u64 right) { return signed_of(static_cast<u32>(binary(function, left, right))); };
    const auto to_double = [&](u32 value) { return call_wide(rt, ctx, 0x08B71CE0u, {value}); };
    const auto to_int = [&](u64 value) {
        return signed_of(call(rt, ctx, 0x08B71DC8u, {static_cast<u32>(value), static_cast<u32>(value >> 32)}));
    };
    const auto scale_by = [&](u64 value, s32 exponent) {
        return call_wide(rt, ctx, 0x08B6E74Cu,
                         {static_cast<u32>(value), static_cast<u32>(value >> 32), static_cast<u32>(exponent)});
    };
    const auto negated = [](u64 value) { return value ^ 0x8000000000000000ull; };

    s32 jv = (input_exponent - 3) / 24;
    const s32 initial_jk = s32_at(rt, 0x08C96610u + static_cast<u32>(input_precision) * 4u);
    const s32 initial_jx = input_count - 1;
    set(precision_slot, input_precision);
    set(jv_slot, jv);
    put(rt, x_slot, x_table);
    put(rt, y_slot, y_table);
    put(rt, table_slot, two_over_pi);
    set(jk_slot, initial_jk);
    set(jx_slot, initial_jx);
    if (jv < 0) {
        jv = 0;
        set(jv_slot, 0);
    }
    const s32 exponent_left = input_exponent - get(jv_slot) * 24;
    const s32 last_term = get(jk_slot) + get(jx_slot);
    set(scale_exponent_slot, exponent_left);
    s32 table_index = get(jv_slot) - get(jx_slot);
    set(q0_slot, exponent_left - 24);

    // f[] = the digits of 2/pi from jv - jx on, zero below the table.
    if (last_term >= 0) {
        u32 source = at4(get(table_slot), table_index);
        u32 destination = f;
        s32 done = 0;
        do {
            ++done;
            u64 value = 0u;
            if (table_index >= 0) value = to_double(word(rt, source));
            store_double_zr918(rt, destination, value);
            ++table_index;
            source += 4u;
            destination += 8u;
        } while (!(last_term < done));
    }

    // q[i] = sum of x[j] * f[jx + i - j].
    if (get(jk_slot) >= 0) {
        s32 i = 0;
        u32 destination = q;
        s32 jk;
        do {
            u64 sum = 0u;
            const s32 jx = get(jx_slot);
            if (jx >= 0) {
                u32 x_cursor = word(rt, x_slot);
                u32 f_cursor = at8(f, i + jx);
                s32 j = 0;
                do {
                    const u64 x_value = load_double_zr918(rt, x_cursor);
                    const u64 f_value = load_double_zr918(rt, f_cursor);
                    ++j;
                    x_cursor += 8u;
                    sum = add(sum, multiply(x_value, f_value));
                    f_cursor -= 8u;
                } while (!(get(jx_slot) < j));
            }
            jk = get(jk_slot);
            ++i;
            store_double_zr918(rt, destination, sum);
            destination += 8u;
        } while (!(jk < i));
    }
    set(jz_slot, get(jk_slot));

    for (;;) {
        // Distil q[] into the integer digits iq[].
        s32 jz = get(jz_slot);
        u64 z = load_double_zr918(rt, at8(q, jz));
        if (jz > 0) {
            u32 q_cursor = at8(q, jz - 1);
            u32 digit_cursor = iq;
            s32 i = 0;
            do {
                const u64 high_part = to_double(static_cast<u32>(to_int(multiply(z, load_double_zr918(rt, 0x08CB6868u)))));
                const s32 digit = to_int(add(z, multiply(high_part, load_double_zr918(rt, 0x08CB6870u))));
                const u64 next_q = load_double_zr918(rt, q_cursor);
                set(digit_cursor, digit);
                z = add(high_part, next_q);
                ++i;
                digit_cursor += 4u;
                q_cursor -= 8u;
            } while (i != get(jz_slot));
        }

        // The integer part of z modulo 8 is the quadrant.
        const u64 scaled = scale_by(z, get(q0_slot));
        const u64 eighth = multiply(scaled, load_double_zr918(rt, 0x08CB6878u));
        const u64 floored = call_wide(rt, ctx, 0x08B6E290u, {static_cast<u32>(eighth), static_cast<u32>(eighth >> 32)});
        z = add(scaled, multiply(floored, load_double_zr918(rt, 0x08CB6880u)));
        const s32 whole = to_int(z);
        set(quadrant_slot, whole);
        z = subtract(z, to_double(static_cast<u32>(whole)));

        // Whether the fraction is above one half.
        bool above_half;
        if (get(q0_slot) > 0) {
            const u32 top_address = at4(iq, get(jz_slot) - 1);
            const s32 shift = 24 - get(q0_slot);
            const s32 digit = get(top_address);
            const s32 high = digit >> (shift & 31);
            const s32 rest = signed_of(static_cast<u32>(digit) - (static_cast<u32>(high) << (shift & 31)));
            const s32 half = rest >> ((23 - get(q0_slot)) & 31);
            const s32 quadrant = get(quadrant_slot) + high;
            set(half_slot, half);
            set(quadrant_slot, quadrant);
            set(top_address, rest);
            above_half = get(half_slot) > 0;
        } else if (get(q0_slot) == 0) {
            set(half_slot, get(at4(iq, get(jz_slot) - 1)) >> 23);
            above_half = get(half_slot) > 0;
        } else {
            set(half_slot, 0);
            above_half = compare(0x08B71B30u, z, load_double_zr918(rt, 0x08CB6888u)) >= 0;
            if (above_half) set(half_slot, 2);
        }

        if (above_half) {
            // n + 1 and 1 - fraction.
            const s32 quadrant = get(quadrant_slot);
            const s32 digits = get(jz_slot);
            bool carry = false;
            set(quadrant_slot, quadrant + 1);
            if (digits > 0) {
                u32 cursor = iq;
                s32 i = 0;
                s32 end;
                do {
                    const s32 value = get(cursor);
                    if (carry) {
                        end = get(jz_slot);
                        set(cursor, 0x00FFFFFF - value);
                    } else {
                        if (value != 0) {
                            carry = true;
                            set(cursor, 0x01000000 - value);
                        }
                        end = get(jz_slot);
                    }
                    ++i;
                    cursor += 4u;
                } while (i != end);
            }
            if (get(q0_slot) > 0) {
                const s32 bits = get(q0_slot);
                if (bits == 1) {
                    const u32 top_address = at4(iq, get(jz_slot) - 1);
                    put(rt, top_address, word(rt, top_address) & 0x007FFFFFu);
                } else if (bits == 2) {
                    const u32 top_address = at4(iq, get(jz_slot) - 1);
                    put(rt, top_address, word(rt, top_address) & 0x003FFFFFu);
                }
            }
            if (get(half_slot) == 2) {
                const u64 one = load_double_zr918(rt, 0x08CB6890u);
                z = subtract(one, z);
                if (carry) z = subtract(z, scale_by(one, get(q0_slot)));
            }
        }

        if (compare(0x08B71980u, z, 0u) != 0) {
            // z != 0: scale it back and split it into one more digit when it reaches 2^24.
            const u64 fraction = scale_by(z, signed_of(0u - word(rt, q0_slot)));
            if (compare(0x08B71B30u, fraction, load_double_zr918(rt, 0x08CB6898u)) >= 0) {
                const u64 radix_inverse = load_double_zr918(rt, 0x08CB6868u);
                const u64 high_part = to_double(static_cast<u32>(to_int(multiply(fraction, radix_inverse))));
                const s32 low_index = get(jz_slot);
                const u64 rest = add(fraction, multiply(high_part, load_double_zr918(rt, 0x08CB6870u)));
                set(jz_slot, get(jz_slot) + 1);
                const s32 low = to_int(rest);
                const u32 high_address = at4(iq, get(jz_slot));
                set(at4(iq, low_index), low);
                set(high_address, to_int(high_part));
            } else {
                const u32 top_address = at4(iq, get(jz_slot));
                const s32 digit = to_int(fraction);
                const s32 exponent = get(q0_slot);
                set(top_address, digit);
                set(scale_exponent_slot, exponent);
            }
            break;
        }

        // z == 0: are all the digits from jk up zero too?
        jz = get(jz_slot);
        const s32 top = jz - 1;
        if (!(top < get(jk_slot))) {
            u32 bits = 0u;
            u32 cursor = at4(iq, top);
            s32 i = top;
            s32 jk;
            do {
                jk = get(jk_slot);
                const u32 value = word(rt, cursor);
                --i;
                bits |= value;
                cursor -= 4u;
            } while (!(i < jk));
            if (bits != 0u) {
                // Drop the zero digits.
                const s32 exponent = get(scale_exponent_slot);
                const u32 top_digit = word(rt, at4(iq, top));
                set(scale_exponent_slot, exponent - 48);
                set(jz_slot, top);
                if (top_digit == 0u) {
                    u32 lower = at4(iq, top) - 4u;
                    u32 value;
                    do {
                        const s32 current = get(jz_slot);
                        const s32 current_exponent = get(scale_exponent_slot);
                        value = word(rt, lower);
                        set(jz_slot, current - 1);
                        lower -= 4u;
                        set(scale_exponent_slot, current_exponent - 24);
                    } while (value == 0u);
                }
                break;
            }
        }

        // Compute as many more terms as there are zero digits below jk, plus one.
        const s32 jk = get(jk_slot);
        s32 needed = 1;
        if (get(at4(iq, jk - 1)) == 0) {
            u32 cursor = at4(iq, jk - 2);
            u32 value;
            do {
                value = word(rt, cursor);
                ++needed;
                cursor -= 4u;
            } while (value == 0u);
        }
        const s32 previous = get(jz_slot);
        s32 i = previous + 1;
        set(jz_slot, previous + needed);
        if (previous + needed < i) continue;
        const s32 jx = get(jx_slot);
        const s32 jv_now = get(jv_slot);
        const u32 digits_table = word(rt, table_slot);
        const s32 first_index = jx + i;
        u32 q_cursor = at8(q, i);
        u32 source = at4(digits_table, jv_now + i);
        u32 destination = at8(f, first_index);
        set(index_slot, first_index);
        s32 limit;
        do {
            u64 sum = 0u;
            const u64 value = to_double(word(rt, source));
            put(rt, destination, static_cast<u32>(value));
            const s32 terms = get(jx_slot);
            put(rt, destination + 4u, static_cast<u32>(value >> 32));
            if (terms >= 0) {
                const s32 newest = get(index_slot);
                u32 x_cursor = word(rt, x_slot);
                u32 f_cursor = at8(f, newest);
                s32 j = 0;
                do {
                    const u64 x_value = load_double_zr918(rt, x_cursor);
                    const u64 f_value = load_double_zr918(rt, f_cursor);
                    ++j;
                    x_cursor += 8u;
                    sum = add(sum, multiply(x_value, f_value));
                    f_cursor -= 8u;
                } while (!(get(jx_slot) < j));
            }
            const s32 newest = get(index_slot);
            limit = get(jz_slot);
            ++i;
            store_double_zr918(rt, q_cursor, sum);
            source += 4u;
            destination += 8u;
            q_cursor += 8u;
            set(index_slot, newest + 1);
        } while (!(limit < i));
    }
    // q[] = the digits scaled back to doubles, then fq[] = the pieces of pi/2 times q[].
    u64 scale = scale_by(load_double_zr918(rt, 0x08CB6890u), get(scale_exponent_slot));
    const s32 jz = get(jz_slot);
    if (jz >= 0) {
        u32 digit_cursor = at4(iq, jz);
        u32 q_cursor = at8(q, jz);
        const s32 count = jz + 1;
        s32 done = 0;
        do {
            const u64 digit = to_double(word(rt, digit_cursor));
            ++done;
            digit_cursor -= 4u;
            const u64 product = multiply(scale, digit);
            const u64 radix_inverse = load_double_zr918(rt, 0x08CB6868u);
            store_double_zr918(rt, q_cursor, product);
            scale = multiply(scale, radix_inverse);
            q_cursor -= 8u;
        } while (done != count);

        s32 n = 0;
        do {
            const s32 top = get(jz_slot);
            const s32 jk = get(jk_slot);
            u64 sum = 0u;
            if (jk >= 0) {
                u32 q_term = at8(q, top - n);
                u32 piece = 0x08C965D0u;
                s32 k = 0;
                do {
                    const u64 pio2 = load_double_zr918(rt, piece);
                    const u64 value = load_double_zr918(rt, q_term);
                    ++k;
                    piece += 8u;
                    sum = add(sum, multiply(pio2, value));
                    q_term += 8u;
                } while (!(get(jk_slot) < k) && !(n < k));
            }
            store_double_zr918(rt, at8(fq, n), sum);
            ++n;
        } while (n != count);
    }

    // Compress fq[] into y[] according to prec, negated when the fraction was above one half.
    const s32 precision = get(precision_slot);
    if (precision < 3) {
        if (precision >= 0) {
            const s32 top = get(jz_slot);
            u64 sum = 0u;
            if (top >= 0) {
                u32 cursor = at8(fq, top);
                s32 done = 0;
                do {
                    sum = add(sum, load_double_zr918(rt, cursor));
                    ++done;
                    cursor -= 8u;
                } while (top + 1 != done);
            }
            const u64 head = get(half_slot) != 0 ? negated(sum) : sum;
            const u32 y = word(rt, y_slot);
            if (precision == 0) {
                store_double_zr918(rt, y, head);
            } else {
                const u64 first = load_double_zr918(rt, fq);
                store_double_zr918(rt, y, head);
                u64 rest = subtract(first, sum);
                if (get(jz_slot) > 0) {
                    u32 cursor = fq + 8u;
                    s32 i = 1;
                    do {
                        rest = add(rest, load_double_zr918(rt, cursor));
                        ++i;
                        cursor += 8u;
                    } while (!(get(jz_slot) < i));
                }
                if (get(half_slot) != 0) rest = negated(rest);
                store_double_zr918(rt, word(rt, y_slot) + 8u, rest);
            }
        }
    } else if (precision == 3) {
        const s32 top = get(jz_slot);
        if (top > 0) {
            const u32 offset = static_cast<u32>(top - 1) * 8u;
            u32 cursor = fq + offset;
            const u32 span = static_cast<u32>(top) * 8u;
            put(rt, step_slot, offset);
            put(rt, counter_slot, 0u);
            do {
                const u32 step = word(rt, step_slot);
                const u64 left = load_double_zr918(rt, cursor);
                const u32 upper = cursor + span - step;
                const u64 right = load_double_zr918(rt, upper);
                put(rt, counter_slot, word(rt, counter_slot) + 1u);
                const u64 pair = add(left, right);
                const u64 carried = add(right, subtract(left, pair));
                store_double_zr918(rt, upper, carried);
                const u32 done = word(rt, counter_slot);
                const u32 end = word(rt, jz_slot);
                store_double_zr918(rt, cursor, pair);
                cursor -= 8u;
                if (done == end) break;
            } while (true);
        }

        u64 tail = 0u;
        const s32 upper_top = get(jz_slot);
        if (upper_top >= 2) {
            u32 cursor = at8(fq, upper_top - 1);
            const u32 upper_start = at8(fq, upper_top);
            set(last_slot, upper_top - 1);
            put(rt, upper_slot, upper_start);
            put(rt, distance_slot, upper_start - cursor);
            s32 done = 0;
            s32 last;
            do {
                const u32 distance = word(rt, distance_slot);
                const u64 left = load_double_zr918(rt, cursor);
                const u32 upper = distance + cursor;
                const u64 right = load_double_zr918(rt, upper);
                const u64 pair = add(left, right);
                const u64 carried = add(right, subtract(left, pair));
                put(rt, upper + 4u, static_cast<u32>(carried >> 32));
                ++done;
                last = get(last_slot);
                put(rt, upper, static_cast<u32>(carried));
                store_double_zr918(rt, cursor, pair);
                cursor -= 8u;
            } while (last != done);

            u32 term = word(rt, upper_slot);
            s32 added = 0;
            do {
                tail = add(tail, load_double_zr918(rt, term));
                last = get(last_slot);
                ++added;
                term -= 8u;
            } while (last != added);
        }

        u64 head = load_double_zr918(rt, fq);
        u64 middle = load_double_zr918(rt, fq + 8u);
        if (get(half_slot) != 0) {
            head = negated(head);
            middle = negated(middle);
            tail = negated(tail);
        }
        const u32 y = word(rt, y_slot);
        store_double_zr918(rt, y + 0x10u, tail);
        store_double_zr918(rt, y, head);
        store_double_zr918(rt, y + 8u, middle);
    }
    give(ctx, word(rt, quadrant_slot) & 7u);
}

} // namespace st_08B6C518
} // namespace gt::game

GT_DECOMP(0x08B6C518u, gt::game::st_08B6C518::func_08B6C518, gt::ReturnKind::Word);
