// Functions from 08948000 on, in address order.
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;

// func_08948170(this) -> whether this->ptrC's byte at +0x270 is 7.
GT_FUNCTION(0x08948170u, func_08948170, Word, (Game &game, u32 a0)) {
    return u8_at(game, word(game, a0 + 0xCu) + 0x270u) == 7u ? 1u : 0u;
}

// func_08948184(this): when func_08948170(this) holds, clears this->ptr8's byte at +0x77D.
GT_FUNCTION(0x08948184u, func_08948184, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    if (func_08948170(game, self) != 0u) {
        const u32 q = word(game, self + 0x8u);
        put8(game, q + 0x77Du, 0u);
    }
}

// func_089481B8(this): when func_08948170 allows, the feedback record (+0x778 of the car +0x8) takes the
// default 0x08CF2EC4 with its two flags cleared.
GT_FUNCTION(0x089481B8u, func_089481B8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        if (func_08948170(game, self) == 0u) return;
    }
    const u32 record = word(game, self + 8u) + 1912u;
    put8(game, record + 5u, 0u);
    put(game, record, word(game, 0x08CF2EC4u));
    put8(game, record + 4u, 0u);
}

// func_08948AE4(record): clears its 32 bytes of flags and counters.
GT_FUNCTION(0x08948AE4u, func_08948AE4, Void, (Game &game, u32 r)) {
    for (const u32 at : {0x16u, 0x0u, 0x1Fu, 0x1u, 0x2u, 0x3u}) put8(game, r + at, 0u);
    put16(game, r + 0x4u, 0u);
    put8(game, r + 0x6u, 0u);
    put8(game, r + 0x7u, 0u);
    for (const u32 at : {0x8u, 0xAu, 0xCu, 0xEu, 0x10u}) put16(game, r + at, 0u);
    for (u32 at = 0x12u; at <= 0x1Eu; ++at) {
        if (at != 0x16u) put8(game, r + at, 0u);
    }
}

// func_08948B78(this): clamps the input halfwords — steering +0x4 to [-8192, 8192], the pedals +0x8..+0x10
// to [0, 4096].
GT_FUNCTION(0x08948B78u, func_08948B78, Void, (Game &game, u32 self)) {
    auto clamp = [&](u32 at, s32 low, s32 high) {
        const auto value = s16_at(game, self + at);
        if (!(value < high + 1)) put16(game, self + at, static_cast<u16>(high));
        else if (value < low) put16(game, self + at, static_cast<u16>(low));
    };
    clamp(4u, -8192, 8192);
    for (const u32 at : {8u, 10u, 12u, 14u, 16u}) clamp(at, 0, 4096);
}

// func_0892B4B0 with other constants:
GT_FUNCTION(0x08948C4Cu, func_08948C4C, Word, (Game &game, u32 dst, u32 src)) {
    if (((src | dst) & 3u) == 0u) {
        for (u32 i = 0; i < 32u; i += 4u) put(game, dst + i, word(game, src + i));
    } else {
        for (u32 i = 0; i < 32u; i += 2u) put16(game, dst + i, u16_at(game, src + i));
    }
    return dst;
}

// Clears the fields of a small record.
GT_FUNCTION(0x08948CD4u, func_08948CD4, Void, (Game &game, u32 self)) {
    put8(game, self + 0x13u, 0u);
    put8(game, self + 0x2u, 0u);
    put16(game, self + 0x4u, 0u);
    put8(game, self + 0x6u, 0u);
    put8(game, self + 0x7u, 0u);
    put16(game, self + 0x8u, 0u);
    put16(game, self + 0xAu, 0u);
    put16(game, self + 0xCu, 0u);
    put16(game, self + 0xEu, 0u);
    put16(game, self + 0x10u, 0u);
    put8(game, self + 0x12u, 0u);
}

