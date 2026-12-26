// Functions from 08958000 on, in address order.
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089582F8u, func_089582F8, Word, (Game &game, u32 self)) {
    put(game, self + 0x14u, 0u);
    put(game, self + 0x0u, 0u);
    put8(game, self + 0x14u, 1u);
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu}) put(game, self + offset, 0u);
    return 1u;
}

GT_FUNCTION(0x08958324u, func_08958324, Void, (Game &game, u32 a0)) {
    func_089582F8(game, a0);
}

GT_FUNCTION(0x0895832Cu, func_0895832C, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 result = gt_libc_memcmp(game, a0, a1, 0x20u);
        return result == 0u ? 1u : 0u;
    }
}

GT_FUNCTION(0x0895834Cu, func_0895834C, Word, (Game &game, u32 a0)) {
    return func_089582F8(game, a0);
}

// func_08958354(): six records of six bytes at 0x08CDE1B4 become six 24-byte records at 0x08CF3440: +0 = byte0 (a byte store), +4 = byte1 * 0.001f, +8 = byte2 / 100, +0xC = byte3 * 0.001f,
// +0x10 = byte4 * 0.2777778f, +0x14 = byte5 * 0.2777778f. v0 = byte0 of the last record.
// Branches the routes do not take: none (a counted loop of six rounds).
GT_FUNCTION(0x08958354u, func_08958354, Void, (Game &game)) {
    u32 source = 0x08CDE1B4u, target = 0x08CF3440u;
    const float milli = float_of(0x3A83126Fu), hundred = float_of(0x42C80000u), ninth = float_of(0x3E8E38E4u);
    u32 first = 0u;
    for (int record = 0; record < 6; ++record) {
        const u32 b2 = u8_at(game, source + 2u), b1 = u8_at(game, source + 1u), b3 = u8_at(game, source + 3u), b4 = u8_at(game, source + 4u), b5 = u8_at(game, source + 5u);
        first = u8_at(game, source);
        put_float(game, target + 4u, hot::psp_mul(static_cast<float>(static_cast<s32>(b1)), milli));
        put_float(game, target + 0xCu, hot::psp_mul(static_cast<float>(static_cast<s32>(b3)), milli));
        put_float(game, target + 0x10u, hot::psp_mul(static_cast<float>(static_cast<s32>(b4)), ninth));
        put_float(game, target + 0x14u, hot::psp_mul(static_cast<float>(static_cast<s32>(b5)), ninth));
        put8(game, target, static_cast<u8>(first));
        put_float(game, target + 8u, static_cast<float>(static_cast<s32>(b2)) / hundred);
        source += 6u;
        target += 0x18u;
    }
}

// The force of wheel a1's suspension at travel f12 (0 when the car type's table at 0x08CF3440 + 24 * type, type the
// byte +0x140E of the state *(a0 + 0xC), says the axle has none). Per axle (a1 >> 1) the state holds a 116-byte block
// at +0x360: below its rest point +0 a bump term -(d * d * k), k at +0x3C; the spring func_08958410(a0, a1, f12) times
// +0x14 subtracted; and, while the travel past +0x10 plus the spring stays negative, a damper half (table +8, scaled by
// x / -(table +4) when x is beyond -(table +4), times the axle's +0x13D0).
GT_FUNCTION(0x089584F4u, func_089584F4, Float, (Game &game, u32 a0, u32 a1, float travel)) {
    const Frame original_frame(game, 0x30u);
    const u32 state = word(game, a0 + 0xCu);
    const u32 type = u8_at(game, state + 0x140Eu);
    const u32 table = 0x08CF3440u + (type << 5u) - (type << 3u);
    const auto axle = static_cast<u32>(static_cast<s32>(a1) >> 1);
    const u32 block = state + ((((axle << 5u) - (axle << 2u)) + axle) << 2u) + 0x360u;
    if (u8_at(game, table) == 0u) {
        return 0.0f;
    }
    float bump = 0.0f;
    const float below = travel - float_at(game, block);
    if (below < 0.0f) bump = -hot::psp_mul(hot::psp_mul(below, below), float_at(game, block + 0x3Cu));
    const float offset = travel - float_at(game, block + 0x10u);
    const float spring = func_08958410(game, a0, a1);
    const float x = offset + spring;
    float damper = 0.0f;
    if (x < 0.0f) {
        const float limit = -float_at(game, table + 4u);
        float rate = float_at(game, table + 8u);
        const float scaled = hot::psp_mul(x, rate);
        if (limit < x) rate = scaled / limit;
        damper = hot::psp_mul(hot::psp_mul(rate, float_at(game, state + (axle << 2u) + 0x13D0u)), 0.5f);
    }
    return bump + (damper - hot::psp_mul(spring, float_at(game, block + 0x14u)));
}

// func_0895861C(this): with the setup's (+0xC) flag +0x140E, each wheel's (func_08955300) +0xCC loses the
// load func_08958410 gives, and half of the sum weighted by the axle's other-end factor (+0x20 / +0x24)
// goes into the car's (+0x8) +0x18; then func_08954870(this).
GT_FUNCTION(0x0895861Cu, func_0895861C, Void, (Game &game, u32 self)) {
    const u32 setup = word(game, self + 12u);
    if (u8_at(game, setup + 5134u) == 0u) return;
    {
        Frame frame(game, 0x30u);
        float sum = 0.0f;
        for (u32 i = 0u; i < 4u; ++i) {
            const float load = func_08958410(game, self, i);
            const u32 wheel = func_08955300(game, self, i);
            put_float(game, wheel + 204u, float_at(game, wheel + 204u) - load);
            const float factor = float_at(game, setup + 32u + ((1u - static_cast<u32>(static_cast<s32>(i) >> 1)) << 2));
            sum = sum - hot::psp_mul(load, factor);
        }
        const u32 car = word(game, self + 8u);
        put_float(game, car + 24u, float_at(game, car + 24u) + hot::psp_mul(sum, 0.5f));
    }
    func_08954870(game, self);
}

