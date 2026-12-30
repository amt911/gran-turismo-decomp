// Functions from 0894C000 on, in address order.
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF2.hpp"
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

// func_0894C178 of the low halves of `x_word` and `y_word` as signed numbers, at most the float at +0xFC plus 1
GT_FUNCTION(0x0894C240u, func_0894C240, Float, (Game &game, Ptr<Object_0894BFA0> self, u32 x_word, u32 y_word, Ptr<float> output)) {
    const auto x = static_cast<u32>(static_cast<s32>(static_cast<s16>(x_word)));
    const auto y = static_cast<u32>(static_cast<s32>(static_cast<s16>(y_word)));
    float value;
    {
        GT_FRAME(0x10u);
        value = func_0894C178(game, self, x, y, output);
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
GT_FUNCTION(0x0894C460u, func_0894C460, Void, (Game &game, Ptr<Object_0894BFA0> out, Ptr<Object_0893C2C0> in, s32 count, u32 option)) {
    u32 answer = 0u;
    GT_FRAME(0x70u);
    const u32 scratch = frame.at(0u);
    put(game, frame.at(0x10u), option);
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
        const float first = static_cast<float>((static_cast<s32>(g_08CDE096))) / float_of(0xC2C80000u);
        const float second = static_cast<float>((static_cast<s32>(g_08CDE097))) / float_of(0x42C80000u);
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
    const float floor_factor = hot::psp_mul(factor, static_cast<float>((static_cast<s32>(g_08CDE095))) / float_of(0x42C80000u));  // f26
    func_08960A48(game, scratch, kind < 3u ? kind : 0u, g_08CDE094);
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
        const bool direct = g_08CDE690 != 0u;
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
        const u32 level = g_08CDE510;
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
// last = the signed halfword out[0xE + 2 * m ... ] (the last stored, out[0xE] itself when none), top = max(obj[0xCC] (halfword), last), s0 = the signed halfword out[0x10], out[0xC] = obj[0xCC]. When top < s0: out[0] = out[4] = 0.0f and out[8] = out[0xA] = 0. Otherwise for s = s0, s0 + 100, .. while s <= top: scaled_speed = (float)s * 0x3DD67750, g = func_0894BF60(obj, a2; f12 = scaled_speed), h = func_0894BFF4(obj; f12 = g, f13 = scaled_speed) / 9.8f (0x411CCCCD), w = ((float)s * h) / 0x44330CCD;
// when s equals the next stored halfword (out + 0x10 + 2 * j) out[0x40 + 4 * j] = w and out[0xA0 + 4 * j] = h (j counts the matches); when out[0xC] (unsigned) is not below s: the best h is kept (h > best: out[4] = h, out[0xA] = s) and the best w (w > best: out[0] = w, out[8] = s).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (n > 0) {`; `if (kept <= 0u || signed_of(sext16(half_u(rt, out + 0xEu + 2u * kept))) < signed_of(rounded)) {`; `if (top < start) {`; `if (static_cast<s32>(half_u(rt, out + 0xCu)) < start) continue;`
GT_FUNCTION(0x0894CA04u, func_0894CA04, Void, (Game &game, Ptr<Object_0894BFA0> obj, Ptr<Object_08948D04_1> out, u32 arg)) {
    GT_FRAME(0x50u);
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
        const float speed = static_cast<float>(start);
        const float scaled_speed = hot::psp_mul(speed, scale);
        const float g = func_0894BF60(game, address_of(obj->f0), scaled_speed);
        const float h = func_0894BFF4(game, obj, g, scaled_speed) / gravity;
        const float w = hot::psp_mul(speed, h) / divisor;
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
    g_08CF2F08 = 1u;
    return 0x08CF0000u;
}

GT_FUNCTION(0x0894CCACu, func_0894CCAC, Void, (Game &game)) {
    g_08CF2F08 = 0u;
}

GT_FUNCTION(0x0894CCB8u, func_0894CCB8, Word, (Game &game)) {
    return g_08CF2F08;
}

// func_0894CCC4(this): vtable 0x08CC6818, members cleared, func_0895E63C(this + 0x64), func_08946698(this + 0xE0), byte
// +0xC = 1, +0xDC = +0x8 = +0x20 = 0.
GT_FUNCTION(0x0894CCC4u, func_0894CCC4, Void, (Game &game, Ptr<World> self)) {
    self->f0 = methods_08CC6818;
    for (const u32 offset : {4u, 16u, 20u, 24u, 28u}) put(game, self + offset, 0u);
    {
        GT_FRAME(0x10u);
        (void)func_0895E63C(game, address_of(self->f64));
        (void)func_08946698(game, address_of(self->fE0.f0));
    }
    self->fC = 1u;
    self->fDC = 0u;
    self->f8 = 0u;
    self->f20 = 0u;
}

// Class_08CC6818_destroy_and_free(this): this[0] = 0x08CC6818 (also when this[1] is null); a set this[1] calls func_0894CE2C(this); then operator delete(this) (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): this[1] set (the routes see only null: the call func_0894CE2C(this) is checked against the asm only; the store of this[0] sits in the delay slot of the beqz so it happens either way).
GT_FUNCTION(0x0894CEB8u, Class_08CC6818_destroy_and_free, Void, (Game &game, Ptr<World> self)) {
    const Ptr<Object_08BDFFB0> member = self->f4;
    self->f0 = methods_08CC6818;
    if (member != 0u) {
        GT_FRAME(0x10u);
        func_0894CE2C(game, pointer_cast<Object_0894CE2C>(self));
    }
    operator_delete(game, self);
}

// func_0894CF40(this, i) -> &this->array4[i] (stride 0x2100); func_088C50C4: stride 0x40.
GT_FUNCTION(0x0894CF40u, func_0894CF40, Word, (Game &game, Ptr<World> self, u32 index)) {
    return self->f4 + index * 0x2100u;
}

GT_FUNCTION(0x0894CF58u, func_0894CF58, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0894CF40(game, self, index) + 12u;
}

GT_FUNCTION(0x0894CF78u, func_0894CF78, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0894CF40(game, self, index) + 0x14ACu;
}

GT_FUNCTION(0x0894CF98u, func_0894CF98, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0894CF40(game, self, index) + 0x14E0u;
}

// func_0894CFB8(this, i) -> &this->array4[i] + 0x14E0.
GT_FUNCTION(0x0894CFB8u, func_0894CFB8, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0894CF40(game, self, index) + 0x14E0u;
}

// func_0894CFD8 / func_0894CF98(...) -> func_0894CF40(...) + 0x1F50 / + 0x14E0.
GT_FUNCTION(0x0894CFD8u, func_0894CFD8, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0894CF40(game, self, index) + 0x1F50u;
}

// func_0894CFF8(this, i) -> &this->array4[i] + 0x2010 (func_0894CF40 + 0x2010).
GT_FUNCTION(0x0894CFF8u, func_0894CFF8, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0894CF40(game, self, index) + 0x2010u;
}

// func_0894D018(this, i) -> &this->array4[i] + 0x2000.
GT_FUNCTION(0x0894D018u, func_0894D018, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0894CF40(game, self, index) + 0x2000u;
}

GT_FUNCTION(0x0894D038u, func_0894D038, Void, (Game &game, Ptr<World> self, u32 value)) {
    self->fC = value;
}

// Readers: func_0894D040 (the byte at +0xC), func_0892B968 (the object at +0x260, plus 0x90),
// func_08AF2B64 (the float at +0x50 of *this), func_08ACF14C (the constant 0x3FE1E1E2, 1.7647...).
GT_FUNCTION(0x0894D040u, func_0894D040, Word, (Game &game, Ptr<World> group)) {
    return group->fC;
}

GT_FUNCTION(0x0894D048u, func_0894D048, Word, (Game &game, Ptr<World> self)) {
    return self->fDC;
}

// func_0894D050(this) -> 1 for mode 2, 2 for mode 3, 0 otherwise (the mode at +0xDC).
GT_FUNCTION(0x0894D050u, func_0894D050, Word, (Game &game, Ptr<World> world)) {
    const u32 mode = world->fDC;
    return mode == 2u ? 1u : mode == 3u ? 2u : 0u;
}

GT_FUNCTION(0x0894D074u, func_0894D074, Word, (Game &game, Ptr<World> world)) {
    return world->fDC == 1u ? 1u : 0u;
}

// func_08915D8C with other constants:
GT_FUNCTION(0x0894D084u, func_0894D084, Word, (Game &game, Ptr<Object_0894D084> self)) {
    return self->fDC == 3u ? 1u : 0u;
}

// func_0894D1EC(world, i) -> whether i is a valid car slot: then its +0x8 = 0 and +0x4 = 1.
GT_FUNCTION(0x0894D1ECu, func_0894D1EC, Void, (Game &game, Ptr<World> world, u32 i)) {
    if (!(static_cast<s32>(i) < static_cast<s32>(world->f8))) return;
    GT_FRAME(0x10u);
    Ptr<Object_08BDFFB0>(func_0894CF40(game, world, i))->f8 = 0u;
    Ptr<Object_08BDFFB0>(func_0894CF40(game, world, i))->f4 = 1u;
}

// func_0894D24C(world, i) -> whether car i exists and is live (func_0894CF40's +0x4): then it is marked
// (+0x8 = 0) and func_08958D48 / func_08959EE4(world, i) run.
GT_FUNCTION(0x0894D24Cu, func_0894D24C, Void, (Game &game, Ptr<World> world, u32 i)) {
    if (!(static_cast<s32>(i) < static_cast<s32>(world->f8))) return;
    GT_FRAME(0x10u);
    const Ptr<Object_08BDFFB0> slot = func_0894CF40(game, world, i);
    if (slot->f4 == 0u) return;
    slot->f8 = 0u;
    (void)func_08958D48(game, world, i);
    (void)func_08959EE4(game, world, i);
}

// func_0894D5A0(world, i) -> whether car i exists and is live (func_0894CF40's +0x4); then marks it (+0x8 = 1).
GT_FUNCTION(0x0894D5A0u, func_0894D5A0, Void, (Game &game, Ptr<World> world, u32 index)) {
    const auto i = static_cast<s32>(index);
    if (!(i < static_cast<s32>(world->f8))) return;
    GT_FRAME(0x10u);
    const Ptr<Object_08BDFFB0> slot = func_0894CF40(game, world, index);
    if (slot->f4 == 0u) return;
    slot->f8 = 1u;
}

// 0x0894D5F0: with index not below a0's word at +8 the function returns 0; otherwise 0x0894CF40(a0, index) picks an entry
// and the function returns 1 after clearing the entry's word at +8 — or 0 without clearing it when that entry's word
// at +4 is 0.
GT_FUNCTION(0x0894D5F0u, func_0894D5F0, Void, (Game &game, Ptr<World> object, u32 index)) {
    GT_FRAME(0x10u);
    if (!(static_cast<s32>(index) < static_cast<s32>(object->f8))) {
        return;
    }
    const Ptr<Object_08BDFFB0> entry = func_0894CF40(game, object, index);
    if (entry->f4 == 0u) {
        return;
    }
    entry->f8 = 0u;
}

GT_FUNCTION(0x0894D6C0u, func_0894D6C0, Void, (Game &game)) {
    func_089596A8(game);
}

// Constants and plain readers: func_0894D6C8 (2448), func_088F8A9C (8), func_088FE2A4 (the byte at
// +0x8), hModuleVariable_the_class (the word at kGlobalF428), race_parameter::delay_start_second(this, i) (the signed byte at +0x58 + i
// of *this), func_08ACCC60 (whether the int at +0x32C is positive).
GT_FUNCTION(0x0894D6C8u, func_0894D6C8, Word, (Game &)) {
    return 2448u;
}

// func_0894DB6C(a0, a1, dest = a2): four turns i = 0..3: s = func_0894CF40(a0, a1) + 0x1E70 + 0x38 * i, d = func_0894CF98(a0, a1) + 0x7C0 + 0x30 * i; the three words at s go to d, the 0x20 bytes at s + 0xC to d + 0xC (two turns of four words) and the word at s + 0x2C to d + 0x2C.
// Then 0x990 bytes from func_0894CF98(a0, a1) go to dest in 16-byte turns (four loads, then four stores; swl/swr stores, i.e. byte-exact unaligned ones, when source or dest is not word aligned). v0 = the first word of the last 16-byte block read.
// Branches the routes do not take (checked against the asm by hand): the unaligned arm of the final copy (swl/swr stores).
GT_FUNCTION(0x0894DB6Cu, func_0894DB6C, Void, (Game &game, Ptr<World> owner, u32 key, Ptr<Object_088A220C_2> dest)) {
    GT_FRAME(0x30u);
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
    GT_FRAME(0x70u);
    const auto count = [&] { return static_cast<s32>(world->f8); };
    const auto live = [&](u32 index) {
        return Ptr<Object_08BDFFB0>(func_0894CF40(game, world, index))->f8 != 0u;
    };
    const auto car_of = [&](u32 index) { return func_0894CFF8(game, world, index); };
    const auto vcall = [&](u32 object, u32 slot, std::initializer_list<u32> arguments) {
        return call_virtual(game, object, slot, arguments);
    };
    GT_LOCAL(Object_08948AE4, input, 0x20u);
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
        func_08948AE4(game, &input);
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
            func_08952B68(game, car, &input.f0[0]);
        } else {
            const u32 mode = vcall(controller, 8u, {controller, index}).v0;
            if (mode == 0u) {
                if (constants->f3 == 4) {
                    func_089525A0(game, car);
                } else {
                    vcall(world->f10, 0xCu, {world->f10, index, address_of(input)});
                    func_08948B78(game, address_of(input));
                    vcall(world->f10, 0x10u, {world->f10, index, frame.at(4u)});
                    gear_request();
                    func_08952B68(game, car, &input.f0[0]);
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
    GT_FRAME(0x10u);
    self->f0 = methods_08CC6818;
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
    const Ptr<Object_0894E678_base> base = pointer_cast<Object_0894E678_base>(&g_08CDE508);
    const Ptr<Object_0894E678_state> state = &g_08CF2F0C;
    u32 selected = base->f139;
    state->f0 = selected;
    state->f4 = base->f13A;
    Ptr<float> out = table_08CF2F14;
    for (u32 entry = pointer_cast<Object_08BDFFB0>(data_08CDE643); entry != data_08CDE645; ++entry) {
        const u32 last = *Ptr<u8>{entry};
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
    return g_08CF2F0C->f0;
}

// Float of a table entry.
GT_FUNCTION(0x0894E720u, func_0894E720, Float, (Game &game, u32 index)) {
    return float_at(game, &g_08CF2F0C + (index << 2) + 0x8u);
}

// 0x0894F0AC (a0 = this, f12 = value): the value is scaled, clamped to [-top, top] (top = *(body+0x78)), 0x089567C0 runs on
// this, the clamped value is stored at list+0x520 (list = *(this+8)), and the tail call 0x0894E9C0 takes this.
GT_FUNCTION(0x0894F0ACu, func_0894F0AC, Void, (Game &game, Ptr<Car> self, float angle_degrees)) {
    const float scale = std::bit_cast<float>(0x3C8EFA35u);
    float value = hot::psp_mul(angle_degrees, scale);
    {
        GT_FRAME(0x20u);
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
    GT_FRAME(0x10u);
    Ptr<u32> slot = pointer_cast<u32>(table_08CF2F2C);
    for (u32 n = 50u; n != 0u; n -= 5u, ++slot) {
        const float result = func_0894F130(game, n);
        *slot = std::bit_cast<u32>(result);
    }
}

// func_0894F438(): the settings table (0x08CDE508) bytes 0x1B8-0x1C3 into 0x08CF2F54: +0, +0xC, +0x18, +0x24 = bytes 0x1B8, 0x1BB, 0x1BE, 0x1C1 as words; +4, +8, +0x10, +0x14, +0x1C, +0x20, +0x28, +0x2C =
// bytes 0x1B9, 0x1BA, 0x1BC, 0x1BD, 0x1BF, 0x1C0, 0x1C2, 0x1C3 divided by 100.0f. v0 = 0x08CF2F54.
// Branches the routes do not take: none (a straight line).
GT_FUNCTION(0x0894F438u, func_0894F438, Void, (Game &game)) {
    constexpr Ptr<Object_0894F438_table> table = pointer_cast<Object_0894F438_table>(&g_08CDE508);
    constexpr Ptr<Object_0894F438_target> target = &g_08CF2F54;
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
    GT_FRAME(0x50u);
    GT_LOCAL(float[2], sp, 0u);
    const Ptr<CarState> state = self->state;
    const Ptr<CarRecord> record = self->record;
    constexpr u32 kTable = &g_08CDE508;
    bits(sp[0]) = 0u;
    bits(sp[1]) = 0u;
    const s32 mode = state->f3;
    const bool alternate = mode == 2 || state->fE != 0u;
    do {
        if (state->speed <= 0.0f) break;
        float sum = 0.0f;
        for (u32 i = 0; i < 4u; ++i) {
            const Ptr<Object_0894F6C8_entry> entry = func_08955300(game, self, i);
            const u32 kind = entry->fE9;
            const Ptr<float> value = func_0894268C(game, record, i, kind);
            sum = sum + *value;
        }
        if (func_0895B744(game, self, &sp[0], &sp[1]) != 0u) break;
        bool split_single_value;
        if (!alternate) split_single_value = u8_at(game, kTable + 0x1ACu) != 0u || record->f270.f0 == 0xBu;
        else split_single_value = u8_at(game, kTable + 0x1ADu) != 0u;
        if (split_single_value) {
            const float combined = state->f564;
            if (1.0f < combined) {
                const float above_one = combined - 1.0f;
                sp[1] = above_one;
                if (1.0f < above_one) sp[1] = 1.0f;
            } else {
                sp[0] = 1.0f - combined;
            }
            break;
        }
        float input = state->f520;
        float measured = state->f6F8;
        float correction = state->f6E0;
        if (0.0f <= hot::psp_mul(input, measured)) {
            if (input < 0.0f) {
                input = -input;
                measured = -measured;
                correction = -correction;
            }
            const float speed = state->speed;
            const float scale = func_08B49CC8(game, input);
            const float expected = hot::psp_mul(speed, scale) / record->wheel_base;
            if (0.0f < expected) {
                float magnitude_6B8 = state->f6B8;
                if (magnitude_6B8 < 0.0f) magnitude_6B8 = -magnitude_6B8;
                const float ratio_to_sum = magnitude_6B8 / sum;
                if (float_of(0x3E4CCCCDu) < ratio_to_sum) {
                    if (0.0f < hot::psp_mul(measured, correction)) measured = measured + hot::psp_mul(correction, 0.5f);
                    if (measured < expected) sp[0] = 1.0f - measured / expected;
                }
            }
            if (!alternate) {
                if (func_0895541C(game, self) != 0u && u8_at(game, kTable + 0x180u) != 0u) {
                    const float scaled = hot::psp_mul(sp[0], g_08CF2F8C);
                    sp[0] = scaled;
                    if (1.0f < scaled) sp[0] = 1.0f;
                }
            }
        }
        const float forward = state->speed;
        const float side = state->f6C8;
        const float side_squared = hot::psp_mul(side, side);
        const float magnitude = func_08B49D7C(game, hot::psp_mul(forward, forward) + side_squared);
        if (magnitude < float_of(0x40DE38E4u)) break;
        if (alternate) {
            const float value_6F8 = state->f6F8;
            float load = state->f6B8;
            float turn = hot::psp_mul(magnitude, value_6F8);
            const float product = hot::psp_mul(turn, load);
            if (0.0f <= product) break;
            if (turn < 0.0f) turn = -turn;
            if (load < 0.0f) load = -load;
            const float difference = turn - load;
            float doubled = 0.0f;
            if (!(difference < 0.0f)) doubled = difference + difference;
            sp[1] = doubled / sum;
            break;
        }
        for (u32 i = 2; i < 4u; ++i) {
            const Ptr<Object_0894F6C8_entry_v2> entry = func_08955300(game, self, i);
            float absolute = entry->f24;
            if (absolute < 0.0f) absolute = -absolute;
            if (sp[1] < absolute) sp[1] = absolute;
        }
        float blend = hot::psp_mul(magnitude, float_of(0x3C9374BCu));
        if (1.0f < blend) blend = 1.0f;
        const float radians_per_degree = float_of(0x3C8EFA35u);
        const float peak = sp[1];
        // the threshold and the gain are linear interpolations by `blend` between two table bytes
        const float threshold_start = hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, (kTable + 0x129u)))), radians_per_degree);
        const float threshold_end = hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, (kTable + 0x12Au)))), radians_per_degree);
        const float threshold = threshold_start + hot::psp_mul(blend, threshold_end - threshold_start);
        if (!(threshold <= peak)) break;
        const float excess = peak - threshold;
        const float tenth = float_of(0x3DCCCCCDu);
        const float gain_start = hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, (kTable + 0x12Bu)))), tenth);
        const float gain_end = hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, (kTable + 0x12Cu)))), tenth);
        const float range = float_of(0x3FC90FDBu) - threshold;  // from the threshold to half pi
        const float gain = gain_start + hot::psp_mul(blend, gain_end - gain_start);
        sp[1] = hot::psp_mul(gain, excess) / range;
        const u32 busy = func_0895541C(game, self);
        float second = sp[1];
        if (busy != 0u && u8_at(game, kTable + 0x181u) != 0u) {
            second = hot::psp_mul(second, g_08CF2F88);
            sp[1] = second;
        }
        if (1.0f < second) sp[1] = 1.0f;
    } while (false);
    // The end section: smooth the outputs into the 0x550 / 0x558 pairs.
    const float step = func_0895549C(game, self);
    if (u8_at(game, kTable + 0x182u) != 0u) {
        const float position = state->f550;
        float velocity = state->f554;
        const float pull = hot::psp_mul(sp[0] - position, float_of(0x43FA0000u)) + hot::psp_mul(velocity, float_of(0xC1A00000u));
        velocity = velocity + hot::psp_mul(step, pull);
        state->f554 = velocity;
        sp[0] = position + hot::psp_mul(step, velocity);
    }
    if (u8_at(game, kTable + 0x183u) != 0u) {
        const float position = state->f558;
        float velocity = state->f55C;
        const float pull = hot::psp_mul(sp[1] - position, float_of(0x43FA0000u)) + hot::psp_mul(velocity, float_of(0xC1A00000u));
        velocity = velocity + hot::psp_mul(step, pull);
        state->f55C = velocity;
        sp[1] = position + hot::psp_mul(step, velocity);
    }
    bits(state->f550) = bits(sp[0]);
    state->f731 = 0u;
    bits(state->f558) = bits(sp[1]);
    state->f730 = 0u;
    func_0894FCA8(game, self);
    const s32 end_mode = state->f3;
    bool finish_with_0894F63C = false; // true: 0x0894F63C, false: 0x0894F5D0
    if (end_mode == 0) {
        finish_with_0894F63C = state->fE != 0u && state->fD == 0u;
    } else if (end_mode == 2) {
        finish_with_0894F63C = true;
    } else {
        return;
    }
    if (finish_with_0894F63C) {
        func_0894F63C(game, self);
        state->f730 = 0u;
        state->f731 = 0u;
    } else {
        func_0894F5D0(game, self);
    }
}

} // namespace gt::game