// func_089491A0(self; f12 = t; f0 result): per-frame smoothing of a gauge. s = self[8] (the state record), r = self[0xC] + 0x170, k = func_0895549C(self) (f22). When the float r[0xFC] equals 0.0f: s[0x584] = s[0x59C] = t and the byte s[0x736] = 0, then the last step with f12 = t. Otherwise m = func_0894C240(r, s.h[0x58E], s.h[0x58E], sp) and, with d = s.h[0x58E] * s[0x584] / m, the two halfwords s.h[0x588 + 2 * i] move by trunc(k * (d - s.h[0x588 + 2 * i]) * r[0xEC + 4 * i]) (clamped to 0 when negative; skipped when r[0xE4 + 4 * i] is 0.0f), for i = 0, 1. Then q = t * func_0894C240(r, s.h[0x588], s.h[0x58A], sp), g = max(s.h[0x58E] * 2^-12 * -0.25f + 0.5f, 0.0625f), s[0x5A0] = 0 and s[0x5A4] = (q + g * (1.0f - t) + s[0x5A4]) * 0.5f; by the byte s[0x57B]: 0 sets it to 1 and s[0x5A0] = max(s[0x584] - 0.8f, 0.0f) when t < 0.75f, 1 clears it when 0.9f < t. s[0x584] = q, f12 = 1.0f (q / m when q is below m), s.h[0x58C] = max(s.h[0x588] (unsigned), s.h[0x58A]). The last step: f3 = func_08949128(self; f12); when r[0xFC] is above 0.0f and both s[0x59C] - 0.75f and f3 are above 0.0f the byte s[0x736] = clamp(trunc(x * x * 128.0f)) (1 .. 0x7F, x = s[0x59C] - 0.75f, times f3 * 0x3ADEE95C unless f3 is 588.0f or more); with either not above 0.0f the byte is 1; s[0x5A8] = f3; f0 = f3.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (signed_of(h) < 0) put16(rt, a0 + 0x588u, 0u);`; `if (g < floor_f) g = floor_f;`; `if (f1 < 0.0f) f1 = 0.0f;`; `else if (mode == 1u) {`; `if (std::bit_cast<float>(0x3F666666u) < t) put8(rt, s0 + 0x57Bu, 0u);`; `if (signed_of(low) < signed_of(high)) put16(rt, s0 + 0x58Cu, high);`; `if (f1 <= 0.0f || f3 <= 0.0f) {`; `if (!(std::bit_cast<float>(0x44130000u) <= f3)) {`; `if (signed_of(a0) < 0x80) a1 = signed_of(a0) > 0 ? (a0 & 0xFFu) : 1u;`.
GT_FUNCTION(0x089491A0u, func_089491A0, Float, (Game &game, u32 self, float t)) {
    Frame frame(game, 0x30u);
    const u32 s0 = word(game, self + 8u);
    const u32 s2 = word(game, self + 0xCu) + 0x170u;
    const float f22 = func_0895549C(game, self);
    float f12;
    float f23 = 0.0f, f3 = 0.0f;
    if (float_at(game, s2 + 0xFCu) == 0.0f) {
        put_float(game, s0 + 0x584u, t);
        put8(game, s0 + 0x736u, 0u);
        put_float(game, s0 + 0x59Cu, t);
        f12 = t;
    } else {
        const u32 a1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, s0 + 0x58Eu))));
        f23 = func_0894C240(game, s2, a1, a1, frame.at(0u));
        const u32 v0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, s0 + 0x58Eu))));
        const float f2_in = float_at(game, s0 + 0x584u);
        put(game, s0 + 0x59Cu, word(game, s0 + 0x584u));
        float f0 = static_cast<float>(signed_of(v0));
        f0 = hot::psp_mul(f0, f2_in);
        const float f2 = f0 / f23;
        for (u32 i = 0u; i != 2u; ++i) {
            const u32 v1 = s2 + 4u * i;
            const u32 a0 = s0 + 2u * i;
            if (float_at(game, v1 + 0xE4u) == 0.0f) continue;
            u32 h = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, a0 + 0x588u))));
            const float f1 = float_at(game, v1 + 0xECu);
            float g = f2 - static_cast<float>(signed_of(h));
            g = hot::psp_mul(g, f1);
            g = hot::psp_mul(f22, g);
            const u32 moved = truncated_word(g);
            h = static_cast<u32>(static_cast<s32>(static_cast<s16>((h + moved))));
            put16(game, a0 + 0x588u, h);
            if (signed_of(h) < 0) put16(game, a0 + 0x588u, 0u);
        }
        const u32 b1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, s0 + 0x588u))));
        const u32 b2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, s0 + 0x58Au))));
        const float next = func_0894C240(game, s2, b1, b2, frame.at(0u));
        const u32 v = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, s0 + 0x58Eu))));
        f3 = hot::psp_mul(t, next);
        const float half_f = 0.5f, floor_f = std::bit_cast<float>(0x3D800000u);
        float g = static_cast<float>(signed_of(v));
        g = hot::psp_mul(g, std::bit_cast<float>(0x39800000u));
        g = hot::psp_mul(g, std::bit_cast<float>(0xBE800000u));
        g = g + half_f;
        if (g < floor_f) g = floor_f;
        float f0b = 1.0f - t;
        const float prev = float_at(game, s0 + 0x5A4u);
        const u32 mode = u8_at(game, s0 + 0x57Bu);
        put(game, s0 + 0x5A0u, 0u);
        f0b = hot::psp_mul(g, f0b);
        f0b = f3 + f0b;
        f0b = f0b + prev;
        f0b = hot::psp_mul(f0b, half_f);
        put_float(game, s0 + 0x5A4u, f0b);
        if (mode == 0u) {
            if (t < std::bit_cast<float>(0x3F400000u)) {
                float f1 = float_at(game, s0 + 0x584u) - std::bit_cast<float>(0x3F4CCCCDu);
                if (f1 < 0.0f) f1 = 0.0f;
                put_float(game, s0 + 0x5A0u, f1);
                put8(game, s0 + 0x57Bu, 1u);
            }
        } else if (mode == 1u) {
            if (std::bit_cast<float>(0x3F666666u) < t) put8(game, s0 + 0x57Bu, 0u);
        }
        put_float(game, s0 + 0x584u, f3);
        f12 = 1.0f;
        if (!(f23 <= f3)) f12 = f3 / f23;
        const u32 low = u16_at(game, s0 + 0x588u);
        const u32 high = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, s0 + 0x58Au))));
        put16(game, s0 + 0x58Cu, low);
        if (signed_of(low) < signed_of(high)) put16(game, s0 + 0x58Cu, high);
    }
    f3 = func_08949128(game, self, f12);
    if (!(0.0f < float_at(game, s2 + 0xFCu))) {
        put_float(game, s0 + 0x5A8u, f3);
        return f3;
    }
    float f1 = float_at(game, s0 + 0x59Cu) - std::bit_cast<float>(0x3F400000u);
    if (f1 <= 0.0f || f3 <= 0.0f) {
        put8(game, s0 + 0x736u, 1u);
    } else {
        float f0 = f1;
        if (!(std::bit_cast<float>(0x44130000u) <= f3)) {
            f1 = hot::psp_mul(f3, f1);
            f0 = hot::psp_mul(f1, std::bit_cast<float>(0x3ADEE95Cu));
        }
        f0 = hot::psp_mul(f0, f0);
        f0 = hot::psp_mul(f0, std::bit_cast<float>(0x43000000u));
        const u32 a0 = truncated_word(f0);
        u32 a1 = 0x7Fu;
        if (signed_of(a0) < 0x80) a1 = signed_of(a0) > 0 ? (a0 & 0xFFu) : 1u;
        put8(game, s0 + 0x736u, a1);
    }
    put_float(game, s0 + 0x5A8u, f3);
    return f3;
}

// Fills the 16-bit table at a2 (entries 1..n, n = byte +0x155) from a car's settings at a0: wheel data from
// func_089515C4(self, &b0, &b1, &b2, &b3, &w0, &w1) and func_089514A4(self, b2, &radius, &x, &y) (a3 non-zero first
// clears byte +0x156). A gear table row (0x08CDE070 + 6 * row, row 0 below 5 gears, n - 5 below 8, else 2) gives three
// ratios interpolated by (a1 - 150) / 250; the base is 100 * byte +0xBD rpm in rad/s times the radius over a1 km/h in
// m/s, over lh +0x150 thousandths (times lh +0x152 thousandths when byte +0x154 is 1). Entry n, n-1 .. 1 get 1000 * the
// running value (the first one also times the first ratio), each step multiplying it by the second and that by the
// third; entry 0 = (3 * entry 1 + entry 2) / 4, rounded toward zero.
GT_FUNCTION(0x089494D4u, func_089494D4, Void, (Game &game, u32 self, u32 speed, u32 out, u32 a3)) {
    Frame frame(game, 0x30u);
    if ((a3 & 0xFFu) != 0u) put8(game, self + 0x156u, 0u);
    func_089515C4(game, self, frame.at(0u), frame.at(1u), frame.at(2u), frame.at(3u), frame.at(0x10u), frame.at(0x14u));
    func_089514A4(game, self, u8_at(game, frame.at(2u)), frame.at(4u), frame.at(8u), frame.at(0xCu));
    const auto gears = static_cast<s32>(u8_at(game, self + 0x155u));
    const u32 row = gears < 5 ? 0u : (gears < 8 ? static_cast<u32>(gears - 5) : 2u);
    const u32 ratios = 0x08CDE070u + row * 6u;
    const auto byte_of = [&](u32 at) { return static_cast<float>(static_cast<s32>(u8_at(game, at))); };
    const auto half_of = [&](u32 at) {
        return static_cast<float>(s16_at(game, at));
    };
    const float thousandth = std::bit_cast<float>(0x3A83126Fu);
    const float meters = hot::psp_mul(static_cast<float>(static_cast<s32>(speed)), std::bit_cast<float>(0x3E8E38E4u));
    const float blend = static_cast<float>(static_cast<s32>(speed - 0x96u)) / 250.0f;
    float divisor = hot::psp_mul(half_of(self + 0x150u), thousandth);
    if (u8_at(game, self + 0x154u) == 1u) divisor = hot::psp_mul(divisor, hot::psp_mul(half_of(self + 0x152u), thousandth));
    const float r1 = 200.0f / byte_of(ratios + 1u), r3 = 200.0f / byte_of(ratios + 3u), r5 = 200.0f / byte_of(ratios + 5u);
    const float r4 = 200.0f / byte_of(ratios + 4u), r0 = 200.0f / byte_of(ratios + 0u), r2 = 200.0f / byte_of(ratios + 2u);
    const u32 rpm = u8_at(game, self + 0xBDu) * 100u;
    float base = hot::psp_mul(static_cast<float>(static_cast<s32>(rpm)), std::bit_cast<float>(0x3DD67750u));
    base = hot::psp_mul(base, float_at(game, frame.at(4u))) / meters;
    const float first = r5 + hot::psp_mul(blend, r4 - r5);
    float second = r1 + hot::psp_mul(blend, r0 - r1);
    const float third = r3 + hot::psp_mul(blend, r2 - r3);
    float value = base / divisor;
    u32 slot = out + static_cast<u32>(gears) * 2u;
    for (s32 i = 0; i < gears; ++i) {
        if (gears - i == 1) value = hot::psp_mul(value, first);
        const u32 whole = truncated_word(hot::psp_mul(value, 1000.0f));
        value = hot::psp_mul(value, second);
        second = hot::psp_mul(second, third);
        put16(game, slot, static_cast<u16>(whole));
        slot -= 2u;
    }
    const s32 one = s16_at(game, out + 2u);
    const s32 two = s16_at(game, out + 4u);
    const s32 sum = one * 3 + two;
    const s32 average = (sum < 0 ? sum + 3 : sum) >> 2;
    put16(game, out, static_cast<u16>(average));
}