GT_FUNCTION(0x089588F0u, func_089588F0, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0xCu);
    return (u8_at(game, kept_v1 + 0x52u) ^ 6u) == 0u ? 1u : 0u;
}

// func_08958904(this) -> when func_089588F0(this) holds, whether this->ptr8's byte at +0x780 is set.
GT_FUNCTION(0x08958904u, func_08958904, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (func_089588F0(game, self) != 0u)
        result = u8_at(game, word(game, self + 0x8u) + 0x780u) != 0u ? 1u : 0u;
    return result;
}

// Calls 0x08958904 on a0; when it reports success, returns word(self+8)+0x77C in f0 and v0, else f0 = 0
// with v0 = 0.
GT_FUNCTION(0x08958940u, func_08958940, Float, (Game &game, u32 self)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 result = func_08958904(game, self);
        answer = result;
    }
    if (answer != 0u) {
        const u32 member = word(game, self + 8u);
        return float_at(game, member + 0x77Cu);
    }
    return 0.0f;
}

// func_08958AD8(this, t): when func_08958904 allows, the +0x8 state's +0x778 moves toward 1 / func_089468C0
// (the context at 0x08CF3514, t) by the step at 0x08CF34D0 times func_0895549C, without overshooting.
GT_FUNCTION(0x08958AD8u, func_08958AD8, Void, (Game &game, u32 self, float t)) {
    Frame frame(game, 0x20u);
    if (func_08958904(game, self) == 0u) return;
    const u32 state = word(game, self + 0x8u);
    const float limit = 1.0f / func_089468C0(game, 0x08CF3514u, t);
    const float base = float_at(game, 0x08CF34D0u);
    const float step = hot::psp_mul(base, func_0895549C(game, self));
    const float current = float_at(game, state + 1912u);
    float value;
    if (current < limit) {
        value = step + current;
        if (limit < value) value = limit;
    } else {
        value = current - step;
        if (value < limit) value = limit;
    }
    put(game, state + 1912u, std::bit_cast<u32>(value));
}

// func_08958B94(this, on): when func_089588F0 allows, the feedback byte +0x780 of the car (+0x8) = on.
GT_FUNCTION(0x08958B94u, func_08958B94, Void, (Game &game, u32 self, u32 a1)) {
    const u32 on = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        if (func_089588F0(game, self) == 0u) return;
    }
    const u32 record = word(game, self + 8u) + 1912u;
    put8(game, record + 8u, 0u);
    if (on != 0u) put8(game, record + 8u, 1u);
}

// func_08958BE4(this): +0x5C = -11, +0x28 = +0x24 = 0, the 12 words from +0x2C cleared.
GT_FUNCTION(0x08958BE4u, func_08958BE4, Void, (Game &game, u32 self)) {
    put(game, self + 92u, 0xFFFFFFF5u);
    put(game, self + 40u, 0u);
    put(game, self + 36u, 0u);
    for (u32 k = 0u; k < 12u; ++k) put(game, self + 44u + 4u * k, 0u);
}

GT_FUNCTION(0x08958D40u, func_08958D40, Word, (Game &game, u32 self)) {
    return word(game, self + 36u);
}

GT_FUNCTION(0x08958D48u, func_08958D48, Void, (Game &game, u32 a0, u32 a1)) {
    func_089593DC(game, a0, a1);
}

// 0x08958D50 (a0 = object, a1 = a value passed through): func_0894CFF8(a0) names a record whose byte at +3 is held
// against 4; unless it is 4, when the object at +0x1C exists it is called through the virtual at its vtable +8 with
// a1 = the value and a2 = a 0x34-byte stack block (-1 then zeros). Then func_089593DC(a0, a1) answers.
GT_FUNCTION(0x08958D50u, func_08958D50, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x50u);
    const u32 record = func_0894CFF8(game, self, value);
    const u32 kind = static_cast<u32>(static_cast<s32>(static_cast<s8>((u8_at(game, word(game, record + 8u) + 3u)))));
    const u32 object = word(game, self + 0x1Cu);
    if (kind != 4u && object != 0u) {
        put(game, frame.at(0u), 0xFFFFFFFFu);
        for (u32 offset = 4u; offset <= 0x30u; offset += 4u) put(game, frame.at(offset), 0u);
        const u32 vtable = word(game, object);
        call_address(game, word(game, vtable + 8u), {object, value, frame.at(0u)});
    }
    func_089593DC(game, self, value);
}

