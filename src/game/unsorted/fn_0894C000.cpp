// Functions from 0894C000 on, in address order.
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x0894C240u, func_0894C240, Float, (Game &game, Ptr<Object_0894BFA0> self, u32 a1, u32 a2, Ptr<float> a3)) {
    const auto x = static_cast<u32>(static_cast<s32>(static_cast<s16>(a1)));
    const auto y = static_cast<u32>(static_cast<s32>(static_cast<s16>(a2)));
    float value;
    {
        Frame frame(game, 0x10u);
        value = func_0894C178(game, self, x, y, a3);
    }
    const float limit = self->fFC + 1.0f;
    if (limit < value) value = limit;
    return value;
}

// 0x0894C460 (a0 = output record, a1 = input record, a2 = a count, a3 = passed on to 0x0894C294). The input's byte at +0xBF is the
// number of points n. The output gets: the halves at +0xCE / +0xCC (10x and 100x of input bytes/halves), the n floats at +0xC (input
// bytes at +0xC0 times 100 * 0.0262), the n floats at +0x6C (a curve from 0x08960BE8 or a ramp, times the +0xD8 halves and 9.8),
// then 0x08946734 / 0x0894C294 run, the +0x6C floats are scaled by the ratio of 0x0894C240 and 0x0894C178 and the +0xDC / +0xE0 floats
// come from the count. The input's half at +0xD8 + 2(n - 1) is filled from +0xD4 + 2n when it is 0.
GT_FUNCTION(0x0894C460u, func_0894C460, Void, (Game &game, Ptr<Object_0894BFA0> out, Ptr<Object_0893C2C0> in, s32 count, u32 saved_a3)) {
    u32 answer = 0u;
    Frame frame(game, 0x70u);
    const u32 scratch = frame.at(0u);
    put(game, frame.at(0x10u), saved_a3);
    s32 wide = in->f120;
    if (wide == 0) wide = static_cast<s32>(in->fBC);
    out->fCE = static_cast<u16>(wide * 10);
    u32 tens = in->fBD;
    if (tens == 0u) tens = u8_at(game, in + 0xBFu + in->fBF);
    out->fCC = static_cast<u16>(tens * 100u);
    {
        const s32 floor_value = static_cast<s32>(in->fBE * 100u + 0xC8u);
        if (static_cast<s32>(out->fCC) < floor_value) out->fCC = static_cast<u16>(floor_value);
    }
    const s32 points = static_cast<s32>(in->fBF);
    const Ptr<s16> last_half = address_of(in->fD8[points - 1]);
    if (*last_half == 0) *last_half = static_cast<u16>(in->fD4[points]);
    for (s32 i = 0; i < points; ++i)
        out->fC[i] = hot::psp_mul(static_cast<float>((static_cast<s32>(in->fC0[i] * 100u))), float_of(0x3DD67750u));
    const s32 mode = static_cast<s8>(in->fB);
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
        if (in->f10C != 0u) scale_a = hot::psp_mul(static_cast<float>((static_cast<s32>(in->f10C))), float_of(0x3C23D70Au));
        scale_b = float_of(0x3F800000u);
        if (in->f10A != 0u) scale_b = hot::psp_mul(static_cast<float>((static_cast<s32>(in->f10A))), float_of(0x3A83126Fu));
    }
    float last_point = float_at(game, out + 8u + 4u * static_cast<u32>(points));  // f23
    float factor = float_of(0x3C23D70Au);                                          // f24
    const float first_point = out->fC[0u];                          // f20
    if (in->f108 != 0u) {
        const float scaled = hot::psp_mul(static_cast<float>((static_cast<s32>(in->f108))), float_of(0x3A83126Fu));
        factor = hot::psp_mul(scaled, factor);
    }
    const u32 percent = in->f7;
    if (percent != 0u && percent != 0x64u) factor = hot::psp_mul(factor, static_cast<float>((static_cast<s32>(percent))) / float_of(0x42C80000u));
    const u32 kind = in->fC;
    const float floor_factor = hot::psp_mul(factor, static_cast<float>((static_cast<s32>(u8_at(game, 0x08CDE095u)))) / float_of(0x42C80000u));  // f26
    func_08960A48(game, scratch, kind < 3u ? kind : 0u, u8_at(game, 0x08CDE094u));
    if (points > 0) {
        last_point = last_point - first_point;
        scale_b = scale_b - scale_a;
        for (s32 i = 0; i < points; ++i) {
            float value;
            const float point = out->fC[i];
            if (mode != 0) {
                const float curve = func_08960BE8(game, scratch, 0u, (point - first_point) / last_point);
                value = hot::psp_mul(factor, scale_a + hot::psp_mul(curve, scale_b));
                if (value < floor_factor) value = floor_factor;
            } else {
                value = hot::psp_mul(factor, scale_a + hot::psp_mul(scale_b, point - first_point) / last_point);
            }
            s32 half = in->fD8[i];
            if (half < -1) half += 0x10000;
            out->f6C[i] = hot::psp_mul(value, hot::psp_mul(static_cast<float>(half), float_of(0x411CCCCDu)));
        }
    }
    func_08946734(game, address_of(out->f0), in->fBF, address_of(out->fC[0u]), address_of(out->f6C[0u]));
    {
        float rate = hot::psp_mul(static_cast<float>((static_cast<s32>(in->fBA))), float_of(0x3DCCCCCDu));
        rate = hot::psp_mul(rate, float_of(0x411CCCCDu));
        const float divisor = float_at(game, out + 8u + 4u * in->fBF);
        const bool direct = u8_at(game, 0x08CDE508u + 0x188u) != 0u;
        out->fD0 = direct ? hot::psp_mul(rate, float_of(0x3F666666u)) : rate / divisor;
    }
    func_0894C294(game, in, out);
    if (out->f0.f0 > 0) {
        s32 done = 0;
        do {
            const s32 entry = static_cast<s16>(in->fC0[done] * 100u);
            float ratio = func_0894C240(game, out, static_cast<u32>(entry), static_cast<u32>(entry), scratch);
            const float divisor = func_0894C178(game, out, static_cast<u32>(entry), static_cast<u32>(entry), scratch);
            ratio = ratio / divisor;
            ++done;
            answer = done < out->f0.f0 ? 1u : 0u;
            out->f6C[done - 1] = hot::psp_mul(ratio, out->f6C[done - 1]);
        } while (answer != 0u);
    }
    out->fDB = 0u;
    out->fDC = 0.0f;
    if (count > 0) {
        out->fDB = 1u;
        const u32 level = u8_at(game, 0x08CDE508u + 8u);
        float swing = hot::psp_mul(static_cast<float>(count), float_of(0x411CCCCDu));
        swing = hot::psp_mul(swing, float_of(0x44330CCDu));
        swing = hot::psp_mul(swing, float_of(0x40C90FDBu));
        const float level_scaled = hot::psp_mul(static_cast<float>((static_cast<s32>(level))), float_of(0x3C23D70Au));
        swing = swing / float_of(0x42700000u);
        out->fE0 = level_scaled;
        const float denominator = hot::psp_mul(level_scaled, float_of(0xBF000000u)) + float_of(0x3F800000u);
        out->fDC = swing / denominator;
    }
}