GT_FUNCTION(0x08949960u, func_08949960, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 12u) + static_cast<std::uint32_t>(5236));
}

GT_FUNCTION(0x0894996Cu, func_0894996C, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 8u) + static_cast<std::uint32_t>(1464));
}

GT_FUNCTION(0x08949978u, func_08949978, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 8u) + static_cast<std::uint32_t>(1468));
}

// func_08949984(this, keep): resets the car's (+0x8) boost — on (+0x5C1), timers cleared, the level
// +0x5D4 / +0x5D0 from the setup's (+0xC) +0x13E3 when kept (else 0) — and its two thresholds +0x5D8 /
// +0x5DC = 0.74 x level + the setup's +0x68 / +0x6C.
GT_FUNCTION(0x08949984u, func_08949984, Void, (Game &game, u32 self, u32 a1)) {
    const u32 car = word(game, self + 8u);
    put8(game, car + 1473u, 1u);
    put_float(game, car + 1476u, 0.0f);
    put16(game, car + 1474u, 0u);
    put_float(game, car + 1480u, 0.0f);
    put_float(game, car + 1484u, 0.0f);
    float level = 0.0f;
    if (a1 != 0u) level = static_cast<float>(static_cast<s32>(u8_at(game, word(game, self + 12u) + 5091u)));
    put_float(game, car + 1492u, level);
    put_float(game, car + 1488u, level);
    const u32 state = word(game, self + 8u), setup = word(game, self + 12u);
    const float scaled = hot::psp_mul(float_at(game, state + 1492u), std::bit_cast<float>(0x3F3D70A4u));
    put_float(game, state + 1496u, scaled + float_at(game, setup + 104u));
    put_float(game, state + 1500u, scaled + float_at(game, setup + 108u));
}

GT_FUNCTION(0x089499F8u, func_089499F8, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x158u) == 9u ? 1u : 0u;
}

// func_08949A08(this) -> whether the byte at +0x281 is 9.
GT_FUNCTION(0x08949A08u, func_08949A08, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x281u) == 9u ? 1u : 0u;
}

GT_FUNCTION(0x08949A18u, func_08949A18, Void, (Game &game, u32 self)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    if (func_089499F8(game, self) != 0u) {
        answer = u8_at(game, self + 0x3Cu);
        if (answer == 0u) {
            const u32 limit = u8_at(game, 0x08CDE092u);
            answer_2 = u8_at(game, self + 0x28u) < limit ? 1u : 0u;
            if (answer_2 != 0u) put8(game, self + 0x3Cu, limit);
        }
    }
}

// Turns the two percentage settings into fractions.
GT_FUNCTION(0x08949A68u, func_08949A68, Void, (Game &game)) {
    const u32 second = u8_at(game, 0x08CDE091u);
    const u32 first = u8_at(game, 0x08CDE090u);
    put_float(game, 0x08CDE08Cu, static_cast<float>(second) / 100.0f);
    put_float(game, 0x08CDE088u, static_cast<float>(first) / 100.0f);
}

GT_FUNCTION(0x08949AACu, func_08949AAC, Float, (Game &game)) {
    return float_at(game, 0x08CDE08Cu);
}

GT_FUNCTION(0x08949AB8u, func_08949AB8, Float, (Game &game)) {
    return float_at(game, 0x08CDE088u);
}

// func_08949AC4(this): clears the byte at +0x1 and then the low byte of the halfword at +0x0, the
// bytes at +0xE and +0xF and the halfword at +0xC.
GT_FUNCTION(0x08949AC4u, func_08949AC4, Word, (Game &game, u32 self)) {
    put8(game, self + 0x1u, 0u);
    const u32 kept = u16_at(game, self) & 0xFF00u;
    put8(game, self + 0xFu, 0u);
    put16(game, self, static_cast<u16>(kept));
    put16(game, self + 0xCu, 0u);
    put8(game, self + 0xEu, 0u);
    return kept;
}

GT_FUNCTION(0x08949AE4u, func_08949AE4, Word, (Game &game, u32 a0)) {
    return func_08949AC4(game, a0);
}

GT_FUNCTION(0x08949AECu, func_08949AEC, Void, (Game &game, u32 a0)) {
    func_08949AC4(game, a0);
}

// func_08949AF4(args) -> func_0894D018(args->first, *args->ptr8 as a byte).
GT_FUNCTION(0x08949AF4u, func_08949AF4, Word, (Game &game, u32 args)) {
    return func_0894D018(game, word(game, args), u8_at(game, word(game, args + 0x8u)));
}

// Float angle to a sign: x = f12. Writes to a0 the float +1.0 when x < -pi/2 or 0 <= x < pi/2, else -1.0 (ranges
// checked in that order with pi/2 = 0x3FC90FDB; the -1.0 branch covers -pi/2 <= x < 0 and x >= pi/2). f0 and f1 are left
// as the asm leaves them on each path.
GT_FUNCTION(0x08949B9Cu, func_08949B9C, Float, (Game &game, u32 a0, float x)) {
    float result = 0.0f;
    float kept_f1 = 0.0f;
    const float pi = std::bit_cast<float>(0x40490FDBu);
    const float half_pi = std::bit_cast<float>(0x3FC90FDBu);
    const float neg_half_pi = std::bit_cast<float>(0xBFC90FDBu);
    bool below = x < neg_half_pi;
    kept_f1 = 1.0f;
    result = x + pi;
    if (!below) {
        kept_f1 = -1.0f;
        below = x < (0.0f);
        result = -x;
        if (!below) {
            below = x < half_pi;
            kept_f1 = 1.0f;
            result = x;
            if (!below) {
                result = pi - x;
                kept_f1 = -1.0f;
            }
        }
    }
    put_float(game, a0, kept_f1);
    return result;
}

// func_08949C24(this) -> an angle: without the fixed flag (+0x251), the one of 0..45 degrees whose curve
// value (func_089467AC of +0x6C at func_08949B9C's input) times func_08949B9C's factor is largest (90
// degrees when none is positive), in radians; with it, the value at the curve's largest key.
GT_FUNCTION(0x08949C24u, func_08949C24, Float, (Game &game, u32 self)) {
    const u32 curve = self + 108u;
    constexpr float kRadiansPerDegree = std::bit_cast<float>(0x3C8EFA35u);
    if (u8_at(game, self + 593u) != 0u) {
        const s32 count = s16_at(game, curve);
        float best = 0.0f, value = 0.0f;
        const u32 keys = word(game, curve + 8u);
        for (s32 i = 0; i < count; ++i) {
            if (const float key = float_at(game, keys + static_cast<u32>(i) * 4u); best < key) {
                best = key;
                value = float_at(game, word(game, curve + 4u) + static_cast<u32>(i) * 4u);
            }
        }
        return value;
    }
    Frame frame(game, 0x40u);
    float largest = 0.0f;
    s32 best = 90;
    for (s32 degrees = 0; degrees != 46; ++degrees) {
        const float input = func_08949B9C(game, frame.at(0u), hot::psp_mul(static_cast<float>(degrees), kRadiansPerDegree));
        const float value = hot::psp_mul(func_089467AC(game, curve, input), float_at(game, frame.at(0u)));
        if (largest < value) {
            largest = value;
            best = degrees;
        }
    }
    return hot::psp_mul(static_cast<float>(best), kRadiansPerDegree);
}