// func_0895900C(this, i): func_0895A050(this, i); then, unless car i (func_0894CFF8) is in state 4, the
// listener (+0x1C) gets its snapshot (func_0895A0D8 with func_08958D40) through its virtual +0x8(i, &snapshot).
GT_FUNCTION(0x0895900Cu, func_0895900C, Void, (Game &game, u32 self, u32 i)) {
    Frame frame(game, 0x50u);
    (void)func_0895A050(game, self, i);
    const u32 car = func_0894CFF8(game, self, i);
    if (static_cast<s8>(u8_at(game, word(game, car + 8u) + 3u)) == 4) return;
    if (word(game, self + 28u) == 0u) return;
    (void)func_0895A0D8(game, car, frame.at(0u), func_08958D40(game, self));
    const u32 listener = word(game, self + 28u);
    call_pointer(game, word(game, word(game, listener) + 8u), {listener, i, frame.at(0u)});
}

GT_FUNCTION(0x08959180u, func_08959180, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0894CF40(game, a0, a1) + 0x2028u;
}

GT_FUNCTION(0x08959344u, func_08959344, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x0895934Cu, func_0895934C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08959354u, func_08959354, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0895935Cu, func_0895935C, Void, (Game &)) {
}

GT_FUNCTION(0x08959364u, func_08959364, Word, (Game &)) {
    return 0u;
}

// func_089593DC(this = a0, index = a1): initialises records of 0xD4 bytes of the pool this (record i is func_08959180(this, i); this[2] is the count). An index outside [-1, count) counts as -1; -1 initialises every record 0 .. count - 1 (each cleared with func_08B36018 first), any other index only that record (not cleared). Each record then gets [0x74] = 1, [0x9C] = [0] = [4] = [0x38] = [0x3C] = [0x70] = -1, the bytes [0x75..0x78] = 0 and func_089593B8(record). v0 = 1 after a loop, otherwise the compare result the early exit leaves (-1 for an index below the count, 0 for one at or above it).
GT_FUNCTION(0x089593DCu, func_089593DC, Void, (Game &game, u32 self, s32 requested)) {
    Frame frame(game, 0x20u);
    const s32 count = signed_of(word(game, self + 8u));
    const bool below_count = requested < count;
    s32 only = -1;  // s3
    s32 first = 0, last = 0;  // s2, s4
    if (below_count && requested >= -1) {
        only = requested;
        first = requested;
        last = requested;
    }
    if (only == -1) {
        last = count - 1;
        if (last < 0) return;
        first = 0;
    }
    for (;;) {
        const u32 record = func_08959180(game, self, static_cast<u32>(first));
        ++first;
        if (only == -1) (void)gt_libc_memset(game, record, 0u, 0xD4u);
        put8(game, record + 0x74u, 1u);
        put(game, record + 0x9Cu, 0xFFFFFFFFu);
        put(game, record, 0xFFFFFFFFu);
        put8(game, record + 0x76u, 0u);
        put(game, record + 4u, 0xFFFFFFFFu);
        put(game, record + 0x38u, 0xFFFFFFFFu);
        put(game, record + 0x3Cu, 0xFFFFFFFFu);
        put(game, record + 0x70u, 0xFFFFFFFFu);
        put8(game, record + 0x75u, 0u);
        put8(game, record + 0x77u, 0u);
        put8(game, record + 0x78u, 0u);  // the delay slot of the jal
        func_089593B8(game, record);
        if (last < first) break;
    }
}

// func_089594D8(): converts byte tables of the static block at 0x08CDE1xx into float tables around 0x08CF35xx. For i below 6: dst[0x08CF3588 + 4i] = (float)byte[0x08CDE218 + i + 8], dst[0x08CF3570 + 4i] = (float)(byte[0x08CDE218 + i] * 10). Then with b = byte[0x08CDE1FC]: word 0x08CF3550 = 6 * b; float 0x08CF354C = (100 - byte[0x08CDE1FD]) / (float)(600 * b) when 6 * b > 0, else 0. The remaining bytes of the block at 0x08CDE1F4 become floats: +0xB / 100 -> 0x08CDE22C; signed +0x1C / +0x1D / +0x1E -> 0x08CF3548 / 0x08CF3544 / 0x08CF3540 (unscaled); +0x10 -> 0x08CF3568, +0x11 -> 0x08CF355C, +0x20 -> 0x08CF3558, +0x21 -> 0x08CF3554, +0x22 -> 0x08CF3560, +0x23 -> 0x08CF356C and signed +0x1F -> 0x08CF3564, each times 0.1f. v0 = the lui of the last store's address pair.
// Branches the routes do not take (checked against the asm by hand): a zero count byte at 0x08CDE1FC (six <= 0: no ratio).
GT_FUNCTION(0x089594D8u, func_089594D8, Void, (Game &game)) {
    const auto as_float = [](u32 integer) { return static_cast<float>(static_cast<s32>(integer)); };
    for (u32 i = 0u; i < 6u; ++i) {
        const u32 low = u8_at(game, 0x08CDE218u + i), high = u8_at(game, 0x08CDE218u + i + 8u);
        put_float(game, 0x08CF3588u + 4u * i, as_float(high));
        put_float(game, 0x08CF3570u + 4u * i, as_float(low * 10u));
    }
    const u32 base = 0x08CDE1F4u;
    const u32 count = u8_at(game, base + 8u);
    const u32 six = count * 8u - count * 2u;
    put(game, 0x08CF3550u, six);
    put(game, 0x08CF354Cu, 0u);
    if (signed_of(six) > 0) {
        const u32 scaled = count * 600u;
        const u32 remaining = 100u - u8_at(game, base + 9u);
        put_float(game, 0x08CF354Cu, as_float(remaining) / as_float(scaled));
    }
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);
    const float hundred = 100.0f;
    const float f5 = as_float(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, base + 0xBu))))) / hundred;
    const float f11 = as_float(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, base + 0x1Fu)))));
    const float f4 = as_float(u8_at(game, base + 0x10u));
    const float f6 = as_float(u8_at(game, base + 0x11u));
    const float f9 = as_float(u8_at(game, base + 0x20u));
    const float f7 = as_float(u8_at(game, base + 0x21u));
    const float f8 = as_float(u8_at(game, base + 0x22u));
    const float f10 = as_float(u8_at(game, base + 0x23u));
    const float f12 = as_float(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, base + 0x1Cu)))));
    const float f13 = as_float(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, base + 0x1Du)))));
    const float f1 = as_float(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, base + 0x1Eu)))));
    put_float(game, 0x08CDE22Cu, f5);
    put_float(game, 0x08CF3548u, f12);
    put_float(game, 0x08CF3544u, f13);
    put_float(game, 0x08CF3540u, f1);
    put_float(game, 0x08CF3568u, f4 * tenth);
    put_float(game, 0x08CF355Cu, f6 * tenth);
    put_float(game, 0x08CF3558u, f9 * tenth);
    put_float(game, 0x08CF3554u, f7 * tenth);
    put_float(game, 0x08CF3560u, f8 * tenth);
    put_float(game, 0x08CF356Cu, f10 * tenth);
    put_float(game, 0x08CF3564u, f11 * tenth);
}

