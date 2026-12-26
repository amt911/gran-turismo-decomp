// Functions that share the helpers of this file.
#include "gt/functions/088C.hpp"
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 mips_hi(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0u;
    return static_cast<u32>(signed_of(dividend) % signed_of(divisor));
}

} // namespace

// func_088CB9B0(self, n): a ring of 0x24 records of 0x24 bytes at self + 0x640 whose head index is self[0xB50]. i = (self[0xB50] + n) wrapped below 0x24 (one subtraction of 0x24, signed compare), j = i + 1 wrapped the same way; low = float self[0xB58], high = float self[0xB54]. A record's float x = r[0x18] is "inside" when low < x < high. The weights r_i[0x1C] and r_j[0x1C] move 2 % (0x3CA3D70A) of the way
// to 0.0 (inside) or 1.0 (outside) — r_i[0x1C] += ((inside_i ? 0 : 1) - r_i[0x1C]) * 0.02f, the same for r_j — and are clamped to [0, 1]. Then r_i[0x20] = 0.5f for n < 0x1F, ((1 - (n - 0x1E) / 5) * 0.5f) * 0.5f above and ((n / 0.0f) * 0.5f) * 0.5f for a negative n; when i is not a multiple of self[0x600] (mfhi of the signed div; a zero divisor leaves hi = i) r_i[0x20] = (1 - r_i[0x1C]) * that value.
// v0 = self[0x600], v1 = i % self[0x600] (the div's HI).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (!(j < 0x24)) j = i - 0x23;`; `const bool inside_i = low < xi && xi < high;`; `const bool inside_j = low < xj && xj < high;`; `wi = wi + psp_mul((inside_i ? 0.0f : 1.0f) - wi, rate);`; `wj = wj + psp_mul((inside_j ? 0.0f : 1.0f) - wj, rate);`; `if (wi < 0.0f) wi = 0.0f;`; `if (1.0f < wi) wi = 1.0f;`; `if (wj < 0.0f) wj = 0.0f;`; `if (1.0f < wj) wj = 1.0f;`; `if (n < 0) {`
GT_FUNCTION(0x088CB9B0u, func_088CB9B0, Void, (Game &game, u32 self, s32 n)) {
    s32 i = signed_of(word(game, self + 0xB50u) + static_cast<u32>(n));
    if (!(i < 0x24)) i -= 0x24;
    s32 j = i + 1;
    if (!(j < 0x24)) j = i - 0x23;
    const auto record = [&](s32 index) { return self + 0x640u + 36u * static_cast<u32>(index); };
    const u32 ri = record(i), rj = record(j);
    const u32 window = self + 0xB50u;  // t0 of the asm
    const float low = float_at(game, window + 8u), high = float_at(game, window + 4u);
    const float xi = float_at(game, ri + 0x18u), xj = float_at(game, rj + 0x18u);
    const bool inside_i = low < xi && xi < high;
    const bool inside_j = low < xj && xj < high;
    const float rate = std::bit_cast<float>(0x3CA3D70Au);
    float wi = float_at(game, ri + 0x1Cu);
    wi = wi + hot::psp_mul((inside_i ? 0.0f : 1.0f) - wi, rate);
    float wj = float_at(game, rj + 0x1Cu);
    wj = wj + hot::psp_mul((inside_j ? 0.0f : 1.0f) - wj, rate);
    if (wi < 0.0f) wi = 0.0f;
    if (1.0f < wi) wi = 1.0f;
    if (wj < 0.0f) wj = 0.0f;
    if (1.0f < wj) wj = 1.0f;
    put_float(game, ri + 0x1Cu, wi);
    put_float(game, rj + 0x1Cu, wj);
    float scale;
    if (n < 0) {
        scale = hot::psp_mul(hot::psp_mul(static_cast<float>(n) / 0.0f, 0.5f), 0.5f);
    } else if (n < 0x1F) {
        scale = 0.5f;
    } else {
        scale = hot::psp_mul(hot::psp_mul(1.0f - static_cast<float>(n - 0x1E) / 5.0f, 0.5f), 0.5f);
    }
    put_float(game, ri + 0x20u, scale);
    const u32 divisor = word(game, self + 0x600u);
    const u32 remainder = mips_hi(static_cast<u32>(i), divisor);
    if (remainder != 0u) put_float(game, ri + 0x20u, hot::psp_mul(1.0f - wi, scale));
}

