// Functions from 08948000 on, in address order.
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08948170u, func_08948170, Word, (Game &game, Ptr<Car> a0)) {
    return a0->record->f270.f0 == 7u ? 1u : 0u;
}

// func_08948184(this): when func_08948170(this) holds, clears this->ptr8's byte at +0x77D.
GT_FUNCTION(0x08948184u, func_08948184, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x10u);
    if (func_08948170(game, self) != 0u) {
        const Ptr<CarState> q = self->state;
        put8(game, q + 0x77Du, 0u);
    }
}

// func_089481B8(this): when func_08948170 allows, the feedback record (+0x778 of the car +0x8) takes the
// default 0x08CF2EC4 with its two flags cleared.
GT_FUNCTION(0x089481B8u, func_089481B8, Void, (Game &game, Ptr<Car> self)) {
    {
        GT_FRAME(0x10u);
        if (func_08948170(game, self) == 0u) return;
    }
    const Ptr<Object_089481B8_record> record = self->state + 1912u;
    record->f5 = 0u;
    record->f0 = word(game, 0x08CF2EC4u);
    record->f4 = 0u;
}

// func_08948AE4(record): clears its 32 bytes of flags and counters.
GT_FUNCTION(0x08948AE4u, func_08948AE4, Void, (Game &game, Ptr<Object_08948AE4> r)) {
    for (const u32 at : {0x16u, 0x0u, 0x1Fu, 0x1u, 0x2u, 0x3u}) r->f0[at] = 0u;
    r->f4 = 0u;
    r->f6 = 0u;
    r->f7 = 0u;
    for (const u32 at : {0x8u, 0xAu, 0xCu, 0xEu, 0x10u}) put16(game, r + at, 0u);
    for (u32 at = 0x12u; at <= 0x1Eu; ++at) {
        if (at != 0x16u) r->f0[at] = 0u;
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
GT_FUNCTION(0x08948CD4u, func_08948CD4, Void, (Game &game, Ptr<Object_08948CD4> self)) {
    self->f13 = 0u;
    self->f2 = 0u;
    self->f4 = 0u;
    self->f6 = 0u;
    self->f7 = 0u;
    self->f8 = 0u;
    self->fA = 0u;
    self->fC = 0u;
    self->fE = 0u;
    self->f10 = 0u;
    self->f12 = 0u;
}

// func_089491A0(self; f12 = t; f0 result): per-frame smoothing of a gauge. s = self[8] (the state record), r = self[0xC] + 0x170, k = func_0895549C(self) (f22). When the float r[0xFC] equals 0.0f: s[0x584] = s[0x59C] = t and the byte s[0x736] = 0, then the last step with f12 = t. Otherwise m = func_0894C240(r, s.h[0x58E], s.h[0x58E], sp) and, with d = s.h[0x58E] * s[0x584] / m, the two halfwords s.h[0x588 + 2 * i] move by trunc(k * (d - s.h[0x588 + 2 * i]) * r[0xEC + 4 * i]) (clamped to 0 when negative; skipped when r[0xE4 + 4 * i] is 0.0f), for i = 0, 1. Then q = t * func_0894C240(r, s.h[0x588], s.h[0x58A], sp), g = max(s.h[0x58E] * 2^-12 * -0.25f + 0.5f, 0.0625f), s[0x5A0] = 0 and s[0x5A4] = (q + g * (1.0f - t) + s[0x5A4]) * 0.5f; by the byte s[0x57B]: 0 sets it to 1 and s[0x5A0] = max(s[0x584] - 0.8f, 0.0f) when t < 0.75f, 1 clears it when 0.9f < t. s[0x584] = q, f12 = 1.0f (q / m when q is below m), s.h[0x58C] = max(s.h[0x588] (unsigned), s.h[0x58A]). The last step: f3 = func_08949128(self; f12); when r[0xFC] is above 0.0f and both s[0x59C] - 0.75f and f3 are above 0.0f the byte s[0x736] = clamp(trunc(x * x * 128.0f)) (1 .. 0x7F, x = s[0x59C] - 0.75f, times f3 * 0x3ADEE95C unless f3 is 588.0f or more); with either not above 0.0f the byte is 1; s[0x5A8] = f3; f0 = f3.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (signed_of(h) < 0) put16(rt, a0 + 0x588u, 0u);`; `if (g < floor_f) g = floor_f;`; `if (f1 < 0.0f) f1 = 0.0f;`; `else if (mode == 1u) {`; `if (std::bit_cast<float>(0x3F666666u) < t) put8(rt, s0 + 0x57Bu, 0u);`; `if (signed_of(low) < signed_of(high)) put16(rt, s0 + 0x58Cu, high);`; `if (f1 <= 0.0f || f3 <= 0.0f) {`; `if (!(std::bit_cast<float>(0x44130000u) <= f3)) {`; `if (signed_of(a0) < 0x80) a1 = signed_of(a0) > 0 ? (a0 & 0xFFu) : 1u;`.
GT_FUNCTION(0x089491A0u, func_089491A0, Float, (Game &game, Ptr<Car> self, float t)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    const Ptr<CarState> s0 = self->state;
    const Ptr<Object_0894BFA0> s2 = address_of(self->record->f170);
    const float f22 = func_0895549C(game, self);
    float f12;
    float f23 = 0.0f, f3 = 0.0f;
    if (s2->fFC == 0.0f) {
        s0->f584 = t;
        s0->f736 = 0u;
        s0->f59C = t;
        f12 = t;
    } else {
        const u32 a1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16(s0->f58E))));
        f23 = func_0894C240(game, s2, a1, a1, &local_0);
        const u32 v0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16(s0->f58E))));
        const float f2_in = s0->f584;
        bits(s0->f59C) = bits(s0->f584);
        float f0 = static_cast<float>(signed_of(v0));
        f0 = hot::psp_mul(f0, f2_in);
        const float f2 = f0 / f23;
        for (u32 i = 0u; i != 2u; ++i) {
            if (s2->fE4[i] == 0.0f) continue;
            u32 h = static_cast<u32>(static_cast<s32>(static_cast<s16>(s0->f588[i])));
            const float f1 = s2->fEC[i];
            float g = f2 - static_cast<float>(signed_of(h));
            g = hot::psp_mul(g, f1);
            g = hot::psp_mul(f22, g);
            const u32 moved = truncated_word(g);
            h = static_cast<u32>(static_cast<s32>(static_cast<s16>((h + moved))));
            s0->f588[i] = h;
            if (signed_of(h) < 0) s0->f588[i] = 0u;
        }
        const u32 b1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(s0->f588[0u])));
        const u32 b2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(s0->f588[1u])));
        const float next = func_0894C240(game, s2, b1, b2, &local_0);
        const u32 v = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16(s0->f58E))));
        f3 = hot::psp_mul(t, next);
        const float half_f = 0.5f, floor_f = std::bit_cast<float>(0x3D800000u);
        float g = static_cast<float>(signed_of(v));
        g = hot::psp_mul(g, std::bit_cast<float>(0x39800000u));
        g = hot::psp_mul(g, std::bit_cast<float>(0xBE800000u));
        g = g + half_f;
        if (g < floor_f) g = floor_f;
        float f0b = 1.0f - t;
        const float prev = s0->f5A4;
        const u32 mode = s0->f57B;
        s0->f5A0 = 0.0f;
        f0b = hot::psp_mul(g, f0b);
        f0b = f3 + f0b;
        f0b = f0b + prev;
        f0b = hot::psp_mul(f0b, half_f);
        s0->f5A4 = f0b;
        if (mode == 0u) {
            if (t < std::bit_cast<float>(0x3F400000u)) {
                float f1 = s0->f584 - std::bit_cast<float>(0x3F4CCCCDu);
                if (f1 < 0.0f) f1 = 0.0f;
                s0->f5A0 = f1;
                s0->f57B = 1u;
            }
        } else if (mode == 1u) {
            if (std::bit_cast<float>(0x3F666666u) < t) s0->f57B = 0u;
        }
        s0->f584 = f3;
        f12 = 1.0f;
        if (!(f23 <= f3)) f12 = f3 / f23;
        const u32 low = s0->f588[0u];
        const u32 high = static_cast<u32>(static_cast<s32>(static_cast<s16>(s0->f588[1u])));
        s0->f58C = low;
        if (signed_of(low) < signed_of(high)) s0->f58C = high;
    }
    f3 = func_08949128(game, self, f12);
    if (!(0.0f < s2->fFC)) {
        s0->f5A8 = f3;
        return f3;
    }
    float f1 = s0->f59C - std::bit_cast<float>(0x3F400000u);
    if (f1 <= 0.0f || f3 <= 0.0f) {
        s0->f736 = 1u;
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
        s0->f736 = a1;
    }
    s0->f5A8 = f3;
    return f3;
}

