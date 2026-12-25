// New batch (main session 324): functions the synthetic gate could not run with useful inputs until the shapes in
// config/synth_shapes.txt described their arguments. Structured C written from tools.disasm; the shape lines are the
// spec for the generator's cases (one line per function, see the comment by the registration).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace big_08B6C518 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// 0x08B6C518 (a0 = x, a1 = y, a2 = e0, a3 = nx, t0 = prec, t1 = ipio2), 859 instructions.
// The double argument-reduction kernel of the libm (fdlibm's __kernel_rem_pio2, the code behind the double sin, cos and
// tan): x holds the nx 24-bit chunks of the input's mantissa as doubles, e0 is its binary exponent, prec (0..3) how many
// reduced words to answer and ipio2 the bits of 2/pi. v0 = n & 7; y receives two doubles of the reduced argument, three
// for prec 3, and nothing for a prec outside 0..3.
// Evidence for the identity: the 8-double PIo2 table at 0x08C965D0 (read in the fq loop) holds 1.570796251296997,
// 7.549789415861596e-08, 5.390302529957765e-15, ... exactly fdlibm's PIo2, and init_jk at 0x08C96610 is {2, 3, 4, 6}.
// The original has no FPU code: every double operation is a call into the soft-float library (0x08B71328 add,
// 0x08B712B0 sub, 0x08B71394 mul, 0x08B71CE0 int to double, 0x08B71DC8 double to int, 0x08B71B30 ordered compare,
// 0x08B71980 not-equal test, 0x08B6E290 floor, 0x08B6E74C scalbn), and the harness compares those calls, their
// arguments and the frame the callees can see. So each operation here is that call, in the asm's order, and the
// frame slots the asm spills (sp+0x230..0x274: q0, the scale exponent, jv, jx, jz, the pointers, n, ih and the
// loop counters) are written when and with what the asm writes them. The doubles are {low, high} word pairs.
struct D {
    u32 lo;
    u32 hi;
};
D load(Runtime &rt, u32 address) { return {word(rt, address), word(rt, address + 4u)}; }
void store(Runtime &rt, u32 address, D value) {
    put(rt, address, value.lo);
    put(rt, address + 4u, value.hi);
}

struct Soft {
    Runtime &rt;
    AllegrexContext &ctx;
    // Only the registers the callee reads are passed (and so counted as set by the harness), as in the asm.
    GuestResult call(u32 target, std::initializer_list<u32> args) {
        u32 index = 4;
        for (const u32 value : args) ctx.gpr[index++] = value;
        const GuestResult result = call_guest(rt, ctx, target, args, {});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.gpr[5] = result.a1;
        return result;
    }
    D pair(u32 target, D a, D b) {
        const GuestResult r = call(target, {a.lo, a.hi, b.lo, b.hi});
        return {r.v0, r.v1};
    }
    D add(D a, D b) { return pair(0x08B71328u, a, b); }
    D sub(D a, D b) { return pair(0x08B712B0u, a, b); }
    D mul(D a, D b) { return pair(0x08B71394u, a, b); }
    D i2d(u32 value) {
        const GuestResult r = call(0x08B71CE0u, {value});
        return {r.v0, r.v1};
    }
    s32 d2i(D a) { return static_cast<s32>(call(0x08B71DC8u, {a.lo, a.hi}).v0); }
    s32 compare(D a, D b) { return static_cast<s32>(call(0x08B71B30u, {a.lo, a.hi, b.lo, b.hi}).v0); }
    u32 not_equal(D a, D b) { return call(0x08B71980u, {a.lo, a.hi, b.lo, b.hi}).v0; }
    D floor_(D a) {
        const GuestResult r = call(0x08B6E290u, {a.lo, a.hi});
        return {r.v0, r.v1};
    }
    D scalbn(D a, s32 exponent) {
        const GuestResult r = call(0x08B6E74Cu, {a.lo, a.hi, static_cast<u32>(exponent)});
        return {r.v0, r.v1};
    }
};

