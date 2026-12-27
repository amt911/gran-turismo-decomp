// Functions from 08B6C000 on, in address order.
#include "gt/types/08B6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x08B6C020 (f12 = the value): integer square root. |x| above the largest finite float goes through x + x * x; zero
// returns x; a negative one is (x - x) / (x - x), which the PSP answers as the negative quiet NaN 0xFFC00000. The
// normal / subnormal paths normalise the mantissa, halve the exponent and run 25 restoring-division steps, then build
// the result from the mantissa (rounded by its lowest bit when the remainder is non-zero) and half the exponent.
GT_FUNCTION(0x08B6C020u, func_08B6C020, Float, (Game &, float value)) {
    const u32 bits = std::bit_cast<u32>(value);
    const u32 magnitude = bits & ~(1u << 31u);
    if (magnitude > 0x7F7FFFFFu) {
        const float next_f0 = value + hot::psp_mul(value, value);
        return next_f0;
    }
    if (magnitude == 0u) {
        return value;
    }
    if (static_cast<s32>(bits) < 0) {
        const float next_f0_2 = std::bit_cast<float>(0xFFC00000u);
        return next_f0_2;
    }
    u32 exponent = bits >> 23;
    u32 mantissa = bits;
    if (magnitude <= 0x007FFFFFu) {
        u32 shifts = 0u;
        if ((bits & 0x00800000u) == 0u) {
            do {
                mantissa = mantissa << 1;
                ++shifts;
            } while ((mantissa & 0x00800000u) == 0u);
        }
        exponent = (exponent - shifts) + 1u;
    }
    mantissa &= 0x007FFFFFu;
    u32 root = (mantissa | 0x00800000u);
    const u32 biased = exponent - 0x7Fu;
    if ((biased & 1u) != 0u) root = root << 1;
    u32 remainder = root << 1;
    const u32 half = static_cast<u32>(static_cast<s32>(biased) >> 1);
    u32 trial = 0u;
    u32 answer = 0u;
    u32 bit = 0x01000000u;
    for (u32 steps = 0x19u; steps != 0u; steps = steps - 1u) {
        const u32 next = trial + bit;
        if (!(static_cast<s32>(remainder) < static_cast<s32>(next))) {
            remainder = remainder - next;
            answer = answer + bit;
            trial = next + bit;
        }
        remainder = remainder << 1;
        bit = bit >> 1;
    }
    if (remainder != 0u) answer = answer + (answer & 1u);
    const u32 result = (static_cast<u32>(static_cast<s32>(answer) >> 1) + 0x3F000000u) + (half << 23);
    const float next_f0_3 = std::bit_cast<float>(result);
    return next_f0_3;
}

