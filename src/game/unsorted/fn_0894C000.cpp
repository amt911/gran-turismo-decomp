// Functions from 0894C000 on, in address order.
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;

// func_0894C240(this, x, y) -> func_0894C178(this, (s16) x, (s16) y), at most the float at +0xFC plus 1.
GT_FUNCTION(0x0894C240u, func_0894C240, Float, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    const auto x = static_cast<u32>(static_cast<s32>(static_cast<s16>(a1)));
    const auto y = static_cast<u32>(static_cast<s32>(static_cast<s16>(a2)));
    float value;
    {
        Frame frame(game, 0x10u);
        value = func_0894C178(game, self, x, y, a3);
    }
    const float limit = float_at(game, self + 0xFCu) + 1.0f;
    if (limit < value) value = limit;
    return value;
}

// 0x0894C460 (a0 = output record, a1 = input record, a2 = a count, a3 = passed on to 0x0894C294). The input's byte at +0xBF is the
// number of points n. The output gets: the halves at +0xCE / +0xCC (10x and 100x of input bytes/halves), the n floats at +0xC (input
// bytes at +0xC0 times 100 * 0.0262), the n floats at +0x6C (a curve from 0x08960BE8 or a ramp, times the +0xD8 halves and 9.8),
// then 0x08946734 / 0x0894C294 run, the +0x6C floats are scaled by the ratio of 0x0894C240 and 0x0894C178 and the +0xDC / +0xE0 floats
// come from the count. The input's half at +0xD8 + 2(n - 1) is filled from +0xD4 + 2n when it is 0.
GT_FUNCTION(0x0894C460u, func_0894C460, Void, (Game &game, u32 out, u32 in, s32 count, u32 saved_a3)) {
    u32 answer = 0u;
    Frame frame(game, 0x70u);
    const u32 scratch = frame.at(0u);
    put(game, frame.at(0x10u), saved_a3);
    s32 wide = s16_at(game, in + 0x120u);
    if (wide == 0) wide = static_cast<s32>(u8_at(game, in + 0xBCu));
    put16(game, out + 0xCEu, static_cast<u16>(wide * 10));
    u32 tens = u8_at(game, in + 0xBDu);
    if (tens == 0u) tens = u8_at(game, in + 0xBFu + u8_at(game, in + 0xBFu));
    put16(game, out + 0xCCu, static_cast<u16>(tens * 100u));
    {
        const s32 floor_value = static_cast<s32>(u8_at(game, in + 0xBEu) * 100u + 0xC8u);
        if (static_cast<s32>(u16_at(game, out + 0xCCu)) < floor_value) put16(game, out + 0xCCu, static_cast<u16>(floor_value));
    }
    const s32 points = static_cast<s32>(u8_at(game, in + 0xBFu));
    const u32 last_half = in + 0xD8u + 2u * static_cast<u32>(points - 1);
    if (s16_at(game, last_half) == 0) put16(game, last_half, static_cast<u16>(u16_at(game, in + 0xD4u + 2u * static_cast<u32>(points))));
    for (s32 i = 0; i < points; ++i)
        put_float(game, out + 0xCu + 4u * static_cast<u32>(i), hot::psp_mul(static_cast<float>((static_cast<s32>(u8_at(game, in + 0xC0u + static_cast<u32>(i)) * 100u))), float_of(0x3DD67750u)));
    const s32 mode = static_cast<s8>(u8_at(game, in + 0xBu));
    float scale_a;  // f21
    float scale_b;  // f22
    if (mode != 0) {
        const float k = static_cast<float>(mode) / float_of(0x42C80000u);
        const float first = static_cast<float>((static_cast<s32>(u8_at(game, 0x08CDE096u)))) / float_of(0xC2C80000u);
        const float second = static_cast<float>((static_cast<s32>(u8_at(game, 0x08CDE097u)))) / float_of(0x42C80000u);
        scale_a = hot::psp_mul(k, first) + float_of(0x3F800000u);
        scale_b = hot::psp_mul(k, second) + float_of(0x3F800000u);
    } else {
        scale_a = float_of(0x3F800000u);
        if (u16_at(game, in + 0x10Cu) != 0u) scale_a = hot::psp_mul(static_cast<float>((static_cast<s32>(u16_at(game, in + 0x10Cu)))), float_of(0x3C23D70Au));
        scale_b = float_of(0x3F800000u);
        if (u16_at(game, in + 0x10Au) != 0u) scale_b = hot::psp_mul(static_cast<float>((static_cast<s32>(u16_at(game, in + 0x10Au)))), float_of(0x3A83126Fu));
    }
    float last_point = float_at(game, out + 8u + 4u * static_cast<u32>(points));  // f23
    float factor = float_of(0x3C23D70Au);                                          // f24
    const float first_point = float_at(game, out + 0xCu);                          // f20
    if (u16_at(game, in + 0x108u) != 0u) {
        const float scaled = hot::psp_mul(static_cast<float>((static_cast<s32>(u16_at(game, in + 0x108u)))), float_of(0x3A83126Fu));
        factor = hot::psp_mul(scaled, factor);
    }
    const u32 percent = u8_at(game, in + 7u);
    if (percent != 0u && percent != 0x64u) factor = hot::psp_mul(factor, static_cast<float>((static_cast<s32>(percent))) / float_of(0x42C80000u));
    const u32 kind = u8_at(game, in + 0xCu);
    const float floor_factor = hot::psp_mul(factor, static_cast<float>((static_cast<s32>(u8_at(game, 0x08CDE095u)))) / float_of(0x42C80000u));  // f26
    func_08960A48(game, scratch, kind < 3u ? kind : 0u, u8_at(game, 0x08CDE094u));
    if (points > 0) {
        last_point = last_point - first_point;
        scale_b = scale_b - scale_a;
        for (s32 i = 0; i < points; ++i) {
            float value;
            const float point = float_at(game, out + 0xCu + 4u * static_cast<u32>(i));
            if (mode != 0) {
                const float curve = func_08960BE8(game, scratch, 0u, (point - first_point) / last_point);
                value = hot::psp_mul(factor, scale_a + hot::psp_mul(curve, scale_b));
                if (value < floor_factor) value = floor_factor;
            } else {
                value = hot::psp_mul(factor, scale_a + hot::psp_mul(scale_b, point - first_point) / last_point);
            }
            s32 half = s16_at(game, in + 0xD8u + 2u * static_cast<u32>(i));
            if (half < -1) half += 0x10000;
            put_float(game, out + 0x6Cu + 4u * static_cast<u32>(i), hot::psp_mul(value, hot::psp_mul(static_cast<float>(half), float_of(0x411CCCCDu))));
        }
    }
    func_08946734(game, out, u8_at(game, in + 0xBFu), out + 0xCu, out + 0x6Cu);
    {
        float rate = hot::psp_mul(static_cast<float>((static_cast<s32>(u16_at(game, in + 0xBAu)))), float_of(0x3DCCCCCDu));
        rate = hot::psp_mul(rate, float_of(0x411CCCCDu));
        const float divisor = float_at(game, out + 8u + 4u * u8_at(game, in + 0xBFu));
        const bool direct = u8_at(game, 0x08CDE508u + 0x188u) != 0u;
        put_float(game, out + 0xD0u, direct ? hot::psp_mul(rate, float_of(0x3F666666u)) : rate / divisor);
    }
    func_0894C294(game, in, out);
    if (s16_at(game, out) > 0) {
        s32 done = 0;
        do {
            const s32 entry = static_cast<s16>(u8_at(game, in + 0xC0u + static_cast<u32>(done)) * 100u);
            float ratio = func_0894C240(game, out, static_cast<u32>(entry), static_cast<u32>(entry), scratch);
            const float divisor = func_0894C178(game, out, static_cast<u32>(entry), static_cast<u32>(entry), scratch);
            ratio = ratio / divisor;
            ++done;
            answer = done < s16_at(game, out) ? 1u : 0u;
            put_float(game, out + 0x6Cu + 4u * static_cast<u32>(done - 1), hot::psp_mul(ratio, float_at(game, out + 0x6Cu + 4u * static_cast<u32>(done - 1))));
        } while (answer != 0u);
    }
    put8(game, out + 0xDBu, 0u);
    put(game, out + 0xDCu, 0u);
    if (count > 0) {
        put8(game, out + 0xDBu, 1u);
        const u32 level = u8_at(game, 0x08CDE508u + 8u);
        float swing = hot::psp_mul(static_cast<float>(count), float_of(0x411CCCCDu));
        swing = hot::psp_mul(swing, float_of(0x44330CCDu));
        swing = hot::psp_mul(swing, float_of(0x40C90FDBu));
        const float level_scaled = hot::psp_mul(static_cast<float>((static_cast<s32>(level))), float_of(0x3C23D70Au));
        swing = swing / float_of(0x42700000u);
        put_float(game, out + 0xE0u, level_scaled);
        const float denominator = hot::psp_mul(level_scaled, float_of(0xBF000000u)) + float_of(0x3F800000u);
        put_float(game, out + 0xDCu, swing / denominator);
    }
}