GT_FUNCTION(0x089596A8u, func_089596A8, Void, (Game &)) {
}

GT_FUNCTION(0x089596B0u, func_089596B0, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    {
      Frame frame(game, 0x10u);
      {
          const u32 result = func_08959180(game, a0, a1);
          answer = result;
      }
  }
    put8(game, answer + 0x78u, 2u);
}

// func_089596D4(this): decrements the countdown byte at +0x78 of func_08959180(this), if not 0.
GT_FUNCTION(0x089596D4u, func_089596D4, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 owner = func_08959180(game, a0, a1);
    const u32 count = u8_at(game, owner + 0x78u);
    if (count != 0u) put8(game, owner + 0x78u, static_cast<u8>(count - 1u));
}

// 0x08959B58 (a0 = the object; v0 = the last record address): for i = 0, 1, 2: a target value (i = 0: 0x089564E4(object); 1: 0x089564D8(object); 2: the float at
// word(object + 8) + 0x6E0) and the record 0x08959180(word(object), byte [word(object + 8)]) + i * 4 whose floats +0x7C (position) and +0x8C (rate) are advanced: with
// the gains g1 = [0x08CF3570 + i * 4] and g2 = [0x08CF3588 + i * 4], d = (g1 * (target - position) - g2 * rate) * k (k = the constant 0x3C88AB7C): rate += d, position += rate * k.
GT_FUNCTION(0x08959B58u, func_08959B58, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x40u);
    const float k = std::bit_cast<float>(0x3C88AB7Cu);
    const u32 state = word(game, object + 8u);
    const u32 state_byte = u8_at(game, state);
    for (u32 i = 0; i < 3u; ++i) {
        float target = 0.0f;
        if (i == 0u) {
            const float answer = func_089564E4(game, object);
            target = answer;
        } else if (i == 1u) {
            const float answer_2 = func_089564D8(game, object);
            target = answer_2;
        } else {
            target = float_at(game, state + 0x6E0u);
        }
        const u32 record = func_08959180(game, word(game, object), state_byte) + 4u * i;
        const float position = float_at(game, record + 0x7Cu);
        const float gain_position = float_at(game, 0x08CF3570u + 4u * i);
        const float gain_rate = float_at(game, 0x08CF3588u + 4u * i);
        const float rate = float_at(game, record + 0x8Cu);
        float delta = hot::psp_mul(gain_position, target - position) - hot::psp_mul(gain_rate, rate);
        delta = hot::psp_mul(delta, k);
        const float new_rate = rate + delta;
        put_float(game, record + 0x8Cu, new_rate);
        put_float(game, record + 0x7Cu, position + hot::psp_mul(new_rate, k));
    }
}

// func_08959EE4(this, i): for a valid index, sets +0xA0 of record func_08959180(this, i).
GT_FUNCTION(0x08959EE4u, func_08959EE4, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    const auto i = static_cast<s32>(a1);
    if (i < 0) return;
    answer = i < static_cast<s32>(word(game, a0 + 0x8u)) ? 1u : 0u;
    if (answer == 0u) return;
    {
        Frame frame(game, 0x10u);
        answer_2 = func_08959180(game, a0, a1);
    }
    put(game, answer_2 + 0xA0u, 1u);
}

GT_FUNCTION(0x08959F1Cu, func_08959F1C, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    if (static_cast<s32>(a1) < 0) return;
    answer = static_cast<s32>(a1) < static_cast<s32>(word(game, a0 + 8u)) ? 1u : 0u;
    if (answer == 0u) return;
    {
                                                                                                                                                                                                                const u32 result = func_08959180(game, a0, a1);
                                                                                                                                                                                                                answer_2 = result;
                                                                                                                                                                                                            }
    put(game, answer_2 + 0xA0u, 3u);
}