// Fills the 16-bit table at a2 (entries 1..n, n = byte +0x155) from a car's settings at a0: wheel data from
// func_089515C4(self, &b0, &b1, &b2, &b3, &w0, &w1) and func_089514A4(self, b2, &radius, &x, &y) (a3 non-zero first
// clears byte +0x156). A gear table row (0x08CDE070 + 6 * row, row 0 below 5 gears, n - 5 below 8, else 2) gives three
// ratios interpolated by (a1 - 150) / 250; the base is 100 * byte +0xBD rpm in rad/s times the radius over a1 km/h in
// m/s, over lh +0x150 thousandths (times lh +0x152 thousandths when byte +0x154 is 1). Entry n, n-1 .. 1 get 1000 * the
// running value (the first one also times the first ratio), each step multiplying it by the second and that by the
// third; entry 0 = (3 * entry 1 + entry 2) / 4, rounded toward zero.
GT_FUNCTION(0x089494D4u, func_089494D4, Void, (Game &game, Ptr<Object_0893C2C0> self, u32 speed, Ptr<u16> out, u32 a3)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(u8, local_1, 1u);
    GT_LOCAL(u8, local_2, 2u);
    GT_LOCAL(u8, local_3, 3u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    if ((a3 & 0xFFu) != 0u) self->f156 = 0u;
    func_089515C4(game, self, &local_0, &local_1, &local_2, &local_3, &local_10, &local_14);
    func_089514A4(game, self, local_2, &local_4, &local_8, &local_C);
    const auto gears = static_cast<s32>(self->f155);
    const u32 row = gears < 5 ? 0u : (gears < 8 ? static_cast<u32>(gears - 5) : 2u);
    const Ptr<Object_089494D4_ratios> ratios = 0x08CDE070u + row * 6u;
    const auto byte_of = [&](Ptr<u8> at) { return static_cast<float>(static_cast<s32>(*at)); };
    const auto half_of = [&](Ptr<s16> at) {
        return static_cast<float>(*at);
    };
    const float thousandth = std::bit_cast<float>(0x3A83126Fu);
    const float meters = hot::psp_mul(static_cast<float>(static_cast<s32>(speed)), std::bit_cast<float>(0x3E8E38E4u));
    const float blend = static_cast<float>(static_cast<s32>(speed - 0x96u)) / 250.0f;
    float divisor = hot::psp_mul(half_of(address_of(self->f150)), thousandth);
    if (self->f154 == 1u) divisor = hot::psp_mul(divisor, hot::psp_mul(half_of(address_of(self->f152)), thousandth));
    const float r1 = 200.0f / byte_of(address_of(ratios->f1)), r3 = 200.0f / byte_of(address_of(ratios->f3)), r5 = 200.0f / byte_of(address_of(ratios->f5));
    const float r4 = 200.0f / byte_of(address_of(ratios->f4)), r0 = 200.0f / byte_of(address_of(ratios->f0)), r2 = 200.0f / byte_of(address_of(ratios->f2));
    const u32 rpm = self->fBD * 100u;
    float base = hot::psp_mul(static_cast<float>(static_cast<s32>(rpm)), std::bit_cast<float>(0x3DD67750u));
    base = hot::psp_mul(base, local_4) / meters;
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
        *Ptr<u16>{slot} = static_cast<u16>(whole);
        slot -= 2u;
    }
    const s32 one = s16(out[1u]);
    const s32 two = s16(out[2u]);
    const s32 sum = one * 3 + two;
    const s32 average = (sum < 0 ? sum + 3 : sum) >> 2;
    *out = static_cast<u16>(average);
}