// func_0894CA04(obj, out, a2): fills the record out. n = the signed halfword obj[0]; for the entries i < n: v = trunc(obj[4 * i + 0xC] * 60.0f / 6.28318548f) (0x42700000, 0x40C90FDB) rounded to the hundreds, ((v + 50) / 100) * 100 (the PSP's multiply-high division); it is stored as the next halfword out[0x10 + 2 * m] when m is 0 or the previous stored halfword is below it (m = the number stored so far); out[0xE] = m.
// last = the signed halfword out[0xE + 2 * m ... ] (the last stored, out[0xE] itself when none), top = max(obj[0xCC] (halfword), last), s0 = the signed halfword out[0x10], out[0xC] = obj[0xCC]. When top < s0: out[0] = out[4] = 0.0f and out[8] = out[0xA] = 0. Otherwise for s = s0, s0 + 100, .. while s <= top: f21 = (float)s * 0x3DD67750, g = func_0894BF60(obj, a2; f12 = f21), h = func_0894BFF4(obj; f12 = g, f13 = f21) / 9.8f (0x411CCCCD), w = ((float)s * h) / 0x44330CCD;
// when s equals the next stored halfword (out + 0x10 + 2 * j) out[0x40 + 4 * j] = w and out[0xA0 + 4 * j] = h (j counts the matches); when out[0xC] (unsigned) is not below s: the best h is kept (h > best: out[4] = h, out[0xA] = s) and the best w (w > best: out[0] = w, out[8] = s).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (n > 0) {`; `if (kept <= 0u || signed_of(sext16(half_u(rt, out + 0xEu + 2u * kept))) < signed_of(rounded)) {`; `if (top < start) {`; `if (static_cast<s32>(half_u(rt, out + 0xCu)) < start) continue;`
GT_FUNCTION(0x0894CA04u, func_0894CA04, Void, (Game &game, u32 obj, u32 out, u32 arg)) {
    const Frame original_frame(game, 0x50u);
    const s32 n = signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, obj)))));
    u32 kept = 0u;
    if (n > 0) {
        const float sixty = std::bit_cast<float>(0x42700000u), two_pi = std::bit_cast<float>(0x40C90FDBu);
        for (s32 i = 0; i < n; ++i) {
            const float angle = hot::psp_mul(float_at(game, obj + 0xCu + 4u * static_cast<u32>(i)), sixty) / two_pi;
            const u32 truncated = truncated_word(angle);
            const u32 biased = truncated + 0x32u;
            const s64 product = static_cast<s64>(signed_of(biased)) * static_cast<s64>(0x51EB851F);
            const s32 high = static_cast<s32>(product >> 32) >> 5;
            const s32 quotient = high - (signed_of(biased) >> 31);
            const u32 rounded = static_cast<u32>(quotient) * 100u;
            if (kept <= 0u || signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, out + 0xEu + 2u * kept))))) < signed_of(rounded)) {
                put16(game, out + 0x10u + 2u * kept, rounded);
                ++kept;
            }
        }
    }
    put16(game, out + 0xEu, kept);
    const u32 last = static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, out + (kept - 1u) * 2u + 0x10u)))));
    const u32 limit = u16_at(game, obj + 0xCCu);
    s32 start = signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, out + 0x10u)))));
    const s32 top = std::max(signed_of(limit), signed_of(last));
    put16(game, out + 0xCu, limit);
    if (top < start) {
        put_float(game, out + 4u, 0.0f);
        put_float(game, out, 0.0f);
        put16(game, out + 8u, 0u);
        put16(game, out + 0xAu, 0u);
        return;
    }
    float best_h = 0.0f, best_w = 0.0f;
    u32 best_h_at = 0u, best_w_at = 0u;
    u32 write = out;
    u32 match = out + 0x10u;
    const float scale = std::bit_cast<float>(0x3DD67750u), gravity = std::bit_cast<float>(0x411CCCCDu), divisor = std::bit_cast<float>(0x44330CCDu);
    for (; !(top < start); start += 100) {
        const float f20 = static_cast<float>(start);
        const float f21 = hot::psp_mul(f20, scale);
        const float g = func_0894BF60(game, obj, f21);
        const float h = func_0894BFF4(game, obj, g, f21) / gravity;
        const float w = hot::psp_mul(f20, h) / divisor;
        if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, match))))) == start) {
            put_float(game, write + 0x40u, w);
            match += 2u;
            put_float(game, write + 0xA0u, h);
            write += 4u;
        }
        if (static_cast<s32>(u16_at(game, out + 0xCu)) < start) continue;  // slt: a signed compare of the zero-extended halfword
        if (best_h < h) {
            best_h = h;
            best_h_at = static_cast<u32>(start);
        }
        if (best_w < w) {
            best_w = w;
            best_w_at = static_cast<u32>(start);
        }
    }
    put16(game, out + 0xAu, best_h_at);
    put_float(game, out, best_w);
    put16(game, out + 8u, best_w_at);
    put_float(game, out + 4u, best_h);
}