// Payne-Hanek range reduction of x by a multiple of pi/2 into y, returning the quadrant (n & 7).
// Arguments: x, y double addresses; exponent, count, precision and the 2/pi table pointer.
GT_FUNCTION(0x08B6C518u, func_08B6C518, Word, (Game &game, u32 x_address, Ptr<Object_08B6975C_2> y_address, u32 exp, u32 cnt, u32 prec_arg, u32 table)) {
    const s32 exponent = static_cast<s32>(exp);
    const s32 count = static_cast<s32>(cnt);
    const s32 precision = static_cast<s32>(prec_arg);
    Frame frame(game, 0x2B0u);

    // The asm's frame: iq[] at sp+0, f[] at +0x50, fq[] at +0xF0, q[] at +0x190, in the guest frame so an out-of-contract
    // nx or prec touches the words the original's stack would.
    const auto iq_at = [&](s32 i) { return frame.at(0u) + 4u * static_cast<u32>(i); };
    const auto f_at = [&](s32 i) { return frame.at(0x50u) + 8u * static_cast<u32>(i); };
    const auto fq_at = [&](s32 i) { return frame.at(0xF0u) + 8u * static_cast<u32>(i); };
    const auto q_at = [&](s32 i) { return frame.at(0x190u) + 8u * static_cast<u32>(i); };
    const auto slot = [&](u32 offset) { return frame.at(offset); };
    const auto spill = [&](u32 offset, u32 value) { put(game, slot(offset), value); };
    const auto slot_s = [&](u32 offset) { return static_cast<s32>(word(game, slot(offset))); };
    const auto iq_get = [&](s32 i) { return static_cast<s32>(word(game, iq_at(i))); };
    const auto iq_put = [&](s32 i, s32 value) { put(game, iq_at(i), static_cast<u32>(value)); };

    const auto low = [](u64 value) { return static_cast<u32>(value); };
    const auto high = [](u64 value) { return static_cast<u32>(value >> 32); };
    const auto load = [&](Ptr<Object_08B6C518_address_load> address) { return pair(address->f0, address->f4); };
    const auto store = [&](Ptr<Object_08B6C518_address_load> address, u64 value) {
        address->f0 = low(value);
        address->f4 = high(value);
    };
    const auto mul = [&](u64 a, u64 b) {
        return func_08B71394(game, low(a), high(a), low(b), high(b));
    };
    const auto add = [&](u64 a, u64 b) {
        return func_08B71328(game, low(a), high(a), low(b), high(b));
    };
    const auto sub = [&](u64 a, u64 b) {
        return func_08B712B0(game, low(a), high(a), low(b), high(b));
    };
    const auto i2d = [&](u32 value) { return func_08B71CE0(game, value); };
    const auto d2i = [&](u64 value) {
        return static_cast<s32>(func_08B71DC8(game, low(value), high(value)));
    };
    const auto compare = [&](u64 a, u64 b) {
        return static_cast<s32>(func_08B71B30(game, low(a), high(a), low(b), high(b)));
    };
    const auto not_equal = [&](u64 a, u64 b) {
        return func_08B71980(game, low(a), high(a), low(b), high(b));
    };
    const auto floor_ = [&](u64 value) { return func_08B6E290(game, low(value), high(value)); };
    const auto scalbn = [&](u64 value, s32 shift) {
        return func_08B6E74C(game, low(value), high(value), static_cast<u32>(shift));
    };

    // Prologue (0x08B6C518..0x08B6C5D4): jv = (e0-3)/24 by the reciprocal multiply, jk = init_jk[prec], jx = nx-1.
    const s32 e3 = exponent - 3;
    s32 jv = static_cast<s32>((static_cast<std::int64_t>(e3) * 0x2AAAAAABll) >> 32) >> 2;
    jv -= e3 >> 31;
    const s32 jk = static_cast<s32>(word(game, 0x08C96610u + 4u * static_cast<u32>(precision)));
    const s32 jx = count - 1;
    spill(0x264u, static_cast<u32>(precision));
    spill(0x250u, static_cast<u32>(jv));
    spill(0x25Cu, x_address);
    spill(0x260u, y_address);
    spill(0x268u, table);
    spill(0x24Cu, static_cast<u32>(jk));
    spill(0x254u, static_cast<u32>(jx));
    if (jv < 0) {  // 0x08B6D1D0
        jv = 0;
        spill(0x250u, 0u);
    }
    const u32 scaled = static_cast<u32>(exponent) - 24u * static_cast<u32>(jv);
    spill(0x244u, scaled);
    const s32 q0 = static_cast<s32>(scaled - 0x18u);
    spill(0x230u, static_cast<u32>(q0));

    // f[0..jx+jk] = (double)ipio2[jv-jx..], zero below the table.
    {
        const s32 last = jk + jx;
        s32 index = jv - jx;
        if (last >= 0) {
            Ptr<u32> source = table + 4u * static_cast<u32>(index);
            s32 i = 0;
            s32 counter = 0;
            do {
                ++counter;
                u64 value = 0u;
                if (index >= 0) value = i2d(*source);
                store(f_at(i), value);
                ++index;
                ++source;
                ++i;
            } while (!(last < counter));
        }
    }

    // q[i] = sum(j=0..jx) x[j]*f[jx+i-j], i = 0..jk. The asm reloads jk, jx and x from their slots in the loops (0x08B6C628,
    // 0x08B6C638, 0x08B6C64C, 0x08B6C690, 0x08B6C6A8), and a call may change what those slots read.
    if (!(slot_s(0x24Cu) < 0)) {
        s32 i = 0;
        s32 limit;
        Ptr<Object_08B6C518_address_load> qp = q_at(0);
        do {
            u64 sum = 0u;
            const s32 jx_s = slot_s(0x254u);
            if (!(jx_s < 0)) {
                Ptr<Object_08B6C518_address_load> xp = word(game, slot(0x25Cu));
                Ptr<Object_08B6C518_address_load> fp = f_at(jx_s + i);
                s32 j = 0;
                do {
                    const u64 xv = load(xp);
                    const u64 fv = load(fp);
                    ++j;
                    ++xp;
                    const u64 product = mul(xv, fv);
                    sum = add(sum, product);
                    --fp;
                } while (!(slot_s(0x254u) < j));
            }
            limit = slot_s(0x24Cu);  // read before the store: q[] overruns the slots when jk is wild (0x08B6C6A8)
            store(qp, sum);
            ++i;
            ++qp;
        } while (!(limit < i));
    }
    spill(0x258u, word(game, slot(0x24Cu)));  // jz = jk, read back from its slot (0x08B6C6C4)

    // The epilogue (0x08B6CE10): n from its slot, returning n & 7.
    const auto finish = [&]() -> u32 { return word(game, slot(0x248u)) & 7u; };

    u64 z = 0u;
    bool dropped_digits = false;
    for (;;) {  // 0x08B6C6D0: distil, take the integer part, test the fraction
        s32 jz = slot_s(0x258u);
        z = load(q_at(jz));
        if (jz > 0) {
            Ptr<Object_08B6C518_address_load> qp = q_at(jz - 1);
            s32 i = 0;
            do {
                const u64 scaled_down = mul(z, load(0x08CB6868u));
                const s32 digit_int = d2i(scaled_down);
                const u64 fw = i2d(static_cast<u32>(digit_int));
                const u64 product = mul(fw, load(0x08CB6870u));
                const u64 remainder = add(z, product);
                const s32 low_digit = d2i(remainder);
                iq_put(i, low_digit);
                z = add(fw, load(qp));
                ++i;
                --qp;
            } while (i != slot_s(0x258u));
        }

        const u64 zs = scalbn(z, slot_s(0x230u));
        const u64 tenth = mul(zs, load(0x08CB6878u));
        const u64 flo = floor_(tenth);
        const u64 eight = mul(flo, load(0x08CB6880u));
        z = add(zs, eight);
        const s32 n = d2i(z);
        spill(0x248u, static_cast<u32>(n));
        const u64 nd = i2d(static_cast<u32>(n));
        z = sub(z, nd);

        s32 ih;
        if (slot_s(0x230u) > 0) {
            const s32 shift = 24 - slot_s(0x230u);
            const s32 digit = iq_get(slot_s(0x258u) - 1);
            const s32 high_digit = digit >> (shift & 31);
            const s32 rest = digit - (high_digit << (shift & 31));
            ih = rest >> ((23 - slot_s(0x230u)) & 31);
            const s32 n_now = slot_s(0x248u) + high_digit;
            spill(0x240u, static_cast<u32>(ih));
            spill(0x248u, static_cast<u32>(n_now));
            iq_put(slot_s(0x258u) - 1, rest);
        } else if (slot_s(0x230u) == 0) {
            ih = iq_get(slot_s(0x258u) - 1) >> 23;
            spill(0x240u, static_cast<u32>(ih));
        } else {
            spill(0x240u, 0u);
            if (compare(z, load(0x08CB6888u)) < 0) {
                ih = 0;
            } else {
                ih = 2;
                spill(0x240u, 2u);
            }
        }

        u32 carry = 0;
        if (ih > 0) {  // 0x08B6C8A0: n += 1 and 1 - fraction
            spill(0x248u, static_cast<u32>(slot_s(0x248u) + 1));
            const s32 jzv = slot_s(0x258u);
            if (jzv > 0) {
                for (s32 i = 0; i != jzv; ++i) {
                    const s32 value = iq_get(i);
                    if (carry == 0) {
                        if (value != 0) {
                            carry = 1;
                            iq_put(i, 0x01000000 - value);
                        }
                    } else {
                        iq_put(i, 0x00FFFFFF - value);
                    }
                }
            }
            const s32 qv = slot_s(0x230u);
            if (qv > 0) {
                if (qv == 1) iq_put(jzv - 1, iq_get(jzv - 1) & 0x007FFFFF);
                else if (qv == 2) iq_put(jzv - 1, iq_get(jzv - 1) & 0x003FFFFF);
            }
            if (slot_s(0x240u) == 2) {
                const u64 one = load(0x08CB6890u);
                z = sub(one, z);
                if (carry != 0) {
                    const u64 unit = scalbn(one, slot_s(0x230u));
                    z = sub(z, unit);
                }
            }
        }

        if (not_equal(z, 0u) != 0u) break;  // z != 0: scale it back (0x08B6CB54)

        // z == 0: are the digits above jk all zero? (jz and jk are read back from their slots, 0x08B6C95C..0x08B6C9A4)
        jz = slot_s(0x258u);
        const s32 top = jz - 1;
        bool chop = false;
        if (!(top < slot_s(0x24Cu))) {
            u32 bits = 0;
            s32 i = top;
            for (;;) {
                const u32 v = word(game, iq_at(i));
                --i;
                bits |= v;
                if (i < slot_s(0x24Cu)) break;
            }
            if (bits != 0u) chop = true;
        }
        if (chop) {  // 0x08B6CED8: drop the zero digits
            spill(0x244u, static_cast<u32>(slot_s(0x244u) - 0x30));
            spill(0x258u, static_cast<u32>(top));
            u32 v = word(game, iq_at(top));
            while (v == 0u) {
                const s32 current = slot_s(0x258u);
                const s32 exponent_now = slot_s(0x244u);
                v = word(game, iq_at(current - 1));
                spill(0x258u, static_cast<u32>(current - 1));
                spill(0x244u, static_cast<u32>(exponent_now - 0x18));
            }
            dropped_digits = true;
            break;
        }

        // Recompute with more of 2/pi: needed = how many digits below jk are zero, plus one.
        {
            const s32 jk_s = slot_s(0x24Cu);
            s32 needed = 1;
            if (iq_get(jk_s - 1) == 0) {
                u32 p = iq_at(jk_s - 2);
                u32 v;
                do {
                    v = *Ptr<u32>{p};
                    ++needed;
                    p -= 4u;
                } while (v == 0u);
            }
            const s32 old_jz = slot_s(0x258u);
            const s32 next = old_jz + 1;
            spill(0x258u, static_cast<u32>(old_jz + needed));
            const s32 jx_s = slot_s(0x254u);
            const s32 jv_s = slot_s(0x250u);
            const Ptr<u32> ipio_s = word(game, slot(0x268u));
            const s32 f_index = jx_s + next;
            Ptr<Object_08B6C518_address_load> qp = q_at(next);
            Ptr<u32> ip = address_of(ipio_s[jv_s + next]);
            Ptr<Object_08B6C518_address_load> fp = f_at(f_index);
            spill(0x234u, static_cast<u32>(f_index));
            s32 index = next;
            for (;;) {
                u64 sum = 0u;
                const u64 value = i2d(*ip);
                store(fp, value);
                if (!(slot_s(0x254u) < 0)) {
                    u32 fq = f_at(slot_s(0x234u));
                    Ptr<Object_08B6C518_address_load> xp = word(game, slot(0x25Cu));
                    s32 j = 0;
                    do {
                        const u64 xv = load(xp);
                        const u64 fv = load(fq);
                        ++j;
                        ++xp;
                        const u64 product = mul(xv, fv);
                        sum = add(sum, product);
                        fq -= 8u;
                    } while (!(slot_s(0x254u) < j));
                }
                const s32 current_index = slot_s(0x234u);
                const s32 limit = slot_s(0x258u);
                ++index;
                store(qp, sum);
                ++ip;
                ++fp;
                ++qp;
                spill(0x234u, static_cast<u32>(current_index + 1));
                if (limit < index) break;
            }
        }
    }
    if (!dropped_digits) {
        // z != 0 (0x08B6CB54): z * 2^-q0 and the split into one more digit when it reaches 2^24.
        const u64 zz = scalbn(z, -slot_s(0x230u));
        if (compare(zz, load(0x08CB6898u)) >= 0) {
            const u64 scaled_down = mul(zz, load(0x08CB6868u));
            const s32 digit_int = d2i(scaled_down);
            const u64 fw = i2d(static_cast<u32>(digit_int));
            const s32 jz_low = slot_s(0x258u);  // 0x08B6D15C: t1, the index of the digit written below
            const u64 product = mul(fw, load(0x08CB6870u));
            const u64 remainder = add(zz, product);
            spill(0x258u, static_cast<u32>(slot_s(0x258u) + 1));  // read after the add (0x08B6D194), stored in the d2i call's delay slot
            const s32 low_digit = d2i(remainder);
            put(game, iq_at(jz_low), static_cast<u32>(low_digit));
            const Ptr<Object_08B6C518_high_address> high_address = iq_at(slot_s(0x258u));
            high_address->f0 = static_cast<u32>(d2i(fw));
        } else {
            const s32 jz_now = slot_s(0x258u);
            const s32 digit = d2i(zz);
            put(game, iq_at(jz_now), static_cast<u32>(digit));
            spill(0x244u, static_cast<u32>(slot_s(0x230u)));
        }
    }
    {
        // q[i] = 2^e * iq[i], the scale dropping 24 bits per digit; then fq[] = PIo2 * q[].
        u64 scale = scalbn(load(0x08CB6890u), slot_s(0x244u));
        const s32 jz = slot_s(0x258u);
        if (!(jz < 0)) {
            Ptr<u32> ip = iq_at(jz);
            Ptr<Object_08B6C518_address_load> qp = q_at(jz);
            const s32 total = jz + 1;
            s32 done = 0;
            do {
                const u64 digit = i2d(*ip);
                ++done;
                --ip;
                const u64 scaled_digit = mul(scale, digit);
                store(qp, scaled_digit);
                scale = mul(scale, load(0x08CB6868u));
                --qp;
            } while (done != total);
            s32 position = 0;
            do {
                u64 sum = 0u;
                const s32 jz_i = slot_s(0x258u);
                const s32 jk_i = slot_s(0x24Cu);
                if (!(jk_i < 0)) {
                    Ptr<Object_08B6C518_address_load> table = 0x08C965D0u;
                    Ptr<Object_08B6C518_address_load> qq = q_at(jz_i - position);
                    s32 k = 0;
                    for (;;) {
                        const u64 a_val = load(table);
                        const u64 b_val = load(qq);
                        ++k;
                        ++table;
                        const u64 product = mul(a_val, b_val);
                        sum = add(sum, product);
                        ++qq;
                        if (slot_s(0x24Cu) < k) break;
                        if (position < k) break;
                    }
                }
                store(fq_at(position), sum);
                ++position;
            } while (position != total);
        }
    }

    // Compress fq[] into y[] (prec 0..3), flipping the sign when the fraction was above one half (ih). The slots are
    // read where the asm reads them, after each run of calls.
    const s32 prec = slot_s(0x264u);
    if (prec < 3) {
        if (prec < 0) return finish();
        const s32 jz_a = slot_s(0x258u);
        u64 sum = 0u;
        if (!(jz_a < 0)) {
            Ptr<Object_08B6C518_address_load> fp = fq_at(jz_a);
            s32 done = 0;
            do {
                sum = add(sum, load(fp));
                ++done;
                --fp;
            } while (done != jz_a + 1);
        }
        const bool negate = slot_s(0x240u) != 0;
        const Ptr<Object_08B6C518_address_load> y0 = word(game, slot(0x260u));
        store(y0, pair(low(sum), negate ? high(sum) ^ 0x80000000u : high(sum)));
        if (prec == 0) return finish();
        u64 rest = sub(load(fq_at(0)), sum);
        if (slot_s(0x258u) > 0) {
            Ptr<Object_08B6C518_address_load> fp = fq_at(1);
            s32 i = 1;
            do {
                rest = add(rest, load(fp));
                ++i;
                ++fp;
            } while (!(slot_s(0x258u) < i));
        }
        const bool negate2 = slot_s(0x240u) != 0;
        const Ptr<Object_08B6C518_y1> y1 = word(game, slot(0x260u));
        store(address_of(y1->f8), pair(low(rest), negate2 ? high(rest) ^ 0x80000000u : high(rest)));
        return finish();
    }
    if (prec != 3) return finish();
    // prec 3: two passes of the Kahan-style renormalisation, then three words out.
    u64 tail = 0u;
    const s32 jz_p = slot_s(0x258u);
    if (jz_p > 0) {
        const s32 span = jz_p * 8;
        spill(0x270u, static_cast<u32>((jz_p - 1) * 8));
        spill(0x238u, 0u);
        Ptr<Object_08B6C518_address_load> fp = fq_at(jz_p - 1);
        do {
            const u32 base = word(game, slot(0x270u));
            const u64 a_val = load(fp);
            const Ptr<Object_08B6C518_address_load> other = fp + static_cast<u32>(span) - base;
            const u64 b_val = load(other);
            const u32 counter = word(game, slot(0x238u));
            const u64 total_pair = add(a_val, b_val);
            spill(0x238u, counter + 1u);
            const u64 rest_pair = sub(a_val, total_pair);
            const u64 corrected = add(b_val, rest_pair);
            store(other, corrected);
            store(fp, total_pair);
            --fp;
        } while (slot_s(0x238u) != slot_s(0x258u));
    }
    const s32 jz_q = slot_s(0x258u);
    if (!(jz_q < 2)) {
        u32 start = fq_at(jz_q - 1);
        const u32 end = fq_at(jz_q);
        spill(0x274u, static_cast<u32>(jz_q - 1));
        spill(0x23Cu, end);
        spill(0x26Cu, end - start);
        s32 pass = 0;
        do {
            const u32 step = word(game, slot(0x26Cu));
            const u64 a_val = load(start);
            const Ptr<Object_08B6C518_address_load> other = step + start;
            const u64 b_val = load(other);
            const u64 total_pair = add(a_val, b_val);
            const u64 rest_pair = sub(a_val, total_pair);
            const u64 corrected = add(b_val, rest_pair);
            store(other, corrected);
            ++pass;
            const s32 last_index = slot_s(0x274u);
            store(start, total_pair);
            if (last_index == pass) break;
            start -= 8u;
        } while (true);
        u32 cursor = word(game, slot(0x23Cu));
        s32 n_terms = 0;
        for (;;) {
            tail = add(tail, load(cursor));
            const s32 count_terms = slot_s(0x274u);
            ++n_terms;
            cursor -= 8u;
            if (count_terms == n_terms) break;
        }
    }
    const u64 f0_val = load(fq_at(0));
    const u64 f1_val = load(fq_at(1));
    const bool negate3 = slot_s(0x240u) != 0;
    const Ptr<Object_08B6C518_y> y = word(game, slot(0x260u));
    store(address_of(y->f0), pair(low(f0_val), negate3 ? high(f0_val) ^ 0x80000000u : high(f0_val)));
    store(address_of(y->f8), pair(low(f1_val), negate3 ? high(f1_val) ^ 0x80000000u : high(f1_val)));
    store(address_of(y->f10), pair(low(tail), negate3 ? high(tail) ^ 0x80000000u : high(tail)));
    return finish();
}