// func_08905300(f12 = t, out, obj, arr): out = {x, y} floats, v0 = out. When t > 0 and not above obj[0x14] the search starts from t (f12 = t); otherwise (t <= 0 or obj[0x14] < t) a probe is made first: sp[0x14..0x1C] = arr[0..2] with sp[0x18] += 0.5f, sp[0x50] = 0, sp[0x54] = -1, func_08904A04(obj, sp + 0x20, sp + 0x14), sp[4] = sp[0x50], sp[8] = sp[0x54] and w = func_08904E08(obj, sp + 0x14, sp + 4) (f0, also stored at sp[0xC]); w < 0.0f gives out = {0.0f, -1.0f} and ends,
// otherwise t = w when 0.0f < w, else 0.0f. Then n = halfword obj[0x3C] (zero: out = {0, -1.0f}) and s = func_0890345C(obj) (f12 = t); for i = 0, 1, ...: s = s - i (i even) or s + i (i odd), k = (s < 0 ? s + n : s) mod n, func_08905000(sp + 0xC, obj, arr, obj[0x60] + 40 * k, obj[0x60] + 40 * (k + 1) (0 added instead when k + 1 == n)) fills sp[0xC] and sp[0x10]; when 0.0f <= sp[0x10] the answer is out = {sp[0xC], sp[0x10]} and the loop ends; after n rounds (n re-read from obj[0x3C] every round) out = {0, -1.0f}.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (t <= 0.0f || float_at(rt, obj + 0x14u) < t) {`; `for (u32 offset = 0u; offset != 0xCu; offset += 4u) put(rt, frame.at(0x14u) + offset, word(r...`; `if (w < 0.0f) {`; `t = (0.0f < w) ? float_at(rt, frame.at(0xCu)) : float_at(rt, frame.at(0u));`; `if (n != 0u) {`; `start = (round & 1u) == 0u ? start - round : start + round;`; `const u32 wrapped = signed_of(start) < 0 ? start + n : start;`; `const u32 next = base + ((n == k + 1u) ? 0u : 40u * (k + 1u));`; `if (0.0f <= found) {`; `if (!(signed_of(round) < signed_of(n))) break;`
GT_FUNCTION(0x08905300u, func_08905300, Void, (Game &game, u32 out, u32 obj, u32 arr, float t)) {
    Frame frame(game, 0x90u);
    if (t <= 0.0f || float_at(game, obj + 0x14u) < t) {
        put(game, frame.at(0x54u), 0xFFFFFFFFu);
        put(game, frame.at(0x50u), 0u);
        for (u32 offset = 0u; offset != 0xCu; offset += 4u) put(game, frame.at(0x14u) + offset, word(game, arr + offset));
        put_float(game, frame.at(0x18u), float_at(game, frame.at(0x18u)) + 0.5f);
        func_08904A04(game, obj, frame.at(0x20u), frame.at(0x14u));
        put(game, frame.at(4u), word(game, frame.at(0x50u)));
        put(game, frame.at(8u), word(game, frame.at(0x54u)));
        const float w = func_08904E08(game, obj, frame.at(0x14u), frame.at(4u));
        put_float(game, frame.at(0xCu), w);
        if (w < 0.0f) {
            put_float(game, out, 0.0f);
            put_float(game, out + 4u, -1.0f);
            return;
        }
        put_float(game, frame.at(0u), 0.0f);
        t = (0.0f < w) ? float_at(game, frame.at(0xCu)) : float_at(game, frame.at(0u));
    }
    u32 start = func_0890345C(game, obj, t);
    u32 n = u16_at(game, obj + 0x3Cu);
    if (n != 0u) {
        for (u32 round = 0u;;) {
            start = (round & 1u) == 0u ? start - round : start + round;
            const u32 wrapped = signed_of(start) < 0 ? start + n : start;
            const u32 k = mips_hi(wrapped, n);
            const u32 base = word(game, obj + 0x60u);
            ++round;
            const u32 current = base + 40u * k;
            const u32 next = base + ((n == k + 1u) ? 0u : 40u * (k + 1u));
            func_08905000(game, frame.at(0xCu), obj, arr, current, next);
            const float found = float_at(game, frame.at(0x10u));
            if (0.0f <= found) {
                put_float(game, out + 4u, found);
                put_float(game, out, float_at(game, frame.at(0xCu)));
                return;
            }
            n = u16_at(game, obj + 0x3Cu);
            if (!(signed_of(round) < signed_of(n))) break;
        }
    }
    put_float(game, out + 4u, -1.0f);
    put(game, out, 0u);
}

} // namespace gt::game