// Sets the word at 0x08CF2F08 to 1.
GT_FUNCTION(0x0894CC9Cu, func_0894CC9C, Word, (Game &game)) {
    put(game, 0x08CF2F08u, 1u);
    return 0x08CF0000u;
}

GT_FUNCTION(0x0894CCACu, func_0894CCAC, Void, (Game &game)) {
    put(game, 0x08CF2F08u, 0u);
}

GT_FUNCTION(0x0894CCB8u, func_0894CCB8, Word, (Game &game)) {
    return word(game, 0x08CF2F08u);
}

// func_0894CCC4(this): vtable 0x08CC6818, members cleared, func_0895E63C(this + 0x64), func_08946698(this + 0xE0), byte
// +0xC = 1, +0xDC = +0x8 = +0x20 = 0.
GT_FUNCTION(0x0894CCC4u, func_0894CCC4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6818u);
    for (const u32 offset : {4u, 16u, 20u, 24u, 28u}) put(game, self + offset, 0u);
    {
        Frame frame(game, 0x10u);
        (void)func_0895E63C(game, self + 100u);
        (void)func_08946698(game, self + 224u);
    }
    put8(game, self + 12u, 1u);
    put(game, self + 220u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 32u, 0u);
}

// func_0894CEB8(this): this[0] = 0x08CC6818 (also when this[1] is null); a set this[1] calls func_0894CE2C(this); then operator delete(this) (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): this[1] set (the routes see only null: the call func_0894CE2C(this) is checked against the asm only; the store of this[0] sits in the delay slot of the beqz so it happens either way).
GT_FUNCTION(0x0894CEB8u, func_0894CEB8, Void, (Game &game, u32 self)) {
    const u32 member = word(game, self + 4u);
    put(game, self, 0x08CC6818u);
    if (member != 0u) {
        Frame frame(game, 0x10u);
        func_0894CE2C(game, self);
    }
    func_08B64654(game, self);
}

// func_0894CF40(this, i) -> &this->array4[i] (stride 0x2100); func_088C50C4: stride 0x40.
GT_FUNCTION(0x0894CF40u, func_0894CF40, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 0x4u) + a1 * 0x2100u;
}

GT_FUNCTION(0x0894CF58u, func_0894CF58, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 12u;
}

GT_FUNCTION(0x0894CF78u, func_0894CF78, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 0x14ACu;
}

GT_FUNCTION(0x0894CF98u, func_0894CF98, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 0x14E0u;
}

// func_0894CFB8(this, i) -> &this->array4[i] + 0x14E0.
GT_FUNCTION(0x0894CFB8u, func_0894CFB8, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 0x14E0u;
}

// func_0894CFD8 / func_0894CF98(...) -> func_0894CF40(...) + 0x1F50 / + 0x14E0.
GT_FUNCTION(0x0894CFD8u, func_0894CFD8, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 0x1F50u;
}

// func_0894CFF8(this, i) -> &this->array4[i] + 0x2010 (func_0894CF40 + 0x2010).
GT_FUNCTION(0x0894CFF8u, func_0894CFF8, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 0x2010u;
}

// func_0894D018(this, i) -> &this->array4[i] + 0x2000.
GT_FUNCTION(0x0894D018u, func_0894D018, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 0x2000u;
}

GT_FUNCTION(0x0894D038u, func_0894D038, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 12u, value);
}

// Readers: func_0894D040 (the byte at +0xC), func_0892B968 (the object at +0x260, plus 0x90),
// func_08AF2B64 (the float at +0x50 of *this), func_08ACF14C (the constant 0x3FE1E1E2, 1.7647...).
GT_FUNCTION(0x0894D040u, func_0894D040, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0xCu);
}

GT_FUNCTION(0x0894D048u, func_0894D048, Word, (Game &game, u32 self)) {
    return word(game, self + 220u);
}