GT_FUNCTION(0x08949960u, func_08949960, Float, (Game &game, Ptr<Object_08949960> self)) {
    return self->fC->f1474;
}

GT_FUNCTION(0x0894996Cu, func_0894996C, Float, (Game &game, Ptr<Object_0894996C> self)) {
    return self->f8->f5B8;
}

GT_FUNCTION(0x08949978u, func_08949978, Float, (Game &game, Ptr<Object_08949978> self)) {
    return self->f8->f5BC;
}

// func_08949984(this, keep): resets the car's (+0x8) boost — on (+0x5C1), timers cleared, the level
// +0x5D4 / +0x5D0 from the setup's (+0xC) +0x13E3 when kept (else 0) — and its two thresholds +0x5D8 /
// +0x5DC = 0.74 x level + the setup's +0x68 / +0x6C.
GT_FUNCTION(0x08949984u, func_08949984, Void, (Game &game, Ptr<Car> self, u32 a1)) {
    const Ptr<CarState> car = self->state;
    car->f5C1 = 1u;
    car->f5C4 = 0.0f;
    car->f5C2 = 0u;
    car->f5C8 = 0.0f;
    car->f5CC = 0.0f;
    float level = 0.0f;
    if (a1 != 0u) level = static_cast<float>(static_cast<s32>(self->record->f13E3));
    car->f5D4 = level;
    car->f5D0 = level;
    const Ptr<CarState> state = self->state;
    const Ptr<CarRecord> setup = self->record;
    const float scaled = hot::psp_mul(state->f5D4, std::bit_cast<float>(0x3F3D70A4u));
    state->f5D8 = scaled + setup->f68;
    state->mass = scaled + setup->f6C;
}

GT_FUNCTION(0x089499F8u, func_089499F8, Word, (Game &game, Ptr<Object_0893C2C0> a0)) {
    return a0->f158 == 9u ? 1u : 0u;
}

// func_08949A08(this) -> whether the byte at +0x281 is 9.
GT_FUNCTION(0x08949A08u, func_08949A08, Word, (Game &game, Ptr<CarRecord> a0)) {
    return a0->f270.f11 == 9u ? 1u : 0u;
}