// func_0894CA04(obj, out, a2): fills the record out. n = the signed halfword obj[0]; for the entries i < n: v = trunc(obj[4 * i + 0xC] * 60.0f / 6.28318548f) (0x42700000, 0x40C90FDB) rounded to the hundreds, ((v + 50) / 100) * 100 (the PSP's multiply-high division); it is stored as the next halfword out[0x10 + 2 * m] when m is 0 or the previous stored halfword is below it (m = the number stored so far); out[0xE] = m.
// last = the signed halfword out[0xE + 2 * m ... ] (the last stored, out[0xE] itself when none), top = max(obj[0xCC] (halfword), last), s0 = the signed halfword out[0x10], out[0xC] = obj[0xCC]. When top < s0: out[0] = out[4] = 0.0f and out[8] = out[0xA] = 0. Otherwise for s = s0, s0 + 100, .. while s <= top: f21 = (float)s * 0x3DD67750, g = func_0894BF60(obj, a2; f12 = f21), h = func_0894BFF4(obj; f12 = g, f13 = f21) / 9.8f (0x411CCCCD), w = ((float)s * h) / 0x44330CCD;
// when s equals the next stored halfword (out + 0x10 + 2 * j) out[0x40 + 4 * j] = w and out[0xA0 + 4 * j] = h (j counts the matches); when out[0xC] (unsigned) is not below s: the best h is kept (h > best: out[4] = h, out[0xA] = s) and the best w (w > best: out[0] = w, out[8] = s).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (n > 0) {`; `if (kept <= 0u || signed_of(sext16(half_u(rt, out + 0xEu + 2u * kept))) < signed_of(rounded)) {`; `if (top < start) {`; `if (static_cast<s32>(half_u(rt, out + 0xCu)) < start) continue;`
GT_FUNCTION(0x0894CA04u, func_0894CA04, Void, (Game &game, Ptr<Object_0894BFA0> obj, Ptr<Object_08948D04_1> out, u32 arg)) {
    const Frame original_frame(game, 0x50u);
    const s32 n = signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16(obj->f0.f0)))));
    u32 kept = 0u;
    if (n > 0) {
        const float sixty = std::bit_cast<float>(0x42700000u), two_pi = std::bit_cast<float>(0x40C90FDBu);
        for (s32 i = 0; i < n; ++i) {
            const float angle = hot::psp_mul(obj->fC[i], sixty) / two_pi;
            const u32 truncated = truncated_word(angle);
            const u32 biased = truncated + 0x32u;
            const s64 product = static_cast<s64>(signed_of(biased)) * static_cast<s64>(0x51EB851F);
            const s32 high = static_cast<s32>(product >> 32) >> 5;
            const s32 quotient = high - (signed_of(biased) >> 31);
            const u32 rounded = static_cast<u32>(quotient) * 100u;
            if (kept <= 0u || signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(out->fE[kept])))) < signed_of(rounded)) {
                out->fE[kept + 1u] = rounded;
                ++kept;
            }
        }
    }
    out->fE[0u] = kept;
    const u32 last = static_cast<u32>(static_cast<s32>(static_cast<s16>((out->fE[(kept - 1u) + 1u]))));
    const u32 limit = obj->fCC;
    s32 start = signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(out->fE[1u]))));
    const s32 top = std::max(signed_of(limit), signed_of(last));
    out->fC = limit;
    if (top < start) {
        out->f4 = 0.0f;
        out->f0 = 0.0f;
        out->f8 = 0u;
        out->fA = 0u;
        return;
    }
    float best_h = 0.0f, best_w = 0.0f;
    u32 best_h_at = 0u;
    u32 best_w_at = 0u;
    u32 write = out;
    Ptr<u16> match = address_of(out->fE[1u]);
    const float scale = std::bit_cast<float>(0x3DD67750u), gravity = std::bit_cast<float>(0x411CCCCDu), divisor = std::bit_cast<float>(0x44330CCDu);
    for (; !(top < start); start += 100) {
        const float f20 = static_cast<float>(start);
        const float f21 = hot::psp_mul(f20, scale);
        const float g = func_0894BF60(game, address_of(obj->f0), f21);
        const float h = func_0894BFF4(game, obj, g, f21) / gravity;
        const float w = hot::psp_mul(f20, h) / divisor;
        if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(*match)))) == start) {
            put_float(game, write + 0x40u, w);
            ++match;
            put_float(game, write + 0xA0u, h);
            write += 4u;
        }
        if (static_cast<s32>(out->fC) < start) continue;  // slt: a signed compare of the zero-extended halfword
        if (best_h < h) {
            best_h = h;
            best_h_at = static_cast<u32>(start);
        }
        if (best_w < w) {
            best_w = w;
            best_w_at = static_cast<u32>(start);
        }
    }
    out->fA = best_h_at;
    out->f0 = best_w;
    out->f8 = best_w_at;
    out->f4 = best_h;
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
GT_FUNCTION(0x0894CCC4u, func_0894CCC4, Void, (Game &game, Ptr<World> self)) {
    self->f0 = 0x08CC6818u;
    for (const u32 offset : {4u, 16u, 20u, 24u, 28u}) put(game, self + offset, 0u);
    {
        Frame frame(game, 0x10u);
        (void)func_0895E63C(game, address_of(self->f64));
        (void)func_08946698(game, address_of(self->fE0.f0));
    }
    self->fC = 1u;
    self->fDC = 0u;
    self->f8 = 0u;
    self->f20 = 0u;
}

