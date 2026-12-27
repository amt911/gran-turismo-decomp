// Functions from 08944000 on, in address order.
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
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

GT_FUNCTION(0x08944378u, func_08944378, Word, (Game &game, Ptr<Object_088A6068_1> a0)) {
    return a0->f128 == 0x202u ? 1u : 0u;
}

// func_089443BC(u8 *a, u8 *b): both bytes stepped by func_08944388(byte, 5, 50, 5).
GT_FUNCTION(0x089443BCu, func_089443BC, Void, (Game &game, u32 a, u32 b)) {
    Frame frame(game, 0x10u);
    for (const u32 at : {a, b})
        put8(game, at, static_cast<u8>(static_cast<u8>((func_08944388(game, u8_at(game, at), 5u, 50u, 5u)))));
}

// func_08944418(this) -> when func_08944378 allows and the two levels +0x12C / +0x12D differ, func_08944388
// of +0x12A with them stepped (func_089443BC); else 0.
GT_FUNCTION(0x08944418u, func_08944418, Word, (Game &game, Ptr<Object_088A6068_1> self)) {
    Frame frame(game, 0x20u);
    if (func_08944378(game, self) == 0u) return 0u;
    const u32 second = self->f12D;
    const u32 first = self->f12C;
    if (second == first) return 0u;
    put8(game, frame.at(1u), static_cast<u8>(static_cast<u8>(second)));
    put8(game, frame.at(0u), static_cast<u8>(static_cast<u8>(first)));
    (void)func_089443BC(game, frame.at(0u), frame.at(1u));
    return func_08944388(game, self->f12A, u8_at(game, frame.at(0u)), u8_at(game, frame.at(1u)), 5u);
}

