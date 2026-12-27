// Functions from 08944000 on, in address order.
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// 0x0894419C (no arguments): fills the timer tables. Six bytes at 0x08CF2AF0 get 0, six at 0x08CF2AE8 get 10 and six at
// 0x08CF2AE0 get 1; the loop walks the index 1, 2, 3 and again 5, 6, 7 (it increments once more before testing `>= 6`),
// which is exactly six stores per table. Then func_0894F158() and func_08944304() fill the level tables. Eleven rounds
// store 0.01 * (50 + 10k - 40) at 0x08CF2B8C + 4k, 0.01 * (50 + 10k) at 0x08CF2BBC + 4k and 0.01 * (44 + 7k) at both
// 0x08CF2B2C + 4k and 0x08CF2B5C + 4k; the last round clears 0x08CF2AF8 and stores k/10 at 0x08CF2AFC + 4k for k = 0..10.
// v0 is 0.
GT_FUNCTION(0x0894419Cu, func_0894419C, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    for (u32 index = 0u; index < 6u; ++index) put8(game, 0x08CF2AF0u + index, 0u);
    for (u32 index = 0u; index < 6u; ++index) put8(game, 0x08CF2AE8u + index, 0x0Au);
    for (u32 index = 0u; index < 6u; ++index) put8(game, 0x08CF2AE0u + index, 1u);
    func_0894F158(game);
    func_08944304(game);
    for (u32 round = 0u; round < 11u; ++round) {
        const u32 high = 50u + 10u * round;
        const u32 low = 44u + 7u * round;
        const float third = hot::psp_mul(static_cast<float>(high - 40u), 0.01f);
        const float second = hot::psp_mul(static_cast<float>(high), 0.01f);
        const float first = hot::psp_mul(static_cast<float>(low), 0.01f);
        put_float(game, 0x08CF2B8Cu + 4u * round, third);
        put_float(game, 0x08CF2BBCu + 4u * round, second);
        put_float(game, 0x08CF2B2Cu + 4u * round, first);
        put_float(game, 0x08CF2B5Cu + 4u * round, first);
    }
    put(game, 0x08CF2AF8u, 0u);
    for (u32 index = 0u; index < 11u; ++index)
        put_float(game, 0x08CF2AF8u + 4u + 4u * index, static_cast<float>(index) / 10.0f);
}

GT_FUNCTION(0x08944378u, func_08944378, Word, (Game &game, u32 a0)) {
    return u16_at(game, a0 + 0x128u) == 0x202u ? 1u : 0u;
}

// func_089443BC(u8 *a, u8 *b): both bytes stepped by func_08944388(byte, 5, 50, 5).
GT_FUNCTION(0x089443BCu, func_089443BC, Void, (Game &game, u32 a, u32 b)) {
    Frame frame(game, 0x10u);
    for (const u32 at : {a, b})
        put8(game, at, static_cast<u8>(static_cast<u8>((func_08944388(game, u8_at(game, at), 5u, 50u, 5u)))));
}

// func_08944418(this) -> when func_08944378 allows and the two levels +0x12C / +0x12D differ, func_08944388
// of +0x12A with them stepped (func_089443BC); else 0.
GT_FUNCTION(0x08944418u, func_08944418, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    if (func_08944378(game, self) == 0u) return 0u;
    const u32 second = u8_at(game, self + 301u), first = u8_at(game, self + 300u);
    if (second == first) return 0u;
    put8(game, frame.at(1u), static_cast<u8>(static_cast<u8>(second)));
    put8(game, frame.at(0u), static_cast<u8>(static_cast<u8>(first)));
    (void)func_089443BC(game, frame.at(0u), frame.at(1u));
    return func_08944388(game, u8_at(game, self + 298u), u8_at(game, frame.at(0u)), u8_at(game, frame.at(1u)), 5u);
}

// func_08944484(this): the car's (+0x8) six balance bytes +0x540.. (16 cleared first) = the average of the
// two default tables 0x08CF2AF0 and 0x08CF2AE8.
GT_FUNCTION(0x08944484u, func_08944484, Void, (Game &game, u32 a0)) {
    const u32 car = word(game, a0 + 8u);
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_memset(game, car + 1344u, 0u, 16u);
    }
    for (u32 i = 0u; i < 6u; ++i) {
        const s32 sum = s8_at(game, 0x08CF2AF0u + i) + s8_at(game, 0x08CF2AE8u + i);
        put8(game, car + 1344u + i, static_cast<u8>(static_cast<u8>((static_cast<u32>(sum / 2)))));
    }
}

// func_089444F8(a0, a1, a2, a3): -1 unless 1 <= a1 <= 6. With i = a1 - 1: *a2 (when a2 is non-null) and *a3 (when a3 is non-null) are filled, from the
// bytes +0x16 / +0x17 of the record at a0[3] + 0x270 when i is 1, else from the signed byte tables at 0x08CF2AF0 + i / 0x08CF2AE8 + i. The result is the
// signed byte at a0[2] + i + 0x540.
// Branches the routes do not take (checked against the asm by hand, reading the targets): a1 outside 1..6 (blez / the slti fall to the `jr ra` with v0 = -1) and
// i == 1 (the bne to the table path falls through: a0 + 0x270 is formed in the delay slot of the beqz a2, the bytes +0x16 / +0x17 are zero-extended
// (lbu) and stored; the beql a3 skips to the result with the delay slot v0 = i + a0[2]). The routes only take the table path (i != 1) with a1 in range.
GT_FUNCTION(0x089444F8u, func_089444F8, Word, (Game &game, u32 self, s32 a1, u32 a2, u32 a3)) {
    const u32 base = word(game, self + 8u);
    if (a1 <= 0 || a1 >= 7) {
        return 0xFFFFFFFFu;
    }
    const u32 i = static_cast<u32>(a1 - 1);
    if (i == 1u) {
        const u32 record = word(game, self + 12u) + 0x270u;
        if (a2 != 0u) put(game, a2, u8_at(game, record + 0x16u));
        if (a3 != 0u) put(game, a3, u8_at(game, record + 0x17u));
    } else {
        if (a2 != 0u) put(game, a2, static_cast<u32>(s8_at(game, 0x08CF2AF0u + i)));
        if (a3 != 0u) put(game, a3, static_cast<u32>(s8_at(game, 0x08CF2AE8u + i)));
    }
    return static_cast<u32>(s8_at(game, i + base + 0x540u));
}