// func_0894D050(this) -> 1 for mode 2, 2 for mode 3, 0 otherwise (the mode at +0xDC).
GT_FUNCTION(0x0894D050u, func_0894D050, Word, (Game &game, u32 a0)) {
    const u32 mode = word(game, a0 + 0xDCu);
    return mode == 2u ? 1u : mode == 3u ? 2u : 0u;
}

GT_FUNCTION(0x0894D074u, func_0894D074, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0xDCu) == 1u ? 1u : 0u;
}

// func_08915D8C with other constants:
GT_FUNCTION(0x0894D084u, func_0894D084, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0xDCu) == 3u ? 1u : 0u;
}

// func_0894D1EC(world, i) -> whether i is a valid car slot: then its +0x8 = 0 and +0x4 = 1.
GT_FUNCTION(0x0894D1ECu, func_0894D1EC, Void, (Game &game, u32 world, u32 i)) {
    if (!(static_cast<s32>(i) < static_cast<s32>(word(game, world + 8u)))) return;
    Frame frame(game, 0x10u);
    put(game, func_0894CF40(game, world, i) + 8u, 0u);
    put(game, func_0894CF40(game, world, i) + 4u, 1u);
}

// func_0894D24C(world, i) -> whether car i exists and is live (func_0894CF40's +0x4): then it is marked
// (+0x8 = 0) and func_08958D48 / func_08959EE4(world, i) run.
GT_FUNCTION(0x0894D24Cu, func_0894D24C, Void, (Game &game, u32 world, u32 i)) {
    if (!(static_cast<s32>(i) < static_cast<s32>(word(game, world + 8u)))) return;
    Frame frame(game, 0x10u);
    const u32 slot = func_0894CF40(game, world, i);
    if (word(game, slot + 4u) == 0u) return;
    put(game, slot + 8u, 0u);
    (void)func_08958D48(game, world, i);
    (void)func_08959EE4(game, world, i);
}

// func_0894D5A0(world, i) -> whether car i exists and is live (func_0894CF40's +0x4); then marks it (+0x8 = 1).
GT_FUNCTION(0x0894D5A0u, func_0894D5A0, Void, (Game &game, u32 world, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    if (!(i < static_cast<s32>(word(game, world + 8u)))) return;
    Frame frame(game, 0x10u);
    const u32 slot = func_0894CF40(game, world, a1);
    if (word(game, slot + 4u) == 0u) return;
    put(game, slot + 8u, 1u);
}

// 0x0894D5F0: with a1 not below a0's word at +8 the function returns 0; otherwise 0x0894CF40(a0, a1) picks an entry
// and the function returns 1 after clearing the entry's word at +8 — or 0 without clearing it when that entry's word
// at +4 is 0.
GT_FUNCTION(0x0894D5F0u, func_0894D5F0, Void, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x10u);
    if (!(static_cast<s32>(a1) < static_cast<s32>(word(game, object + 0x8u)))) {
        return;
    }
    const u32 entry = func_0894CF40(game, object, a1);
    if (word(game, entry + 0x4u) == 0u) {
        return;
    }
    put(game, entry + 0x8u, 0u);
}

GT_FUNCTION(0x0894D6C0u, func_0894D6C0, Void, (Game &game)) {
    func_089596A8(game);
}

// Constants and plain readers: func_0894D6C8 (2448), func_088F8A9C (8), func_088FE2A4 (the byte at
// +0x8), func_08A7AD8C (the word at kGlobalF428), race_parameter::delay_start_second(this, i) (the signed byte at +0x58 + i
// of *this), func_08ACCC60 (whether the int at +0x32C is positive).
GT_FUNCTION(0x0894D6C8u, func_0894D6C8, Word, (Game &)) {
    return 2448u;
}

// func_0894DB6C(a0, a1, dest = a2): four turns i = 0..3: s = func_0894CF40(a0, a1) + 0x1E70 + 0x38 * i, d = func_0894CF98(a0, a1) + 0x7C0 + 0x30 * i; the three words at s go to d, the 0x20 bytes at s + 0xC to d + 0xC (two turns of four words) and the word at s + 0x2C to d + 0x2C.
// Then 0x990 bytes from func_0894CF98(a0, a1) go to dest in 16-byte turns (four loads, then four stores; swl/swr stores, i.e. byte-exact unaligned ones, when source or dest is not word aligned). v0 = the first word of the last 16-byte block read.
// Branches the routes do not take (checked against the asm by hand): the unaligned arm of the final copy (swl/swr stores).
GT_FUNCTION(0x0894DB6Cu, func_0894DB6C, Void, (Game &game, u32 owner, u32 key, u32 dest)) {
    const Frame original_frame(game, 0x30u);
    u32 step_a = 0x7C0u;
    u32 step_b = 0x1E70u;
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 source = func_0894CF40(game, owner, key) + step_b;
        const u32 target = func_0894CF98(game, owner, key) + step_a;
        put(game, target, word(game, source));
        put(game, target + 4u, word(game, source + 4u));
        put(game, target + 8u, word(game, source + 8u));
        for (u32 offset = 0xCu; offset < 0x2Cu; offset += 0x10u) {
            const u32 w0 = word(game, source + offset), w1 = word(game, source + offset + 4u), w2 = word(game, source + offset + 8u), w3 = word(game, source + offset + 0xCu);
            put(game, target + offset, w0);
            put(game, target + offset + 4u, w1);
            put(game, target + offset + 8u, w2);
            put(game, target + offset + 0xCu, w3);
        }
        put(game, target + 0x2Cu, word(game, source + 0x2Cu));
        step_b += 0x38u;
        step_a += 0x30u;
    }
    const u32 source = func_0894CF98(game, owner, key);
    const bool unaligned = ((source | dest) & 3u) != 0u;
    for (u32 offset = 0u; offset < 0x990u; offset += 0x10u) {
        const u32 w0 = word(game, source + offset), w1 = word(game, source + offset + 4u), w2 = word(game, source + offset + 8u), w3 = word(game, source + offset + 0xCu);
        const u32 words[4] = {w0, w1, w2, w3};
        for (unsigned k = 0u; k < 4u; ++k) {
            if (unaligned) {
                for (unsigned b = 0u; b < 4u; ++b) put8(game, dest + offset + 4u * k + b, static_cast<u8>(words[k] >> (8u * b)));
            } else {
                put(game, dest + offset + 4u * k, words[k]);
            }
        }
    }
}