void func_08B6C518(Runtime &rt, AllegrexContext &ctx) {
    const u32 x_address = ctx.gpr[4];
    const u32 y_address = ctx.gpr[5];
    const s32 exponent = static_cast<s32>(ctx.gpr[6]);
    const s32 count = static_cast<s32>(ctx.gpr[7]);
    const s32 precision = static_cast<s32>(ctx.gpr[8]);
    const u32 two_over_pi = ctx.gpr[9];
    const u32 saved_ra = ctx.gpr[31];
    GuestFrame frame(ctx, 0x2B0u);
    Soft m{rt, ctx};

    // The asm's frame: iq[] at sp+0, f[] at +0x50, fq[] at +0xF0, q[] at +0x190, in the guest frame so an out-of-contract
    // nx or prec touches the words the original's stack would.
    const auto iq_at = [&](s32 i) { return frame.at(0u) + 4u * static_cast<u32>(i); };
    const auto f_at = [&](s32 i) { return frame.at(0x50u) + 8u * static_cast<u32>(i); };
    const auto fq_at = [&](s32 i) { return frame.at(0xF0u) + 8u * static_cast<u32>(i); };
    const auto q_at = [&](s32 i) { return frame.at(0x190u) + 8u * static_cast<u32>(i); };
    const auto slot = [&](u32 offset) { return frame.at(offset); };
    const auto spill = [&](u32 offset, u32 value) { put(rt, slot(offset), value); };
    const auto slot_s = [&](u32 offset) { return static_cast<s32>(word(rt, slot(offset))); };
    const auto iq_get = [&](s32 i) { return static_cast<s32>(word(rt, iq_at(i))); };
    const auto iq_put = [&](s32 i, s32 value) { put(rt, iq_at(i), static_cast<u32>(value)); };

    // Prologue (0x08B6C518..0x08B6C5D4): jv = (e0-3)/24 by the reciprocal multiply, jk = init_jk[prec], jx = nx-1.
    const s32 e3 = exponent - 3;
    s32 jv = static_cast<s32>((static_cast<std::int64_t>(e3) * 0x2AAAAAABll) >> 32) >> 2;
    jv -= e3 >> 31;
    const s32 jk = static_cast<s32>(word(rt, 0x08C96610u + 4u * static_cast<u32>(precision)));
    const s32 jx = count - 1;
    spill(0x2A4u, saved_ra);
    spill(0x2A0u, ctx.gpr[30]);
    for (u32 reg = 0; reg < 8u; ++reg) spill(0x280u + 4u * reg, ctx.gpr[16 + reg]);
    spill(0x264u, static_cast<u32>(precision));
    spill(0x250u, static_cast<u32>(jv));
    spill(0x25Cu, x_address);
    spill(0x260u, y_address);
    spill(0x268u, two_over_pi);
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
            u32 source = two_over_pi + 4u * static_cast<u32>(index);
            s32 i = 0;
            s32 counter = 0;
            do {
                ++counter;
                D value{0u, 0u};
                if (index >= 0) value = m.i2d(word(rt, source));
                store(rt, f_at(i), value);
                ++index;
                source += 4u;
                ++i;
            } while (!(last < counter));
        }
    }

    // q[i] = sum(j=0..jx) x[j]*f[jx+i-j], i = 0..jk. The asm reloads jk, jx and x from their slots in the loops (0x08B6C628,
    // 0x08B6C638, 0x08B6C64C, 0x08B6C690, 0x08B6C6A8), and a call may change what those slots read.
    if (!(slot_s(0x24Cu) < 0)) {
        s32 i = 0;
        s32 limit;
        u32 qp = q_at(0);
        do {
            D sum{0u, 0u};
            const s32 jx_s = slot_s(0x254u);
            if (!(jx_s < 0)) {
                u32 xp = word(rt, slot(0x25Cu));
                u32 fp = f_at(jx_s + i);
                s32 j = 0;
                do {
                    const D xv = load(rt, xp);
                    const D fv = load(rt, fp);
                    ++j;
                    xp += 8u;
                    const D product = m.mul(xv, fv);
                    sum = m.add(sum, product);
                    fp -= 8u;
                } while (!(slot_s(0x254u) < j));
            }
            limit = slot_s(0x24Cu);  // read before the store: q[] overruns the slots when jk is wild (0x08B6C6A8)
            store(rt, qp, sum);
            ++i;
            qp += 8u;
        } while (!(limit < i));
    }
    spill(0x258u, word(rt, slot(0x24Cu)));  // jz = jk, read back from its slot (0x08B6C6C4)

    // The epilogue (0x08B6CE10): n from its slot, then ra, fp and s0-s7 reloaded from the prologue's save slots.
    const auto finish = [&] {
        const u32 n_slot = word(rt, slot(0x248u));
        ctx.gpr[31] = word(rt, slot(0x2A4u));
        ctx.gpr[30] = word(rt, slot(0x2A0u));
        for (u32 reg = 0; reg < 8u; ++reg) ctx.gpr[16 + reg] = word(rt, slot(0x280u + 4u * reg));
        ctx.gpr[2] = n_slot & 7u;
    };

    D z{0u, 0u};
    for (;;) {  // 0x08B6C6D0: distil, take the integer part, test the fraction
        s32 jz = slot_s(0x258u);
        z = load(rt, q_at(jz));
        if (jz > 0) {
            u32 qp = q_at(jz - 1);
            s32 i = 0;
            do {
                const D scaled_down = m.mul(z, load(rt, 0x08CB6868u));
                const s32 digit_int = m.d2i(scaled_down);
                const D fw = m.i2d(static_cast<u32>(digit_int));
                const D product = m.mul(fw, load(rt, 0x08CB6870u));
                const D remainder = m.add(z, product);
                const s32 low = m.d2i(remainder);
                iq_put(i, low);
                z = m.add(fw, load(rt, qp));
                ++i;
                qp -= 8u;
            } while (i != slot_s(0x258u));
        }

        const D zs = m.scalbn(z, slot_s(0x230u));
        const D tenth = m.mul(zs, load(rt, 0x08CB6878u));
        const D flo = m.floor_(tenth);
        const D eight = m.mul(flo, load(rt, 0x08CB6880u));
        z = m.add(zs, eight);
        const s32 n = m.d2i(z);
        spill(0x248u, static_cast<u32>(n));
        const D nd = m.i2d(static_cast<u32>(n));
        z = m.sub(z, nd);

        s32 ih;
        if (slot_s(0x230u) > 0) {
            const s32 shift = 24 - slot_s(0x230u);
            const s32 digit = iq_get(slot_s(0x258u) - 1);
            const s32 high = digit >> (shift & 31);
            const s32 rest = digit - (high << (shift & 31));
            ih = rest >> ((23 - slot_s(0x230u)) & 31);
            const s32 n_now = slot_s(0x248u) + high;
            spill(0x240u, static_cast<u32>(ih));
            spill(0x248u, static_cast<u32>(n_now));
            iq_put(slot_s(0x258u) - 1, rest);
        } else if (slot_s(0x230u) == 0) {
            ih = iq_get(slot_s(0x258u) - 1) >> 23;
            spill(0x240u, static_cast<u32>(ih));
        } else {
            spill(0x240u, 0u);
            if (m.compare(z, load(rt, 0x08CB6888u)) < 0) {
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
                const D one = load(rt, 0x08CB6890u);
                z = m.sub(one, z);
                if (carry != 0) {
                    const D unit = m.scalbn(one, slot_s(0x230u));
                    z = m.sub(z, unit);
                }
            }
        }

        if (m.not_equal(z, D{0u, 0u}) != 0u) break;  // z != 0: scale it back (0x08B6CB54)

        // z == 0: are the digits above jk all zero? (jz and jk are read back from their slots, 0x08B6C95C..0x08B6C9A4)
        jz = slot_s(0x258u);
        const s32 top = jz - 1;
        bool chop = false;
        if (!(top < slot_s(0x24Cu))) {
            u32 bits = 0;
            s32 i = top;
            for (;;) {
                const u32 v = word(rt, iq_at(i));
                --i;
                bits |= v;
                if (i < slot_s(0x24Cu)) break;
            }
            if (bits != 0u) chop = true;
        }
        if (chop) {  // 0x08B6CED8: drop the zero digits
            spill(0x244u, static_cast<u32>(slot_s(0x244u) - 0x30));
            spill(0x258u, static_cast<u32>(top));
            u32 v = word(rt, iq_at(top));
            while (v == 0u) {
                const s32 current = slot_s(0x258u);
                const s32 exponent_now = slot_s(0x244u);
                v = word(rt, iq_at(current - 1));
                spill(0x258u, static_cast<u32>(current - 1));
                spill(0x244u, static_cast<u32>(exponent_now - 0x18));
            }
            goto scale_back;
        }

        // Recompute with more of 2/pi: needed = how many digits below jk are zero, plus one.
        {
            const s32 jk_s = slot_s(0x24Cu);
            s32 needed = 1;
            if (iq_get(jk_s - 1) == 0) {
                u32 p = iq_at(jk_s - 2);
                u32 v;
                do {
                    v = word(rt, p);
                    ++needed;
                    p -= 4u;
                } while (v == 0u);
            }
            const s32 old_jz = slot_s(0x258u);
            const s32 next = old_jz + 1;
            spill(0x258u, static_cast<u32>(old_jz + needed));
            const s32 jx_s = slot_s(0x254u);
            const s32 jv_s = slot_s(0x250u);
            const u32 ipio_s = word(rt, slot(0x268u));
            const s32 a2 = jx_s + next;
            u32 qp = q_at(next);
            u32 ip = ipio_s + 4u * static_cast<u32>(jv_s + next);
            u32 fp = f_at(a2);
            spill(0x234u, static_cast<u32>(a2));
            s32 s3 = next;
            for (;;) {
                D sum{0u, 0u};
                const D value = m.i2d(word(rt, ip));
                store(rt, fp, value);
                if (!(slot_s(0x254u) < 0)) {
                    u32 fq = f_at(slot_s(0x234u));
                    u32 xp = word(rt, slot(0x25Cu));
                    s32 j = 0;
                    do {
                        const D xv = load(rt, xp);
                        const D fv = load(rt, fq);
                        ++j;
                        xp += 8u;
                        const D product = m.mul(xv, fv);
                        sum = m.add(sum, product);
                        fq -= 8u;
                    } while (!(slot_s(0x254u) < j));
                }
                const s32 t0 = slot_s(0x234u);
                const s32 limit = slot_s(0x258u);
                ++s3;
                store(rt, qp, sum);
                ip += 4u;
                fp += 8u;
                qp += 8u;
                spill(0x234u, static_cast<u32>(t0 + 1));
                if (limit < s3) break;
            }
        }
    }
    {
        // z != 0 (0x08B6CB54): z * 2^-q0 and the split into one more digit when it reaches 2^24.
        const D zz = m.scalbn(z, -slot_s(0x230u));
        if (m.compare(zz, load(rt, 0x08CB6898u)) >= 0) {
            const D scaled_down = m.mul(zz, load(rt, 0x08CB6868u));
            const s32 digit_int = m.d2i(scaled_down);
            const D fw = m.i2d(static_cast<u32>(digit_int));
            const s32 jz_low = slot_s(0x258u);  // 0x08B6D15C: t1, the index of the digit written below
            const D product = m.mul(fw, load(rt, 0x08CB6870u));
            const D remainder = m.add(zz, product);
            spill(0x258u, static_cast<u32>(slot_s(0x258u) + 1));  // read after the add (0x08B6D194), stored in the d2i call's delay slot
            const s32 low = m.d2i(remainder);
            put(rt, iq_at(jz_low), static_cast<u32>(low));
            const u32 high_address = iq_at(slot_s(0x258u));
            put(rt, high_address, static_cast<u32>(m.d2i(fw)));
        } else {
            const s32 jz_now = slot_s(0x258u);
            const s32 digit = m.d2i(zz);
            put(rt, iq_at(jz_now), static_cast<u32>(digit));
            spill(0x244u, static_cast<u32>(slot_s(0x230u)));
        }
    }