// func_08944588(this) -> 1 when this->ptr8's signed byte at +3 is 2 or its byte at +0xE is set,
// else whether func_089444F8(this, 4, 0, 0) is positive.
GT_FUNCTION(0x08944588u, func_08944588, Word, (Game &game, u32 self)) {
    const u32 q = word(game, self + 0x8u);
    u32 result = 1u;
    if (s8_at(game, q + 0x3u) != 2 && u8_at(game, q + 0xEu) == 0u) {
        Frame frame(game, 0x10u);
        result = static_cast<s32>(func_089444F8(game, self, 4u, 0u, 0u)) > 0 ? 1u : 0u;
    }
    return result;
}

// func_089446C0(this, x) -> x, or for a car not in mode 2 (+0x8's +0x3) nor flagged (+0xE) with kind-4
// parts (func_089445D8) the factor of the table at 0x08CF2AF8 for func_089444F8's count (0..10).
GT_FUNCTION(0x089446C0u, func_089446C0, Float, (Game &game, u32 self, float result)) {
    const u32 state = word(game, self + 0x8u);
    if (s8_at(game, state + 0x3u) != 2 && u8_at(game, state + 0xEu) == 0u) {
        Frame frame(game, 0x20u);
        if (static_cast<s32>(func_089445D8(game, self, 4u)) > 0) {
            auto count = static_cast<s32>(func_089444F8(game, self, 4u, 0u, 0u));
            count = count < 0 ? 0 : std::min(count, 10);
            result = float_at(game, 0x08CF2AF8u + (static_cast<u32>(count) << 2));
        }
    }
    return result;
}

// func_08944768(this, braking, x) -> x scaled by the grip table for the surface step func_089444F8 finds
// (0..10; tables 0x08CF2B2C / 0x08CF2B5C by braking), or the replacement table value (0x08CF2B8C /
// 0x08CF2BBC) when the override flag (0x08CF2B28) is off and func_08944588 holds; x itself for a car in
// state 2 or flagged (+0xE), or when func_089445D8 finds no surface.
GT_FUNCTION(0x08944768u, func_08944768, Float, (Game &game, u32 self, u32 braking, float x)) {
    const u32 record = word(game, self + 8u);
    if (s8_at(game, record + 3u) == 2) return x;
    if (u8_at(game, record + 14u) != 0u) return x;
    Frame frame(game, 0x20u);
    const u32 kind = braking != 0u ? 6u : 5u;
    if (static_cast<s32>(func_089445D8(game, self, kind)) <= 0) return x;
    auto step = static_cast<s32>(func_089444F8(game, self, kind, 0u, 0u));
    step = step < 0 ? 0 : std::min(step, 10);
    const auto index = static_cast<u32>(step) * 4u;
    if (u8_at(game, 0x08CF2B28u) != 0u || func_08944588(game, self) == 0u) {
        return hot::psp_mul(x, float_at(game, (braking == 0u ? 0x08CF2B5Cu : 0x08CF2B2Cu) + index));
    } else {
        return float_at(game, (braking != 0u ? 0x08CF2B8Cu : 0x08CF2BBCu) + index);
    }
}

GT_FUNCTION(0x08944A70u, func_08944A70, Word, (Game &)) {
    return 0x08CF2BECu;
}

// Static initialiser: constructs the global when asked to.
GT_FUNCTION(0x08944A7Cu, func_08944A7C, Void, (Game &game, u32 initialise, u32 priority)) {
    if (initialise == 1u && priority == 0xFFFFu) func_08946698(game, 0x08CF2BECu);
}

// func_089455E0(): two settings bytes of D_08CDE508 (+0x18F and +0x18E) become D_08CF2E9C (the float byte@0x18F * 0.01f + 1.0f) and D_08CF2EA0 (the word byte@0x18E). v0 = the high half of
// the address (0x08CF0000), v1 = the second byte, f0 = 1.0f and f1 = the float, as the instructions leave them.
GT_FUNCTION(0x089455E0u, func_089455E0, Void, (Game &game)) {
    const float scale = static_cast<float>(static_cast<s32>((u8_at(game, 0x08CDE508u + 0x18Fu))));
    const u32 second = u8_at(game, 0x08CDE508u + 0x18Eu);
    put(game, 0x08CF2EA0u, second);
    const float result = hot::psp_mul(scale, float_of(0x3C23D70Au)) + float_of(0x3F800000u);
    put_float(game, 0x08CF2E9Cu, result);
}

// Small readers: func_08945628 (1), func_088F8A14(this, i) (the signed byte i at +0x24), func_08B2080C
// (+0x8 minus +0x4), func_089499F8 (whether the byte at +0x158 is 9).
GT_FUNCTION(0x08945628u, func_08945628, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08945630u, func_08945630, Word, (Game &game, u32 a0)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a0 + 0x20u);
    kept_f0 = 0.0f;
    return kept_f1 == kept_f0 ? 0u : 1u;
}

// func_08945654(this): +0x570 = the float at +0x534, +0x574 = 0.
GT_FUNCTION(0x08945654u, func_08945654, Void, (Game &game, u32 a0)) {
    float kept_f0 = 0.0f;
    kept_f0 = float_at(game, a0 + 0x534u);
    put(game, a0 + 0x574u, 0u);
    put(game, a0 + 0x570u, std::bit_cast<u32>(kept_f0));
}

GT_FUNCTION(0x08945DB0u, func_08945DB0, Void, (Game &game, u32 a0)) {
    float answer = 0.0f;
    {
        Frame frame(game, 0x20u);
        const u32 record = word(game, a0 + 8u);
        float f20 = float_at(game, record + 0x714u);
        {
            const float result = func_0895549C(game, a0);
            answer = result;
        }
        float f0 = hot::psp_mul(answer, std::bit_cast<float>(0x42DE38E4u));
        float f1 = float_at(game, record + 0x718u);
        const bool first = f1 < f20;
        const float f2 = f0 + f1;
        f1 = f1 - f0;
        float clamped = f1;
        if (first) {
            clamped = f2;
            if (f20 < f2) clamped = f20;
        } else if (f1 < f20) {
            clamped = f20;
        }
        put_float(game, record + 0x718u, clamped);

        float f5 = float_at(game, record + 0x720u);
        float f3 = float_at(game, record + 0x71Cu);
        const float rate = std::bit_cast<float>(0x3C88AB7Cu);
        f0 = float_at(game, record + 0x6B8u) - f5;
        f0 = hot::psp_mul(f0, std::bit_cast<float>(0x43480000u));
        f0 = f0 + hot::psp_mul(f3, std::bit_cast<float>(0xC1A00000u));
        f0 = hot::psp_mul(f0, rate);
        f3 = f3 + f0;
        const float f4 = hot::psp_mul(f3, rate);
        put_float(game, record + 0x71Cu, f3);
        f5 = f5 + f4;
        put_float(game, record + 0x720u, f5);
    }
}