// func_0894DD9C(world): one physics step for the world's cars (count world+8; func_0894CF40(world, i)->8 says the
// slot is live, func_0894CFF8(world, i) gives the car; constants = car+8). Per car: func_08948184, the controller
// world+0x10 fills a stack input record that drives the car, then the drive chain and aids run, the recorder or
// integration updates positions, and the outputs are sent. Returns 0 after the last car, else func_0895F7C0's result.
GT_FUNCTION(0x0894DD9Cu, func_0894DD9C, Word, (Game &game, u32 world)) {
    Frame frame(game, 0x70u);
    const auto f = [&](u32 address) { return float_at(game, address); };
    const auto count = [&] { return static_cast<s32>(word(game, world + 8u)); };
    const auto live = [&](u32 index) {
        return word(game, static_cast<u32>(func_0894CF40(game, world, index)) + 8u) != 0u;
    };
    const auto car_of = [&](u32 index) { return func_0894CFF8(game, world, index); };
    const auto vcall = [&](u32 object, u32 slot, std::initializer_list<u32> arguments) {
        return call_virtual(game, object, slot, arguments);
    };
    const u32 input = frame.at(0x20u);
    s32 total = count();
    for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
        if (!live(index)) continue;
        const u32 car = car_of(index);
        const u32 constants = word(game, car + 8u);
        func_08948184(game, car);
        put8(game, constants + 0xDu, 0u);
        const u32 active = word(game, world + 0x10u);
        if (active != 0u && vcall(active, 0x1Cu, {active, index}).v0 != 0u) {
            put8(game, constants + 0xDu, 1u);
        }
        func_08958AD8(game, car, f(constants + 0x6C4u));
        func_08948AE4(game, input);
        for (u32 offset = 4u; offset < 0x20u; offset += 4u) put(game, frame.at(offset), 0u);
        put_float(game, frame.at(0x18u), 1.0f);
        const u32 drive = word(game, car + 0x14u);
        put_float(game, drive + 8u, 1.0f);
        put8(game, constants + 0xEu, 0u);
        const u32 controller = word(game, world + 0x10u);
        const auto gear_request = [&] {
            vcall(word(game, world + 0x10u), 0x24u, {word(game, world + 0x10u), index, constants + 0x764u});
            put(game, frame.at(0u), 0u);
            const float limit = vcall(word(game, world + 0x10u), 0x28u, {word(game, world + 0x10u), index, frame.at(0u)}).f0;
            u32 gear = 0xFFFFFFFFu;
            if (limit < f(constants + 0x6C4u)) {
                const u32 selected = func_0895DD80(game, car, 1u, limit);
                gear = static_cast<u32>(static_cast<s32>(static_cast<s8>(selected)));
            }
            put8(game, constants + 0x732u, gear);
            put8(game, constants + 0x733u, word(game, frame.at(0u)));
        };
        if (controller == 0u) {
            func_08952B68(game, car, input);
        } else {
            const u32 mode = vcall(controller, 8u, {controller, index}).v0;
            if (mode == 0u) {
                if (s8_at(game, constants + 3u) == 4) {
                    func_089525A0(game, car);
                } else {
                    vcall(word(game, world + 0x10u), 0xCu, {word(game, world + 0x10u), index, input});
                    func_08948B78(game, input);
                    vcall(word(game, world + 0x10u), 0x10u, {word(game, world + 0x10u), index, frame.at(4u)});
                    gear_request();
                    func_08952B68(game, car, input);
                }
            } else if (mode == 1u) {
                vcall(word(game, world + 0x10u), 0x10u, {word(game, world + 0x10u), index, frame.at(4u)});
                const float grip = f(frame.at(0x18u));
                if (s8_at(game, constants + 3u) == 0u) {
                    put8(game, constants + 0xEu, 1u);
                } else {
                    put_float(game, drive + 8u, grip);
                    if (grip == 0.0f) put_float(game, drive + 8u, 1.0f);
                }
                gear_request();
                func_08952A5C(game, car, frame.at(4u));
            } else if (mode == 2u) {
                func_089525A0(game, car);
            }
        }
        if (s8_at(game, word(game, car + 8u) + 3u) != 4) {
            func_0894E9C0(game, car);
            func_08946EC0(game, car);
            func_0894A15C(game, car);
            func_0894E738(game, car);
            func_0894F6C8(game, car);
            func_0894B310(game, car);
        }
        func_08954FF8(game, car);
        func_0893AE44(game, car);
        total = count();
    }
    if (word(game, world + 0x20u) != 0u) {
        func_089590A4(game, world);
        if (word(game, world + 0x20u) != 0u) func_08958F20(game, world);
    }
    total = count();
    u32 walked = 0u;
    for (; static_cast<s32>(walked) < total; ++walked) {
        if (!live(walked)) continue;
        func_089596D4(game, world, walked);
        total = count();
    }
    u32 recorder = word(game, world + 0x18u);
    if (recorder != 0u) {
        for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
            if (!live(index)) continue;
            const u32 car = car_of(index);
            const u32 constants = word(game, car + 8u);
            const u32 record = vcall(recorder, 0x18u, {recorder, index}).v0;
            for (u32 k = 0u; k < 12u; k += 4u) {
                put_float(game, record + k, f(constants + 0x10u + k));
                put_float(game, record + 0xCu + k, f(constants + 0x6CCu + k));
            }
            put_float(game, record + 0x20u, f(constants + 0x704u));
            put_float(game, record + 0x1Cu, f(constants + 0x700u));
            put_float(game, record + 0x18u, f(constants + 0x6FCu));
            put_float(game, record + 0x2Cu, f(constants + 0x6F8u));
            put_float(game, record + 0x28u, f(constants + 0x6F4u));
            put_float(game, record + 0x24u, f(constants + 0x6F0u));
            put(game, record + 0x30u, word(game, constants + 0x690u));
            put(game, record + 0x34u, word(game, constants + 0x694u));
            put_float(game, record + 0x38u, func_0895549C(game, car));
            total = count();
            recorder = word(game, world + 0x18u);
        }
        if (walked != 0u) {
            vcall(recorder, 0x1Cu, {recorder, walked});
        } else {
            vcall(recorder, 0x1Cu, {recorder});
        }
        total = count();
        if (total > 0) {
            constexpr float kFullTurn = std::bit_cast<float>(0x41490FDBu);
            for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
                if (!live(index)) continue;
                const u32 car = car_of(index);
                const u32 constants = word(game, car + 8u);
                const u32 current = word(game, world + 0x18u);
                const u32 record = vcall(current, 0x18u, {current, index}).v0;
                for (u32 k = 0u; k < 12u; k += 4u) {
                    put_float(game, constants + 0x10u + k, f(record + k));
                    put_float(game, constants + 0x6CCu + k, f(record + 0xCu + k));
                }
                put_float(game, constants + 0x704u, f(record + 0x20u));
                put_float(game, constants + 0x6F8u, f(record + 0x2Cu));
                if (func_0894CCB8(game) != 0u && func_089557AC(game, car) != 0u &&
                    f(constants + 0x18u) < f(constants + 0x48u)) {
                    put(game, constants + 0x6D4u, 0u);
                    put_float(game, constants + 0x18u, f(constants + 0x48u) + std::bit_cast<float>(0x38D1B718u));
                }
                for (u32 field : {0x6F8u, 0x6F4u, 0x6F0u}) {
                    const float angle = f(constants + field);
                    if (kFullTurn < angle) {
                        put_float(game, constants + field, kFullTurn);
                    } else if (angle < -kFullTurn) {
                        put_float(game, constants + field, -kFullTurn);
                    }
                }
                total = count();
            }
        }
    } else if (total > 0) {
        for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
            if (!live(index)) continue;
            const u32 car = car_of(index);
            const u32 constants = word(game, car + 8u);
            const float dt = func_0895549C(game, car);
            for (u32 k = 0u; k < 12u; k += 4u) {
                put_float(game, constants + 0x10u + k, f(constants + 0x10u + k) + psp_mul(dt, f(constants + 0x6CCu + k)));
            }
            put_float(game, constants + 0x704u, f(constants + 0x704u) + psp_mul(dt, f(constants + 0x6F8u)));
            total = count();
        }
    }
    if (total > 0) {
        for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
            if (!live(index)) continue;
            const u32 car = car_of(index);
            if (u8_at(game, word(game, car + 0xCu) + 0x52u) == 8u) func_08954B78(game, car);
            func_08957C3C(game, car);
            func_08956930(game, car);
            total = count();
        }
        if (total > 0) {
            for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
                if (!live(index)) continue;
                func_08956EF4(game, car_of(index));
                total = count();
            }
            if (total > 0) {
                for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
                    if (!live(index)) continue;
                    const u32 car = car_of(index);
                    func_0893D188(game, car);
                    func_08956DC8(game, car);
                    func_0895F3BC(game, car);
                    total = count();
                }
            }
        }
    }
    const u32 left = func_0895F7C0(game, world);
    total = count();
    if (total <= 0) return left;
    for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
        if (!live(index)) continue;
        const u32 car = car_of(index);
        func_0895EC4C(game, car);
        func_08960D4C(game, car);
        const u32 controller = word(game, world + 0x10u);
        if (controller != 0u) {
            const u32 output = word(game, word(game, controller) + 0x30u);
            const u32 state = func_08949AF4(game, car);
            call_pointer(game, output, {controller, index, state});
        }
        func_08957154(game, car);
        total = count();
    }
    return 0u;
}