// func_08B6D564(f12 = x, f13 = tail; f0 result): a cosine-style polynomial in x * x from the constants at 0x08CB64C0..0x08CB64E4 (0x08CB64C0 is the value returned for a tiny x). a = |x| as integer bits. When a <= 0x31FFFFFF and trunc(x) == 0 the answer is the float at 0x08CB64C0. Otherwise p = ((((C4 * x^2 + C8) * x^2 - CC) * x^2 + D0) * x^2 - D4) * x^2 + D8, r = x^2 * p (the original multiplies in this order):
// a <= 0x3E999999: C0 - (DC * x^2 - (x^2 * r - x * tail)); a above that: the bits a + 0xFF000000 are read as a float h (an exponent step down by two); a > 0x3F480000: E4 - ((DC * x^2 - E0) - (x^2 * r - x * tail)); otherwise (C0 - h) - ((DC * x^2 - h) - (x^2 * r - x * tail)). Products use the PSP multiply.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (!above_tiny && ctx.fpu_float_to_word_ct<1u>(x) == 0u) {`; `if (above_high) {`.
GT_FUNCTION(0x08B6D564u, func_08B6D564, Float, (Game &game, float x, float tail)) {
    u32 a0 = std::bit_cast<u32>(x) & 0x7FFFFFFFu;
    const bool above_tiny = signed_of(a0) > 0x31FFFFFF;
    const bool above_mid = signed_of(a0) > 0x3E999999;
    const bool above_high = signed_of(a0) > 0x3F480000;
    if (!above_tiny && truncated_word(x) == 0u) {
        return float_at(game, 0x08CB64C0u);
    }
    const float f3 = hot::psp_mul(x, x);
    float f0 = hot::psp_mul(f3, float_at(game, 0x08CB64C4u));
    f0 = f0 + float_at(game, 0x08CB64C8u);
    f0 = hot::psp_mul(f3, f0);
    f0 = f0 - float_at(game, 0x08CB64CCu);
    f0 = hot::psp_mul(f3, f0);
    f0 = f0 + float_at(game, 0x08CB64D0u);
    f0 = hot::psp_mul(f3, f0);
    f0 = f0 - float_at(game, 0x08CB64D4u);
    f0 = hot::psp_mul(f3, f0);
    f0 = f0 + float_at(game, 0x08CB64D8u);
    float f1 = hot::psp_mul(f3, f0);
    if (!above_mid) {
        f0 = hot::psp_mul(x, tail);
        f1 = hot::psp_mul(f3, f1);
        f1 = f1 - f0;
        f0 = float_at(game, 0x08CB64DCu);
        f0 = hot::psp_mul(f3, f0);
        f0 = f0 - f1;
        return float_at(game, 0x08CB64C0u) - f0;
    }
    a0 += 0xFF000000u;
    float f4 = std::bit_cast<float>(a0);
    if (above_high) {
        f4 = float_at(game, 0x08CB64E0u);
        f0 = float_at(game, 0x08CB64DCu);
        f1 = hot::psp_mul(f3, f1);
        const float f2 = hot::psp_mul(x, tail);
        f0 = hot::psp_mul(f3, f0);
        const float f5 = float_at(game, 0x08CB64E4u);
        f1 = f1 - f2;
        f0 = f0 - f4;
        f0 = f0 - f1;
        return f5 - f0;
    }
    f0 = float_at(game, 0x08CB64C0u);
    f1 = hot::psp_mul(f3, f1);
    const float f5 = f0 - f4;
    f0 = float_at(game, 0x08CB64DCu);
    const float f2 = hot::psp_mul(x, tail);
    f0 = hot::psp_mul(f3, f0);
    f1 = f1 - f2;
    f0 = f0 - f4;
    f0 = f0 - f1;
    return f5 - f0;
}