GT_FUNCTION(0x08949A18u, func_08949A18, Void, (Game &game, Ptr<Object_0893C2C0> self)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    if (func_089499F8(game, self) != 0u) {
        answer = self->f3C;
        if (answer == 0u) {
            const u32 limit = u8_at(game, 0x08CDE092u);
            answer_2 = u32(self->f28) < limit ? 1u : 0u;
            if (answer_2 != 0u) self->f3C = limit;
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
GT_FUNCTION(0x08949AC4u, func_08949AC4, Word, (Game &game, Ptr<Object_08949AC4> self)) {
    put8(game, self + 0x1u, 0u);
    const u32 kept = self->f0 & 0xFF00u;
    self->fF = 0u;
    self->f0 = static_cast<u16>(kept);
    self->fC = 0u;
    self->fE = 0u;
    return kept;
}

GT_FUNCTION(0x08949AE4u, func_08949AE4, Word, (Game &game, Ptr<Object_08949AC4> a0)) {
    return func_08949AC4(game, a0);
}

GT_FUNCTION(0x08949AECu, func_08949AEC, Void, (Game &game, Ptr<Object_08949AC4> a0)) {
    func_08949AC4(game, a0);
}

// func_08949AF4(args) -> func_0894D018(args->first, *args->ptr8 as a byte).
GT_FUNCTION(0x08949AF4u, func_08949AF4, Word, (Game &game, Ptr<Car> args)) {
    return func_0894D018(game, args->world, args->state->f0[0u]);
}

// Float angle to a sign: x = f12. Writes to a0 the float +1.0 when x < -pi/2 or 0 <= x < pi/2, else -1.0 (ranges
// checked in that order with pi/2 = 0x3FC90FDB; the -1.0 branch covers -pi/2 <= x < 0 and x >= pi/2). f0 and f1 are left
// as the asm leaves them on each path.
GT_FUNCTION(0x08949B9Cu, func_08949B9C, Float, (Game &game, Ptr<float> a0, float x)) {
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
    *a0 = kept_f1;
    return result;
}

// func_08949C24(this) -> an angle: without the fixed flag (+0x251), the one of 0..45 degrees whose curve
// value (func_089467AC of +0x6C at func_08949B9C's input) times func_08949B9C's factor is largest (90
// degrees when none is positive), in radians; with it, the value at the curve's largest key.
GT_FUNCTION(0x08949C24u, func_08949C24, Float, (Game &game, Ptr<Object_08949C24> self)) {
    const Ptr<Object_0894161C> curve = address_of(self->f6C);
    constexpr float kRadiansPerDegree = std::bit_cast<float>(0x3C8EFA35u);
    if (self->f251 != 0u) {
        const s32 count = curve->f0;
        float best = 0.0f, value = 0.0f;
        const Ptr<float> keys = curve->f8;
        for (s32 i = 0; i < count; ++i) {
            if (const float key = keys[i]; best < key) {
                best = key;
                value = curve->f4[i];
            }
        }
        return value;
    }
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_0, 0u);
    float largest = 0.0f;
    s32 best = 90;
    for (s32 degrees = 0; degrees != 46; ++degrees) {
        const float input = func_08949B9C(game, &local_0, hot::psp_mul(static_cast<float>(degrees), kRadiansPerDegree));
        const float value = hot::psp_mul(func_089467AC(game, curve, input), local_0);
        if (largest < value) {
            largest = value;
            best = degrees;
        }
    }
    return hot::psp_mul(static_cast<float>(best), kRadiansPerDegree);
}

// func_08949DC4(this): for the object at +0x8, +0x594 = (float) the signed halfword at +0x58E, +0x598 = 0.
GT_FUNCTION(0x08949DC4u, func_08949DC4, Void, (Game &game, Ptr<Car> a0)) {
    float kept_f0 = 0.0f;
    const Ptr<CarState> object = a0->state;
    const auto value = s32(object->f58E);
    object->f598 = 0.0f;
    kept_f0 = static_cast<float>(value);
    object->f594 = kept_f0;
}

// func_08949E8C(this): o = this[2], p = this[3]; t = (float)(int) the float at o + 0x594; when func_08949A08(p) answers non-zero and |t - (float) the halfword at p + 0x23E| < 100, t += random * 60 - 10
// (random = func_08B1ECFC with f12 = 1.0); the answer is the truncation of t. v0 = (int) t.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): func_08949A08 answering non-zero (the halfword at +0x23E, the distance test and the random term). The compared cases all take the `beql` (answer 0) and answer trunc(t).
GT_FUNCTION(0x08949E8Cu, func_08949E8C, Word, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x20u);
    const Ptr<CarState> owner = self->state;
    const Ptr<CarRecord> target = self->record;
    const float raw = owner->f594;
    float t = static_cast<float>(static_cast<s32>((truncated_word(raw))));
    if (func_08949A08(game, target) != 0u) {
        const u32 half = target->f170.fCE;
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
GT_FUNCTION(0x0894A15Cu, func_0894A15C, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x50u);
    constexpr u32 kS7 = 0x08CDE508u;
    const float f25 = std::bit_cast<float>(0x3C8E38E4u);
    const float f24 = std::bit_cast<float>(0xBC8E38E4u);
    const float f23 = 0.0f;
    const Ptr<CarRecord> game_object = self->record;
    for (u32 i = 0u; i != 4u; ++i) {
        const Ptr<Object_0893BB3C_wheel> a = func_08955300(game, self, i);
        const Ptr<Object_0894A15C_b> b = func_0894268C(game, game_object, i, a->fE9);
        const Ptr<Object_0894A15C_c> c = func_089554A8(game, self, i);
        float f1 = c->f0;
        float f0 = c->f4;
        const float f12 = a->f30;
        const float f2c = a->f2C;
        a->f51 = 0u;
        f0 = hot::psp_mul(f0, f12);
        f1 = hot::psp_mul(f1, f2c);
        const float f21 = a->f34;
        const float f22 = f0 - f1;
        if (b->f250 != 0u) {
            float f2 = f22 - f21;
            if (f23 <= f21) {
                if (f22 <= f21) {
                    a->f52 = 1u;
                    a->f51 = 1u;
                } else {
                    a->f52 = 0xFFFFFFFFu;
                    a->f51 = 0xFFFFFFFFu;
                }
            } else {
                f2 = -f2;
                if (f21 <= f22) {
                    a->f52 = 0xFFFFFFFFu;
                    a->f51 = 1u;
                } else {
                    a->f52 = 1u;
                    a->f51 = 0xFFFFFFFFu;
                }
            }
            f0 = game_object->f1348;
            f1 = 1.0f;
            f0 = hot::psp_mul(f2, f0);
            a->f38 = f1;
            if (f1 < f0) {
                f0 = f1;
                a->f3C = f0;
            } else {
                f1 = -1.0f;
                if (!(f0 < f1)) {
                    a->f3C = f0;
                } else {
                    f0 = f1;
                    a->f3C = f0;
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
                    a->f52 = 1u;
                    f20 = f20 / f21;
                    a->f51 = 1u;
                } else {
                    const float answer_2 = func_08949B04(game, 0u, f12);
                    f1 = answer_2;
                    if (f25 <= f22) {
                        ratio();
                    } else {
                        f20 = 0.0f;
                        if (f22 <= f24) ratio();
                    }
                    a->f52 = 0xFFFFFFFFu;
                    a->f51 = 0xFFFFFFFFu;
                }
            } else {
                f20 = f22 - f21;
                if (f21 <= f22) {
                    const float answer_3 = func_08949B04(game, 1u, f12);
                    f1 = answer_3;
                    f20 = hot::psp_mul(f20, f1);
                    a->f52 = 0xFFFFFFFFu;
                    f20 = f20 / f21;
                    a->f51 = 1u;
                } else {
                    const float answer_4 = func_08949B04(game, 0u, f12);
                    f1 = answer_4;
                    if (f25 <= f22) {
                        ratio();
                    } else {
                        f20 = 0.0f;
                        if (f22 <= f24) ratio();
                    }
                    a->f52 = 1u;
                    a->f51 = 0xFFFFFFFFu;
                }
            }
        } else {
            const float answer_5 = func_08949B04(game, 0u, f12);
            f1 = answer_5;
            if (f21 < f22) {
                f20 = 1.0f;
                a->f52 = 0xFFFFFFFFu;
            } else if (f22 < f21) {
                f20 = 1.0f;
                a->f52 = 1u;
            } else {
                f20 = 0.0f;
                a->f52 = 0u;
            }
            a->f51 = 0xFFFFFFFFu;
        }
        // 0x0894A428: the common tail.
        a->f38 = f1;
        if (1.0f < f20) {
            f20 = 1.0f;
        } else {
            const float low = -1.0f;
            if (f20 < low) f20 = low;
        }
        const u32 sign = static_cast<u32>(static_cast<s32>(static_cast<s8>(a->f51)));
        if (sign == 0u) {
            f20 = 0.0f;
            a->f3C = f20;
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
            a->f3C = f20;
            continue;
        }
        const float converted = static_cast<float>(signed_of(scale));
        const bool negative = bound_d < f23;
        float limit = hot::psp_mul(converted, std::bit_cast<float>(0x3E8E38E4u));
        if (negative) bound_d = -bound_d;
        if (!(bound_d < limit)) {
            a->f3C = f20;
        } else {
            limit = bound_d / limit;
            f20 = hot::psp_mul(f20, limit);
            a->f3C = f20;
        }
    }
}

// 0x0894A520 (a0 = a game object): sums over the four entries 0..3 the product of the float at +8 of the table
// 0x0894268C answers (indexed by the byte at +0xE9 of 0x08955300(a0, i)) and that table's own first float; f0 is the sum.
GT_FUNCTION(0x0894A520u, func_0894A520, Float, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x30u);
    const Ptr<CarRecord> table = self->record;
    float total = 0.0f;
    for (u32 slot = 0; slot < 4u; ++slot) {
        const Ptr<Object_0894A520_entry> entry = func_08955300(game, self, slot);
        const u32 index = entry->fE9;
        const Ptr<float> values = func_0894268C(game, table, slot, index);
        total = total + values[index + 2u] * *values;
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
GT_FUNCTION(0x0894A600u, func_0894A600, Void, (Game &game, Ptr<Car> a0)) {
    const Ptr<Car> self = a0;               // s2
    const Ptr<CarState> state = self->state;     // s1
    const Ptr<CarRecord> lanes = self->record;   // s3
    GT_FRAME(0x40u);
    const float f21v = func_0895549C(game, self);  // f21
    float f20v = 0.0f;                                                  // f20
    u32 code = state->f5F9;
    float candidate = 0.0f;  // f4
    const bool free_running = code == 0u;  // this path leaves through 0x0894A9E4, past the final clamp
    if (code == 0u) {
        f20v = static_cast<float>(static_cast<s32>(lanes->f170.fCE)) * float_of(0x3DD67750u);
        float factor = 0.0f;  // f2
        if (lanes->f270.f0 == 7u) {
            factor = func_08947CF0(game, self);
        } else {
            factor = func_089491A0(game, self, state->f534);
        }
        const float added = state->f590 + f21v * (factor * lanes->f270.fE4);
        candidate = added;
        state->f590 = added;
        if (added < f20v) {
            candidate = f20v;
            state->f590 = f20v;
        }
        code = state->f5F9;
    } else {
        f20v = func_0894A0DC(game, self);
        code = state->f5F9;
        if (code == 1u) {
            const u32 answer = func_0895BBC4(game, address_of(lanes->f270));
            candidate = answer == 0u ? f20v : f20v * state->f5F0;
            state->f590 = candidate;
            code = state->f5F9;
        } else if (code == 2u || code == 3u) {
            const u32 selector = state->fE != 0u ? 0u : u32(state->f4);
            if ((selector == 3u || selector == 6u) && state->f5EC == 1.0f) {
                const float base = state->f590;
                const u32 index = state->f5F8;
                const u32 answer = func_0895BBB4(game, address_of(lanes->f270));
                const u32 lane = answer != 0u ? (index <= 1u ? index : 1u) : index;
                float step = base / lanes->f270.f58[lane];
                state->f5FC[0u] = step;
                for (u32 i = 0; i < 2u; ++i) {
                    const float scale = lanes->f270.fA8[i];
                    const u32 even = i << 1;
                    const u32 odd = even ^ 1u;
                    const Ptr<Object_0894A600_first> first = func_08955300(game, self, even);
                    step *= scale;
                    first->f34 = step;
                    if (odd != 0x7Fu) {
                        const Ptr<Object_0894A600_second> second = func_08955300(game, self, odd);
                        second->f34 = step;
                    }
                    if (i != 1u) state->f5FC[i + 1u] = step;
                }
                candidate = state->f590;
                code = 1u;
                state->f5F9 = 1u;
            } else {
                const float upper = state->f5E4;   // f0
                const float current = state->f5E8; // f1
                candidate = state->f590;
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
                    state->f512 = 0x0Cu;
                    state->f5F9 = 1u;
                    state->f590 = f20v;
                }
            }
            // 0x0894A880 / 0x0894A8C8: the code word decides between the lap-length test and the vehicle block
            if (code == 3u) {
                const float bound = static_cast<float>(static_cast<s32>(lanes->f170.fCE)) * float_of(0x3DD67750u);
                if (state->f5E8 <= bound) {
                    state->f5F9 = 0u;
                    code = 0u;
                }
            } else if (code == 2u) {
                const Ptr<CarState> other = self->state;
                const Ptr<CarRecord> vehicle = self->record;
                bool reached = other->fD != 0u;
                if (!reached) {
                    if (float_of(0x3F400000u) < other->brake) {
                        reached = true;
                    } else if (vehicle->f270.f2 == 1u && float_of(0x3E800000u) < other->f53C) {
                        reached = true;
                    }
                }
                if (reached) {
                    const u32 units = static_cast<u32>(static_cast<s32>(lanes->f170.fCE) + 0x1F4u);
                    const float bound = static_cast<float>(static_cast<s32>(units)) * float_of(0x3DD67750u);
                    if (candidate < bound) {
                        code = 0u;
                        state->f5F9 = 0u;
                    } else {
                        const float limit = state->speed;
                        if (!(float_of(0x4031C71Du) <= limit) && float_of(0xC031C71Du) < limit) {
                            code = 0u;
                            state->f5F9 = 0u;
                        }
                    }
                }
            }
        } else {
            candidate = state->f590;
        }
    }
    // 0x0894A998: a negative candidate stores zero; one past the distance stores the distance
    if (free_running) {
        // already stored above
    } else if (candidate < 0.0f) {
        state->f590 = 0.0f;
    } else {
        const float bound = static_cast<float>(static_cast<s32>(lanes->f170.fCC) + 0xAu) * float_of(0x3DD67750u);
        if (bound <= candidate) state->f590 = bound;
    }
    if ((code & 0xFFu) != 3u) state->f74F = 0u;
    const Ptr<CarState> counter = self->state;
    const Ptr<CarRecord> vehicle = self->record;
    const float frames = (counter->f590 * float_of(0x42700000u)) / float_of(0x40C90FDBu);
    // trunc.w.s: toward zero; NaN and too large give 0x7FFFFFFF.
    const s32 rounded = !(frames < 2147483648.0f) ? 0x7FFFFFFF
                        : frames < -2147483648.0f ? static_cast<s32>(0x80000000u)
                                                  : static_cast<s32>(frames);
    const u32 flag = vehicle->f270.f11 ^ 4u;
    const s32 lap = static_cast<s32>(vehicle->f170.fCE) - 1;
    const u32 chosen = flag != 0u ? static_cast<u32>(std::max(rounded, lap)) : static_cast<u32>(rounded);
    counter->f58E = chosen;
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
GT_FUNCTION(0x0894B310u, func_0894B310, Void, (Game &game, Ptr<Car> car)) {
    GT_FRAME(0x80u);
    const auto wheel_of = [&](u32 index) { return func_08955300(game, car, index); };
    const auto contact_of = [&](u32 index) { return func_089554A8(game, car, index); };
    const auto tyre_of = [&](Ptr<CarRecord> state, Ptr<Object_0893BB3C_wheel> wheel, u32 index) {
        return func_0894268C(game, state, index, wheel->fE9);
    };
    const auto curve = [&](Ptr<Object_0894161C> table, float x) { return func_089467AC(game, table, x); };
    const auto ellipse = [&](Ptr<Object_0894161C> table, float x) { return func_089468C0(game, table, x); };
    const auto grip_table = [&](Ptr<CarState> settings, Ptr<Object_0893D188_surfaces> course, u32 same_offset, u32 by_kind) {
        if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8(settings->f3))))) == 2 || settings->fE != 0u) return course + same_offset;
        return course + static_cast<u32>(static_cast<s32>(static_cast<s8>(settings->f8))) * 4u + by_kind;
    };
    GT_LOCAL(float, sign, 0u);
    float slip[4];
    float direction[4];
    float average = 0.0f;
    int loaded = 0;
    {
        const Ptr<CarRecord> state = car->record;
        for (u32 index = 0u; index < 4u; ++index) {
            const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(index);
            const Ptr<Object_0894B310_contact> contact = contact_of(index);
            slip[index] = 0.0f;
            direction[index] = 0.0f;
            if (wheel->f70 == 0.0f) continue;
            const Ptr<Object_0894B310_tyre> tyre = tyre_of(state, wheel, index);
            float speed;
            if (tyre->f251 != 0u) {
                speed = hot::psp_mul(hot::psp_mul(contact->f10, wheel->f2C) + hot::psp_mul(contact->fC, wheel->f30),
                                state->f134C);
                sign = 1.0f;
                if (speed < 0.0f) {
                    speed = -speed;
                    sign = -1.0f;
                }
            } else {
                speed = func_08949B9C(game, &sign, wheel->f24);
                if (wheel->f30 < 0.0f) sign = -sign;
            }
            slip[index] = speed;
            direction[index] = sign;
            if (index < 2u) {
                average = average + speed;
                ++loaded;
            }
        }
    }
    if (loaded >= 2) average = average / static_cast<float>(loaded);
    car->state->f6B0 = average;
    const Ptr<CarRecord> state = car->record;
    const Ptr<CarState> constants = car->state;
    constants->f5E8 = 0.0f;
    constants->f5E4 = 0.0f;
    if (func_0893EB40(game, address_of(state->f270)) != 0u) {
        constants->f5F9 = constants->f5EC == 0.0f ? 0u : 1u;
    } else {
        const Ptr<CarState> settings = car->state;
        const Ptr<Object_0893EB08> drivetrain = address_of(car->record->f270);
        const auto set_clutch = [&](u32 value) {
            settings->f5F9 = value;
            return value;
        };
        u32 clutch = settings->f5F9;
        constexpr float kTenKmh = std::bit_cast<float>(0x4031C71Du);
        if (clutch == 0u) {
            if (!(settings->f5EC == 0.0f)) {
                const float speed = settings->speed;
                bool engage;
                if (!(speed <= kTenKmh) && settings->f5F8 != 0u) {
                    engage = true;
                } else if (-kTenKmh <= speed) {
                    engage = false;
                } else {
                    engage = settings->f5F8 == 0u;
                }
                if (engage) {
                    if (func_0895BBC4(game, drivetrain) == 0u) {
                        clutch = 0.25f < settings->f534 ? set_clutch(2u) : u32(settings->f5F9);
                    } else if (func_0895BBA4(game, drivetrain) != 0u) {
                        clutch = set_clutch(2u);
                    } else if (func_0895BBB4(game, drivetrain) == 0u) {
                        clutch = settings->f5F9;
                    } else {
                        clutch = set_clutch(settings->f5F8 < 2u ? 2u : 1u);
                    }
                } else if (signed_of(drivetrain->f34) < signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16(settings->f58E)))))) {
                    clutch = set_clutch(2u);
                } else {
                    settings->f5EC = 0.0f;
                }
            }
        } else if (clutch == 1u) {
            if (settings->f5EC == 0.0f) {
                clutch = set_clutch(0u);
            } else if (func_0895BBC4(game, drivetrain) == 0u) {
                clutch = settings->f5F9;
            } else {
                const float launch = func_0894A0DC(game, car);
                clutch = settings->f5F9;
                settings->f5E8 = launch;
            }
        }
        if (((clutch - 2u) & 0xFFu) < 2u) {
            bool cut = true;
            if (settings->fE == 0u) {
                const u32 transmission = settings->f4;
                if (transmission == 3u || transmission == 6u) cut = false;
            }
            settings->f5E4 = settings->f590;
            const float launch = func_0894A0DC(game, car);
            settings->f5E8 = launch;
            if (cut && settings->f5F9 == 3u) {
                if (launch < settings->f5E4) {
                    settings->f534 = 0.0f;
                } else {
                    settings->f534 = 1.0f;
                }
            }
        }
    }
    if (car->record->f270.f11 == 4u) constants->f5F9 = 1u;
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0894B310_wheel> wheel = wheel_of(index);
        const Ptr<Object_0894B310_again> again = wheel_of(index);
        wheel->f90 = hot::psp_mul(again->f84, state->f13A0[index >> 1]);
    }
    const float rear_share = hot::psp_mul(constants->f53C, state->f13A8);
    for (u32 index = 2u; index < 4u; ++index) {
        const Ptr<Object_0894B310_wheel_v3> wheel = wheel_of(index);
        wheel->f90 = rear_share + wheel->f90;
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0894B310_wheel_v4> wheel = wheel_of(index);
        u32 flags = wheel->f90 == 0.0f ? 0u : 2u;
        if (wheel->f54 == 0.0f) flags |= 1u;
        wheel->f53 = flags;
    }
    const Ptr<Object_0893D188_surfaces> course = car->world + 0xE4u;
    const Ptr<CarState> settings = car->state;
    settings->f6A4 = 0.0f;
    settings->f6B4 = 0.0f;
    settings->f6A0 = 0.0f;
    float grip_load = 0.0f;
    bool grass = false;
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0894B310_wheel_v5> wheel = wheel_of(index);
        grip_load = grip_load + hot::psp_mul(wheel->f54, course->f148[wheel->fE9]);
        if ((Ptr<Object_0894B310_given_v3>(func_0893C780(game, car, index))->f2F & 0x40u) != 0u) grass = true;
    }
    const float speed = settings->speed;
    if (0.0f < speed) {
        settings->f6A0 = hot::psp_mul(grip_load, -curve(pointer_cast<Object_0894161C>(course), speed));
    } else {
        settings->f6A0 = hot::psp_mul(grip_load, curve(pointer_cast<Object_0894161C>(course), -speed));
    }
    if (grass) settings->f6A0 = hot::psp_mul(settings->f6A0, course->f4C);
    const Ptr<CarRecord> tyre_state = car->record;
    float boost_front;
    float boost_rear;
    {
        const Ptr<CarState> settings_now = car->state;
        const Ptr<Object_0893D188_surfaces> grip_course = car->world + 0xE4u;
        if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8(settings_now->f3))))) == 2 || settings_now->fE != 0u) {
            boost_rear = grip_course->f70;
            boost_front = grip_course->f6C;
        } else {
            const u32 row = grip_course + static_cast<u32>(static_cast<s32>(static_cast<s8>(settings_now->f8))) * 4u;
            boost_rear = float_at(game, row + 0x60u);
            boost_front = float_at(game, row + 0x58u);
        }
    }
    const bool boosted = 0.0f < boost_front || 0.0f < boost_rear;
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(index);
        const Ptr<Object_0894B310_contact_v2> contact = contact_of(index);
        const Ptr<Object_0894B310_tyre_v2> tyre = tyre_of(tyre_state, wheel, index);
        const float load = wheel->f40;
        if (0.0f < load) {
            const float scale = hot::psp_mul(ellipse(address_of(tyre->fBC), contact->f1C), wheel->f58) / load;
            const float lateral = hot::psp_mul(scale, wheel->f48);
            wheel->f48 = lateral;
            wheel->f44 = hot::psp_mul(scale, wheel->f44);
            if (boosted) {
                const u32 mode = contact->f20;
                const float boost = mode == 1u ? boost_rear : boost_front;
                if ((mode == 0u || mode == 1u) && 0.0f < boost) {
                    const float factor = boost + 1.0f;
                    const float cx = contact->f10;
                    const float cz = contact->fC;
                    const float longitudinal = wheel->f44;
                    const float along = hot::psp_mul(hot::psp_mul(cx, longitudinal) + hot::psp_mul(lateral, cz), factor);
                    const float across = hot::psp_mul(lateral, cx) - hot::psp_mul(cz, longitudinal);
                    wheel->f44 = hot::psp_mul(cx, along) - hot::psp_mul(across, cz);
                    wheel->f48 = hot::psp_mul(cx, across) + hot::psp_mul(cz, along);
                }
            }
        }
        wheel->f64 = ellipse(address_of(tyre->fF8), wheel->f3C);
        wheel->f68 = ellipse(address_of(tyre->f1AC), contact->f1C);
    }
    {
        const Ptr<CarState> settings_now = car->state;
        const float side_boost = float_at(game, grip_table(settings_now, car->world + 0xE4u, 0x68u, 0x50u));
        if (0.0f < side_boost) {
            const float factor = side_boost + 1.0f;
            for (u32 index = 0u; index < 4u; ++index) {
                const Ptr<Object_0894B310_wheel_v6> wheel = wheel_of(index);
                if (Ptr<Object_0894B310_given>(contact_of(index))->f20 != 1u) wheel->f68 = hot::psp_mul(factor, wheel->f68);
            }
        }
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(index);
        float drive = hot::psp_mul(wheel->f64, wheel->f58);
        if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(wheel->f52)))) < 0) drive = -drive;
        float forward = drive;
        float backward = 0.0f;
        if (!(signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(wheel->f51)))) > 0)) {
            backward = drive;
            forward = 0.0f;
        }
        wheel->f88 = forward;
        wheel->f8C = backward;
        wheel->f94 = forward;
        wheel->f98 = backward;
    }
    {
        const Ptr<CarRecord> slip_state = car->record;
        for (u32 index = 0u; index < 4u; ++index) {
            const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(index);
            const Ptr<Object_0894B310_tyre_v3> tyre = tyre_of(slip_state, wheel, index);
            const float load = wheel->f70;
            if (load == 0.0f) {
                wheel->f78 = 0u;
                wheel->f74 = 0.0f;
                continue;
            }
            const float shape = curve(address_of(tyre->f6C), slip[index]);
            const float grip = wheel->f58;
            wheel->f78 = 0u;
            wheel->f6C = shape;
            wheel->f7C = hot::psp_mul(hot::psp_mul(load, 0.0f), grip);
            wheel->f74 = hot::psp_mul(hot::psp_mul(hot::psp_mul(direction[index], shape), load), grip);
        }
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(index);
        const float grip = wheel->f58;
        if (!(0.0f < grip)) continue;
        const float limit = hot::psp_mul(grip, wheel->f68);
        const float drive = wheel->f88 + wheel->f8C;
        const float side = wheel->f74;
        const float total = func_08B49D7C(game, hot::psp_mul(drive, drive) + hot::psp_mul(side, side));
        if (limit < total) {
            const float scale = limit / total;
            wheel->f74 = hot::psp_mul(scale, wheel->f74);
            wheel->f88 = hot::psp_mul(scale, wheel->f88);
            wheel->f8C = hot::psp_mul(scale, wheel->f8C);
            wheel->f98 = hot::psp_mul(scale, wheel->f98);
            wheel->f94 = hot::psp_mul(scale, wheel->f94);
        }
    }
    const float crawl = car->state->speed;
    const float slow = std::bit_cast<float>(0x3F555556u);
    if (!(crawl <= -slow) && !(slow <= crawl)) {
        bool balanced[4];
        float total = 0.0f;
        float driven = 0.0f;
        int count = 0;
        const float still = std::bit_cast<float>(0x3E8E38E4u);
        for (u32 index = 0u; index < 4u; ++index) {
            const Ptr<Object_0894B310_wheel_v2> wheel = wheel_of(index);
            const float grip = wheel->f58;
            balanced[index] = false;
            const float rate = wheel->f34;
            total = total + grip;
            if (still < rate || rate < -still || wheel->f90 == 0.0f || grip == 0.0f) continue;
            driven = driven + grip;
            ++count;
            balanced[index] = true;
        }
        if (count != 0) {
            const float share = total / driven;
            for (u32 index = 0u; index < 4u; ++index) {
                if (!balanced[index]) continue;
                const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(index);
                const float push = hot::psp_mul(hot::psp_mul(share, wheel->fA0), wheel->f58);
                wheel->f8C -= push;
                wheel->f98 -= push;
            }
        }
    }
    for (u32 function : {0x0894AC4Cu, 0x0895BFC4u, 0x0895C140u, 0x0895C394u, 0x0895D7CCu}) call_address(game, function, {car});
    if (func_0893EB40(game, address_of(car->record->f270)) != 0u) {
        func_08940120(game, car);
        func_0894A01C(game, car);
    } else if (func_0895BBA4(game, address_of(car->record->f270)) != 0u ||
               (func_0895BBB4(game, address_of(car->record->f270)) == 0u &&
                car->record->f52 == 2u)) {
        func_0894A600(game, car);
        func_0894A01C(game, car);
    } else {
        func_0894A600(game, car);
        func_08949F44(game, car);
    }
    func_08949DE0(game, car, 0u);
    float support = 0.0f;
    for (u32 index = 0u; index < 4u; ++index) support = support + Ptr<Object_0894B310_given_v2>(wheel_of(index))->f54;
    const u32 airborne = support == 0.0f ? 1u : 0u;
    func_0894AE54(game, car, airborne);
    func_0894AA7C(game, car, airborne);
}