// func_0894CEB8(this): this[0] = 0x08CC6818 (also when this[1] is null); a set this[1] calls func_0894CE2C(this); then operator delete(this) (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): this[1] set (the routes see only null: the call func_0894CE2C(this) is checked against the asm only; the store of this[0] sits in the delay slot of the beqz so it happens either way).
GT_FUNCTION(0x0894CEB8u, func_0894CEB8, Void, (Game &game, Ptr<World> self)) {
    const Ptr<Object_08BDFFB0> member = self->f4;
    self->f0 = 0x08CC6818u;
    if (member != 0u) {
        Frame frame(game, 0x10u);
        func_0894CE2C(game, pointer_cast<Object_0894CE2C>(self));
    }
    func_08B64654(game, self);
}

// func_0894CF40(this, i) -> &this->array4[i] (stride 0x2100); func_088C50C4: stride 0x40.
GT_FUNCTION(0x0894CF40u, func_0894CF40, Word, (Game &game, Ptr<World> a0, u32 a1)) {
    return a0->f4 + a1 * 0x2100u;
}

GT_FUNCTION(0x0894CF58u, func_0894CF58, Word, (Game &game, Ptr<World> a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 12u;
}

GT_FUNCTION(0x0894CF78u, func_0894CF78, Word, (Game &game, Ptr<World> a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 0x14ACu;
}

GT_FUNCTION(0x0894CF98u, func_0894CF98, Word, (Game &game, Ptr<World> a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 0x14E0u;
}

// func_0894CFB8(this, i) -> &this->array4[i] + 0x14E0.
GT_FUNCTION(0x0894CFB8u, func_0894CFB8, Word, (Game &game, Ptr<World> a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 0x14E0u;
}

// func_0894CFD8 / func_0894CF98(...) -> func_0894CF40(...) + 0x1F50 / + 0x14E0.
GT_FUNCTION(0x0894CFD8u, func_0894CFD8, Word, (Game &game, Ptr<World> a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 0x1F50u;
}

// func_0894CFF8(this, i) -> &this->array4[i] + 0x2010 (func_0894CF40 + 0x2010).
GT_FUNCTION(0x0894CFF8u, func_0894CFF8, Word, (Game &game, Ptr<World> a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 0x2010u;
}

// func_0894D018(this, i) -> &this->array4[i] + 0x2000.
GT_FUNCTION(0x0894D018u, func_0894D018, Word, (Game &game, Ptr<World> a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 0x2000u;
}

GT_FUNCTION(0x0894D038u, func_0894D038, Void, (Game &game, Ptr<World> self, u32 value)) {
    self->fC = value;
}

// Readers: func_0894D040 (the byte at +0xC), func_0892B968 (the object at +0x260, plus 0x90),
// func_08AF2B64 (the float at +0x50 of *this), func_08ACF14C (the constant 0x3FE1E1E2, 1.7647...).
GT_FUNCTION(0x0894D040u, func_0894D040, Word, (Game &game, Ptr<World> a0)) {
    return a0->fC;
}

GT_FUNCTION(0x0894D048u, func_0894D048, Word, (Game &game, Ptr<World> self)) {
    return self->fDC;
}

// func_0894D050(this) -> 1 for mode 2, 2 for mode 3, 0 otherwise (the mode at +0xDC).
GT_FUNCTION(0x0894D050u, func_0894D050, Word, (Game &game, Ptr<World> a0)) {
    const u32 mode = a0->fDC;
    return mode == 2u ? 1u : mode == 3u ? 2u : 0u;
}

GT_FUNCTION(0x0894D074u, func_0894D074, Word, (Game &game, Ptr<World> a0)) {
    return a0->fDC == 1u ? 1u : 0u;
}

// func_08915D8C with other constants:
GT_FUNCTION(0x0894D084u, func_0894D084, Word, (Game &game, Ptr<Object_0894D084> a0)) {
    return a0->fDC == 3u ? 1u : 0u;
}

// func_0894D1EC(world, i) -> whether i is a valid car slot: then its +0x8 = 0 and +0x4 = 1.
GT_FUNCTION(0x0894D1ECu, func_0894D1EC, Void, (Game &game, Ptr<World> world, u32 i)) {
    if (!(static_cast<s32>(i) < static_cast<s32>(world->f8))) return;
    Frame frame(game, 0x10u);
    Ptr<Object_08BDFFB0>(func_0894CF40(game, world, i))->f8 = 0u;
    Ptr<Object_08BDFFB0>(func_0894CF40(game, world, i))->f4 = 1u;
}

// func_0894D24C(world, i) -> whether car i exists and is live (func_0894CF40's +0x4): then it is marked
// (+0x8 = 0) and func_08958D48 / func_08959EE4(world, i) run.
GT_FUNCTION(0x0894D24Cu, func_0894D24C, Void, (Game &game, Ptr<World> world, u32 i)) {
    if (!(static_cast<s32>(i) < static_cast<s32>(world->f8))) return;
    Frame frame(game, 0x10u);
    const Ptr<Object_08BDFFB0> slot = func_0894CF40(game, world, i);
    if (slot->f4 == 0u) return;
    slot->f8 = 0u;
    (void)func_08958D48(game, world, i);
    (void)func_08959EE4(game, world, i);
}

// func_0894D5A0(world, i) -> whether car i exists and is live (func_0894CF40's +0x4); then marks it (+0x8 = 1).
GT_FUNCTION(0x0894D5A0u, func_0894D5A0, Void, (Game &game, Ptr<World> world, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    if (!(i < static_cast<s32>(world->f8))) return;
    Frame frame(game, 0x10u);
    const Ptr<Object_08BDFFB0> slot = func_0894CF40(game, world, a1);
    if (slot->f4 == 0u) return;
    slot->f8 = 1u;
}

// 0x0894D5F0: with a1 not below a0's word at +8 the function returns 0; otherwise 0x0894CF40(a0, a1) picks an entry
// and the function returns 1 after clearing the entry's word at +8 — or 0 without clearing it when that entry's word
// at +4 is 0.
GT_FUNCTION(0x0894D5F0u, func_0894D5F0, Void, (Game &game, Ptr<World> object, u32 a1)) {
    Frame frame(game, 0x10u);
    if (!(static_cast<s32>(a1) < static_cast<s32>(object->f8))) {
        return;
    }
    const Ptr<Object_08BDFFB0> entry = func_0894CF40(game, object, a1);
    if (entry->f4 == 0u) {
        return;
    }
    entry->f8 = 0u;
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
GT_FUNCTION(0x0894DB6Cu, func_0894DB6C, Void, (Game &game, Ptr<World> owner, u32 key, Ptr<Object_088A220C_2> dest)) {
    const Frame original_frame(game, 0x30u);
    u32 step_a = 0x7C0u;
    u32 step_b = 0x1E70u;
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0894DB6C_source> source = func_0894CF40(game, owner, key) + step_b;
        const Ptr<Object_0894DB6C_target> target = func_0894CF98(game, owner, key) + step_a;
        target->f0 = source->f0;
        target->f4 = source->f4;
        target->f8 = source->f8;
        for (u32 offset = 0xCu; offset < 0x2Cu; offset += 0x10u) {
            const u32 w0 = word(game, source + offset);
            const u32 w1 = word(game, source + offset + 4u);
            const u32 w2 = word(game, source + offset + 8u);
            const u32 w3 = word(game, source + offset + 0xCu);
            put(game, target + offset, w0);
            put(game, target + offset + 4u, w1);
            put(game, target + offset + 8u, w2);
            put(game, target + offset + 0xCu, w3);
        }
        target->f2C = source->f2C;
        step_b += 0x38u;
        step_a += 0x30u;
    }
    const u32 source = func_0894CF98(game, owner, key);
    const bool unaligned = ((source | dest) & 3u) != 0u;
    for (u32 offset = 0u; offset < 0x990u; offset += 0x10u) {
        const u32 w0 = word(game, source + offset);
        const u32 w1 = word(game, source + offset + 4u);
        const u32 w2 = word(game, source + offset + 8u);
        const u32 w3 = word(game, source + offset + 0xCu);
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
GT_FUNCTION(0x0894DD9Cu, func_0894DD9C, Word, (Game &game, Ptr<World> world)) {
    Frame frame(game, 0x70u);
    const auto count = [&] { return static_cast<s32>(world->f8); };
    const auto live = [&](u32 index) {
        return Ptr<Object_08BDFFB0>(func_0894CF40(game, world, index))->f8 != 0u;
    };
    const auto car_of = [&](u32 index) { return func_0894CFF8(game, world, index); };
    const auto vcall = [&](u32 object, u32 slot, std::initializer_list<u32> arguments) {
        return call_virtual(game, object, slot, arguments);
    };
    const u32 input = frame.at(0x20u);
    s32 total = count();
    for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
        if (!live(index)) continue;
        const Ptr<Car> car = car_of(index);
        const Ptr<CarState> constants = car->state;
        func_08948184(game, car);
        constants->fD = 0u;
        const Ptr<Object_08898FF8> active = world->f10;
        if (active != 0u && vcall(active, 0x1Cu, {active, index}).v0 != 0u) {
            constants->fD = 1u;
        }
        func_08958AD8(game, car, constants->speed);
        func_08948AE4(game, input);
        for (u32 offset = 4u; offset < 0x20u; offset += 4u) put(game, frame.at(offset), 0u);
        put_float(game, frame.at(0x18u), 1.0f);
        const Ptr<Object_0894CFD8_result> drive = car->f14;
        drive->f8 = 1.0f;
        constants->fE = 0u;
        const Ptr<Object_08898FF8> controller = world->f10;
        const auto gear_request = [&] {
            vcall(world->f10, 0x24u, {world->f10, index, constants + 0x764u});
            put(game, frame.at(0u), 0u);
            const float limit = vcall(world->f10, 0x28u, {world->f10, index, frame.at(0u)}).f0;
            u32 gear = 0xFFFFFFFFu;
            if (limit < constants->speed) {
                const u32 selected = func_0895DD80(game, car, 1u, limit);
                gear = static_cast<u32>(static_cast<s32>(static_cast<s8>(selected)));
            }
            constants->f732 = gear;
            constants->f733 = word(game, frame.at(0u));
        };
        if (controller == 0u) {
            func_08952B68(game, car, input);
        } else {
            const u32 mode = vcall(controller, 8u, {controller, index}).v0;
            if (mode == 0u) {
                if (constants->f3 == 4) {
                    func_089525A0(game, car);
                } else {
                    vcall(world->f10, 0xCu, {world->f10, index, input});
                    func_08948B78(game, input);
                    vcall(world->f10, 0x10u, {world->f10, index, frame.at(4u)});
                    gear_request();
                    func_08952B68(game, car, input);
                }
            } else if (mode == 1u) {
                vcall(world->f10, 0x10u, {world->f10, index, frame.at(4u)});
                const float grip = float_at(game, frame.at(0x18u));
                if (constants->f3 == 0u) {
                    constants->fE = 1u;
                } else {
                    drive->f8 = grip;
                    if (grip == 0.0f) drive->f8 = 1.0f;
                }
                gear_request();
                func_08952A5C(game, car, frame.at(4u));
            } else if (mode == 2u) {
                func_089525A0(game, car);
            }
        }
        if (car->state->f3 != 4) {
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
    if (world->f20 != 0u) {
        func_089590A4(game, world);
        if (world->f20 != 0u) func_08958F20(game, world);
    }
    total = count();
    u32 walked = 0u;
    for (; static_cast<s32>(walked) < total; ++walked) {
        if (!live(walked)) continue;
        func_089596D4(game, world, walked);
        total = count();
    }
    Ptr<Object_088AF0F8> recorder = world->f18;
    if (recorder != 0u) {
        for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
            if (!live(index)) continue;
            const Ptr<Car> car = car_of(index);
            const Ptr<Object_0894DD9C_constants> constants = pointer_cast<Object_0894DD9C_constants>(car->state);
            const Ptr<Object_0894DD9C_record> record = vcall(recorder, 0x18u, {recorder, index}).v0;
            for (u32 k = 0u; k < 12u; k += 4u) {
                put_float(game, record + k, float_at(game, constants + 0x10u + k));
                put_float(game, record + 0xCu + k, float_at(game, constants + 0x6CCu + k));
            }
            record->f20 = constants->f704;
            record->f1C = constants->f700;
            record->f18 = constants->f6FC;
            record->f2C = constants->f6F8;
            record->f28 = constants->f6F4;
            record->f24 = constants->f6F0;
            record->f30 = constants->f690;
            record->f34 = constants->f694;
            record->f38 = func_0895549C(game, car);
            total = count();
            recorder = world->f18;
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
                const Ptr<Object_0894DD9C_car> car = car_of(index);
                const Ptr<Object_0894DD9C_constants_v2> constants = car->f8;
                const Ptr<Object_088AF0F8> current = world->f18;
                const Ptr<Object_0894DD9C_record_v2> record = vcall(current, 0x18u, {current, index}).v0;
                for (u32 k = 0u; k < 12u; k += 4u) {
                    put_float(game, constants + 0x10u + k, float_at(game, record + k));
                    put_float(game, constants + 0x6CCu + k, float_at(game, record + 0xCu + k));
                }
                constants->f704 = record->f20;
                constants->f6F8 = record->f2C;
                if (func_0894CCB8(game) != 0u && func_089557AC(game, pointer_cast<Object_089557AC>(car)) != 0u &&
                    constants->f18 < constants->f48) {
                    constants->f6D4 = 0u;
                    constants->f18 = constants->f48 + std::bit_cast<float>(0x38D1B718u);
                }
                for (u32 field : {0x6F8u, 0x6F4u, 0x6F0u}) {
                    const float angle = float_at(game, constants + field);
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
            const Ptr<Car> car = car_of(index);
            const Ptr<Object_0894DD9C_constants_v3> constants = pointer_cast<Object_0894DD9C_constants_v3>(car->state);
            const float dt = func_0895549C(game, car);
            for (u32 k = 0u; k < 12u; k += 4u) {
                put_float(game, constants + 0x10u + k, float_at(game, constants + 0x10u + k) + psp_mul(dt, float_at(game, constants + 0x6CCu + k)));
            }
            constants->f704 += psp_mul(dt, constants->f6F8);
            total = count();
        }
    }
    if (total > 0) {
        for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
            if (!live(index)) continue;
            const Ptr<Car> car = car_of(index);
            if (car->record->f52 == 8u) func_08954B78(game, car);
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
                    const Ptr<Car> car = car_of(index);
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
        const Ptr<Car> car = car_of(index);
        func_0895EC4C(game, car);
        func_08960D4C(game, car);
        const Ptr<Object_08898FF8> controller = world->f10;
        if (controller != 0u) {
            const u32 output = controller->f0->f30;
            const Ptr<Object_08949AC4> state = func_08949AF4(game, car);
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
GT_FUNCTION(0x0894E614u, func_0894E614, Word, (Game &game, Ptr<World> self)) {
    Frame frame(game, 0x10u);
    self->f0 = 0x08CC6818u;
    self->f4 = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f1C = 0u;
    func_0895E63C(game, address_of(self->f64));
    func_08946698(game, address_of(self->fE0.f0));
    self->fC = 1u;
    self->fDC = 0u;
    self->f8 = 0u;
    self->f20 = 0u;
    return 1u;
}

// 0x0894E678: copies the bytes at 0x08CDE641 and 0x08CDE642 into 0x08CF2F0C and 0x08CF2F10, then, over the two 3-byte
// entries at 0x08CDE643, writes three floats per 4 bytes at 0x08CF2F14 (r * 0.0017453292, g * 10.0, b) and clears the first
// word when a zero byte is met; that word goes back to 0x08CF2F0C and v0 keeps the last byte read.
GT_FUNCTION(0x0894E678u, func_0894E678, Void, (Game &game)) {
    const Ptr<Object_0894E678_base> base = 0x08CDE508u;
    const Ptr<Object_0894E678_state> state = 0x08CF2F0Cu;
    u32 selected = base->f139;
    state->f0 = selected;
    state->f4 = base->f13A;
    Ptr<float> out = 0x08CF2F14u;
    u32 last = 0u;
    for (u32 entry = 0x08CDE643u; entry != 0x08CDE645u; ++entry) {
        last = *Ptr<u8>{entry};
        const u32 green = Ptr<u8>{entry}[2u];
        const u32 blue = Ptr<u8>{entry}[4u];
        if (last == 0u) selected = 0u;
        *out = static_cast<float>(static_cast<s32>(last)) * std::bit_cast<float>(0x3AE4C388u);
        out[4u] = static_cast<float>(static_cast<s32>(blue));
        out[2u] = static_cast<float>(static_cast<s32>(green)) * 10.0f;
        ++out;
    }
    state->f0 = selected;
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
GT_FUNCTION(0x0894F0ACu, func_0894F0AC, Void, (Game &game, Ptr<Car> self, float f0)) {
    const float scale = std::bit_cast<float>(0x3C8EFA35u);
    float value = hot::psp_mul(f0, scale);
    {
        Frame frame(game, 0x20u);
        const Ptr<CarRecord> body = self->record;
        const float top = body->f78;
        const float low = -top;
        const Ptr<CarState> list = self->state;
        if (value < low) {
            value = low;
        } else if (top < value) {
            value = top;
        }
        func_089567C0(game, self);
        list->f520 = value;
    }
    func_0894E9C0(game, self);
}

// func_0894F158(): the 10 floats from 0x08CF2F2C = func_0894F130(50), (45), ..., (5) (the float results).
GT_FUNCTION(0x0894F158u, func_0894F158, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    Ptr<u32> slot = 0x08CF2F2Cu;
    for (u32 n = 50u; n != 0u; n -= 5u, ++slot) {
        const float result = func_0894F130(game, n);
        *slot = std::bit_cast<u32>(result);
    }
}

// func_0894F438(): the settings table (0x08CDE508) bytes 0x1B8-0x1C3 into 0x08CF2F54: +0, +0xC, +0x18, +0x24 = bytes 0x1B8, 0x1BB, 0x1BE, 0x1C1 as words; +4, +8, +0x10, +0x14, +0x1C, +0x20, +0x28, +0x2C =
// bytes 0x1B9, 0x1BA, 0x1BC, 0x1BD, 0x1BF, 0x1C0, 0x1C2, 0x1C3 divided by 100.0f. v0 = 0x08CF2F54.
// Branches the routes do not take: none (a straight line).
GT_FUNCTION(0x0894F438u, func_0894F438, Void, (Game &game)) {
    constexpr Ptr<Object_0894F438_table> table = 0x08CDE508u;
    constexpr Ptr<Object_0894F438_target> target = 0x08CF2F54u;
    const float hundred = float_of(0x42C80000u);
    const u32 whole[4] = {u32(table->f1B8), table->f1BB, table->f1BE, table->f1C1};
    const u32 fraction_offsets[8] = {0x1B9u, 0x1BAu, 0x1BCu, 0x1BDu, 0x1BFu, 0x1C0u, 0x1C2u, 0x1C3u};
    const u32 fraction_targets[8] = {4u, 8u, 0x10u, 0x14u, 0x1Cu, 0x20u, 0x28u, 0x2Cu};
    float values[8];
    for (int i = 0; i < 8; ++i) values[i] = static_cast<float>(static_cast<s32>(u8_at(game, table + fraction_offsets[i]))) / hundred;
    target->f0 = whole[0];
    target->fC = whole[1];
    target->f18 = whole[2];
    target->f24 = whole[3];
    for (int i = 0; i < 8; ++i) put_float(game, target + fraction_targets[i], values[i]);
}

// 0x0894F6C8 (a0 = object): reads the state object (+8) and the other object (+0xC), asks 0x0895B744 for two
// outputs (sp+0, sp+4), derives them from the state's floats (a steering-like pair clamped to 0..1, smoothed
// below), then integrates both through the 0x550/0x554 and 0x558/0x55C pairs and calls the finishers.
GT_FUNCTION(0x0894F6C8u, func_0894F6C8, Void, (Game &game, Ptr<Car> self)) {
    Frame frame(game, 0x50u);
    const u32 sp = frame.at(0u);
    const Ptr<CarState> state = self->state;
    const Ptr<CarRecord> other = self->record;
    constexpr u32 kTable = 0x08CDE508u;
    put(game, sp, 0u);
    put(game, sp + 4u, 0u);
    const s32 mode = state->f3;
    const bool flag = mode == 2 || state->fE != 0u;
    do {
        if (state->speed <= 0.0f) break;
        float sum = 0.0f;
        for (u32 i = 0; i < 4u; ++i) {
            const Ptr<Object_0894F6C8_entry> entry = func_08955300(game, self, i);
            const u32 kind = entry->fE9;
            const Ptr<float> slot = func_0894268C(game, other, i, kind);
            sum = sum + *slot;
        }
        if (func_0895B744(game, self, sp, sp + 4u) != 0u) break;
        bool clamp_path;
        if (!flag) clamp_path = u8_at(game, kTable + 0x1ACu) != 0u || other->f270.f0 == 0xBu;
        else clamp_path = u8_at(game, kTable + 0x1ADu) != 0u;
        if (clamp_path) {
            const float value = state->f564;
            if (1.0f < value) {
                const float rest = value - 1.0f;
                put_float(game, sp + 4u, rest);
                if (1.0f < rest) put_float(game, sp + 4u, 1.0f);
            } else {
                put_float(game, sp, 1.0f - value);
            }
            break;
        }
        float f12 = state->f520;
        float f22 = state->f6F8;
        float f24 = state->f6E0;
        if (0.0f <= hot::psp_mul(f12, f22)) {
            if (f12 < 0.0f) {
                f12 = -f12;
                f22 = -f22;
                f24 = -f24;
            }
            float f20 = state->speed;
            const float scale = func_08B49CC8(game, f12);
            f20 = hot::psp_mul(f20, scale);
            f20 = f20 / other->wheel_base;
            if (0.0f < f20) {
                float f1 = state->f6B8;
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
        const float f0 = state->speed;
        float f12b = state->f6C8;
        f12b = hot::psp_mul(f12b, f12b);
        const float radius = func_08B49D7C(game, hot::psp_mul(f0, f0) + f12b);
        if (radius < float_of(0x40DE38E4u)) break;
        if (flag) {
            float f1 = state->f6F8;
            float f2 = state->f6B8;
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
            const Ptr<Object_0894F6C8_entry_v2> entry = func_08955300(game, self, i);
            float f0b = entry->f24;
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
        const float position = state->f550;
        float velocity = state->f554;
        float delta = float_at(game, sp) - position;
        delta = hot::psp_mul(delta, float_of(0x43FA0000u));
        delta = delta + hot::psp_mul(velocity, float_of(0xC1A00000u));
        delta = hot::psp_mul(step, delta);
        velocity = velocity + delta;
        state->f554 = velocity;
        put_float(game, sp, position + hot::psp_mul(step, velocity));
    }
    if (u8_at(game, kTable + 0x183u) != 0u) {
        const float position = state->f558;
        float velocity = state->f55C;
        float delta = float_at(game, sp + 4u) - position;
        delta = hot::psp_mul(delta, float_of(0x43FA0000u));
        delta = delta + hot::psp_mul(velocity, float_of(0xC1A00000u));
        delta = hot::psp_mul(step, delta);
        velocity = velocity + delta;
        state->f55C = velocity;
        put_float(game, sp + 4u, position + hot::psp_mul(step, velocity));
    }
    bits(state->f550) = word(game, sp);
    state->f731 = 0u;
    bits(state->f558) = word(game, sp + 4u);
    state->f730 = 0u;
    func_0894FCA8(game, self);
    const s32 tail_mode = state->f3;
    bool finish_b = false; // true: 0x0894F63C, false: 0x0894F5D0
    if (tail_mode == 0) {
        finish_b = state->fE != 0u && state->fD == 0u;
    } else if (tail_mode == 2) {
        finish_b = true;
    } else {
        return;
    }
    if (finish_b) {
        func_0894F63C(game, self);
        state->f730 = 0u;
        state->f731 = 0u;
    } else {
        func_0894F5D0(game, self);
    }
}

} // namespace gt::game