// func_08959F54(this, i): for i == -1 (and i below the count +0x8): the 13 words +0xA0..+0xD0 of every record func_08959180(this, k) cleared.
GT_FUNCTION(0x08959F54u, func_08959F54, Void, (Game &game, u32 self, u32 index)) {
    const u32 count = word(game, self + 8u);
    if (!(static_cast<s32>(index) < static_cast<s32>(count))) return;
    if (static_cast<s32>(index) < -1) return;
    if (index != 0xFFFFFFFFu) return;
    const s32 last = static_cast<s32>(count) - 1;
    if (last < 0) return;
    Frame frame(game, 0x10u);
    s32 k = 0;
    do {
        const u32 record = func_08959180(game, self, static_cast<u32>(k));
        ++k;
        for (const u32 offset : {208u, 160u, 164u, 168u, 172u, 176u, 180u, 184u, 188u, 192u, 196u, 200u, 204u})
            put(game, record + offset, 0u);
    } while (!(last < k));
}

// func_0895A004(this, i): for a valid car i (0 <= i < +0x8), its counter +0x76 (func_08959180) steps 1..4.
GT_FUNCTION(0x0895A004u, func_0895A004, Void, (Game &game, u32 self, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    if (i < 0 || !(i < static_cast<s32>(word(game, self + 8u)))) return;
    Frame frame(game, 0x10u);
    const u32 car = func_08959180(game, self, a1);
    const u32 next = u8_at(game, car + 118u) + 1u;
    put8(game, car + 118u, static_cast<s32>(next) < 5 ? static_cast<u8>(static_cast<u8>(next)) : 1u);
}

// Fills `record` from the object's state (+8) and its animation: `header` at +0, flag byte, packed angles, positions and two
// clamped halfwords at +0x2C built from the floats of the four entries given by func_08955300.
GT_FUNCTION(0x0895A0D8u, func_0895A0D8, Void, (Game &game, u32 object, u32 record, u32 header)) {
    Frame frame(game, 0x30u);
    const u32 state = word(game, object + 8u);
    put(game, record, header);
    const u32 animation = func_08959180(game, word(game, object), u8_at(game, state));
    put8(game, record + 4u, 0u);
    put8(game, record + 7u, u8_at(game, animation + 0x76u));
    const u32 level = u8_at(game, state + 0x5F8u);
    put8(game, record + 4u, level < 0x10u ? level : 0xFu);
    const u32 extra = func_08955990(game, object);
    u32 flags = u8_at(game, record + 4u);
    if (extra != 0u) {
        flags |= 0x10u;
        put8(game, record + 4u, flags);
    }
    flags = (u8_at(game, state + 0x5F9u) << 5) | flags;
    put8(game, record + 4u, flags);
    put16(game, record + 0x30u, u16_at(game, state + 0x58Eu));
    const float fifteen = 15.0f;
    const float half_degree = float_of(0x3C0EFA35u);  // in radians
    const u32 first_angle = truncated_word(psp_mul(float_at(game, state + 0x534u), fifteen));
    const u32 second_angle = truncated_word(psp_mul(float_at(game, state + 0x538u), fifteen));
    put8(game, record + 5u, (first_angle << 4) | second_angle);
    const float divided = float_at(game, state + 0x520u) / half_degree;
    put8(game, record + 6u, truncated_word(divided));
    for (u32 i = 0u; i != 2u; ++i) {
        put_float(game, record + 8u + i * 4u, float_at(game, state + 0x10u + i * 4u));
        put_float(game, record + 0x14u + i * 4u, float_at(game, state + 0x6CCu + i * 4u));
    }
    put_float(game, record + 0x10u, float_at(game, state + 0x704u));
    put_float(game, record + 0x1Cu, float_at(game, state + 0x6F8u));
    put_float(game, record + 0x20u, float_at(game, animation + 0x7Cu));
    put_float(game, record + 0x24u, float_at(game, animation + 0x80u));
    put_float(game, record + 0x28u, float_at(game, animation + 0x84u));
    put(game, frame.at(4u), 0u);
    put(game, frame.at(0u), 0u);
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 entry = func_08955300(game, object, i);
        const float second = float_at(game, entry + 0x8Cu);
        const float first = float_at(game, entry + 0x88u);
        const u32 total = frame.at((i >> 1) * 4u);
        const float sum = first + second;
        const float before = float_at(game, total);
        put_float(game, total, before + sum);
    }
    const float scale = float_of(0x3DD0FAC6u);
    for (u32 i = 0u; i != 2u; ++i) {
        const float scaled = psp_mul(float_at(game, frame.at(i * 4u)), scale);
        u32 value = 0u;
        if (16000.0f < scaled) {
            value = 0x3E80u;
        } else if (scaled < -16000.0f) {
            value = static_cast<u32>(-0x3E80);
        } else {
            value = truncated_word(scaled);
        }
        put16(game, record + 0x2Cu + i * 2u, value);
    }
}

// func_0895B58C(this) -> whether the byte at +0x1 is 7.
GT_FUNCTION(0x0895B58Cu, func_0895B58C, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x1u) == 7u ? 1u : 0u;
}

// func_0895B59C(this) -> whether the byte at +0x52 of the object at +0xC is 7.
GT_FUNCTION(0x0895B59Cu, func_0895B59C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    return u8_at(game, object + 0x52u) == 7u ? 1u : 0u;
}