// Copies the eight words of the block at a1 (+0x00..+0x1C) to fields +0x4D0..+0x4EC of the block at word(a0 + 8), and clears
// its word at +0x72C. Returns the block in v0.
GT_FUNCTION(0x08945E80u, func_08945E80, Void, (Game &game, u32 a0, u32 source)) {
    const u32 target = word(game, a0 + 8u);
    u32 words[8];
    for (unsigned i = 0; i < 8; ++i) words[i] = word(game, source + 4u * i);
    for (unsigned i = 0; i < 8; ++i) put(game, target + 0x4D0u + 4u * i, words[i]);
    put(game, target + 0x72Cu, 0u);
}

GT_FUNCTION(0x08945ECCu, func_08945ECC, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x8u) + 0x4D0u;
}

GT_FUNCTION(0x08945ED8u, func_08945ED8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08945EE0u, func_08945EE0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08945EE8u, func_08945EE8, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x8u);
    put(game, answer + 0x728u, 0u);
    put(game, answer + 0x724u, 0u);
}

// func_08945EF8(this, k) -> of this->+8's floats a = +0x724, b = +0x728: k 0 -> a - b, k 1 -> b, else a.
GT_FUNCTION(0x08945EF8u, func_08945EF8, Float, (Game &game, u32 a0, u32 k)) {
    float kept_f1 = 0.0f;
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 8u);
    const u32 object = kept_v1;
    if (k == 0u) {
        kept_f1 = float_at(game, object + 0x728u);
        return float_at(game, object + 0x724u) - kept_f1;
    }
    return float_of(word(game, object + (k != 1u ? 0x724u : 0x728u)));
}

// func_08945F6C(self): reads the four parts func_08955300(self, i) (float +0xBC each, kept at sp+0..0xC); the body
// self+8 copies +0x10/+0x14 to +0x40/+0x44. Unless func_0894CCB8() and func_089557BC(self) are both non-zero, with
// a..d the four floats and s = limits(self+0xC)+0x20: x = a + (c - a)s, y = b + s(d - b), w = |+0x18 x func_08B499B8(body+0x6FC)|,
// h = |+0x1C x func_08B499B8(body+0x700)|; body+0x708 = func_08B4A430(((a+b) - (c+d)) x 0.5, w), +0x70C = func_08B4A430(x - y, h),
// +0x48 = (x + y) x 0.5. Otherwise body+0x48 = float +0xC of func_0893C780(self, 0). Ends in func_0893C3E4 over the body's fields.
GT_FUNCTION(0x08945F6Cu, func_08945F6C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x60u);
    const u32 body = word(game, self + 8u);
    const u32 limits = word(game, self + 0xCu);
    float part[4];
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 entry = func_08955300(game, self, i);
        part[i] = float_at(game, entry + 0xBCu);
        put_float(game, frame.at(i * 4u), part[i]);
    }
    put_float(game, body + 0x40u, float_at(game, body + 0x10u));
    put_float(game, body + 0x44u, float_at(game, body + 0x14u));
    if (func_0894CCB8(game) != 0u && func_089557BC(game, self) != 0u) {
        const u32 point = func_0893C780(game, self, 0u);
        put_float(game, body + 0x48u, float_at(game, point + 0xCu));
    } else {
        const float scale = float_at(game, limits + 0x20u);
        const float across = hot::psp_mul(part[2] - part[0], scale);
        const float down = hot::psp_mul(scale, part[3] - part[1]);
        const float first_sum = part[0] + part[1];
        const float second_sum = part[2] + part[3];
        const float x = part[0] + across;
        const float y = part[1] + down;
        const float width_scale = float_at(game, limits + 0x18u);
        const float height_scale = float_at(game, limits + 0x1Cu);
        float width = hot::psp_mul(width_scale, func_08B499B8(game, float_at(game, body + 0x6FCu)));
        float height = hot::psp_mul(height_scale, func_08B499B8(game, float_at(game, body + 0x700u)));
        if (width < 0.0f) width = -width;
        if (height < 0.0f) height = -height;
        put_float(game, body + 0x708u, func_08B4A430(game, hot::psp_mul(first_sum - second_sum, 0.5f), width));
        put_float(game, body + 0x70Cu, func_08B4A430(game, x - y, height));
        put_float(game, body + 0x48u, hot::psp_mul(x + y, 0.5f));
    }
    frame.close();
    func_0893C3E4(game, body + 0x4Cu, body + 0x58u, body + 0x64u, body + 0x708u, body + 0x70Cu, body + 0x704u);
}

// func_08946598(this): the car state's (+0x8) steering geometry from the angles +0x6FC / +0x700 (func_08B498AC
// sine and cosine) — +0x6EC, +0x6E4 and +0x6E8 — skipped while the first cosine is near zero.
GT_FUNCTION(0x08946598u, func_08946598, Void, (Game &game, u32 a0)) {
    const u32 state = word(game, a0 + 0x8u);
    Frame frame(game, 0x20u);
    (void)func_08B498AC(game, frame.at(4u), frame.at(0u), float_at(game, state + 1788u));
    const float c0 = float_at(game, frame.at(0u));
    if (c0 < std::bit_cast<float>(0x3A83126Fu) && std::bit_cast<float>(0xBA83126Fu) < c0) return;
    (void)func_08B498AC(game, frame.at(12u), frame.at(8u), float_at(game, state + 1792u));
    const float inverse = 1.0f / float_at(game, frame.at(0u));
    const float a = float_at(game, state + 1776u), b = float_at(game, state + 1784u), offset = float_at(game, state + 1780u);
    const float c1 = float_at(game, frame.at(8u)), s1 = float_at(game, frame.at(12u));
    put(game, state + 1772u, std::bit_cast<u32>(hot::psp_mul(inverse, hot::psp_mul(b, c1) - hot::psp_mul(a, s1))));
    put(game, state + 1764u, std::bit_cast<u32>(hot::psp_mul(a, c1) + hot::psp_mul(b, s1)));
    const float twist = hot::psp_mul(hot::psp_mul(b, c1) - hot::psp_mul(a, s1), float_at(game, frame.at(4u)));
    put(game, state + 1768u, std::bit_cast<u32>(offset + hot::psp_mul(inverse, twist)));
}