// func_08949DC4(this): for the object at +0x8, +0x594 = (float) the signed halfword at +0x58E, +0x598 = 0.
GT_FUNCTION(0x08949DC4u, func_08949DC4, Void, (Game &game, u32 a0)) {
    float kept_f0 = 0.0f;
    const u32 object = word(game, a0 + 0x8u);
    const auto value = s16_at(game, object + 0x58Eu);
    put(game, object + 0x598u, 0u);
    kept_f0 = static_cast<float>(value);
    put(game, object + 0x594u, std::bit_cast<u32>(kept_f0));
}

// func_08949E8C(this): o = this[2], p = this[3]; t = (float)(int) the float at o + 0x594; when func_08949A08(p) answers non-zero and |t - (float) the halfword at p + 0x23E| < 100, t += random * 60 - 10
// (random = func_08B1ECFC with f12 = 1.0); the answer is the truncation of t. v0 = (int) t.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): func_08949A08 answering non-zero (the halfword at +0x23E, the distance test and the random term). The compared cases all take the `beql` (answer 0) and answer trunc(t).
GT_FUNCTION(0x08949E8Cu, func_08949E8C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 owner = word(game, self + 8u), target = word(game, self + 0xCu);
    const float raw = float_at(game, owner + 0x594u);
    float t = static_cast<float>(static_cast<s32>((truncated_word(raw))));
    if (func_08949A08(game, target) != 0u) {
        const u32 half = u16_at(game, target + 0x23Eu);
        float difference = t - static_cast<float>(static_cast<s32>(half));
        if (difference < 0.0f) difference = -difference;
        if (difference < float_of(0x42C80000u)) {
            const float random = func_08B1ECFC(game, 1.0f);
            t = t + (hot::psp_mul(random, float_of(0x42700000u)) - float_of(0x41200000u));
        }
    }
    return truncated_word(t);
}

// func_0894A15C(self): for i = 0..3: A = func_08955300(self, i), B = func_0894268C(self[0xC], i, A[0xE9]), C = func_089554A8(self, i) (two floats); d = C[4] * A[0x30] - C[0] * A[0x2C] (f22), k = A[0x34] (f21), A[0x51] = 0.
// B[0x250] != 0: A[0x51] / A[0x52] get the signs (+1 / -1) of the comparisons of d with k; A[0x38] = 1.0f and A[0x3C] = clamp(+-(d - k) * self[0xC][0x1348], -1, 1). B[0x250] == 0: with |k| below 1 degree (0.017453292f = 0x3C8E38E4): f = func_08949B04(0) and A[0x52] = sign(k vs d), f20 = 1 or 0 and A[0x51] = -1; otherwise ratios (d - k) * func_08949B04(0 or 1) / k or d divided into f20; A[0x38] = the last func_08949B04 result f1; f20 is clamped to [-1, 1], A[0x3C] = 0 when A[0x51] == 0, else f20 scaled by (d / (s7[0x100 or 0x101] * 0.27777779f)) when |d| is below that bound (s7 = 0x08CDE508). v0 = 4.
// Branches the compared cases do not take (checked against the asm by hand): see the PR.
GT_FUNCTION(0x0894A15Cu, func_0894A15C, Void, (Game &game, u32 self)) {
    const Frame original_frame(game, 0x50u);
    constexpr u32 kS7 = 0x08CDE508u;
    const float f25 = std::bit_cast<float>(0x3C8E38E4u);
    const float f24 = std::bit_cast<float>(0xBC8E38E4u);
    const float f23 = 0.0f;
    const u32 game_object = word(game, self + 0xCu);
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 a = func_08955300(game, self, i);
        const u32 b = func_0894268C(game, game_object, i, u8_at(game, a + 0xE9u));
        const u32 c = func_089554A8(game, self, i);
        float f1 = float_at(game, c);
        float f0 = float_at(game, c + 4u);
        const float f12 = float_at(game, a + 0x30u);
        const float f2c = float_at(game, a + 0x2Cu);
        put8(game, a + 0x51u, 0u);
        f0 = hot::psp_mul(f0, f12);
        f1 = hot::psp_mul(f1, f2c);
        const float f21 = float_at(game, a + 0x34u);
        const float f22 = f0 - f1;
        if (u8_at(game, b + 0x250u) != 0u) {
            float f2 = f22 - f21;
            if (f23 <= f21) {
                if (f22 <= f21) {
                    put8(game, a + 0x52u, 1u);
                    put8(game, a + 0x51u, 1u);
                } else {
                    put8(game, a + 0x52u, 0xFFFFFFFFu);
                    put8(game, a + 0x51u, 0xFFFFFFFFu);
                }
            } else {
                f2 = -f2;
                if (f21 <= f22) {
                    put8(game, a + 0x52u, 0xFFFFFFFFu);
                    put8(game, a + 0x51u, 1u);
                } else {
                    put8(game, a + 0x52u, 1u);
                    put8(game, a + 0x51u, 0xFFFFFFFFu);
                }
            }
            f0 = float_at(game, game_object + 0x1348u);
            f1 = 1.0f;
            f0 = hot::psp_mul(f2, f0);
            put_float(game, a + 0x38u, f1);
            if (f1 < f0) {
                f0 = f1;
                put_float(game, a + 0x3Cu, f0);
            } else {
                f1 = -1.0f;
                if (!(f0 < f1)) {
                    put_float(game, a + 0x3Cu, f0);
                } else {
                    f0 = f1;
                    put_float(game, a + 0x3Cu, f0);
                }
            }
            continue;
        }
        float f20;
        const auto ratio = [&]() {
            float t = f22 - f21;
            t = hot::psp_mul(f1, t);
            f20 = t / f22;
        };
        if (f21 <= f24 || f25 <= f21) {
            if (f23 < f21) {
                f20 = f22 - f21;
                if (f22 <= f21) {
                    const float answer = func_08949B04(game, 1u, f12);
                    f1 = answer;
                    f20 = hot::psp_mul(f20, f1);
                    put8(game, a + 0x52u, 1u);
                    f20 = f20 / f21;
                    put8(game, a + 0x51u, 1u);
                } else {
                    const float answer_2 = func_08949B04(game, 0u, f12);
                    f1 = answer_2;
                    if (f25 <= f22) {
                        ratio();
                    } else {
                        f20 = 0.0f;
                        if (f22 <= f24) ratio();
                    }
                    put8(game, a + 0x52u, 0xFFFFFFFFu);
                    put8(game, a + 0x51u, 0xFFFFFFFFu);
                }
            } else {
                f20 = f22 - f21;
                if (f21 <= f22) {
                    const float answer_3 = func_08949B04(game, 1u, f12);
                    f1 = answer_3;
                    f20 = hot::psp_mul(f20, f1);
                    put8(game, a + 0x52u, 0xFFFFFFFFu);
                    f20 = f20 / f21;
                    put8(game, a + 0x51u, 1u);
                } else {
                    const float answer_4 = func_08949B04(game, 0u, f12);
                    f1 = answer_4;
                    if (f25 <= f22) {
                        ratio();
                    } else {
                        f20 = 0.0f;
                        if (f22 <= f24) ratio();
                    }
                    put8(game, a + 0x52u, 1u);
                    put8(game, a + 0x51u, 0xFFFFFFFFu);
                }
            }
        } else {
            const float answer_5 = func_08949B04(game, 0u, f12);
            f1 = answer_5;
            if (f21 < f22) {
                f20 = 1.0f;
                put8(game, a + 0x52u, 0xFFFFFFFFu);
            } else if (f22 < f21) {
                f20 = 1.0f;
                put8(game, a + 0x52u, 1u);
            } else {
                f20 = 0.0f;
                put8(game, a + 0x52u, 0u);
            }
            put8(game, a + 0x51u, 0xFFFFFFFFu);
        }
        // 0x0894A428: the common tail.
        put_float(game, a + 0x38u, f1);
        if (1.0f < f20) {
            f20 = 1.0f;
        } else {
            const float low = -1.0f;
            if (f20 < low) f20 = low;
        }
        const u32 sign = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, a + 0x51u))));
        if (sign == 0u) {
            f20 = 0.0f;
            put_float(game, a + 0x3Cu, f20);
            continue;
        }
        float bound_d = f22;
        u32 scale;
        if (signed_of(sign) >= 0) {
            bound_d = f21;
            scale = u8_at(game, kS7 + 0x101u);
        } else {
            scale = u8_at(game, kS7 + 0x100u);
        }
        if (scale == 0u) {
            put_float(game, a + 0x3Cu, f20);
            continue;
        }
        const float converted = static_cast<float>(signed_of(scale));
        const bool negative = bound_d < f23;
        float limit = hot::psp_mul(converted, std::bit_cast<float>(0x3E8E38E4u));
        if (negative) bound_d = -bound_d;
        if (!(bound_d < limit)) {
            put_float(game, a + 0x3Cu, f20);
        } else {
            limit = bound_d / limit;
            f20 = hot::psp_mul(f20, limit);
            put_float(game, a + 0x3Cu, f20);
        }
    }
}