// func_0895B744(this, float *a, float *b) -> whether the slip feedback (settings 0x08CF35A0) applies: from
// the car's slip +0x564 (> 1 over, else under), the record +0x778 gets the weighted excess at +0x10 / +0xC
// and a / b the remainders; 0 for a car in state 2 or flagged, or without a target (+0x778).
GT_FUNCTION(0x0895B744u, func_0895B744, Word, (Game &game, u32 self, u32 a, u32 b)) {
    constexpr u32 kSettings = 0x08CF35A0u;
    {
        Frame frame(game, 0x10u);
        if (func_0895B59C(game, self) == 0u) return 0u;
    }
    if (word(game, kSettings) == 0u) return 0u;
    const u32 record = word(game, self + 8u);
    if (s8_at(game, record + 3u) == 2) return 0u;
    if (u8_at(game, record + 14u) != 0u) return 0u;
    const u32 target = record + 1912u;
    const u32 present = word(game, record + 1912u);
    put(game, target + 12u, 0u);
    put(game, target + 16u, 0u);
    if (present == 0u) return 0u;
    const float slip = float_at(game, record + 1380u);
    float out_a = 0.0f, out_b;
    if (1.0f < slip) {
        float over = slip - 1.0f;
        if (1.0f < over) over = 1.0f;
        put_float(game, target + 16u, word(game, kSettings + 4u) != 0u ? hot::psp_mul(over, over) : over);
        put_float(game, target + 16u, hot::psp_mul(float_at(game, target + 16u), float_at(game, kSettings + 8u)));
        float rest = over - float_at(game, kSettings + 12u);
        if (rest < 0.0f) rest = 0.0f;
        out_b = hot::psp_mul(rest, float_at(game, kSettings + 16u));
    } else {
        const float under = 1.0f - slip;
        put_float(game, target + 12u, word(game, kSettings + 20u) != 0u ? hot::psp_mul(under, under) : under);
        put_float(game, target + 12u, hot::psp_mul(float_at(game, target + 12u), float_at(game, kSettings + 24u)));
        float rest = under - float_at(game, kSettings + 28u);
        if (rest < 0.0f) rest = 0.0f;
        out_b = 0.0f;
        out_a = hot::psp_mul(rest, float_at(game, kSettings + 32u));
    }
    if (s8_at(game, record + 3u) == 2) return 0u;
    if (u8_at(game, record + 14u) != 0u) return 0u;
    put_float(game, a, out_a);
    put_float(game, b, out_b);
    return 1u;
}

// 0x0895B8C4 (a0 = a state object: +8 and +0xC are two sub-objects; f12 = a value): 0x0895B59C(self) gates
// everything (0 when it answers zero). r = self[8] and q = self[0xC]; r + 0x778 has its words +4 / +8 cleared, and
// 0x08B498AC(sp + 4, sp, r[0x51C]) fills two floats at sp. The global 0x08CF35A0 (all fields in .bss) then selects a
// first weight at r + 0x778 + 4: T[0x2C] nonzero picks t = x when T[0x30] != 0 else r[0x6F8], and the weight is
// 1.0 when T[0x38] <= d, 0.0 when d <= -T[0x34], else (d + T[0x34]) / (T[0x38] + T[0x34]). T[0x3C] does the same for
// a second weight at +8 from q[0x2C] and the [0x34] floats of 0x08955300(self, 2) and (self, 3). v0 = 0 or 1.
GT_FUNCTION(0x0895B8C4u, func_0895B8C4, Void, (Game &game, u32 self, float input)) {
    Frame frame(game, 0x40u);
    if (func_0895B59C(game, self) == 0u) {
        return;
    }
    const u32 settings = word(game, self + 8u);
    const u32 weights = settings + 0x778u;
    put(game, weights + 4u, 0u);
    put(game, weights + 8u, 0u);
    const u32 block = word(game, self + 0xCu);
    func_08B498AC(game, frame.at(4u), frame.at(0u), float_at(game, settings + 0x51Cu));
    const u32 table = 0x08CF35A0u;
    const auto band_weight = [](float value, float high, float band) {
        if (high <= value) return 1.0f;
        if (value <= -band) return 0.0f;
        return (value + band) / (high + band);
    };
    if (word(game, table + 0x2Cu) != 0u) {
        const float scale = word(game, table + 0x30u) != 0u ? input : float_at(game, settings + 0x6F8u);
        const float rate = float_at(game, block + 0x10u);
        const float c = float_at(game, settings + 0x6C4u);
        const float p = float_at(game, settings + 0x6C8u) - hot::psp_mul(scale, rate);
        const float d = (hot::psp_mul(c, float_at(game, frame.at(0u))) - hot::psp_mul(p, float_at(game, frame.at(4u)))) - c;
        const float left = hot::psp_mul(float_at(game, settings + 0x5FCu), float_at(game, block + 0x270u + 0xA8u));
        const float right = hot::psp_mul(float_at(game, settings + 0x600u), float_at(game, block + 0x270u + 0xACu));
        const float slip = (left - right) - d;
        put_float(game, weights + 4u,
                  band_weight(slip, float_at(game, table + 0x38u), float_at(game, table + 0x34u)));
    }
    if (word(game, table + 0x3Cu) != 0u) {
        const float scale = word(game, table + 0x40u) != 0u ? input : float_at(game, settings + 0x6F8u);
        float spread = hot::psp_mul(scale + scale, float_at(game, block + 0x2Cu));
        const u32 first = func_08955300(game, self, 2u);
        const float before = float_at(game, first + 0x34u);
        const u32 second = func_08955300(game, self, 3u);
        float difference = float_at(game, second + 0x34u) - before;
        if (spread < 0.0f) {
            spread = -spread;
            difference = -difference;
        }
        put_float(game, weights + 8u,
                  band_weight(difference - spread, float_at(game, table + 0x48u), float_at(game, table + 0x44u)));
    }
}