GT_FUNCTION(0x08946688u, func_08946688, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08946690u, func_08946690, Void, (Game &game, u32 self)) {
    put8(game, self, 0u);
}

GT_FUNCTION(0x08946698u, func_08946698, Void, (Game &game, u32 self)) {
    put8(game, self, 0u);
}

// func_089466A0(this, v, force): unless the byte +0x0 is set and force is 0: func_089571E0(this + 0x29C), func_0895FA54(this +
// 4, v or 0 for -1), and the byte +0x0 = 1.
GT_FUNCTION(0x089466A0u, func_089466A0, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    const u32 value = a1 == 0xFFFFFFFFu ? 0u : a1;
    if ((a2 & 255u) == 0u && u8_at(game, self) != 0u) return;
    Frame frame(game, 0x10u);
    (void)func_089571E0(game, self + 668u);
    (void)func_0895FA54(game, self + 4u, value);
    put8(game, self, 1u);
}

GT_FUNCTION(0x08946708u, func_08946708, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08946710u, func_08946710, Word, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0, static_cast<u16>(a1));
    return 1u;
}

GT_FUNCTION(0x0894671Cu, func_0894671C, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 4u, a1);
    return 1u;
}

GT_FUNCTION(0x08946728u, func_08946728, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 8u, a1);
    return 1u;
}

// func_08946734(this, _, a, c) -> (0 < (func_08946710(this, ...) & func_0894671C(this, a))) & func_08946728(this, c); the bytes +0x3 and +0x2 are cleared.
GT_FUNCTION(0x08946734u, func_08946734, Word, (Game &game, u32 self, u32 a1, u32 a, u32 c)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    u32 both = func_08946710(game, self, a1);
    both &= func_0894671C(game, self, a);
    const u32 last = func_08946728(game, self, c);
    both = both > 0u ? 1u : 0u;
    put8(game, self + 3u, 0u);
    result = both & last;
    put8(game, self + 2u, 0u);
    return result;
}

// func_089467AC(curve, x) -> the curve's value at x: count (s16) at +0x0, ascending keys at +0x4, values at
// +0x8; clamped to the end values, linear between the two keys around x.
GT_FUNCTION(0x089467ACu, func_089467AC, Float, (Game &game, u32 curve, float x)) {
    const u32 keys = word(game, curve + 4u);
    const auto last = static_cast<u32>(s16_at(game, curve) - 1);
    const auto key = [&](u32 i) { return float_at(game, keys + i * 4u); };
    const auto value = [&](u32 i) { return float_at(game, word(game, curve + 8u) + i * 4u); };
    if (x <= key(0u)) {
        return value(0u);
    }
    if (key(last) <= x) {
        return value(last);
    }
    u32 i = 1u;
    if (last >= 2u && !(x < key(1u))) {
        for (i = 2u; i != last; ++i) {
            if (x < key(i)) break;
        }
    }
    const float low_key = key(i - 1u), low = value(i - 1u), high = value(i);
    return low + hot::psp_mul(x - low_key, high - low) / (key(i) - low_key);
}

// func_089468C0(curve, x) -> as func_089467AC, the segment found by bisection while more than four keys
// remain (a key equal to x gives its value directly), then linearly.
GT_FUNCTION(0x089468C0u, func_089468C0, Float, (Game &game, u32 curve, float x)) {
    const u32 keys = word(game, curve + 4u);
    const auto last = static_cast<u32>(s16_at(game, curve) - 1);
    const auto key = [&](u32 i) { return float_at(game, keys + i * 4u); };
    const auto value = [&](u32 i) { return float_at(game, word(game, curve + 8u) + i * 4u); };
    if (x <= key(0u)) {
        return value(0u);
    }
    if (key(last) <= x) {
        return value(last);
    }
    u32 low = 0u, high = last;
    if (!(last < 4u)) {
        do {
            const u32 middle = (low + high) >> 1;
            const float at = key(middle);
            if (x < at) {
                high = middle;
            } else if (x == at) {
                return value(middle);
            } else {
                low = middle;
            }
        } while (!(high - low < 4u));
    }
    u32 i = low;
    if (low < high && !(x < key(low))) {
        i = high;
        for (u32 j = low + 1u; j != high; ++j) {
            if (x < key(j)) {
                i = j;
                break;
            }
        }
    }
    const float upper_key = key(i), lower_key = key(i - 1u);
    const float lower = value(i - 1u), upper = value(i);
    return lower + hot::psp_mul(upper - lower, x - lower_key) / (upper_key - lower_key);
}

// The value of a keyed curve at a time: linear between keys, cut to zero where the values are not negative.
GT_FUNCTION(0x08946A28u, func_08946A28, Float, (Game &game, u32 curve, float time)) {
    const u32 keys = word(game, curve + 0x8u);
    if (time <= float_at(game, keys)) {
        return float_at(game, word(game, curve + 0x4u));
    }
    const s32 count = s16_at(game, curve + 0x0u);
    const u32 values = word(game, curve + 0x4u);
    float value = float_at(game, values);
    const s32 last = count - 1;
    if (last <= 0) {
        return value;
    }
    if (0.0f <= value) {
        return 0.0f;
    }
    s32 i = 0;
    for (;;) {
        const u32 offset = static_cast<u32>(i) * 4u;
        const float next_key = float_at(game, keys + offset + 0x4u);
        if (!(next_key < time)) {
            const float key = float_at(game, keys + offset);
            const float part = (time - key) / (next_key - key);
            const float next_value = float_at(game, values + offset + 0x4u);
            return hot::psp_mul(part, next_value) + hot::psp_mul(value, 1.0f - part);
        }
        const float reached = float_at(game, values + offset + 0x4u);
        i += 1;
        if (i == last) {
            return reached;
        }
        value = float_at(game, values + static_cast<u32>(i) * 4u);
        if (0.0f <= value) {
            return 0.0f;
        }
    }
}