// 0x0894E614 (a0 = this): the constructor: vtable 0x08CC6818, words +4 / +0x10 / +0x14 / +0x18 / +0x1C zero, the member at
// +0x64 built (0x0895E63C) and the one at +0xE0 (0x08946698), then byte +0xC = 1 and words +0xDC / +8 / +0x20 zero.
// v0 = 1.
GT_FUNCTION(0x0894E614u, func_0894E614, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC6818u);
    put(game, self + 4u, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    func_0895E63C(game, self + 0x64u);
    func_08946698(game, self + 0xE0u);
    put8(game, self + 0xCu, 1u);
    put(game, self + 0xDCu, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0x20u, 0u);
    return 1u;
}

// 0x0894E678: copies the bytes at 0x08CDE641 and 0x08CDE642 into 0x08CF2F0C and 0x08CF2F10, then, over the two 3-byte
// entries at 0x08CDE643, writes three floats per 4 bytes at 0x08CF2F14 (r * 0.0017453292, g * 10.0, b) and clears the first
// word when a zero byte is met; that word goes back to 0x08CF2F0C and v0 keeps the last byte read.
GT_FUNCTION(0x0894E678u, func_0894E678, Void, (Game &game)) {
    const u32 base = 0x08CDE508u;
    const u32 state = 0x08CF2F0Cu;
    u32 selected = u8_at(game, base + 0x139u);
    put(game, state, selected);
    put(game, state + 4u, u8_at(game, base + 0x13Au));
    u32 out = 0x08CF2F14u;
    u32 last = 0u;
    for (u32 entry = 0x08CDE643u; entry != 0x08CDE645u; ++entry) {
        last = u8_at(game, entry);
        const u32 green = u8_at(game, entry + 2u);
        const u32 blue = u8_at(game, entry + 4u);
        if (last == 0u) selected = 0u;
        put_float(game, out, static_cast<float>(static_cast<s32>(last)) * std::bit_cast<float>(0x3AE4C388u));
        put_float(game, out + 0x10u, static_cast<float>(static_cast<s32>(blue)));
        put_float(game, out + 8u, static_cast<float>(static_cast<s32>(green)) * 10.0f);
        out += 4u;
    }
    put(game, state, selected);
}