// Single-float argument reduction (__kernel_rem_pio2f style): a0 = weights, a1 = out, a2 = bit, a3 = count, t0 = table
// index, t1 = values. Convolves the weights against the int values ending at bit / 8 into rows + 1 sums, carries the top
// row down in base 256, scales by 2^bit, splits off the wheel position and the fraction, carries the fraction back,
// scales by 2^exponent and applies the coefficient series at 0x08C96620; the table index picks the out floats written.
// v0 = wheel position & 7.
GT_FUNCTION(0x08B6D6B4u, func_08B6D6B4, Word, (Game &game, Ptr<float> weights, Ptr<Object_08B6BAFC> out, u32 bit_value, u32 count_value, u32 table_index, Ptr<s32> values)) {
    const s32 bit = signed_of(bit_value);
    const s32 count = signed_of(count_value);
    Frame frame(game, 0x190u);
    // s0-s7, fp, ra and f20. The arrays below run over these and the argument slots when the table index is out of range,
    // and the original then carries on with what they hold.
    const SavedAndReloaded saved(game, frame, {{16u, 0x150u}, {17u, 0x154u}, {18u, 0x158u}, {19u, 0x15Cu}, {20u, 0x160u}, {21u, 0x164u},
                                       {22u, 0x168u}, {23u, 0x16Cu}, {30u, 0x170u}, {31u, 0x174u}});
    const SavedFloats floats(game, frame, 0x180u, 1u);
    const s32 terms = count - 1;
    // bit / 8 rounded up: (bit - 3) / 8, or 0 when negative.
    s32 index = bit < 3 ? (bit + 4) >> 3 : (bit - 3) >> 3;
    // The original keeps the index and these arguments in its frame.
    put(game, frame.at(0x140u), static_cast<u32>(index));
    const s32 rows = s32_at(game, 0x08C9664Cu + table_index * 4u);
    const s32 columns = rows + terms;
    put(game, frame.at(0x148u), table_index);
    put(game, frame.at(0x144u), out);
    put(game, frame.at(0x14Cu), values);
    if (index < 0) {
        index = 0;
        put(game, frame.at(0x140u), 0u);
    }
    const s32 offset = bit - index * 8;
    const s32 scale_bits = offset - 8;

    // The int values ending at `index` as floats, zero before the first one, one past `columns`.
    if (columns >= 0) {
        s32 source = index - terms;
        for (s32 column = 0; column <= columns; ++column, ++source) {
            const float value = source >= 0 ? static_cast<float>(values[source]) : 0.0f;
            put_float(game, frame.at(0x50u) + static_cast<u32>(column) * 4u, value);
        }
    }
    // Rows: row[r] = sum over the `count` weights of weights[k] * column[r + terms - k].
    for (s32 row = 0; row <= rows; ++row) {
        float sum = 0.0f;
        for (s32 k = 0; k <= terms; ++k) {
            sum = sum + psp_mul(weights[k],
                                float_at(game, frame.at(0x50u) + static_cast<u32>(row + terms - k) * 4u));
        }
        put_float(game, frame.at(0xF0u) + static_cast<u32>(row) * 4u, sum);
    }

    s32 elements = rows;
    s32 wheel = 0;

    // The digit words scaled by 2^exponent into the row array feed the coefficient series; the table index picks how the
    // output floats are built (`sign` reverses them). Every path that reaches it ends the function; v0 = wheel & 7.
    const auto publish = [&](s32 exponent, s32 sign) -> u32 {
        float factor = func_08B6ECC4(game, static_cast<u32>(exponent), float_at(game, 0x08CB64FCu));
        for (s32 k = 0; k <= elements; ++k) {
            const u32 slot = frame.at(0xF0u) + static_cast<u32>(elements - k) * 4u;
            const float digit = static_cast<float>(s32_at(game, frame.at(0u) + static_cast<u32>(elements - k) * 4u));
            put_float(game, slot, psp_mul(factor, digit));
            factor = psp_mul(factor, float_at(game, 0x08CB64E8u));
        }
        for (s32 row = 0; row <= elements; ++row) {
            float sum = 0.0f;
            for (s32 k = 0; k <= rows && k <= row; ++k) {
                const u32 at = frame.at(0xF0u) + static_cast<u32>(elements - row + k) * 4u;
                sum = sum + psp_mul(float_at(game, 0x08C96620u + static_cast<u32>(k) * 4u), float_at(game, at));
            }
            put_float(game, frame.at(0xA0u) + static_cast<u32>(row) * 4u, sum);
        }
        const s32 kind = s32_at(game, frame.at(0x148u));
        if (kind >= 3) {
            if (kind != 3) return static_cast<u32>(wheel) & 7u;
            // The pairs accumulate upward: y[k-1] += y[k], y[k] cleared (the subtract pair is the asm's).
            for (s32 k = 0; k < elements; ++k) {
                const u32 low = frame.at(0xA0u) + static_cast<u32>(elements - 1 - k) * 4u;
                const u32 high = frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u;
                const float a = float_at(game, low);
                const float b = float_at(game, high);
                const float sum = a + b;
                const float rest = b + (a - sum);
                put_float(game, high, rest);
                put_float(game, low, sum);
            }
            float sum = 0.0f;
            if (elements >= 2) {
                for (s32 k = 0; k < elements - 1; ++k) {
                    const u32 low = frame.at(0xA0u) + static_cast<u32>(elements - 1 - k) * 4u;
                    const u32 high = frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u;
                    const float a = float_at(game, low);
                    const float b = float_at(game, high);
                    const float pair_sum = a + b;
                    const float rest = b + (a - pair_sum);
                    put_float(game, high, rest);
                    put_float(game, low, pair_sum);
                }
                for (s32 k = 0; k < elements - 1; ++k)
                    sum = sum + float_at(game, frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u);
            }
            const float head = float_at(game, frame.at(0xA0u));
            const float second = float_at(game, frame.at(0xA0u) + 4u);
            const Ptr<Vector3> target = word(game, frame.at(0x144u));
            target->z = sign == 0 ? sum : -sum;
            target->x = sign == 0 ? head : -head;
            target->y = sign == 0 ? second : -second;
            return static_cast<u32>(wheel) & 7u;
        }
        if (kind <= 0) {
            if (kind != 0) return static_cast<u32>(wheel) & 7u;
            float sum = 0.0f;
            for (s32 k = 0; k <= elements; ++k)
                sum = sum + float_at(game, frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u);
            put_float(game, word(game, frame.at(0x144u)), sign == 0 ? sum : -sum);
            return static_cast<u32>(wheel) & 7u;
        }
        // Table index 1 or 2: the total, then the head's remainder.
        float sum = 0.0f;
        for (s32 k = 0; k <= elements; ++k)
            sum = sum + float_at(game, frame.at(0xA0u) + static_cast<u32>(elements - k) * 4u);
        const float head = float_at(game, frame.at(0xA0u));
        put_float(game, word(game, frame.at(0x144u)), sign == 0 ? sum : -sum);
        float second = head - sum;
        for (s32 k = 1; k <= elements; ++k) second = second + float_at(game, frame.at(0xA0u) + static_cast<u32>(k) * 4u);
        put_float(game, word(game, frame.at(0x144u)) + 4u, sign == 0 ? second : -second);
        return static_cast<u32>(wheel) & 7u;
    };

    for (;;) {
        // The top row carries down in base 256 into the digit words; the leftover is the value's carry.
        float carry = float_at(game, frame.at(0xF0u) + static_cast<u32>(elements) * 4u);
        if (elements > 0) {
            for (s32 k = 0; k < elements; ++k) {
                const float quotient = static_cast<float>(gt::trunc_word(psp_mul(carry, float_at(game, 0x08CB64E8u))));
                const float below = float_at(game, frame.at(0xF0u) + static_cast<u32>(elements - 1 - k) * 4u);
                put(game, frame.at(0u) + static_cast<u32>(k) * 4u, static_cast<u32>(gt::trunc_word(carry + psp_mul(quotient, float_at(game, 0x08CB64ECu)))));
                carry = quotient + below;
            }
        }
        // The value times 2^scale_bits, its whole part as the wheel position and the rest as the fraction.
        float value = func_08B6ECC4(game, static_cast<u32>(scale_bits), carry);
        const float eighths = func_08B663B4(game, psp_mul(value, float_at(game, 0x08CB64F0u)));
        value = value + psp_mul(eighths, float_at(game, 0x08CB64F4u));
        wheel = gt::trunc_word(value);
        float fraction = value - static_cast<float>(wheel);

        // The carry into the digit words' top, from the byte boundary (scale_bits > 0), the word itself (== 0) or the
        // fraction's half (< 0).
        s32 flag = 0;
        if (scale_bits > 0) {
            const u32 top_slot = frame.at(0u) + static_cast<u32>(elements - 1) * 4u;
            const u32 top = word(game, top_slot);
            const u32 shift = static_cast<u32>(8 - scale_bits) & 31u;
            const u32 high = static_cast<u32>(signed_of(top) >> shift);
            const u32 rest = top - (high << shift);
            wheel += signed_of(high);
            put(game, top_slot, rest);
            flag = signed_of(rest) >> (static_cast<u32>(7 - scale_bits) & 31u);
        } else if (scale_bits == 0) {
            flag = s32_at(game, frame.at(0u) + static_cast<u32>(elements - 1) * 4u) >> 8;
        } else {
            flag = float_at(game, 0x08CB64F8u) <= fraction ? 2 : 0;
        }
        s32 carry_flag = 0;
        if (flag > 0) {
            wheel += 1;
            if (elements > 0) {
                // The digits become 1 - x in base 256: the first non-zero word as 256 - x, the rest 255 - x.
                for (s32 k = 0; k < elements; ++k) {
                    const u32 slot = frame.at(0u) + static_cast<u32>(k) * 4u;
                    const u32 digit = word(game, slot);
                    if (carry_flag == 0) {
                        if (digit != 0) {
                            carry_flag = 1;
                            put(game, slot, 256u - digit);
                        }
                    } else {
                        put(game, slot, 255u - digit);
                    }
                }
            }
            // The top word keeps only the bits below the byte boundary.
            if (scale_bits == 1 || scale_bits == 2) {
                const u32 slot = frame.at(0u) + static_cast<u32>(elements - 1) * 4u;
                put(game, slot, word(game, slot) & (scale_bits == 1 ? 0x7Fu : 0x3Fu));
            }
        }
        if (flag == 2) {
            // The fraction's complement, less 2^scale_bits when the digits carried.
            fraction = float_at(game, 0x08CB64FCu) - fraction;
            if (carry_flag != 0)
                fraction = fraction - func_08B6ECC4(game, static_cast<u32>(scale_bits), float_at(game, 0x08CB64FCu));
        }
        if (fraction != 0.0f) {
            // The fraction as a fixed-point value; 256 or more needs one more digit on top.
            const float scaled = func_08B6ECC4(game, static_cast<u32>(-scale_bits), fraction);
            s32 exponent = scale_bits;
            if (float_at(game, 0x08CB6500u) <= scaled) {
                const float quotient = static_cast<float>(gt::trunc_word(psp_mul(scaled, float_at(game, 0x08CB64E8u))));
                put(game, frame.at(0u) + static_cast<u32>(elements) * 4u, static_cast<u32>(gt::trunc_word(scaled + psp_mul(quotient, float_at(game, 0x08CB64ECu)))));
                elements += 1;
                put(game, frame.at(0u) + static_cast<u32>(elements) * 4u, static_cast<u32>(gt::trunc_word(quotient)));
                exponent = offset;
            } else {
                put(game, frame.at(0u) + static_cast<u32>(elements) * 4u, static_cast<u32>(gt::trunc_word(scaled)));
            }
            return publish(exponent, flag);
        }

        // No fraction left. A non-zero word at or above `rows` is published from the digit that holds it; otherwise the
        // array grows by the run of zero words below `rows` and the new rows are convolved from the values again.
        const s32 top_digit = elements - 1;
        bool republish = false;
        s32 exponent = 0;
        if (top_digit >= rows) {
            u32 found = 0u;
            for (s32 k = top_digit; k >= rows; --k) found |= word(game, frame.at(0u) + static_cast<u32>(k) * 4u);
            if (found != 0u) {
                s32 element = top_digit;
                exponent = offset - 0x10;
                if (word(game, frame.at(0u) + static_cast<u32>(top_digit) * 4u) == 0u) {
                    for (s32 k = top_digit - 1;; --k) {
                        const bool non_zero = word(game, frame.at(0u) + static_cast<u32>(k) * 4u) != 0u;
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
            return publish(exponent, flag);
        }
        s32 added = 1;
        for (s32 probe = rows - 1; word(game, frame.at(0u) + static_cast<u32>(probe) * 4u) == 0u; --probe) ++added;
        const s32 first_new_row = elements + 1;
        elements += added;
        s32 column = terms + first_new_row;
        // Index and values are read back from the frame.
        const u32 first_index = word(game, frame.at(0x140u));
        const Ptr<s32> source_values = word(game, frame.at(0x14Cu));
        for (s32 row = first_new_row; row <= elements; ++row, ++column) {
            const Ptr<s32> value_slot = address_of(source_values[first_index + static_cast<u32>(row)]);
            put_float(game, frame.at(0x50u) + static_cast<u32>(column) * 4u, static_cast<float>(*value_slot));
            float sum = 0.0f;
            for (s32 k = 0; k <= terms; ++k) {
                sum = sum + psp_mul(weights[k],
                                    float_at(game, frame.at(0x50u) + static_cast<u32>(column - k) * 4u));
            }
            put_float(game, frame.at(0xF0u) + static_cast<u32>(row) * 4u, sum);
        }
    }
}

// func_08B6DEF8(approximate = a0, x = f12, y = f13): the kernel of a sine / cosine on a small angle. |x| below 2^-27 (and truncating to 0) answers x. Otherwise z = x * x, p = the polynomial of
// the constants at 0x08CB6504..0x08CB6514 evaluated on z, q = x * z; with a0 == 0 the result is x + q * (z * p - c6), else x - (z * (y * c7 - q * p) - y + q * c6).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none that matter: below 2^-27 the truncation is always 0 (answers x), and both that arm and the polynomial arm (a0 == 0 and a0 != 0) are taken.
GT_FUNCTION(0x08B6DEF8u, func_08B6DEF8, Float, (Game &game, u32 a0, float x, float y)) {
    const bool full = a0 != 0u;
    const u32 magnitude = bits_of(x) & 0x7FFFFFFFu;
    if (!(static_cast<s32>(0x31FFFFFFu) < static_cast<s32>(magnitude)) && truncated_word(x) == 0u) {
        return x;
    }
    const float z = hot::psp_mul(x, x);
    float p = hot::psp_mul(z, float_at(game, 0x08CB6504u));
    const float q = hot::psp_mul(x, z);
    p = p - float_at(game, 0x08CB6508u);
    p = hot::psp_mul(z, p);
    p = p + float_at(game, 0x08CB650Cu);
    p = hot::psp_mul(z, p);
    p = p - float_at(game, 0x08CB6510u);
    p = hot::psp_mul(z, p);
    p = p + float_at(game, 0x08CB6514u);
    if (full) {
        const float f2 = hot::psp_mul(q, p);
        float f0 = float_at(game, 0x08CB651Cu);
        const float f1 = float_at(game, 0x08CB6518u);
        f0 = hot::psp_mul(y, f0);
        const float f1b = hot::psp_mul(q, f1);
        f0 = f0 - f2;
        f0 = hot::psp_mul(z, f0);
        f0 = f0 - y;
        f0 = f0 + f1b;
        x = x - f0;
    } else {
        float f0 = hot::psp_mul(z, p);
        f0 = f0 - float_at(game, 0x08CB6518u);
        f0 = hot::psp_mul(q, f0);
        x = x + f0;
    }
    return x;
}

GT_FUNCTION(0x08B6E524u, func_08B6E524, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B6EC94u, func_08B6EC94, Word, (Game &, float f0)) {
    return (std::bit_cast<u32>(f0) & 0x7FFFFFFFu) > 0x7F7FFFFFu ? 0u : 1u;
}

// func_08B6ECB0(x) -> whether x is a NaN; func_08B6EC94(x) -> whether it is finite (the absolute bits against 0x7F800000).
GT_FUNCTION(0x08B6ECB0u, func_08B6ECB0, Word, (Game &, float f0)) {
    return (std::bit_cast<u32>(f0) & 0x7FFFFFFFu) > 0x7F800000u ? 1u : 0u;
}

GT_FUNCTION(0x08B6EE30u, func_08B6EE30, Float, (Game &, float f0, float f1)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = bits_of(f0) & 0x7FFFFFFFu;
    kept_v1 = bits_of(f1) & 0x80000000u;
    answer_2 = answer | (kept_v1);
    return std::bit_cast<float>(answer_2);
}

// func_08B6EE4C(a, b) -> 0, 1 or 2 as the 64-bit a (a1:a0) is less than, equal to or greater than b (a3:a2): signed high words, unsigned low words.
GT_FUNCTION(0x08B6EE4Cu, func_08B6EE4C, Word, (Game &, u32 low_a, u32 a1, u32 low_b, u32 a3)) {
    const auto high_a = static_cast<s32>(a1), high_b = static_cast<s32>(a3);
    if (high_a < high_b) return 0u;
    else if (high_b < high_a) return 2u;
    else if (low_a < low_b) return 0u;
    else return low_b < low_a ? 2u : 1u;
}

// func_08B6EF68(low, high) -> f0: libgcc's 64-bit integer to float through doubles: (double) high x 2^32 (the double at
// 0x08CB6908) plus (double) low (as unsigned: + 2^32 when negative) with the soft-float helpers func_08B71CE0 (int to
// double), func_08B71394 (multiply), func_08B71328 (add) and func_08B71EC8 (to float). Values beyond 2^53 first get the
// low 11 bits folded into a sticky bit (0x800) so the double rounds like the float would.
GT_FUNCTION(0x08B6EF68u, func_08B6EF68, Float, (Game &game, u32 low, u32 high)) {
    u64 both_4 = 0u;
    Frame frame(game, 0x20u);
    const u32 biased_low = low - 1u;
    const u32 biased_high = high + 0x1FFFFFu + (biased_low < low ? 1u : 0u);
    const bool large = 0x3FFFFFu < biased_high || (biased_high == 0x3FFFFFu && !(biased_low < 0xFFFFFFFFu));
    if (large && (low & 0x7FFu) != 0u) low = (low & ~0x7FFu) | 0x800u;
    const u32 two32_low = word(game, 0x08CB6908u);
    const u32 two32_high = word(game, 0x08CB690Cu);
    const u64 both = func_08B71CE0(game, high);
    const u32 h_low = static_cast<u32>(both);
    const u64 both_2 = func_08B71394(game, h_low, static_cast<u32>(both >> 32), two32_low, two32_high);
    const u32 scaled_low = static_cast<u32>(both_2);
    const u32 scaled_high = static_cast<u32>(both_2 >> 32);
    const u64 both_3 = func_08B71CE0(game, low);
    u32 l_low = static_cast<u32>(both_3);
    u32 l_high = static_cast<u32>(both_3 >> 32);
    if (signed_of(low) < 0) {
        l_low = static_cast<u32>(both_4 = func_08B71328(game, l_low, l_high, two32_low, two32_high));
        l_high = static_cast<u32>(both_4 >> 32);
    }
    const u64 both_5 = func_08B71328(game, scaled_low, scaled_high, l_low, l_high);
    const u32 sum_low = static_cast<u32>(both_5);
    return func_08B71EC8(game, sum_low, static_cast<u32>(both_5 >> 32));
}

// func_08B6F518(a0:a1 = n, a2:a3 = d) -> v0:v1: signed 64-bit division, libgcc's divdi3 shape over the same unsigned
// core as func_08B702B4: the magnitudes are divided and the quotient negated when exactly one sign is negative; a zero
// divisor takes the core's `d0 = 1 / d0` step, which the Allegrex divu answers with 0xFFFFFFFF.
GT_FUNCTION(0x08B6F518u, func_08B6F518, DoubleWord, (Game &, u32 a0, u32 a1, u32 a2, u32 a3)) {
    u64 n = (u64{a1} << 32) | a0;
    u64 d = (u64{a3} << 32) | a2;
    bool negative = false;
    if (signed_of(a1) < 0) {
        negative = !negative;
        n = 0u - n;
    }
    if (signed_of(a3) < 0) {
        negative = !negative;
        d = 0u - d;
    }
    u64 q = n / (d != 0u ? d : 0xFFFFFFFFu);
    if (negative) q = 0u - q;
    return pair(static_cast<u32>(q), static_cast<u32>(q >> 32));
}

// Signed 64-bit remainder of the dividend pair by the divisor pair, with the console's break on a zero divisor.
GT_FUNCTION(0x08B6FBA4u, func_08B6FBA4, DoubleWord, (Game &game, u32 dividend_low, u32 dividend_high, u32 divisor_low, u32 divisor_high)) {
    const u64 dividend = (u64{dividend_high} << 32) | dividend_low;
    const u64 divisor = (u64{divisor_high} << 32) | divisor_low;
    const bool negative = static_cast<s32>(dividend_high) < 0;
    const u64 n = negative ? 0u - dividend : dividend;
    const u64 d = static_cast<s32>(divisor_high) < 0 ? 0u - divisor : divisor;
    if (d == 0u) {
        game.rt.unsupported(0x08B6FFDCu, 0x000001CDu, "break 0, 7: 64-bit remainder by zero");
        return 0u;
    }
    u64 r = n % d;
    if (negative) r = 0u - r;
    return pair(static_cast<u32>(r), static_cast<u32>(r >> 32));
}

} // namespace gt::game