// func_08946B38(curve, x) -> as func_089467AC walked from the top: count (s16) at +0x0, values at +0x4,
// keys at +0x8. The last value when x <= the last key; going down, 0 at a value <= 0, else the blend with
// the key below once that key is not under x, the first value when the walk reaches it.
GT_FUNCTION(0x08946B38u, func_08946B38, Float, (Game &game, u32 curve, float x)) {
    const u32 keys = word(game, curve + 8u);
    const u32 values = word(game, curve + 4u);
    const auto key = [&](s32 i) { return float_at(game, keys + static_cast<u32>(i) * 4u); };
    const auto value = [&](s32 i) { return float_at(game, values + static_cast<u32>(i) * 4u); };
    s32 i = s16_at(game, curve) - 1;
    if (x <= key(i) || i <= 0) {
        return value(i);
    }
    for (;;) {
        const float current = value(i);
        if (current <= 0.0f) {
            return 0.0f;
        }
        const float below = key(i - 1);
        if (!(below < x)) {
            const float t = (x - key(i)) / (below - key(i));
            return hot::psp_mul(t, value(i - 1)) + hot::psp_mul(current, 1.0f - t);
        }
        if (--i == 0) {
            return value(0);
        }
    }
}

// func_08946C58(value in $f12, this, pair) -> value / this->floats_328[pair / 2].
GT_FUNCTION(0x08946C58u, func_08946C58, Float, (Game &game, u32 a0, u32 a1, float f0)) {
    const u32 at = static_cast<u32>(static_cast<s32>(a1) >> 1) * 4u + a0;
    return f0 / float_at(game, at + 0x328u);
}

// func_08946D80(this): the car's (+0x8) steering loads +0x57C / +0x580 (func_0894BF60 / func_0894BFA0 of
// +0x170 of +0xC at +0x590), the four wheels' contact terms (+0xA0 of func_08955300(i), from
// func_0893C780(i)'s normal and the car's +0x1C..+0x24) and -(their weighted sum + +0x6A0 + +0x684) into
// +0x6AC; then func_08946C70(this).
GT_FUNCTION(0x08946D80u, func_08946D80, Void, (Game &game, u32 self)) {
    const u32 car = word(game, self + 8u);
    {
        Frame frame(game, 0x30u);
        const u32 body = word(game, self + 12u) + 368u;
        (void)func_0895545C(game, self);
        (void)func_089572C4(game, self);
        put_float(game, car + 1404u, func_0894BF60(game, body, float_at(game, car + 1424u)));
        put_float(game, car + 1408u, func_0894BFA0(game, body, float_at(game, car + 1424u)));
        const float base = float_at(game, car + 1696u) + float_at(game, car + 1668u);
        float sum = 0.0f;
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 wheel = func_08955300(game, self, i);
            const u32 normal = func_0893C780(game, self, i);
            const float nz = float_at(game, normal + 32u), ny = float_at(game, normal + 28u), nx = float_at(game, normal + 24u);
            const float term = hot::psp_mul(hot::psp_mul(nx, ny), float_at(game, car + 28u)) + hot::psp_mul(hot::psp_mul(-nz, ny), float_at(game, car + 32u)) +
                               hot::psp_mul(hot::psp_mul(ny, ny) - 1.0f, float_at(game, car + 36u));
            put_float(game, wheel + 160u, term);
            sum = sum + hot::psp_mul(term, float_at(game, wheel + 84u));
        }
        put_float(game, car + 1708u, -(base + sum));
    }
    func_08946C70(game, self);
}