// func_0895BABC(this) -> whether func_0895B59C allows: then the feedback record (+0x778 of the car +0x8)
// is cleared (+0x4..+0x10).
GT_FUNCTION(0x0895BABCu, func_0895BABC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        if (func_0895B59C(game, self) == 0u) {
            return;
        }
    }
    const u32 record = word(game, self + 8u) + 1912u;
    for (const u32 at : {16u, 4u, 8u, 12u}) put(game, record + at, 0u);
}

// func_0895BB08(this) -> 1 when func_0895B59C(this) holds, the global flag at 0x08CF35A0 is set and
// this->ptr8's word at +0x778 is set.
GT_FUNCTION(0x0895BB08u, func_0895BB08, Word, (Game &game, u32 self)) {
    constexpr u32 kWorldFlag = 0x08CF35A0u;
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (func_0895B59C(game, self) != 0u && word(game, kWorldFlag) != 0u &&
        word(game, word(game, self + 0x8u) + 0x778u) != 0u) {
        result = 1u;
    }
    return result;
}

// func_0895BB58(this, on): when func_0895B59C allows, the car's (+0x8) feedback switch +0x778 = on.
GT_FUNCTION(0x0895BB58u, func_0895BB58, Void, (Game &game, u32 self, u32 a1)) {
    const u32 on = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        if (func_0895B59C(game, self) == 0u) return;
    }
    const u32 record = word(game, self + 8u);
    put(game, record + 1912u, 0u);
    if (on != 0u) put(game, record + 1912u, 1u);
}

GT_FUNCTION(0x0895BBA4u, func_0895BBA4, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x11u) == 1u ? 1u : 0u;
}

// func_0895BBB4(this) -> whether the byte at +0x11 is 2.
GT_FUNCTION(0x0895BBB4u, func_0895BBB4, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x11u) == 2u ? 1u : 0u;
}

// func_0895BBC4(this) -> whether the byte at +0x11 is 1 or 2.
GT_FUNCTION(0x0895BBC4u, func_0895BBC4, Word, (Game &game, u32 a0)) {
    return static_cast<u8>(u8_at(game, a0 + 0x11u) - 1u) < 2u ? 1u : 0u;
}

// func_0895BBD8(this, float *value, float *ratio) -> whether func_0895BBA4 allows: below the floor (+0x48 x
// 0.1047) the ratio is 1; otherwise ratio = floor / value, raised to the gear's minimum (+0x58 + 4 x byte
// +0x10) and value scaled by it.
GT_FUNCTION(0x0895BBD8u, func_0895BBD8, Void, (Game &game, u32 self, u32 value, u32 ratio)) {
    {
        Frame frame(game, 0x10u);
        if (func_0895BBA4(game, self) == 0u) {
            return;
        }
    }
    const float x = float_at(game, value);
    const float floor_value =
        hot::psp_mul(static_cast<float>(static_cast<s32>(u16_at(game, self + 0x48u))), std::bit_cast<float>(0x3DD67750u));
    if (x < floor_value) {
        put(game, ratio, std::bit_cast<u32>(1.0f));
    } else {
        const float r = floor_value / x;
        put(game, ratio, std::bit_cast<u32>(r));
        const float minimum = float_at(game, self + (u8_at(game, self + 0x10u) << 2) + 0x58u);
        if (r < minimum) put(game, ratio, std::bit_cast<u32>(minimum));
        put(game, value, std::bit_cast<u32>(hot::psp_mul(x, float_at(game, ratio))));
    }
}