GT_FUNCTION(0x0894BF50u, func_0894BF50, Void, (Game &game, Ptr<u8> a0)) {
    func_0894BEFC(game, a0);
}

GT_FUNCTION(0x0894BF58u, func_0894BF58, Word, (Game &game, Ptr<u8> a0)) {
    return func_0894BEFC(game, a0);
}

// func_0894BF60(this, x) -> func_089468C0(this, x), after func_08958324 on a local 0x20-byte block.
GT_FUNCTION(0x0894BF60u, func_0894BF60, Float, (Game &game, Ptr<Object_0894161C> self, float x)) {
    GT_FRAME(0x40u);
    (void)func_08958324(game, frame.at(0u));
    const float result = func_089468C0(game, self, x);
    return result;
}

// 0x0894BFA0: when the flag byte at 0x08CDE690 is 0, f0 = the float at +0xD0 times f12. Otherwise the table entry (a0 + 4 * the halfword at
// a0) gives a rational term over the float at +0xD0. v0 = that entry (or the flag's high half on the first path); v1 = the flag.
GT_FUNCTION(0x0894BFA0u, func_0894BFA0, Float, (Game &game, Ptr<Object_0894BFA0> a0, float f0)) {
    float answer_3 = 0.0f;
    float answer_2 = 0.0f;
    float answer = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    u32 kept_v1 = 0u;
    kept_v1 = u8_at(game, 0x08CDE690u);
    if (kept_v1 == 0u) {
        answer = a0->fD0;
        return hot::psp_mul(answer, f0);
    }
    const u32 entry = (static_cast<u32>(a0->f0.f0) << 2) + a0;
    answer_2 = std::bit_cast<float>(0x3DE38E3Au);
    kept_f2 = hot::psp_mul(f0, f0);
    kept_f1 = float_at(game, entry + 8u);
    kept_f3 = a0->fD0;
    kept_f1 = hot::psp_mul(kept_f1, kept_f1);
    answer_3 = hot::psp_mul(kept_f1, answer_2);
    kept_f2 = kept_f2 + answer_3;
    kept_f3 = hot::psp_mul(kept_f3, kept_f2);
    return kept_f3 / kept_f1;
}

} // namespace gt::game