scale_back:
    {
        // q[i] = 2^e * iq[i], the scale dropping 24 bits per digit; then fq[] = PIo2 * q[].
        D scale = m.scalbn(load(rt, 0x08CB6890u), slot_s(0x244u));
        const s32 jz = slot_s(0x258u);
        if (!(jz < 0)) {
            u32 ip = iq_at(jz);
            u32 qp = q_at(jz);
            const s32 total = jz + 1;
            s32 done = 0;
            do {
                const D digit = m.i2d(word(rt, ip));
                ++done;
                ip -= 4u;
                const D scaled_digit = m.mul(scale, digit);
                store(rt, qp, scaled_digit);
                scale = m.mul(scale, load(rt, 0x08CB6868u));
                qp -= 8u;
            } while (done != total);
            s32 s5 = 0;
            do {
                D sum{0u, 0u};
                const s32 jz_i = slot_s(0x258u);
                const s32 jk_i = slot_s(0x24Cu);
                if (!(jk_i < 0)) {
                    u32 table = 0x08C965D0u;
                    u32 qq = q_at(jz_i - s5);
                    s32 k = 0;
                    for (;;) {
                        const D a = load(rt, table);
                        const D b = load(rt, qq);
                        ++k;
                        table += 8u;
                        const D product = m.mul(a, b);
                        sum = m.add(sum, product);
                        qq += 8u;
                        if (slot_s(0x24Cu) < k) break;
                        if (s5 < k) break;
                    }
                }
                store(rt, fq_at(s5), sum);
                ++s5;
            } while (s5 != total);
        }
    }

    // Compress fq[] into y[] (prec 0..3), flipping the sign when the fraction was above one half (ih). The slots are
    // read where the asm reads them, after each run of calls.
    const s32 prec = slot_s(0x264u);
    const auto signed_hi = [&](u32 hi) { return slot_s(0x240u) != 0 ? hi ^ 0x80000000u : hi; };
    if (prec < 3) {
        if (prec < 0) {
            finish();
            return;
        }
        const s32 jz_a = slot_s(0x258u);
        D sum{0u, 0u};
        if (!(jz_a < 0)) {
            u32 fp = fq_at(jz_a);
            s32 done = 0;
            do {
                sum = m.add(sum, load(rt, fp));
                ++done;
                fp -= 8u;
            } while (done != jz_a + 1);
        }
        const bool negate = slot_s(0x240u) != 0;
        const u32 y0 = word(rt, slot(0x260u));
        store(rt, y0, D{sum.lo, negate ? sum.hi ^ 0x80000000u : sum.hi});
        if (prec == 0) {
            finish();
            return;
        }
        D rest = m.sub(load(rt, fq_at(0)), sum);
        if (slot_s(0x258u) > 0) {
            u32 fp = fq_at(1);
            s32 i = 1;
            do {
                rest = m.add(rest, load(rt, fp));
                ++i;
                fp += 8u;
            } while (!(slot_s(0x258u) < i));
        }
        const bool negate2 = slot_s(0x240u) != 0;
        const u32 y1 = word(rt, slot(0x260u));
        store(rt, y1 + 8u, D{rest.lo, negate2 ? rest.hi ^ 0x80000000u : rest.hi});
        finish();
        return;
    }
    if (prec != 3) {
        finish();
        return;
    }
    // prec 3: two passes of the Kahan-style renormalisation, then three words out.
    D tail{0u, 0u};
    const s32 jz_p = slot_s(0x258u);
    if (jz_p > 0) {
        const s32 s5 = jz_p * 8;
        spill(0x270u, static_cast<u32>((jz_p - 1) * 8));
        spill(0x238u, 0u);
        u32 fp = fq_at(jz_p - 1);
        do {
            const u32 t0 = word(rt, slot(0x270u));
            const D a = load(rt, fp);
            const u32 s4 = fp + static_cast<u32>(s5) - t0;
            const D b = load(rt, s4);
            const u32 counter = word(rt, slot(0x238u));
            const D pair = m.add(a, b);
            spill(0x238u, counter + 1u);
            const D rest = m.sub(a, pair);
            const D bb = m.add(b, rest);
            store(rt, s4, bb);
            store(rt, fp, pair);
            fp -= 8u;
        } while (slot_s(0x238u) != slot_s(0x258u));
    }
    const s32 jz_q = slot_s(0x258u);
    if (!(jz_q < 2)) {
        u32 s7 = fq_at(jz_q - 1);
        const u32 a2 = fq_at(jz_q);
        spill(0x274u, static_cast<u32>(jz_q - 1));
        spill(0x23Cu, a2);
        spill(0x26Cu, a2 - s7);
        s32 fpc = 0;
        do {
            const u32 v0 = word(rt, slot(0x26Cu));
            const D a = load(rt, s7);
            const u32 s6 = v0 + s7;
            const D b = load(rt, s6);
            const D pair = m.add(a, b);
            const D rest = m.sub(a, pair);
            const D bb = m.add(b, rest);
            store(rt, s6, bb);
            ++fpc;
            const s32 v1 = slot_s(0x274u);
            store(rt, s7, pair);
            if (v1 == fpc) break;
            s7 -= 8u;
        } while (true);
        u32 s4 = word(rt, slot(0x23Cu));
        s32 s0 = 0;
        for (;;) {
            tail = m.add(tail, load(rt, s4));
            const s32 a0 = slot_s(0x274u);
            ++s0;
            s4 -= 8u;
            if (a0 == s0) break;
        }
    }
    const D f0 = load(rt, fq_at(0));
    const D f1 = load(rt, fq_at(1));
    const bool negate = slot_s(0x240u) != 0;
    const u32 y = word(rt, slot(0x260u));
    store(rt, y, D{f0.lo, negate ? f0.hi ^ 0x80000000u : f0.hi});
    store(rt, y + 8u, D{f1.lo, negate ? f1.hi ^ 0x80000000u : f1.hi});
    store(rt, y + 0x10u, D{tail.lo, negate ? tail.hi ^ 0x80000000u : tail.hi});
    finish();
}

} // namespace
} // namespace big_08B6C518
} // namespace gt::game

// The synthetic inputs: config/synth_shapes.txt shapes a0 (x) over a 256-byte slot, and config/synth_corpus/08B6C518.txt
// holds 20 hand-built cases (e0 = 10, 24, 30, 57, 100 x prec 0..3, x as three 24-bit chunks, fdlibm's 2/pi table at t1),
// because a2 / a3 / t0 are plain ints the shape language cannot bound. The default synthetic run compares them all.
// Every double operation is a guest call into the soft-float library and every frame slot the asm reads after a call is
// read at the same point here (the equivalence oracle gives such a read a fresh value after each call), which is why
// the code reads slots (0x24C jk, 0x254 jx, 0x258 jz, 0x230 q0, ...) where a value could have been kept in a local.
#define BIG_08B6C518(address, name, kind) GT_DECOMP(address, gt::game::big_08B6C518::name, gt::ReturnKind::kind)
BIG_08B6C518(0x08B6C518u, func_08B6C518, Word);