// func_08946EC0(car): brake assist and wheel drive force (constants = car+8, state = car+0xC, settings = car->0 +
// 0x64). While func_0895EA38 / func_0895EA44 of the settings enable it (and constants+0xC bit 0x10 is clear), each
// wheel's slip +0xB4 (EA38) or +0xB0 (EA44) is mapped through the settings' piecewise thresholds to a grip factor
// +0x5C (multiplied in when both are on) and, unless the other mode wins, an indicator byte +0xB9; the factor is then
// held at least at the tyre's +0x68 (func_0894268C). Then, per wheel, the tyre (state+0x4A0 + 0x268 * slot from
// state+0x1318) sets the contact record of func_089554A8 (+0x20 slot % 3, +0x21 flags) and the drive force +0x58 is the
// load +0x54 scaled by func_08946C58 / func_089467AC, the surface (+0x228 when the geometry of func_0893C780 has bit
// 0x40 in +0x2F), the grip factor, +0xA8 (when func_0895EB5C allows), the axle's state+0x1350 and the tyre grip at
// +0x8 + 4 * compound; the steering terms adjust the contact's +0x14.
GT_FUNCTION(0x08946EC0u, func_08946EC0, Void, (Game &game, u32 car)) {
    Frame frame(game, 0x60u);
    const auto f = [&](u32 address) { return float_at(game, address); };
    const auto trunc = [&](float value) { return truncated_word(value); };
    const u32 settings = word(game, car) + 0x64u;
    const u32 constants = word(game, car + 8u);
    const u32 state = word(game, car + 0xCu);
    const auto slip_mode = [&] { return func_0895EA38(game, settings) != 0u; };
    const auto lock_mode = [&] { return func_0895EA44(game, settings) != 0u; };
    const auto wheel_of = [&](u32 index) { return func_08955300(game, car, index); };
    constexpr float kFine = std::bit_cast<float>(0x427F999Au);
    constexpr float kCoarse = std::bit_cast<float>(0x41FF3333u);
    bool grip_scaled = false;
    if ((slip_mode() || lock_mode()) && (u8_at(game, constants + 0xCu) & 0x10u) == 0u) {
        if (slip_mode()) {
            for (u32 index = 0u; index < 4u; ++index) {
                const u32 wheel = wheel_of(index);
                const float slip = f(wheel + 0xB4u);
                const float top = f(settings + 0x18u);
                u32 indicator;
                if (top <= slip) {
                    put_float(game, wheel + 0xB4u, top);
                    put_float(game, wheel + 0x5Cu, 1.0f - f(settings + 0x1Cu));
                    if (lock_mode()) continue;
                    indicator = 0x7Fu;
                } else if (f(settings + 0x10u) <= slip) {
                    const float from = f(settings + 0x10u);
                    const float t = (slip - from) / (top - from);
                    const float base = f(settings + 0x14u);
                    put_float(game, wheel + 0x5Cu, (1.0f - base) - hot::psp_mul(t, f(settings + 0x1Cu) - base));
                    if (lock_mode()) continue;
                    indicator = 1.0f <= t ? 0x7Fu : trunc(hot::psp_mul(t, kFine)) + 0x40u;
                } else if (f(settings + 8u) <= slip) {
                    const float from = f(settings + 8u);
                    const float t = (slip - from) / (f(settings + 0x10u) - from);
                    const float base = f(settings + 0xCu);
                    put_float(game, wheel + 0x5Cu, (1.0f - base) - hot::psp_mul(t, f(settings + 0x14u) - base));
                    if (lock_mode()) continue;
                    indicator = 1.0f <= t ? 0x40u : trunc(hot::psp_mul(t, kCoarse)) + 0x20u;
                } else if (0.0f <= slip) {
                    const float t = slip / f(settings + 8u);
                    put_float(game, wheel + 0x5Cu, 1.0f - hot::psp_mul(t, f(settings + 0xCu)));
                    if (lock_mode()) continue;
                    indicator = 1.0f <= t ? 0x20u : trunc(hot::psp_mul(t, kCoarse));
                } else if (slip < f(settings)) {
                    put_float(game, wheel + 0x5Cu, 1.0f);
                    if (lock_mode()) continue;
                    indicator = 0x80u;
                } else if (lock_mode()) {
                    put_float(game, wheel + 0x5Cu, 1.0f);
                    if (lock_mode()) continue;
                    indicator = 0x80u;
                } else {
                    const float t = f(wheel + 0xB4u) / f(settings);
                    put_float(game, wheel + 0x5Cu, 1.0f - hot::psp_mul(t, f(settings + 4u)));
                    indicator = 1.0f <= t ? 0xC1u : 0u - trunc(hot::psp_mul(t, kFine));
                }
                put8(game, wheel + 0xB9u, indicator);
            }
        }
        if (lock_mode()) {
            for (u32 index = 0u; index < 4u; ++index) {
                const u32 wheel = wheel_of(index);
                const float slip = f(wheel + 0xB0u);
                const float start = f(settings + 0x58u);
                float factor;
                u32 indicator;
                if (start < slip) {
                    float t = (slip - start) / (f(settings + 0x60u) - start);
                    float scaled;
                    if (1.0f < t) {
                        scaled = kFine;
                        t = 1.0f;
                    } else {
                        scaled = hot::psp_mul(t, kFine);
                    }
                    const float base = f(settings + 0x5Cu);
                    indicator = trunc(scaled) + 0x40u;
                    factor = (1.0f - base) - hot::psp_mul(t, f(settings + 0x64u) - base);
                } else if (0.0f <= slip) {
                    const float t = slip / start;
                    indicator = trunc(hot::psp_mul(t, kFine));
                    factor = 1.0f - hot::psp_mul(t, f(settings + 0x5Cu));
                } else {
                    const float low = f(settings + 0x50u);
                    factor = 1.0f;
                    indicator = 0x80u;
                    if (low <= slip) {
                        const float t = slip / low;
                        indicator = 0u - trunc(hot::psp_mul(t, kFine));
                        factor = 1.0f - hot::psp_mul(t, f(settings + 0x54u));
                    }
                }
                put8(game, wheel + 0xB9u, indicator);
                if (slip_mode()) factor = hot::psp_mul(factor, f(wheel + 0x5Cu));
                put_float(game, wheel + 0x5Cu, factor);
            }
        }
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 wheel = wheel_of(index);
            const u32 tyre = func_0894268C(game, state, index, u8_at(game, wheel + 0xE9u));
            const float least = f(tyre + 0x68u);
            if (f(wheel + 0x5Cu) < least) put_float(game, wheel + 0x5Cu, least);
        }
        grip_scaled = true;
    }
    const bool use_side = u8_at(game, constants + 9u) == 1u && func_0895EB5C(game, car) != 0u;
    const float toe = f(constants + 0x700u) - f(constants + 0x70Cu);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 axle = index >> 1;
        const u32 wheel = wheel_of(index);
        const u32 contact = func_089554A8(game, car, index);
        const u32 slot = u8_at(game, state + axle * 24u + u8_at(game, wheel + 0xE9u) + 0x1318u);
        put8(game, contact + 0x20u, slot % 3u);
        const u32 tyre = state + slot * 0x268u + 0x4A0u;
        const u32 grip = tyre + 8u;
        put8(game, contact + 0x21u, (u8_at(game, grip + 0x251u) << 1) | u8_at(game, grip + 0x250u));
        float force = f(wheel + 0x54u);
        const float shaped = func_08946C58(game, state, index, force);
        force = hot::psp_mul(force, func_089467AC(game, tyre + 0x22Cu, shaped));
        const u32 geometry = func_0893C780(game, car, index);
        if ((u8_at(game, geometry + 0x2Fu) & 0x40u) != 0u) force = hot::psp_mul(force, f(word(game, car) + 0x228u));
        if (grip_scaled) force = hot::psp_mul(force, f(wheel + 0x5Cu));
        if (use_side) force = hot::psp_mul(force, f(wheel + 0xA8u));
        force = hot::psp_mul(force, f(state + axle * 4u + 0x1350u));
        const bool even = (index & 1u) == 0u;
        float steer = (even ? -toe : toe) + f(wheel + 0x1Cu);
        if (index < 2u) {
            const float turn = hot::psp_mul(f(wheel + 0x10u), f(state + 0x1394u));
            steer = even ? steer + turn : steer - turn;
        }
        float camber = hot::psp_mul(steer, f(state + axle * 4u + 0x4A0u));
        if (1.0f < camber) {
            camber = 1.0f;
        } else if (camber < -1.0f) {
            camber = -1.0f;
        }
        const float shift = hot::psp_mul(camber, hot::psp_mul(f(state + axle * 4u + 0x328u), 0.5f));
        put_float(game, contact + 0x14u, even ? f(contact + 0x14u) - shift : shift + f(contact + 0x14u));
        const float curve = func_089467AC(game, state + axle * 12u + 0x448u, steer);
        put_float(game, wheel + 0x58u, hot::psp_mul(curve, hot::psp_mul(force, f(grip + u8_at(game, wheel + 0xE9u) * 4u + 8u))));
    }
}