// 0x0895BD2C (a0 = object; f12 stays the caller's until the last call): a follow-the-target float. The shared state is word(a0+8) and
// the table base word(a0+0xC) + 0x270. The current value (+0x5F0, kept in f20, starting at 1.0 or the table entry at +0x58 + 4 * kind)
// moves toward a target by factor * f0-of-0x0895549C * the previous step (+0x5F0): the target comes from byte +0x5F8 / +0x5F9 and, when
// 0x0895BBA4 agrees, from a halfword at +0x48 scaled and clamped between the table entry and 1.0; the constants are the floats at
// 0x08CDE4F0 / 4F4 / 4FC / 500. Byte +0x512 is set when it moves and no flag byte (+0xE, +4) forbids it. The result is the stored value
// times 0x089491A0(a0, f12 = the float at +0x534) (f0; v0 = that call's).
GT_FUNCTION(0x0895BD2Cu, func_0895BD2C, Float, (Game &game, u32 a0)) {
    const u32 self = a0;  // s4
    Frame frame(game, 0x40u);
    float current = 1.0f;  // f20
    const u32 table = word(game, self + 0xCu) + 0x270u;  // s2
    const u32 state = word(game, self + 8u);              // s1
    const float first = func_0895549C(game, a0);
    const float scale = first;  // f24
    func_0895BC94(game);
    const u32 kind = static_cast<u8>(static_cast<u8>(u8_at(game, (state + 0x5F8u))));  // s0
    const float rate = float_at(game, state + 0x534u);  // f23
    const bool small = kind < 2u;                  // s3
    const float gain = float_at(game, state + 0x530u);  // f22
    if (!small) current = float_at(game, table + kind * 4u + 0x58u);
    if (static_cast<u8>(static_cast<u8>(u8_at(game, (state + 0x5F9u)))) == 1u && kind != 0u) {
        const float span = float_at(game, state + 0x5E8u);  // f21
        current = float_at(game, state + 0x590u) / span;
        if (1.0f < current) {
            current = 1.0f;
        } else {
            const float lower = float_at(game, table + static_cast<u8>(static_cast<u8>(u8_at(game, (table + 0x10u)))) * 4u + 0x58u);
            if (current < lower) current = lower;
        }
        float target;       // f4
        float factor;       // f0
        u32 may_flag;       // v1
        if (func_0895BBA4(game, table) != 0u) {
            const float hundredth = hot::psp_mul(static_cast<float>(static_cast<s32>(static_cast<u16>(u16_at(game, (table + 0x48u))))), std::bit_cast<float>(0x3DD67750u));  // f3
            const float blend = hot::psp_mul(gain, std::bit_cast<float>(0x3ECCCCCDu)) + std::bit_cast<float>(0x3F19999Au);  // f2
            const float demand = hot::psp_mul(hundredth, blend);  // f3
            target = 1.0f;
            if (demand < span) {
                target = demand / span;
                const float lower = float_at(game, table + static_cast<u8>(static_cast<u8>(u8_at(game, (table + 0x10u)))) * 4u + 0x58u);
                if (target < lower) {
                    target = lower;
                } else if (1.0f < target) {
                    target = 1.0f;
                }
            }
            const float low = float_at(game, 0x08CDE4FCu);
            const float high = float_at(game, 0x08CDE500u);
            factor = low + hot::psp_mul(gain, high - low);
            may_flag = 0u;
        } else {
            target = 1.0f;
            if (!small) target = float_at(game, table + kind * 4u + 0x58u);
            factor = (target < current) ? float_at(game, 0x08CDE4F4u) : float_at(game, 0x08CDE4F0u);
            may_flag = 1u;
            if (static_cast<u8>(static_cast<u8>(u8_at(game, (state + 0xEu)))) == 0u) may_flag = (static_cast<u8>(static_cast<u8>(u8_at(game, (state + 4u)))) != 0u) ? 0u : 1u;
        }
        const float step = hot::psp_mul(factor, scale);  // f1
        if (!(current == target)) {
            const float previous = hot::psp_mul(step, float_at(game, state + 0x5F0u));  // f0
            bool reached = false;
            if (current < target) {
                current = current + previous;
                if (target <= current) {
                    current = target;
                    reached = true;
                }
            } else {
                current = current - previous;
                if (current <= target) {
                    current = target;
                    reached = true;
                }
            }
            if (!reached && may_flag != 0u) put8(game, state + 0x512u, 1u);
        }
    }
    put_float(game, state + 0x5F0u, current);
    const float last = func_089491A0(game, self, rate);
    return hot::psp_mul(current, last);
}

// func_0895BFC4(this): for the four indices i = 0..3: s0 = func_08955300(this, i) (the result is kept) and func_089554A8(this, i) answers w. With t = [[this + 0xC] + 0x270 + (i >> 1) * 4 + 0xA8]
// the record s0 gets [s0 + 0x9C] = -t * ([s0 + 0x94] + [s0 + 0x98]) (stored once), then + t * ([w + 4] * [s0 + 0x48] - [w] * [s0 + 0x44]) (stored again); when [s0 + 0x34] is not zero the value
// loses [s0 + 0x90] if [s0 + 0x34] > 0 and gains it otherwise (a NaN takes the second way: both compares are false). v0 = w and v1 = the last table address as the instructions leave them.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a non-zero [s0 + 0x34] that is not above 0 (the `bc1f` taken: [s0 + 0x9C] = sum + [s0 + 0x90], the delay slot of the `bc1f` having loaded it); the routes only take the zero and the positive ones.
GT_FUNCTION(0x0895BFC4u, func_0895BFC4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 table = word(game, self + 0xCu) + 0x270u;
    u32 entry_w = 0u;
    for (u32 i = 0; i != 4u; ++i) {
        const u32 s0 = func_08955300(game, self, i);
        entry_w = func_089554A8(game, self, i);
        const u32 row = ((i >> 1) << 2) + table;
        const float t = float_at(game, row + 0xA8u);
        const float sum = float_at(game, s0 + 0x94u) + float_at(game, s0 + 0x98u);
        const float neg_t = float_of(bits_of(t) ^ 0x80000000u);
        float result = hot::psp_mul(neg_t, sum);
        const float factor = float_at(game, s0 + 0x34u);
        put_float(game, s0 + 0x9Cu, result);
        const float cross = hot::psp_mul(float_at(game, entry_w + 4u), float_at(game, s0 + 0x48u)) - hot::psp_mul(float_at(game, entry_w), float_at(game, s0 + 0x44u));
        result = result + hot::psp_mul(t, cross);
        put_float(game, s0 + 0x9Cu, result);
        if (!(factor == 0.0f)) {
            if (0.0f < factor) put_float(game, s0 + 0x9Cu, result - float_at(game, s0 + 0x90u));
            else put_float(game, s0 + 0x9Cu, result + float_at(game, s0 + 0x90u));
        }
    }
}

} // namespace gt::game