GT_FUNCTION(0x0894E714u, func_0894E714, Word, (Game &game)) {
    return word(game, 0x08CF2F0Cu);
}

// Float of a table entry.
GT_FUNCTION(0x0894E720u, func_0894E720, Float, (Game &game, u32 a0)) {
    return float_at(game, 0x08CF2F0Cu + (a0 << 2) + 0x8u);
}

// 0x0894F0AC (a0 = this, f12 = value): the value is scaled, clamped to [-top, top] (top = *(body+0x78)), 0x089567C0 runs on
// this, the clamped value is stored at list+0x520 (list = *(this+8)), and the tail call 0x0894E9C0 takes this.
GT_FUNCTION(0x0894F0ACu, func_0894F0AC, Void, (Game &game, u32 self, float f0)) {
    const float scale = std::bit_cast<float>(0x3C8EFA35u);
    float value = hot::psp_mul(f0, scale);
    {
        Frame frame(game, 0x20u);
        const u32 body = word(game, self + 0xCu);
        const float top = float_at(game, body + 0x78u);
        const float low = -top;
        const u32 list = word(game, self + 8u);
        if (value < low) {
            value = low;
        } else if (top < value) {
            value = top;
        }
        func_089567C0(game, self);
        put_float(game, list + 0x520u, value);
    }
    func_0894E9C0(game, self);
}

// func_0894F158(): the 10 floats from 0x08CF2F2C = func_0894F130(50), (45), ..., (5) (the float results).
GT_FUNCTION(0x0894F158u, func_0894F158, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    u32 slot = 0x08CF2F2Cu;
    for (u32 n = 50u; n != 0u; n -= 5u, slot += 4u) {
        const float result = func_0894F130(game, n);
        put(game, slot, std::bit_cast<u32>(result));
    }
}

// func_0894F438(): the settings table (0x08CDE508) bytes 0x1B8-0x1C3 into 0x08CF2F54: +0, +0xC, +0x18, +0x24 = bytes 0x1B8, 0x1BB, 0x1BE, 0x1C1 as words; +4, +8, +0x10, +0x14, +0x1C, +0x20, +0x28, +0x2C =
// bytes 0x1B9, 0x1BA, 0x1BC, 0x1BD, 0x1BF, 0x1C0, 0x1C2, 0x1C3 divided by 100.0f. v0 = 0x08CF2F54.
// Branches the routes do not take: none (a straight line).
GT_FUNCTION(0x0894F438u, func_0894F438, Void, (Game &game)) {
    constexpr u32 table = 0x08CDE508u, target = 0x08CF2F54u;
    const float hundred = float_of(0x42C80000u);
    const u32 whole[4] = {u8_at(game, table + 0x1B8u), u8_at(game, table + 0x1BBu), u8_at(game, table + 0x1BEu), u8_at(game, table + 0x1C1u)};
    const u32 fraction_offsets[8] = {0x1B9u, 0x1BAu, 0x1BCu, 0x1BDu, 0x1BFu, 0x1C0u, 0x1C2u, 0x1C3u};
    const u32 fraction_targets[8] = {4u, 8u, 0x10u, 0x14u, 0x1Cu, 0x20u, 0x28u, 0x2Cu};
    float values[8];
    for (int i = 0; i < 8; ++i) values[i] = static_cast<float>(static_cast<s32>(u8_at(game, table + fraction_offsets[i]))) / hundred;
    put(game, target, whole[0]);
    put(game, target + 0xCu, whole[1]);
    put(game, target + 0x18u, whole[2]);
    put(game, target + 0x24u, whole[3]);
    for (int i = 0; i < 8; ++i) put_float(game, target + fraction_targets[i], values[i]);
}