// 0x089475F0: a leaf table computation with no calls. It reads 24 bytes from 0x08CDE054..0x08CDE06E, turns them into floats
// (weights of 100, 981, 99840 and 6000, and 0.1), and stores 25 results at 0x08CF2E.. / 0x08CF2EC0..0x08CF2F04. f20 and f21
// are saved on the frame and given back; v0 and v1 are 0x08CF0000 and f0 is the last result.
GT_FUNCTION(0x089475F0u, func_089475F0, Void, (Game &game)) {
    Frame frame(game, 0x10u);

    const float hundred = std::bit_cast<float>(0x42C80000u);
    const float six_thousand = std::bit_cast<float>(0x45BB8000u);
    const float big = std::bit_cast<float>(0x47C35000u);
    const float nine_eighty_one = std::bit_cast<float>(0x44750000u);
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);

    // the bytes, as the original loads them
    const u32 b_06e = u8_at(game, 0x08CDE06Eu), b_06d = u8_at(game, 0x08CDE06Du), b_067 = u8_at(game, 0x08CDE067u);
    const u32 b_060 = u8_at(game, 0x08CDE060u), b_05f = u8_at(game, 0x08CDE05Fu), b_063 = u8_at(game, 0x08CDE063u);
    const u32 b_062 = u8_at(game, 0x08CDE062u), b_05e = u8_at(game, 0x08CDE05Eu), b_068 = u8_at(game, 0x08CDE068u);
    const u32 b_064 = u8_at(game, 0x08CDE064u), b_06c = u8_at(game, 0x08CDE06Cu), b_06b = u8_at(game, 0x08CDE06Bu);
    const u32 b_06a = u8_at(game, 0x08CDE06Au), b_069 = u8_at(game, 0x08CDE069u), b_066 = u8_at(game, 0x08CDE066u);
    const u32 b_061 = u8_at(game, 0x08CDE061u), b_065 = u8_at(game, 0x08CDE065u), b_05a = u8_at(game, 0x08CDE05Au);
    const u32 b_059 = u8_at(game, 0x08CDE059u), b_058 = u8_at(game, 0x08CDE058u), b_057 = u8_at(game, 0x08CDE057u);
    const u32 b_056 = u8_at(game, 0x08CDE056u), b_055 = u8_at(game, 0x08CDE055u), b_054 = u8_at(game, 0x08CDE054u);

    // the first group of weights
    const float w1 = static_cast<float>(b_06e);
    const float w2 = static_cast<float>(b_06d);
    const float w3 = static_cast<float>(b_067);
    const float span = w2 + (w1 + w1);
    const float lift = hot::psp_mul(w3, span);
    const float w4 = static_cast<float>(b_060);
    const float w5 = static_cast<float>(b_05f);
    const float w6 = static_cast<float>(b_063) / big;
    const float w7 = static_cast<float>(b_062) / hundred;
    const float w8 = static_cast<float>(b_05e);
    const float w10 = static_cast<float>(b_064);
    const float ratio = w8 / w1;
    const float mix4 = hot::psp_mul(lift, w4) / hundred;
    const float mix5 = hot::psp_mul(lift, w5) / hundred;

    // the integer sums, stored as floats
    const u32 c11x10 = b_06c * 10u, c12x10 = b_06b * 10u, c13x10 = b_06a * 10u, c14x10 = b_069 * 10u;
    const u32 c15x5 = b_066 * 5u, c17x5 = b_065 * 5u;
    const float f_c9 = static_cast<float>(b_068);
    put_float(game, 0x08CF2EE4u, static_cast<float>(c11x10));
    put_float(game, 0x08CF2EB0u, static_cast<float>(c12x10));
    put_float(game, 0x08CF2ED4u, static_cast<float>(c13x10));
    put_float(game, 0x08CF2EACu, static_cast<float>(c14x10));
    put_float(game, 0x08CF2EE8u, hot::psp_mul(f_c9, tenth));
    put_float(game, 0x08CF2EECu, static_cast<float>(c15x5));
    put_float(game, 0x08CF2EB4u, static_cast<float>(c17x5));
    put_float(game, 0x08CF2F04u, hot::psp_mul(w10, hundred));
    put_float(game, 0x08CF2F00u, w6);
    put_float(game, 0x08CF2EFCu, w7);
    put_float(game, 0x08CF2EF8u, static_cast<float>(b_061));
    put_float(game, 0x08CF2EB8u, mix4);
    put_float(game, 0x08CF2EBCu, mix5);
    put_float(game, 0x08CF2EA8u, w1);
    put_float(game, 0x08CF2EA4u, w2);
    put_float(game, 0x08CF2EC4u, lift);
    put_float(game, 0x08CF2EF0u, ratio);

    // the second group
    const float six_over_span = six_thousand / span;
    const float tail0 = static_cast<float>(b_05a) / hundred;
    const float tail1 = static_cast<float>(b_059) / nine_eighty_one;
    const float tail2 = static_cast<float>(b_058) / nine_eighty_one;
    const float tail3 = static_cast<float>(b_057) / hundred;
    const float tail4 = static_cast<float>(b_056) / nine_eighty_one;
    const float tail5 = static_cast<float>(b_055) / nine_eighty_one;
    const float tail6 = static_cast<float>(b_054) / hundred;
    put_float(game, 0x08CF2EC0u, six_over_span);
    put_float(game, 0x08CF2EF4u, tail0);
    put_float(game, 0x08CF2EDCu, tail1);
    put_float(game, 0x08CF2EE0u, tail2);
    put_float(game, 0x08CF2ED8u, tail3);
    put_float(game, 0x08CF2ECCu, tail4);
    put_float(game, 0x08CF2ED0u, tail5);
    put_float(game, 0x08CF2EC8u, tail6);
}

// Leaf: f0 = f12 * factor, where factor is 49.0 when the int in a0 is below 101, else 0x47BA6236 / (float)a0 capped at 49.0.
GT_FUNCTION(0x089479ECu, func_089479EC, Float, (Game &, s32 count, float f0)) {
    float factor = 49.0f;
    if (count >= 101) {
        factor = std::bit_cast<float>(0x47BA6236u) / static_cast<float>(count);
        if (49.0f < factor) factor = 49.0f;
    }
    return hot::psp_mul(factor, f0);
}

// --- 0x08947A30: a float member of the display list, by the object's type byte (returns in f0) --------------------------------
GT_FUNCTION(0x08947A30u, func_08947A30, Float, (Game &game, u32 self)) {
    float result = 0.0f;
    Frame frame(game, 0x10u);
    result = std::bit_cast<float>(0x41598A02u);
    if (u8_at(game, self) == 7u) {
        func_089475F0(game);
          // the relocated `lui` base of the two constants below
        const float doubled = float_at(game, 0x08CF2EA8u) + float_at(game, 0x08CF2EA8u);
        return (doubled + float_at(game, 0x08CF2EA4u)) / std::bit_cast<float>(0x3F3C49BAu);
    } else if (u8_at(game, self + 0x12u) != 4u) {
        return 0.0f;
    }
    return result;
}