// func_08944484(this): the car's (+0x8) six balance bytes +0x540.. (16 cleared first) = the average of the
// two default tables 0x08CF2AF0 and 0x08CF2AE8.
GT_FUNCTION(0x08944484u, func_08944484, Void, (Game &game, Ptr<Car> a0)) {
    const Ptr<CarState> car = a0->state;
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
GT_FUNCTION(0x089444F8u, func_089444F8, Word, (Game &game, Ptr<Car> self, s32 a1, Ptr<u32> a2, Ptr<u32> a3)) {
    const Ptr<CarState> base = self->state;
    if (a1 <= 0 || a1 >= 7) {
        return 0xFFFFFFFFu;
    }
    const Ptr<Object_089444F8_i> i = static_cast<u32>(a1 - 1);
    if (i == 1u) {
        const Ptr<Object_0893EB08> record = address_of(self->record->f270);
        if (a2 != 0u) *a2 = record->f16;
        if (a3 != 0u) *a3 = record->f17;
    } else {
        if (a2 != 0u) *a2 = static_cast<u32>(s8_at(game, 0x08CF2AF0u + i));
        if (a3 != 0u) *a3 = static_cast<u32>(s8_at(game, 0x08CF2AE8u + i));
    }
    return static_cast<u32>(s8_at(game, i + base + 0x540u));
}

// func_08944588(this) -> 1 when this->ptr8's signed byte at +3 is 2 or its byte at +0xE is set,
// else whether func_089444F8(this, 4, 0, 0) is positive.
GT_FUNCTION(0x08944588u, func_08944588, Word, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> q = self->state;
    u32 result = 1u;
    if (q->f3 != 2 && q->fE == 0u) {
        Frame frame(game, 0x10u);
        result = static_cast<s32>(func_089444F8(game, self, 4u, 0u, 0u)) > 0 ? 1u : 0u;
    }
    return result;
}

// func_089446C0(this, x) -> x, or for a car not in mode 2 (+0x8's +0x3) nor flagged (+0xE) with kind-4
// parts (func_089445D8) the factor of the table at 0x08CF2AF8 for func_089444F8's count (0..10).
GT_FUNCTION(0x089446C0u, func_089446C0, Float, (Game &game, Ptr<Car> self, float result)) {
    const Ptr<CarState> state = self->state;
    if (state->f3 != 2 && state->fE == 0u) {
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
GT_FUNCTION(0x08944768u, func_08944768, Float, (Game &game, Ptr<Car> self, u32 braking, float x)) {
    const Ptr<CarState> record = self->state;
    if (record->f3 == 2) return x;
    if (record->fE != 0u) return x;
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

GT_FUNCTION(0x08945630u, func_08945630, Word, (Game &game, Ptr<Object_08945630> a0)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = a0->f20;
    kept_f0 = 0.0f;
    return kept_f1 == kept_f0 ? 0u : 1u;
}

// func_08945654(this): +0x570 = the float at +0x534, +0x574 = 0.
GT_FUNCTION(0x08945654u, func_08945654, Void, (Game &game, Ptr<CarState> a0)) {
    float kept_f0 = 0.0f;
    kept_f0 = a0->f534;
    a0->f574 = 0.0f;
    a0->f570 = kept_f0;
}

GT_FUNCTION(0x08945DB0u, func_08945DB0, Void, (Game &game, Ptr<Car> a0)) {
    float answer = 0.0f;
    {
        Frame frame(game, 0x20u);
        const Ptr<CarState> record = a0->state;
        float f20 = record->f714;
        {
            const float result = func_0895549C(game, a0);
            answer = result;
        }
        float f0 = hot::psp_mul(answer, std::bit_cast<float>(0x42DE38E4u));
        float f1 = record->f718;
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
        record->f718 = clamped;

        float f5 = record->f720;
        float f3 = record->f71C;
        const float rate = std::bit_cast<float>(0x3C88AB7Cu);
        f0 = record->f6B8 - f5;
        f0 = hot::psp_mul(f0, std::bit_cast<float>(0x43480000u));
        f0 = f0 + hot::psp_mul(f3, std::bit_cast<float>(0xC1A00000u));
        f0 = hot::psp_mul(f0, rate);
        f3 = f3 + f0;
        const float f4 = hot::psp_mul(f3, rate);
        record->f71C = f3;
        f5 = f5 + f4;
        record->f720 = f5;
    }
}

// Copies the eight words of the block at a1 (+0x00..+0x1C) to fields +0x4D0..+0x4EC of the block at word(a0 + 8), and clears
// its word at +0x72C. Returns the block in v0.
GT_FUNCTION(0x08945E80u, func_08945E80, Void, (Game &game, Ptr<Car> a0, Ptr<u32> source)) {
    const Ptr<CarState> target = a0->state;
    u32 words[8];
    for (unsigned i = 0; i < 8; ++i) words[i] = source[i];
    for (unsigned i = 0; i < 8; ++i) target->f4D0[i] = words[i];
    target->f72C = 0u;
}

GT_FUNCTION(0x08945ECCu, func_08945ECC, Word, (Game &game, Ptr<Car> a0)) {
    return a0->state + 0x4D0u;
}

GT_FUNCTION(0x08945ED8u, func_08945ED8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08945EE0u, func_08945EE0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08945EE8u, func_08945EE8, Void, (Game &game, Ptr<Car> a0)) {
    Ptr<CarState> answer = 0u;
    answer = a0->state;
    answer->f728 = 0u;
    answer->f724 = 0.0f;
}

// func_08945EF8(this, k) -> of this->+8's floats a = +0x724, b = +0x728: k 0 -> a - b, k 1 -> b, else a.
GT_FUNCTION(0x08945EF8u, func_08945EF8, Float, (Game &game, Ptr<Car> a0, u32 k)) {
    float kept_f1 = 0.0f;
    Ptr<CarState> kept_v1 = 0u;
    kept_v1 = a0->state;
    const Ptr<Object_08945EF8_object> object = pointer_cast<Object_08945EF8_object>(kept_v1);
    if (k == 0u) {
        kept_f1 = object->f728;
        return object->f724 - kept_f1;
    }
    return float_of(word(game, object + (k != 1u ? 0x724u : 0x728u)));
}

// func_08945F6C(self): reads the four parts func_08955300(self, i) (float +0xBC each, kept at sp+0..0xC); the body
// self+8 copies +0x10/+0x14 to +0x40/+0x44. Unless func_0894CCB8() and func_089557BC(self) are both non-zero, with
// a..d the four floats and s = limits(self+0xC)+0x20: x = a + (c - a)s, y = b + s(d - b), w = |+0x18 x func_08B499B8(body+0x6FC)|,
// h = |+0x1C x func_08B499B8(body+0x700)|; body+0x708 = func_08B4A430(((a+b) - (c+d)) x 0.5, w), +0x70C = func_08B4A430(x - y, h),
// +0x48 = (x + y) x 0.5. Otherwise body+0x48 = float +0xC of func_0893C780(self, 0). Ends in func_0893C3E4 over the body's fields.
GT_FUNCTION(0x08945F6Cu, func_08945F6C, Void, (Game &game, Ptr<Car> self)) {
    Frame frame(game, 0x60u);
    const Ptr<CarState> body = self->state;
    const Ptr<CarRecord> limits = self->record;
    float part[4];
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_08945F6C_entry> entry = func_08955300(game, self, i);
        part[i] = entry->fBC;
        put_float(game, frame.at(i * 4u), part[i]);
    }
    body->f40 = body->position[0u];
    body->f44 = body->position[1u];
    if (func_0894CCB8(game) != 0u && func_089557BC(game, self) != 0u) {
        const Ptr<Object_08945F6C_point> point = func_0893C780(game, self, 0u);
        body->f48 = point->fC;
    } else {
        const float scale = limits->f20[0u];
        const float across = hot::psp_mul(part[2] - part[0], scale);
        const float down = hot::psp_mul(scale, part[3] - part[1]);
        const float first_sum = part[0] + part[1];
        const float second_sum = part[2] + part[3];
        const float x = part[0] + across;
        const float y = part[1] + down;
        const float width_scale = limits->wheel_base;
        const float height_scale = limits->track;
        float width = hot::psp_mul(width_scale, func_08B499B8(game, body->euler[0u]));
        float height = hot::psp_mul(height_scale, func_08B499B8(game, body->euler[1u]));
        if (width < 0.0f) width = -width;
        if (height < 0.0f) height = -height;
        body->f708[0u] = std::bit_cast<u32>(func_08B4A430(game, hot::psp_mul(first_sum - second_sum, 0.5f), width));
        body->f70C = func_08B4A430(game, x - y, height);
        body->f48 = hot::psp_mul(x + y, 0.5f);
    }
    frame.close();
    func_0893C3E4(game, address_of(body->f4C), address_of(body->f58), address_of(body->f64), body + 0x708u, address_of(body->f70C), address_of(body->euler[2u]));
}

// func_08946598(this): the car state's (+0x8) steering geometry from the angles +0x6FC / +0x700 (func_08B498AC
// sine and cosine) — +0x6EC, +0x6E4 and +0x6E8 — skipped while the first cosine is near zero.
GT_FUNCTION(0x08946598u, func_08946598, Void, (Game &game, Ptr<Car> a0)) {
    const Ptr<CarState> state = a0->state;
    Frame frame(game, 0x20u);
    (void)func_08B498AC(game, frame.at(4u), frame.at(0u), state->euler[0u]);
    const float c0 = float_at(game, frame.at(0u));
    if (c0 < std::bit_cast<float>(0x3A83126Fu) && std::bit_cast<float>(0xBA83126Fu) < c0) return;
    (void)func_08B498AC(game, frame.at(12u), frame.at(8u), state->euler[1u]);
    const float inverse = 1.0f / float_at(game, frame.at(0u));
    const float a = state->f6F0, b = state->f6F8, offset = state->roll_rate;
    const float c1 = float_at(game, frame.at(8u)), s1 = float_at(game, frame.at(12u));
    state->f6EC = std::bit_cast<u32>(hot::psp_mul(inverse, hot::psp_mul(b, c1) - hot::psp_mul(a, s1)));
    state->f6E4 = hot::psp_mul(a, c1) + hot::psp_mul(b, s1);
    const float twist = hot::psp_mul(hot::psp_mul(b, c1) - hot::psp_mul(a, s1), float_at(game, frame.at(4u)));
    state->f6E8 = offset + hot::psp_mul(inverse, twist);
}

GT_FUNCTION(0x08946688u, func_08946688, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08946690u, func_08946690, Void, (Game &game, Ptr<u8> self)) {
    *self = 0u;
}

GT_FUNCTION(0x08946698u, func_08946698, Void, (Game &game, Ptr<u8> self)) {
    *self = 0u;
}

// func_089466A0(this, v, force): unless the byte +0x0 is set and force is 0: func_089571E0(this + 0x29C), func_0895FA54(this +
// 4, v or 0 for -1), and the byte +0x0 = 1.
GT_FUNCTION(0x089466A0u, func_089466A0, Void, (Game &game, Ptr<Object_089426C4_5> self, u32 a1, u32 a2)) {
    const u32 value = a1 == 0xFFFFFFFFu ? 0u : a1;
    if ((a2 & 255u) == 0u && self->f0 != 0u) return;
    Frame frame(game, 0x10u);
    (void)func_089571E0(game, address_of(self->f29C));
    (void)func_0895FA54(game, address_of(self->f4), value);
    self->f0 = 1u;
}

GT_FUNCTION(0x08946708u, func_08946708, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08946710u, func_08946710, Word, (Game &game, Ptr<u16> a0, u32 a1)) {
    *a0 = static_cast<u16>(a1);
    return 1u;
}

GT_FUNCTION(0x0894671Cu, func_0894671C, Word, (Game &game, Ptr<Object_0894161C> a0, Ptr<float> a1)) {
    a0->f4 = a1;
    return 1u;
}

GT_FUNCTION(0x08946728u, func_08946728, Word, (Game &game, Ptr<Object_0894161C> a0, Ptr<float> a1)) {
    a0->f8 = a1;
    return 1u;
}

// func_08946734(this, _, a, c) -> (0 < (func_08946710(this, ...) & func_0894671C(this, a))) & func_08946728(this, c); the bytes +0x3 and +0x2 are cleared.
GT_FUNCTION(0x08946734u, func_08946734, Word, (Game &game, Ptr<Object_0894161C> self, u32 a1, Ptr<float> a, Ptr<float> c)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    u32 both = func_08946710(game, pointer_cast<u16>(self), a1);
    both &= func_0894671C(game, self, a);
    const u32 last = func_08946728(game, self, c);
    both = both > 0u ? 1u : 0u;
    self->f3 = 0u;
    result = both & last;
    self->f2 = 0u;
    return result;
}

// func_089467AC(curve, x) -> the curve's value at x: count (s16) at +0x0, ascending keys at +0x4, values at
// +0x8; clamped to the end values, linear between the two keys around x.
GT_FUNCTION(0x089467ACu, func_089467AC, Float, (Game &game, Ptr<Object_0894161C> curve, float x)) {
    const Ptr<float> keys = curve->f4;
    const auto last = static_cast<u32>(curve->f0 - 1);
    const auto key = [&](u32 i) { return float(keys[i]); };
    const auto value = [&](u32 i) { return float(curve->f8[i]); };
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
GT_FUNCTION(0x089468C0u, func_089468C0, Float, (Game &game, Ptr<Object_0894161C> curve, float x)) {
    const Ptr<float> keys = curve->f4;
    const auto last = static_cast<u32>(curve->f0 - 1);
    const auto key = [&](u32 i) { return float(keys[i]); };
    const auto value = [&](u32 i) { return float(curve->f8[i]); };
    if (x <= key(0u)) {
        return value(0u);
    }
    if (key(last) <= x) {
        return value(last);
    }
    u32 low = 0u;
    u32 high = last;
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
GT_FUNCTION(0x08946A28u, func_08946A28, Float, (Game &game, Ptr<Object_08946A28> curve, float time)) {
    const Ptr<float> keys = curve->f8;
    if (time <= *keys) {
        return *curve->f4;
    }
    const s32 count = curve->f0;
    const Ptr<float> values = curve->f4;
    float value = *values;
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
        value = values[i];
        if (0.0f <= value) {
            return 0.0f;
        }
    }
}

// func_08946B38(curve, x) -> as func_089467AC walked from the top: count (s16) at +0x0, values at +0x4,
// keys at +0x8. The last value when x <= the last key; going down, 0 at a value <= 0, else the blend with
// the key below once that key is not under x, the first value when the walk reaches it.
GT_FUNCTION(0x08946B38u, func_08946B38, Float, (Game &game, Ptr<Object_08946B38> curve, float x)) {
    const Ptr<float> keys = curve->f8;
    const Ptr<float> values = curve->f4;
    const auto key = [&](s32 i) { return float(keys[i]); };
    const auto value = [&](s32 i) { return float(values[i]); };
    s32 i = curve->f0 - 1;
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
GT_FUNCTION(0x08946C58u, func_08946C58, Float, (Game &game, Ptr<CarRecord> a0, u32 a1, float f0)) {
    return f0 / a0->f270.fB8[static_cast<s32>(a1) >> 1];
}

// func_08946D80(this): the car's (+0x8) steering loads +0x57C / +0x580 (func_0894BF60 / func_0894BFA0 of
// +0x170 of +0xC at +0x590), the four wheels' contact terms (+0xA0 of func_08955300(i), from
// func_0893C780(i)'s normal and the car's +0x1C..+0x24) and -(their weighted sum + +0x6A0 + +0x684) into
// +0x6AC; then func_08946C70(this).
GT_FUNCTION(0x08946D80u, func_08946D80, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> car = self->state;
    {
        Frame frame(game, 0x30u);
        const Ptr<Object_0894BFA0> body = address_of(self->record->f170);
        (void)func_0895545C(game, self);
        (void)func_089572C4(game, self);
        car->f57C = func_0894BF60(game, address_of(body->f0), car->f590);
        car->f580 = func_0894BFA0(game, body, car->f590);
        const float base = car->f6A0 + car->f684;
        float sum = 0.0f;
        for (u32 i = 0u; i < 4u; ++i) {
            const Ptr<Object_08946D80_wheel> wheel = func_08955300(game, self, i);
            const Ptr<Object_0893CF04_normal> normal = func_0893C780(game, self, i);
            const float nz = normal->f20, ny = normal->f1C, nx = normal->f18;
            const float term = hot::psp_mul(hot::psp_mul(nx, ny), car->forward.x) + hot::psp_mul(hot::psp_mul(-nz, ny), car->forward.y) +
                               hot::psp_mul(hot::psp_mul(ny, ny) - 1.0f, car->forward.z);
            wheel->fA0 = term;
            sum = sum + hot::psp_mul(term, wheel->f54);
        }
        car->f6AC = -(base + sum);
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
GT_FUNCTION(0x08946EC0u, func_08946EC0, Void, (Game &game, Ptr<Car> car)) {
    Frame frame(game, 0x60u);
    const auto trunc = [&](float value) { return truncated_word(value); };
    const Ptr<Object_0895E63C> settings = address_of(car->world->f64);
    const Ptr<CarState> constants = car->state;
    const Ptr<CarRecord> state = car->record;
    const auto slip_mode = [&] { return func_0895EA38(game, settings) != 0u; };
    const auto lock_mode = [&] { return func_0895EA44(game, settings) != 0u; };
    const auto wheel_of = [&](u32 index) { return func_08955300(game, car, index); };
    constexpr float kFine = std::bit_cast<float>(0x427F999Au);
    constexpr float kCoarse = std::bit_cast<float>(0x41FF3333u);
    bool grip_scaled = false;
    if ((slip_mode() || lock_mode()) && (constants->fC & 0x10u) == 0u) {
        if (slip_mode()) {
            for (u32 index = 0u; index < 4u; ++index) {
                const Ptr<Object_08946EC0_wheel> wheel = wheel_of(index);
                const float slip = wheel->fB4;
                const float top = settings->f18;
                u32 indicator;
                if (top <= slip) {
                    wheel->fB4 = top;
                    wheel->f5C = 1.0f - settings->f1C;
                    if (lock_mode()) continue;
                    indicator = 0x7Fu;
                } else if (settings->f10 <= slip) {
                    const float from = settings->f10;
                    const float t = (slip - from) / (top - from);
                    const float base = settings->f14;
                    wheel->f5C = (1.0f - base) - hot::psp_mul(t, settings->f1C - base);
                    if (lock_mode()) continue;
                    indicator = 1.0f <= t ? 0x7Fu : trunc(hot::psp_mul(t, kFine)) + 0x40u;
                } else if (settings->f8 <= slip) {
                    const float from = settings->f8;
                    const float t = (slip - from) / (settings->f10 - from);
                    const float base = settings->fC;
                    wheel->f5C = (1.0f - base) - hot::psp_mul(t, settings->f14 - base);
                    if (lock_mode()) continue;
                    indicator = 1.0f <= t ? 0x40u : trunc(hot::psp_mul(t, kCoarse)) + 0x20u;
                } else if (0.0f <= slip) {
                    const float t = slip / settings->f8;
                    wheel->f5C = 1.0f - hot::psp_mul(t, settings->fC);
                    if (lock_mode()) continue;
                    indicator = 1.0f <= t ? 0x20u : trunc(hot::psp_mul(t, kCoarse));
                } else if (slip < settings->f0) {
                    wheel->f5C = 1.0f;
                    if (lock_mode()) continue;
                    indicator = 0x80u;
                } else if (lock_mode()) {
                    wheel->f5C = 1.0f;
                    if (lock_mode()) continue;
                    indicator = 0x80u;
                } else {
                    const float t = wheel->fB4 / settings->f0;
                    wheel->f5C = 1.0f - hot::psp_mul(t, settings->f4);
                    indicator = 1.0f <= t ? 0xC1u : 0u - trunc(hot::psp_mul(t, kFine));
                }
                wheel->fB9 = indicator;
            }
        }
        if (lock_mode()) {
            for (u32 index = 0u; index < 4u; ++index) {
                const Ptr<Object_08946EC0_wheel_v2> wheel = wheel_of(index);
                const float slip = wheel->fB0;
                const float start = settings->f58;
                float factor;
                u32 indicator;
                if (start < slip) {
                    float t = (slip - start) / (settings->f60 - start);
                    float scaled;
                    if (1.0f < t) {
                        scaled = kFine;
                        t = 1.0f;
                    } else {
                        scaled = hot::psp_mul(t, kFine);
                    }
                    const float base = settings->f5C;
                    indicator = trunc(scaled) + 0x40u;
                    factor = (1.0f - base) - hot::psp_mul(t, settings->f64 - base);
                } else if (0.0f <= slip) {
                    const float t = slip / start;
                    indicator = trunc(hot::psp_mul(t, kFine));
                    factor = 1.0f - hot::psp_mul(t, settings->f5C);
                } else {
                    const float low = settings->f50;
                    factor = 1.0f;
                    indicator = 0x80u;
                    if (low <= slip) {
                        const float t = slip / low;
                        indicator = 0u - trunc(hot::psp_mul(t, kFine));
                        factor = 1.0f - hot::psp_mul(t, settings->f54);
                    }
                }
                wheel->fB9 = indicator;
                if (slip_mode()) factor = hot::psp_mul(factor, wheel->f5C);
                wheel->f5C = factor;
            }
        }
        for (u32 index = 0u; index < 4u; ++index) {
            const Ptr<Object_08946EC0_wheel_v3> wheel = wheel_of(index);
            const Ptr<Object_08946EC0_tyre> tyre = func_0894268C(game, state, index, wheel->fE9);
            const float least = tyre->f68;
            if (wheel->f5C < least) wheel->f5C = least;
        }
        grip_scaled = true;
    }
    const bool use_side = constants->f9 == 1u && func_0895EB5C(game, car) != 0u;
    const float toe = constants->euler[1u] - constants->f70C;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 axle = index >> 1;
        const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(index);
        const Ptr<Object_08946EC0_contact> contact = func_089554A8(game, car, index);
        const u32 slot = u8_at(game, state + axle * 24u + wheel->fE9 + 0x1318u);
        contact->f20 = slot % 3u;
        const Ptr<Object_0894268C_result> tyre = address_of(state->f4A8[slot]);
        contact->f21 = (u32(tyre->f251) << 1) | u32(tyre->f250);
        float force = wheel->f54;
        const float shaped = func_08946C58(game, state, index, force);
        force = hot::psp_mul(force, func_089467AC(game, address_of(tyre->f224), shaped));
        const Ptr<Object_08946EC0_geometry> geometry = func_0893C780(game, car, index);
        if ((geometry->f2F & 0x40u) != 0u) force = hot::psp_mul(force, car->world->fE0.f4.f144);
        if (grip_scaled) force = hot::psp_mul(force, wheel->f5C);
        if (use_side) force = hot::psp_mul(force, wheel->fA8);
        force = hot::psp_mul(force, state->f1350[axle]);
        const bool even = (index & 1u) == 0u;
        float steer = (even ? -toe : toe) + wheel->f1C;
        if (index < 2u) {
            const float turn = hot::psp_mul(wheel->f10, state->f1394);
            steer = even ? steer + turn : steer - turn;
        }
        float camber = hot::psp_mul(steer, state->f4A0[axle]);
        if (1.0f < camber) {
            camber = 1.0f;
        } else if (camber < -1.0f) {
            camber = -1.0f;
        }
        const float shift = hot::psp_mul(camber, hot::psp_mul(state->f270.fB8[axle], 0.5f));
        contact->f14 = even ? contact->f14 - shift : shift + contact->f14;
        const float curve = func_089467AC(game, address_of(state->f448[axle]), steer);
        wheel->f58 = hot::psp_mul(curve, hot::psp_mul(force, tyre->f8[wheel->fE9]));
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
    const u32 b_06e = u8_at(game, 0x08CDE06Eu);
    const u32 b_06d = u8_at(game, 0x08CDE06Du);
    const u32 b_067 = u8_at(game, 0x08CDE067u);
    const u32 b_060 = u8_at(game, 0x08CDE060u);
    const u32 b_05f = u8_at(game, 0x08CDE05Fu);
    const u32 b_063 = u8_at(game, 0x08CDE063u);
    const u32 b_062 = u8_at(game, 0x08CDE062u);
    const u32 b_05e = u8_at(game, 0x08CDE05Eu);
    const u32 b_068 = u8_at(game, 0x08CDE068u);
    const u32 b_064 = u8_at(game, 0x08CDE064u);
    const u32 b_06c = u8_at(game, 0x08CDE06Cu);
    const u32 b_06b = u8_at(game, 0x08CDE06Bu);
    const u32 b_06a = u8_at(game, 0x08CDE06Au);
    const u32 b_069 = u8_at(game, 0x08CDE069u);
    const u32 b_066 = u8_at(game, 0x08CDE066u);
    const u32 b_061 = u8_at(game, 0x08CDE061u);
    const u32 b_065 = u8_at(game, 0x08CDE065u);
    const u32 b_05a = u8_at(game, 0x08CDE05Au);
    const u32 b_059 = u8_at(game, 0x08CDE059u);
    const u32 b_058 = u8_at(game, 0x08CDE058u);
    const u32 b_057 = u8_at(game, 0x08CDE057u);
    const u32 b_056 = u8_at(game, 0x08CDE056u);
    const u32 b_055 = u8_at(game, 0x08CDE055u);
    const u32 b_054 = u8_at(game, 0x08CDE054u);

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
    const u32 c11x10 = b_06c * 10u;
    const u32 c12x10 = b_06b * 10u;
    const u32 c13x10 = b_06a * 10u;
    const u32 c14x10 = b_069 * 10u;
    const u32 c15x5 = b_066 * 5u;
    const u32 c17x5 = b_065 * 5u;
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
GT_FUNCTION(0x08947A30u, func_08947A30, Float, (Game &game, Ptr<Object_0893EB08> self)) {
    float result = 0.0f;
    Frame frame(game, 0x10u);
    result = std::bit_cast<float>(0x41598A02u);
    if (self->f0 == 7u) {
        func_089475F0(game);
          // the relocated `lui` base of the two constants below
        const float doubled = float_at(game, 0x08CF2EA8u) + float_at(game, 0x08CF2EA8u);
        return (doubled + float_at(game, 0x08CF2EA4u)) / std::bit_cast<float>(0x3F3C49BAu);
    } else if (self->f12 != 4u) {
        return 0.0f;
    }
    return result;
}

GT_FUNCTION(0x08947AA0u, func_08947AA0, Float, (Game &game, Ptr<Car> a0)) {
    float answer = 0.0f;
    float kept_f1 = 0.0f;
    Ptr<CarState> kept_v1 = 0u;
    kept_v1 = a0->state;
    kept_f1 = float_at(game, 0x08CF2EC4u);
    answer = float_at(game, kept_v1 + 0x778u);
    return answer / kept_f1;
}

// 0 when the signed byte of the object at +8 is negative, else 1.
GT_FUNCTION(0x08947AB8u, func_08947AB8, Float, (Game &game, Ptr<Object_08947AB8> a0)) {
    const Ptr<Object_08947AB8_object> object = a0->f8;
    const s32 state = object->f77D;
    return state < 0 ? 0.0f : 1.0f;
}

GT_FUNCTION(0x08947B44u, func_08947B44, Void, (Game &game, Ptr<Car> self, float value)) {
    const Ptr<CarState> inner = self->state;
    inner->f778.f0 = value;
}

GT_FUNCTION(0x08947B98u, func_08947B98, Float, (Game &game, Ptr<Car> self)) {
    return self->state->f778.f0;
}

// 0x08947BA4 (a0 = ?, f0 =): 0x08947B98(a0)'s value is normalised between the floats at 0x08CF2EB8 (bottom) and 0x08CF2EBC (top): 1.0f when it is
// at or above the top, 0.0f when it is at or below the bottom, else (value - bottom) / (top - bottom).
GT_FUNCTION(0x08947BA4u, func_08947BA4, Float, (Game &game, Ptr<Car> a0)) {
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
GT_FUNCTION(0x08947CF0u, func_08947CF0, Float, (Game &game, Ptr<Car> self)) {
    Frame frame(game, 0x20u);
    const Ptr<CarState> state = self->state;
    const float count = static_cast<float>(state->f58E);
    float current = state->f534;
    if (1.0f <= func_08947AA0(game, self)) {
        frame.close();
        return func_089491A0(game, self, current);
    }
    const float rate = psp_mul(float_at(game, 0x08CF2EF8u), float_of(0x46151B5Eu));
    const float limit_a = rate / count;
    const float base = state->f57C;
    const float factor = float_at(game, 0x08CF2EFCu);
    float limit = std::isnan(base) ? base + base : psp_mul(base, factor);
    const float offset = psp_mul(float_at(game, 0x08CF2F04u) - count, float_at(game, 0x08CF2F00u));
    if (limit_a < limit) limit = limit_a;
    const float extra = state->f580;
    float target = offset + (limit + extra) / (base + extra);
    if (target < 0.0f) target = 0.0f;
    if (current < target) current = target;
    if (1.0f < current) current = 1.0f;
    state->f534 = current;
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
GT_FUNCTION(0x08947F70u, func_08947F70, Float, (Game &game, Ptr<Car> car)) {
    Frame frame(game, 0x40u);
    const float step = std::bit_cast<float>(0x3A832920u);   // 0.00100068
    const float scale = std::bit_cast<float>(0x46151B5Eu);  // 9542.84
    const float base = func_08947E60(game, car);
    const Ptr<CarState> gears = car->state;  // the delay slot of the next jal
    const float factor = func_0895549C(game, car);
    float total = 0.0f;
    for (u32 gear = 2u; gear != 4u; ++gear) {
        const Ptr<Object_08947F70_entry> entry = func_08955300(game, car, gear);
        if (entry->f84 == 0.0f) continue;
        const Ptr<Object_08947F70_second> second = func_08955300(game, car, gear);
        const float level = second->f98;  // the delay slot of the next jal
        const Ptr<Object_08947F70_third> third = func_08955300(game, car, gear);
        float value = level * third->f34;
        if (value < 0.0f) value = -value;
        total = total + value * step;
    }
    float ratio = float_at(game, 0x08CF2EB4u);
    if (!(ratio < total)) ratio = total;
    func_08947C74(game, car, ratio * factor);
    if (!(0.0f < base)) {
        // No positive answer from 08947E60: the level drives the writer with a negative sign and multiplies.
        const float count = static_cast<float>(gears->f58E);
        float level = (float_at(game, 0x08CF2EA4u) * scale) / count;
        const float cap = float_at(game, 0x08CF2EACu);
        if (cap < level) level = cap;
        float argument_value = ((level * count) / scale) * base;
        argument_value = -argument_value;
        func_08947C74(game, car, factor * argument_value);
        return level * base;
    }
    const float count = static_cast<float>(gears->f58E);
    float level = (float_at(game, 0x08CF2EA4u) * scale) / count;
    const float cap = float_at(game, 0x08CF2EB0u);
    if (cap < level) level = cap;
    const float held = level * base;                                // f21 in the asm
    const float argument_value = factor * (base * ((level * count) / scale));
    const float answer = func_08947C04(game, car, argument_value);
    return held * (answer / argument_value);
}

} // namespace gt::game