// 0x0894F6C8 (a0 = object): reads the state object (+8) and the other object (+0xC), asks 0x0895B744 for two
// outputs (sp+0, sp+4), derives them from the state's floats (a steering-like pair clamped to 0..1, smoothed
// below), then integrates both through the 0x550/0x554 and 0x558/0x55C pairs and calls the finishers.
GT_FUNCTION(0x0894F6C8u, func_0894F6C8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    const u32 sp = frame.at(0u);
    const u32 state = word(game, self + 8u);
    const u32 other = word(game, self + 0xCu);
    constexpr u32 kTable = 0x08CDE508u;
    put(game, sp, 0u);
    put(game, sp + 4u, 0u);
    const s32 mode = s8_at(game, state + 3u);
    const bool flag = mode == 2 || u8_at(game, state + 0xEu) != 0u;
    do {
        if (float_at(game, state + 0x6C4u) <= 0.0f) break;
        float sum = 0.0f;
        for (u32 i = 0; i < 4u; ++i) {
            const u32 entry = func_08955300(game, self, i);
            const u32 kind = u8_at(game, entry + 0xE9u);
            const u32 slot = func_0894268C(game, other, i, kind);
            sum = sum + float_at(game, slot);
        }
        if (func_0895B744(game, self, sp, sp + 4u) != 0u) break;
        bool clamp_path;
        if (!flag) clamp_path = u8_at(game, kTable + 0x1ACu) != 0u || u8_at(game, other + 0x270u) == 0xBu;
        else clamp_path = u8_at(game, kTable + 0x1ADu) != 0u;
        if (clamp_path) {
            const float value = float_at(game, state + 0x564u);
            if (1.0f < value) {
                const float rest = value - 1.0f;
                put_float(game, sp + 4u, rest);
                if (1.0f < rest) put_float(game, sp + 4u, 1.0f);
            } else {
                put_float(game, sp, 1.0f - value);
            }
            break;
        }
        float f12 = float_at(game, state + 0x520u);
        float f22 = float_at(game, state + 0x6F8u);
        float f24 = float_at(game, state + 0x6E0u);
        if (0.0f <= hot::psp_mul(f12, f22)) {
            if (f12 < 0.0f) {
                f12 = -f12;
                f22 = -f22;
                f24 = -f24;
            }
            float f20 = float_at(game, state + 0x6C4u);
            const float scale = func_08B49CC8(game, f12);
            f20 = hot::psp_mul(f20, scale);
            f20 = f20 / float_at(game, other + 0x18u);
            if (0.0f < f20) {
                float f1 = float_at(game, state + 0x6B8u);
                if (f1 < 0.0f) f1 = -f1;
                f1 = f1 / sum;
                if (float_of(0x3E4CCCCDu) < f1) {
                    if (0.0f < hot::psp_mul(f22, f24)) f22 = f22 + hot::psp_mul(f24, 0.5f);
                    if (f22 < f20) put_float(game, sp, 1.0f - f22 / f20);
                }
            }
            if (!flag) {
                if (func_0895541C(game, self) != 0u && u8_at(game, kTable + 0x180u) != 0u) {
                    const float scaled = hot::psp_mul(float_at(game, sp), float_at(game, 0x08CF2F8Cu));
                    put_float(game, sp, scaled);
                    if (1.0f < scaled) put_float(game, sp, 1.0f);
                }
            }
        }
        const float f0 = float_at(game, state + 0x6C4u);
        float f12b = float_at(game, state + 0x6C8u);
        f12b = hot::psp_mul(f12b, f12b);
        const float radius = func_08B49D7C(game, hot::psp_mul(f0, f0) + f12b);
        if (radius < float_of(0x40DE38E4u)) break;
        if (flag) {
            float f1 = float_at(game, state + 0x6F8u);
            float f2 = float_at(game, state + 0x6B8u);
            f1 = hot::psp_mul(radius, f1);
            const float product = hot::psp_mul(f1, f2);
            if (0.0f <= product) break;
            if (f1 < 0.0f) f1 = -f1;
            if (f2 < 0.0f) f2 = -f2;
            const float diff = f1 - f2;
            f1 = 0.0f;
            if (!(diff < 0.0f)) f1 = diff + diff;
            put_float(game, sp + 4u, f1 / sum);
            break;
        }
        for (u32 i = 2; i < 4u; ++i) {
            const u32 entry = func_08955300(game, self, i);
            float f0b = float_at(game, entry + 0x24u);
            if (f0b < 0.0f) f0b = -f0b;
            if (float_at(game, sp + 4u) < f0b) put_float(game, sp + 4u, f0b);
        }
        float f7 = hot::psp_mul(radius, float_of(0x3C9374BCu));
        if (1.0f < f7) f7 = 1.0f;
        const float degrees = float_of(0x3C8EFA35u);
        float f5 = float_at(game, sp + 4u);
        float low = hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, (kTable + 0x129u)))), degrees);
        float high = hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, (kTable + 0x12Au)))), degrees);
        high = high - low;
        high = hot::psp_mul(f7, high);
        const float f6 = low + high;
        if (!(f6 <= f5)) break;
        f5 = f5 - f6;
        const float tenth = float_of(0x3DCCCCCDu);
        float low2 = hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, (kTable + 0x12Bu)))), tenth);
        float high2 = hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, (kTable + 0x12Cu)))), tenth);
        const float half_pi = float_of(0x3FC90FDBu) - f6;
        high2 = high2 - low2;
        high2 = hot::psp_mul(f7, high2);
        low2 = low2 + high2;
        low2 = hot::psp_mul(low2, f5);
        low2 = low2 / half_pi;
        put_float(game, sp + 4u, low2);
        const u32 busy = func_0895541C(game, self);
        float f1 = float_at(game, sp + 4u);
        if (busy != 0u && u8_at(game, kTable + 0x181u) != 0u) {
            f1 = hot::psp_mul(f1, float_at(game, 0x08CF2F88u));
            put_float(game, sp + 4u, f1);
        }
        if (1.0f < f1) put_float(game, sp + 4u, 1.0f);
    } while (false);
    // The end section: smooth the outputs into the 0x550 / 0x558 pairs.
    const float step = func_0895549C(game, self);
    if (u8_at(game, kTable + 0x182u) != 0u) {
        const float position = float_at(game, state + 0x550u);
        float velocity = float_at(game, state + 0x554u);
        float delta = float_at(game, sp) - position;
        delta = hot::psp_mul(delta, float_of(0x43FA0000u));
        delta = delta + hot::psp_mul(velocity, float_of(0xC1A00000u));
        delta = hot::psp_mul(step, delta);
        velocity = velocity + delta;
        put_float(game, state + 0x554u, velocity);
        put_float(game, sp, position + hot::psp_mul(step, velocity));
    }
    if (u8_at(game, kTable + 0x183u) != 0u) {
        const float position = float_at(game, state + 0x558u);
        float velocity = float_at(game, state + 0x55Cu);
        float delta = float_at(game, sp + 4u) - position;
        delta = hot::psp_mul(delta, float_of(0x43FA0000u));
        delta = delta + hot::psp_mul(velocity, float_of(0xC1A00000u));
        delta = hot::psp_mul(step, delta);
        velocity = velocity + delta;
        put_float(game, state + 0x55Cu, velocity);
        put_float(game, sp + 4u, position + hot::psp_mul(step, velocity));
    }
    put(game, state + 0x550u, word(game, sp));
    put8(game, state + 0x731u, 0u);
    put(game, state + 0x558u, word(game, sp + 4u));
    put8(game, state + 0x730u, 0u);
    func_0894FCA8(game, self);
    const s32 tail_mode = s8_at(game, state + 3u);
    bool finish_b = false; // true: 0x0894F63C, false: 0x0894F5D0
    if (tail_mode == 0) {
        finish_b = u8_at(game, state + 0xEu) != 0u && u8_at(game, state + 0xDu) == 0u;
    } else if (tail_mode == 2) {
        finish_b = true;
    } else {
        return;
    }
    if (finish_b) {
        func_0894F63C(game, self);
        put8(game, state + 0x730u, 0u);
        put8(game, state + 0x731u, 0u);
    } else {
        func_0894F5D0(game, self);
    }
}

} // namespace gt::game