GT_FUNCTION(0x08947AA0u, func_08947AA0, Float, (Game &game, u32 a0)) {
    float answer = 0.0f;
    float kept_f1 = 0.0f;
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 8u);
    kept_f1 = float_at(game, 0x08CF2EC4u);
    answer = float_at(game, kept_v1 + 0x778u);
    return answer / kept_f1;
}

// 0 when the signed byte of the object at +8 is negative, else 1.
GT_FUNCTION(0x08947AB8u, func_08947AB8, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 8u);
    const s32 state = s8_at(game, object + 0x77Du);
    return state < 0 ? 0.0f : 1.0f;
}

GT_FUNCTION(0x08947B44u, func_08947B44, Void, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self + 8u);
    put_float(game, inner + 1912u, value);
}

GT_FUNCTION(0x08947B98u, func_08947B98, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 8u) + static_cast<std::uint32_t>(1912));
}

// 0x08947BA4 (a0 = ?, f0 =): 0x08947B98(a0)'s value is normalised between the floats at 0x08CF2EB8 (bottom) and 0x08CF2EBC (top): 1.0f when it is
// at or above the top, 0.0f when it is at or below the bottom, else (value - bottom) / (top - bottom).
GT_FUNCTION(0x08947BA4u, func_08947BA4, Float, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const float answer = func_08947B98(game, a0);
    const float value = answer;
    const float top = float_at(game, 0x08CF2EBCu);
    float result = 1.0f;
    if (!(top <= value)) {
        const float bottom = float_at(game, 0x08CF2EB8u);
        result = 0.0f;
        if (!(value <= bottom)) result = (value - bottom) / (top - bottom);
    }
    return result;
}

// Raises the ratio at state+0x534 (state = self+8) towards a target computed from the values at state+0x57C/0x580/0x58E, at most 1.
// While func_08947AA0 gives 1 or more it only hands the current ratio to func_089491A0.
GT_FUNCTION(0x08947CF0u, func_08947CF0, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 state = word(game, self + 8u);
    const float count = static_cast<float>(s16_at(game, state + 0x58Eu));
    float current = float_at(game, state + 0x534u);
    if (1.0f <= func_08947AA0(game, self)) {
        frame.close();
        return func_089491A0(game, self, current);
    }
    const float rate = psp_mul(float_at(game, 0x08CF2EF8u), float_of(0x46151B5Eu));
    const float limit_a = rate / count;
    const float base = float_at(game, state + 0x57Cu);
    const float factor = float_at(game, 0x08CF2EFCu);
    float limit = std::isnan(base) ? base + base : psp_mul(base, factor);
    const float offset = psp_mul(float_at(game, 0x08CF2F04u) - count, float_at(game, 0x08CF2F00u));
    if (limit_a < limit) limit = limit_a;
    const float extra = float_at(game, state + 0x580u);
    float target = offset + (limit + extra) / (base + extra);
    if (target < 0.0f) target = 0.0f;
    if (current < target) current = target;
    if (1.0f < current) current = 1.0f;
    put_float(game, state + 0x534u, current);
    const float difference = func_089491A0(game, self, current) - limit;
    const float measure = func_0895549C(game, self);
    const float scaled = psp_mul(psp_mul(limit, count), float_of(0x38DBC304u));
    // With two NaNs a product keeps one operand's: the scaled limit here, the base for the limit (as the original does).
    func_08947C74(game, self, std::isnan(scaled) ? scaled : psp_mul(measure, scaled));
    return difference;
}

// a0 = a car. Asks three per-gear objects for their ratios (08955300(car, 2) and (car, 3), skipping the gear whose
// +0x84 is zero, multiplying the +0x98 of the second answer by the +0x34 of the third), takes the smaller of the global at
// 0x08CF2EB4 and the sum, scales it by 0895549C's answer and hands it to 08947C74; then, from the gear count at +0x58E of
// the car's +8 object, the per-gear level (0x08CF2EA4 / 0x08CF2EB0 or 0x08CF2EAC) either drives 08947C04 and divides by its
// answer, or, when 08947E60's answer is not positive, drives 08947C74 again and multiplies. The answer is in $f0.
GT_FUNCTION(0x08947F70u, func_08947F70, Float, (Game &game, u32 car)) {
    Frame frame(game, 0x40u);
    const float step = std::bit_cast<float>(0x3A832920u);   // 0.00100068
    const float scale = std::bit_cast<float>(0x46151B5Eu);  // 9542.84
    const float base = func_08947E60(game, car);
    const u32 gears = word(game, car + 8u);  // the delay slot of the next jal
    const float factor = func_0895549C(game, car);
    float total = 0.0f;
    for (u32 gear = 2u; gear != 4u; ++gear) {
        const u32 entry = func_08955300(game, car, gear);
        if (float_at(game, entry + 0x84u) == 0.0f) continue;
        const u32 second = func_08955300(game, car, gear);
        const float level = float_at(game, second + 0x98u);  // the delay slot of the next jal
        const u32 third = func_08955300(game, car, gear);
        float value = level * float_at(game, third + 0x34u);
        if (value < 0.0f) value = -value;
        total = total + value * step;
    }
    float ratio = float_at(game, 0x08CF2EB4u);
    if (!(ratio < total)) ratio = total;
    func_08947C74(game, car, ratio * factor);
    if (!(0.0f < base)) {
        // No positive answer from 08947E60: the level drives the writer with a negative sign and multiplies.
        const float count = static_cast<float>(s16_at(game, gears + 0x58Eu));
        float level = (float_at(game, 0x08CF2EA4u) * scale) / count;
        const float cap = float_at(game, 0x08CF2EACu);
        if (cap < level) level = cap;
        float argument_value = ((level * count) / scale) * base;
        argument_value = -argument_value;
        func_08947C74(game, car, factor * argument_value);
        return level * base;
    }
    const float count = static_cast<float>(s16_at(game, gears + 0x58Eu));
    float level = (float_at(game, 0x08CF2EA4u) * scale) / count;
    const float cap = float_at(game, 0x08CF2EB0u);
    if (cap < level) level = cap;
    const float held = level * base;                                // f21 in the asm
    const float argument_value = factor * (base * ((level * count) / scale));
    const float answer = func_08947C04(game, car, argument_value);
    return held * (answer / argument_value);
}

} // namespace gt::game