// 0x0894A520 (a0 = a game object): sums over the four entries 0..3 the product of the float at +8 of the table
// 0x0894268C answers (indexed by the byte at +0xE9 of 0x08955300(a0, i)) and that table's own first float; f0 is the sum.
GT_FUNCTION(0x0894A520u, func_0894A520, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 table = word(game, self + 0xCu);
    float total = 0.0f;
    for (u32 slot = 0; slot < 4u; ++slot) {
        const u32 entry = func_08955300(game, self, slot);
        const u32 index = u8_at(game, entry + 0xE9u);
        const u32 values = func_0894268C(game, table, slot, index);
        total = total + float_at(game, values + index * 4u + 8u) * float_at(game, values);
    }
    return total;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x0894A600 (a0 = self): the agent's speed / progress state machine. The float at word(self+8)+0x590 is the accumulator kept
// across frames and the byte at word(self+8)+0x5F9 selects the branch: 0 the plain accumulation through 0x0895549C(self),
// 1 one step of 0x0894A0DC (its answer compared against 0x0895BBC4(word(self+0xC)+0x270) and scaled by word(self+8)+0x5F0),
// 2 / 3 the throttle block (the selector byte at word(self+8)+4, or 0 when byte +0xE is set; the flag at +0x5EC; then the lane
// scale 0x0895BBB4 and the two lanes 0x08955300(self, 2i) / 2i+1), anything else keeps the accumulator. The route length at
// word(self+0xC)+0x23E scaled by 0x3DD67750 is the limit the accumulation is clamped to. The closing block moves the candidate
// against 0 and against the distance at word(self+0xC)+0x23C plus ten units, then stores the lap's frames into the halfword at
// word(self+8)+0x58E: the accumulator over 240 / 6.2831855 rounded toward zero, raised to the lap length - 1 when
// byte(word(self+0xC)+0x281) is not 4. v0 = that halfword's value.
GT_FUNCTION(0x0894A600u, func_0894A600, Void, (Game &game, u32 a0)) {
    const u32 self = a0;               // s2
    const u32 state = word(game, self + 8u);     // s1
    const u32 lanes = word(game, self + 0xCu);   // s3
    Frame frame(game, 0x40u);
    const float f21v = func_0895549C(game, self);  // f21
    float f20v = 0.0f;                                                  // f20
    u32 code = u8_at(game, state + 0x5F9u);
    float candidate = 0.0f;  // f4
    const bool free_running = code == 0u;  // this path leaves through 0x0894A9E4, past the final clamp
    if (code == 0u) {
        f20v = static_cast<float>(static_cast<s32>(u16_at(game, lanes + 0x23Eu))) * float_of(0x3DD67750u);
        float factor = 0.0f;  // f2
        if (u8_at(game, lanes + 0x270u) == 7u) {
            factor = func_08947CF0(game, self);
        } else {
            factor = func_089491A0(game, self, float_at(game, state + 0x534u));
        }
        const float added = float_at(game, state + 0x590u) + f21v * (factor * float_at(game, lanes + 0x270u + 0xE4u));
        candidate = added;
        put_float(game, state + 0x590u, added);
        if (added < f20v) {
            candidate = f20v;
            put_float(game, state + 0x590u, f20v);
        }
        code = u8_at(game, state + 0x5F9u);
    } else {
        f20v = func_0894A0DC(game, self);
        code = u8_at(game, state + 0x5F9u);
        if (code == 1u) {
            const u32 answer = func_0895BBC4(game, lanes + 0x270u);
            candidate = answer == 0u ? f20v : f20v * float_at(game, state + 0x5F0u);
            put_float(game, state + 0x590u, candidate);
            code = u8_at(game, state + 0x5F9u);
        } else if (code == 2u || code == 3u) {
            const u32 selector = u8_at(game, state + 0xEu) != 0u ? 0u : u8_at(game, state + 4u);
            if ((selector == 3u || selector == 6u) && float_at(game, state + 0x5ECu) == 1.0f) {
                const float base = float_at(game, state + 0x590u);
                const u32 index = u8_at(game, state + 0x5F8u);
                const u32 answer = func_0895BBB4(game, lanes + 0x270u);
                const u32 lane = answer != 0u ? (index <= 1u ? index : 1u) : index;
                float step = base / float_at(game, lanes + 0x270u + (lane << 2) + 0x58u);
                put_float(game, state + 0x5FCu, step);
                for (u32 i = 0; i < 2u; ++i) {
                    const float scale = float_at(game, lanes + 0x270u + 4u * i + 0xA8u);
                    const u32 even = i << 1;
                    const u32 odd = even ^ 1u;
                    const u32 first = func_08955300(game, self, even);
                    step *= scale;
                    put_float(game, first + 0x34u, step);
                    if (odd != 0x7Fu) {
                        const u32 second = func_08955300(game, self, odd);
                        put_float(game, second + 0x34u, step);
                    }
                    if (i != 1u) put_float(game, state + 0x5FCu + 4u * (i + 1u), step);
                }
                candidate = float_at(game, state + 0x590u);
                code = 1u;
                put8(game, state + 0x5F9u, 1u);
            } else {
                const float upper = float_at(game, state + 0x5E4u);   // f0
                const float current = float_at(game, state + 0x5E8u); // f1
                candidate = float_at(game, state + 0x590u);
                bool pulled = false;
                if (!(current < upper) && f20v <= candidate) {
                    candidate = f20v;
                    pulled = true;
                }
                if (!pulled && !(upper < current)) {
                    if (candidate <= f20v) {
                        candidate = f20v;
                        pulled = true;
                    }
                }
                if (pulled) {
                    code = 1u;
                    put8(game, state + 0x512u, 0x0Cu);
                    put8(game, state + 0x5F9u, 1u);
                    put_float(game, state + 0x590u, f20v);
                }
            }
            // 0x0894A880 / 0x0894A8C8: the code word decides between the lap-length test and the vehicle block
            if (code == 3u) {
                const float bound = static_cast<float>(static_cast<s32>(u16_at(game, lanes + 0x23Eu))) * float_of(0x3DD67750u);
                if (float_at(game, state + 0x5E8u) <= bound) {
                    put8(game, state + 0x5F9u, 0u);
                    code = 0u;
                }
            } else if (code == 2u) {
                const u32 other = word(game, self + 8u);
                const u32 vehicle = word(game, self + 0xCu);
                bool reached = u8_at(game, other + 0xDu) != 0u;
                if (!reached) {
                    if (float_of(0x3F400000u) < float_at(game, other + 0x538u)) {
                        reached = true;
                    } else if (u8_at(game, vehicle + 0x272u) == 1u && float_of(0x3E800000u) < float_at(game, other + 0x53Cu)) {
                        reached = true;
                    }
                }
                if (reached) {
                    const u32 units = static_cast<u32>(static_cast<s32>(u16_at(game, lanes + 0x23Eu)) + 0x1F4u);
                    const float bound = static_cast<float>(static_cast<s32>(units)) * float_of(0x3DD67750u);
                    if (candidate < bound) {
                        code = 0u;
                        put8(game, state + 0x5F9u, 0u);
                    } else {
                        const float limit = float_at(game, state + 0x6C4u);
                        if (!(float_of(0x4031C71Du) <= limit) && float_of(0xC031C71Du) < limit) {
                            code = 0u;
                            put8(game, state + 0x5F9u, 0u);
                        }
                    }
                }
            }
        } else {
            candidate = float_at(game, state + 0x590u);
        }
    }
    // 0x0894A998: a negative candidate stores zero; one past the distance stores the distance
    if (free_running) {
        // already stored above
    } else if (candidate < 0.0f) {
        put_float(game, state + 0x590u, 0.0f);
    } else {
        const float bound = static_cast<float>(static_cast<s32>(u16_at(game, lanes + 0x23Cu)) + 0xAu) * float_of(0x3DD67750u);
        if (bound <= candidate) put_float(game, state + 0x590u, bound);
    }
    if ((code & 0xFFu) != 3u) put8(game, state + 0x74Fu, 0u);
    const u32 counter = word(game, self + 8u);
    const u32 vehicle = word(game, self + 0xCu);
    const float frames = (float_at(game, counter + 0x590u) * float_of(0x42700000u)) / float_of(0x40C90FDBu);
    // trunc.w.s: toward zero; NaN and too large give 0x7FFFFFFF.
    const s32 rounded = !(frames < 2147483648.0f) ? 0x7FFFFFFF
                        : frames < -2147483648.0f ? static_cast<s32>(0x80000000u)
                                                  : static_cast<s32>(frames);
    const u32 flag = u8_at(game, vehicle + 0x281u) ^ 4u;
    const s32 lap = static_cast<s32>(u16_at(game, vehicle + 0x23Eu)) - 1;
    const u32 chosen = flag != 0u ? static_cast<u32>(std::max(rounded, lap)) : static_cast<u32>(rounded);
    put16(game, counter + 0x58Eu, chosen);
}

// func_0894B310(car): tyre forces and the clutch for one step (course grip = car->0 + 0xE4, constants = car+8, state
// = car+0xC, drivetrain = state+0x270). The loaded wheels' slip speed (tyre +0x251: contact velocity x state+0x134C,
// else func_08949B9C with its sign in the stack) is averaged over the front axle into +0x6B0; the clutch state +0x5F9
// (0 off, 1 slipping, 2 / 3 launch) follows the speed, pedals and drivetrain (func_0893EB40, func_0895BBC4 ..
// func_0895BBB4, func_0894A0DC); the drive share +0x90 (+0x84 x state+0x13A0, rear plus +0x53C x state+0x13A8) and
// contact flags +0x53 are set; the rolling drag +0x6A0 comes from the surface grip (func_089467AC of the speed, x +0x4C
// on grass); each wheel's friction ellipse (+0x44 / +0x48 through func_089468C0, sharpened by the surface's grip
// boost) and longitudinal / lateral limits (+0x64 / +0x68), the drive forces +0x88.. by direction, the slip curve
// (+0x6C / +0x74 / +0x7C) and the circle limit (func_08B49D7C) are applied, nearly stopped cars balance their drive
// forces, and the gearbox / engine passes run (func_0894AC4C .. func_0894AA7C).
GT_FUNCTION(0x0894B310u, func_0894B310, Void, (Game &game, u32 car)) {
    Frame frame(game, 0x80u);
    const auto f = [&](u32 address) { return float_at(game, address); };
    const auto wheel_of = [&](u32 index) { return func_08955300(game, car, index); };
    const auto contact_of = [&](u32 index) { return func_089554A8(game, car, index); };
    const auto tyre_of = [&](u32 state, u32 wheel, u32 index) {
        return func_0894268C(game, state, index, u8_at(game, wheel + 0xE9u));
    };
    const auto curve = [&](u32 table, float x) { return func_089467AC(game, table, x); };
    const auto ellipse = [&](u32 table, float x) { return func_089468C0(game, table, x); };
    const auto grip_table = [&](u32 settings, u32 course, u32 same_offset, u32 by_kind) {
        if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, settings + 3u))))) == 2 || u8_at(game, settings + 0xEu) != 0u) return course + same_offset;
        return course + static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, settings + 8u)))) * 4u + by_kind;
    };
    const u32 sign = frame.at(0u);
    float slip[4];
    float direction[4];
    float average = 0.0f;
    int loaded = 0;
    {
        const u32 state = word(game, car + 0xCu);
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 wheel = wheel_of(index);
            const u32 contact = contact_of(index);
            slip[index] = 0.0f;
            direction[index] = 0.0f;
            if (f(wheel + 0x70u) == 0.0f) continue;
            const u32 tyre = tyre_of(state, wheel, index);
            float speed;
            if (u8_at(game, tyre + 0x251u) != 0u) {
                speed = hot::psp_mul(hot::psp_mul(f(contact + 0x10u), f(wheel + 0x2Cu)) + hot::psp_mul(f(contact + 0xCu), f(wheel + 0x30u)),
                                f(state + 0x134Cu));
                put_float(game, sign, 1.0f);
                if (speed < 0.0f) {
                    speed = -speed;
                    put_float(game, sign, -1.0f);
                }
            } else {
                speed = func_08949B9C(game, sign, f(wheel + 0x24u));
                if (f(wheel + 0x30u) < 0.0f) put_float(game, sign, -f(sign));
            }
            slip[index] = speed;
            direction[index] = f(sign);
            if (index < 2u) {
                average = average + speed;
                ++loaded;
            }
        }
    }
    if (loaded >= 2) average = average / static_cast<float>(loaded);
    put_float(game, word(game, car + 8u) + 0x6B0u, average);
    const u32 state = word(game, car + 0xCu);
    const u32 constants = word(game, car + 8u);
    put(game, constants + 0x5E8u, 0u);
    put(game, constants + 0x5E4u, 0u);
    if (func_0893EB40(game, state + 0x270u) != 0u) {
        put8(game, constants + 0x5F9u, f(constants + 0x5ECu) == 0.0f ? 0u : 1u);
    } else {
        const u32 settings = word(game, car + 8u);
        const u32 drivetrain = word(game, car + 0xCu) + 0x270u;
        const auto set_clutch = [&](u32 value) {
            put8(game, settings + 0x5F9u, value);
            return value;
        };
        u32 clutch = u8_at(game, settings + 0x5F9u);
        constexpr float kTenKmh = std::bit_cast<float>(0x4031C71Du);
        if (clutch == 0u) {
            if (!(f(settings + 0x5ECu) == 0.0f)) {
                const float speed = f(settings + 0x6C4u);
                bool engage;
                if (!(speed <= kTenKmh) && u8_at(game, settings + 0x5F8u) != 0u) {
                    engage = true;
                } else if (-kTenKmh <= speed) {
                    engage = false;
                } else {
                    engage = u8_at(game, settings + 0x5F8u) == 0u;
                }
                if (engage) {
                    if (func_0895BBC4(game, drivetrain) == 0u) {
                        clutch = 0.25f < f(settings + 0x534u) ? set_clutch(2u) : u8_at(game, settings + 0x5F9u);
                    } else if (func_0895BBA4(game, drivetrain) != 0u) {
                        clutch = set_clutch(2u);
                    } else if (func_0895BBB4(game, drivetrain) == 0u) {
                        clutch = u8_at(game, settings + 0x5F9u);
                    } else {
                        clutch = set_clutch(u8_at(game, settings + 0x5F8u) < 2u ? 2u : 1u);
                    }
                } else if (signed_of(u16_at(game, drivetrain + 0x34u)) < signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, settings + 0x58Eu)))))) {
                    clutch = set_clutch(2u);
                } else {
                    put(game, settings + 0x5ECu, 0u);
                }
            }
        } else if (clutch == 1u) {
            if (f(settings + 0x5ECu) == 0.0f) {
                clutch = set_clutch(0u);
            } else if (func_0895BBC4(game, drivetrain) == 0u) {
                clutch = u8_at(game, settings + 0x5F9u);
            } else {
                const float launch = func_0894A0DC(game, car);
                clutch = u8_at(game, settings + 0x5F9u);
                put_float(game, settings + 0x5E8u, launch);
            }
        }
        if (((clutch - 2u) & 0xFFu) < 2u) {
            bool cut = true;
            if (u8_at(game, settings + 0xEu) == 0u) {
                const u32 transmission = u8_at(game, settings + 4u);
                if (transmission == 3u || transmission == 6u) cut = false;
            }
            put_float(game, settings + 0x5E4u, f(settings + 0x590u));
            const float launch = func_0894A0DC(game, car);
            put_float(game, settings + 0x5E8u, launch);
            if (cut && u8_at(game, settings + 0x5F9u) == 3u) {
                if (launch < f(settings + 0x5E4u)) {
                    put(game, settings + 0x534u, 0u);
                } else {
                    put_float(game, settings + 0x534u, 1.0f);
                }
            }
        }
    }
    if (u8_at(game, word(game, car + 0xCu) + 0x281u) == 4u) put8(game, constants + 0x5F9u, 1u);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = wheel_of(index);
        const u32 again = wheel_of(index);
        put_float(game, wheel + 0x90u, hot::psp_mul(f(again + 0x84u), f(state + (index >> 1) * 4u + 0x13A0u)));
    }
    const float rear_share = hot::psp_mul(f(constants + 0x53Cu), f(state + 0x13A8u));
    for (u32 index = 2u; index < 4u; ++index) {
        const u32 wheel = wheel_of(index);
        put_float(game, wheel + 0x90u, rear_share + f(wheel + 0x90u));
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = wheel_of(index);
        u32 flags = f(wheel + 0x90u) == 0.0f ? 0u : 2u;
        if (f(wheel + 0x54u) == 0.0f) flags |= 1u;
        put8(game, wheel + 0x53u, flags);
    }
    const u32 course = word(game, car) + 0xE4u;
    const u32 settings = word(game, car + 8u);
    put_float(game, settings + 0x6A4u, 0.0f);
    put_float(game, settings + 0x6B4u, 0.0f);
    put_float(game, settings + 0x6A0u, 0.0f);
    float grip_load = 0.0f;
    bool grass = false;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = wheel_of(index);
        grip_load = grip_load + hot::psp_mul(f(wheel + 0x54u), f(course + u8_at(game, wheel + 0xE9u) * 4u + 0x148u));
        if ((u8_at(game, func_0893C780(game, car, index) + 0x2Fu) & 0x40u) != 0u) grass = true;
    }
    const float speed = f(settings + 0x6C4u);
    if (0.0f < speed) {
        put_float(game, settings + 0x6A0u, hot::psp_mul(grip_load, -curve(course, speed)));
    } else {
        put_float(game, settings + 0x6A0u, hot::psp_mul(grip_load, curve(course, -speed)));
    }
    if (grass) put_float(game, settings + 0x6A0u, hot::psp_mul(f(settings + 0x6A0u), f(course + 0x4Cu)));
    const u32 tyre_state = word(game, car + 0xCu);
    float boost_front;
    float boost_rear;
    {
        const u32 settings_now = word(game, car + 8u);
        const u32 grip_course = word(game, car) + 0xE4u;
        if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, settings_now + 3u))))) == 2 || u8_at(game, settings_now + 0xEu) != 0u) {
            boost_rear = f(grip_course + 0x70u);
            boost_front = f(grip_course + 0x6Cu);
        } else {
            const u32 row = grip_course + static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, settings_now + 8u)))) * 4u;
            boost_rear = f(row + 0x60u);
            boost_front = f(row + 0x58u);
        }
    }
    const bool boosted = 0.0f < boost_front || 0.0f < boost_rear;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = wheel_of(index);
        const u32 contact = contact_of(index);
        const u32 tyre = tyre_of(tyre_state, wheel, index);
        const float load = f(wheel + 0x40u);
        if (0.0f < load) {
            const float scale = hot::psp_mul(ellipse(tyre + 0xBCu, f(contact + 0x1Cu)), f(wheel + 0x58u)) / load;
            const float lateral = hot::psp_mul(scale, f(wheel + 0x48u));
            put_float(game, wheel + 0x48u, lateral);
            put_float(game, wheel + 0x44u, hot::psp_mul(scale, f(wheel + 0x44u)));
            if (boosted) {
                const u32 mode = u8_at(game, contact + 0x20u);
                const float boost = mode == 1u ? boost_rear : boost_front;
                if ((mode == 0u || mode == 1u) && 0.0f < boost) {
                    const float factor = boost + 1.0f;
                    const float cx = f(contact + 0x10u);
                    const float cz = f(contact + 0xCu);
                    const float longitudinal = f(wheel + 0x44u);
                    const float along = hot::psp_mul(hot::psp_mul(cx, longitudinal) + hot::psp_mul(lateral, cz), factor);
                    const float across = hot::psp_mul(lateral, cx) - hot::psp_mul(cz, longitudinal);
                    put_float(game, wheel + 0x44u, hot::psp_mul(cx, along) - hot::psp_mul(across, cz));
                    put_float(game, wheel + 0x48u, hot::psp_mul(cx, across) + hot::psp_mul(cz, along));
                }
            }
        }
        put_float(game, wheel + 0x64u, ellipse(tyre + 0xF8u, f(wheel + 0x3Cu)));
        put_float(game, wheel + 0x68u, ellipse(tyre + 0x1ACu, f(contact + 0x1Cu)));
    }
    {
        const u32 settings_now = word(game, car + 8u);
        const float side_boost = f(grip_table(settings_now, word(game, car) + 0xE4u, 0x68u, 0x50u));
        if (0.0f < side_boost) {
            const float factor = side_boost + 1.0f;
            for (u32 index = 0u; index < 4u; ++index) {
                const u32 wheel = wheel_of(index);
                if (u8_at(game, contact_of(index) + 0x20u) != 1u) put_float(game, wheel + 0x68u, hot::psp_mul(factor, f(wheel + 0x68u)));
            }
        }
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = wheel_of(index);
        float drive = hot::psp_mul(f(wheel + 0x64u), f(wheel + 0x58u));
        if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, wheel + 0x52u))))) < 0) drive = -drive;
        float forward = drive;
        float backward = 0.0f;
        if (!(signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, wheel + 0x51u))))) > 0)) {
            backward = drive;
            forward = 0.0f;
        }
        put_float(game, wheel + 0x88u, forward);
        put_float(game, wheel + 0x8Cu, backward);
        put_float(game, wheel + 0x94u, forward);
        put_float(game, wheel + 0x98u, backward);
    }
    {
        const u32 slip_state = word(game, car + 0xCu);
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 wheel = wheel_of(index);
            const u32 tyre = tyre_of(slip_state, wheel, index);
            const float load = f(wheel + 0x70u);
            if (load == 0.0f) {
                put(game, wheel + 0x78u, 0u);
                put(game, wheel + 0x74u, 0u);
                continue;
            }
            const float shape = curve(tyre + 0x6Cu, slip[index]);
            const float grip = f(wheel + 0x58u);
            put(game, wheel + 0x78u, 0u);
            put_float(game, wheel + 0x6Cu, shape);
            put_float(game, wheel + 0x7Cu, hot::psp_mul(hot::psp_mul(load, 0.0f), grip));
            put_float(game, wheel + 0x74u, hot::psp_mul(hot::psp_mul(hot::psp_mul(direction[index], shape), load), grip));
        }
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = wheel_of(index);
        const float grip = f(wheel + 0x58u);
        if (!(0.0f < grip)) continue;
        const float limit = hot::psp_mul(grip, f(wheel + 0x68u));
        const float drive = f(wheel + 0x88u) + f(wheel + 0x8Cu);
        const float side = f(wheel + 0x74u);
        const float total = func_08B49D7C(game, hot::psp_mul(drive, drive) + hot::psp_mul(side, side));
        if (limit < total) {
            const float scale = limit / total;
            put_float(game, wheel + 0x74u, hot::psp_mul(scale, f(wheel + 0x74u)));
            put_float(game, wheel + 0x88u, hot::psp_mul(scale, f(wheel + 0x88u)));
            put_float(game, wheel + 0x8Cu, hot::psp_mul(scale, f(wheel + 0x8Cu)));
            put_float(game, wheel + 0x98u, hot::psp_mul(scale, f(wheel + 0x98u)));
            put_float(game, wheel + 0x94u, hot::psp_mul(scale, f(wheel + 0x94u)));
        }
    }
    const float crawl = f(word(game, car + 8u) + 0x6C4u);
    const float slow = std::bit_cast<float>(0x3F555556u);
    if (!(crawl <= -slow) && !(slow <= crawl)) {
        bool balanced[4];
        float total = 0.0f;
        float driven = 0.0f;
        int count = 0;
        const float still = std::bit_cast<float>(0x3E8E38E4u);
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 wheel = wheel_of(index);
            const float grip = f(wheel + 0x58u);
            balanced[index] = false;
            const float rate = f(wheel + 0x34u);
            total = total + grip;
            if (still < rate || rate < -still || f(wheel + 0x90u) == 0.0f || grip == 0.0f) continue;
            driven = driven + grip;
            ++count;
            balanced[index] = true;
        }
        if (count != 0) {
            const float share = total / driven;
            for (u32 index = 0u; index < 4u; ++index) {
                if (!balanced[index]) continue;
                const u32 wheel = wheel_of(index);
                const float push = hot::psp_mul(hot::psp_mul(share, f(wheel + 0xA0u)), f(wheel + 0x58u));
                put_float(game, wheel + 0x8Cu, f(wheel + 0x8Cu) - push);
                put_float(game, wheel + 0x98u, f(wheel + 0x98u) - push);
            }
        }
    }
    for (u32 function : {0x0894AC4Cu, 0x0895BFC4u, 0x0895C140u, 0x0895C394u, 0x0895D7CCu}) call_address(game, function, {car});
    if (func_0893EB40(game, word(game, car + 0xCu) + 0x270u) != 0u) {
        func_08940120(game, car);
        func_0894A01C(game, car);
    } else if (func_0895BBA4(game, word(game, car + 0xCu) + 0x270u) != 0u ||
               (func_0895BBB4(game, word(game, car + 0xCu) + 0x270u) == 0u &&
                u8_at(game, word(game, car + 0xCu) + 0x52u) == 2u)) {
        func_0894A600(game, car);
        func_0894A01C(game, car);
    } else {
        func_0894A600(game, car);
        func_08949F44(game, car);
    }
    func_08949DE0(game, car, 0u);
    float support = 0.0f;
    for (u32 index = 0u; index < 4u; ++index) support = support + f(wheel_of(index) + 0x54u);
    const u32 airborne = support == 0.0f ? 1u : 0u;
    func_0894AE54(game, car, airborne);
    func_0894AA7C(game, car, airborne);
}

GT_FUNCTION(0x0894BF50u, func_0894BF50, Void, (Game &game, u32 a0)) {
    func_0894BEFC(game, a0);
}

GT_FUNCTION(0x0894BF58u, func_0894BF58, Word, (Game &game, u32 a0)) {
    return func_0894BEFC(game, a0);
}

// func_0894BF60(this, x) -> func_089468C0(this, x), after func_08958324 on a local 0x20-byte block.
GT_FUNCTION(0x0894BF60u, func_0894BF60, Float, (Game &game, u32 self, float x)) {
    Frame frame(game, 0x40u);
    (void)func_08958324(game, frame.at(0u));
    const float result = func_089468C0(game, self, x);
    return result;
}

// 0x0894BFA0: when the flag byte at 0x08CDE690 is 0, f0 = the float at +0xD0 times f12. Otherwise the table entry (a0 + 4 * the halfword at
// a0) gives a rational term over the float at +0xD0. v0 = that entry (or the flag's high half on the first path); v1 = the flag.
GT_FUNCTION(0x0894BFA0u, func_0894BFA0, Float, (Game &game, u32 a0, float f0)) {
    float answer_3 = 0.0f;
    float answer_2 = 0.0f;
    float answer = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    u32 kept_v1 = 0u;
    kept_v1 = u8_at(game, 0x08CDE690u);
    if (kept_v1 == 0u) {
        answer = float_at(game, a0 + 0xD0u);
        return hot::psp_mul(answer, f0);
    }
    const u32 entry = (static_cast<u32>(s16_at(game, a0)) << 2) + a0;
    answer_2 = std::bit_cast<float>(0x3DE38E3Au);
    kept_f2 = hot::psp_mul(f0, f0);
    kept_f1 = float_at(game, entry + 8u);
    kept_f3 = float_at(game, a0 + 0xD0u);
    kept_f1 = hot::psp_mul(kept_f1, kept_f1);
    answer_3 = hot::psp_mul(kept_f1, answer_2);
    kept_f2 = kept_f2 + answer_3;
    kept_f3 = hot::psp_mul(kept_f3, kept_f2);
    return kept_f3 / kept_f1;
}

} // namespace gt::game
