// Functions from 08958000 on, in address order.
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089582F8u, func_089582F8, Word, (Game &game, Ptr<Object_089582F8> self)) {
    self->f14 = 0u;
    self->f0 = 0u;
    put8(game, self + 0x14u, 1u);
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu}) put(game, self + offset, 0u);
    return 1u;
}

GT_FUNCTION(0x08958324u, func_08958324, Void, (Game &game, u32 a0)) {
    func_089582F8(game, a0);
}

GT_FUNCTION(0x0895832Cu, func_0895832C, Word, (Game &game, Ptr<Object_08838DA8_1> a0, Ptr<Object_08838DA8_1> a1)) {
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
    Ptr<Object_08958354_source> source = 0x08CDE1B4u;
    Ptr<Object_08958354_target> target = 0x08CF3440u;
    const float milli = float_of(0x3A83126Fu), hundred = float_of(0x42C80000u), ninth = float_of(0x3E8E38E4u);
    u32 first = 0u;
    for (int record = 0; record < 6; ++record) {
        const u32 b2 = source->f2;
        const u32 b1 = source->f1;
        const u32 b3 = source->f3;
        const u32 b4 = source->f4;
        const u32 b5 = source->f5;
        first = source->f0;
        target->f4 = hot::psp_mul(static_cast<float>(static_cast<s32>(b1)), milli);
        target->fC = hot::psp_mul(static_cast<float>(static_cast<s32>(b3)), milli);
        target->f10 = hot::psp_mul(static_cast<float>(static_cast<s32>(b4)), ninth);
        target->f14 = hot::psp_mul(static_cast<float>(static_cast<s32>(b5)), ninth);
        target->f0 = static_cast<u8>(first);
        target->f8 = static_cast<float>(static_cast<s32>(b2)) / hundred;
        ++source;
        ++target;
    }
}

// The force of wheel a1's suspension at travel f12 (0 when the car type's table at 0x08CF3440 + 24 * type, type the
// byte +0x140E of the state *(a0 + 0xC), says the axle has none). Per axle (a1 >> 1) the state holds a 116-byte block
// at +0x360: below its rest point +0 a bump term -(d * d * k), k at +0x3C; the spring func_08958410(a0, a1, f12) times
// +0x14 subtracted; and, while the travel past +0x10 plus the spring stays negative, a damper half (table +8, scaled by
// x / -(table +4) when x is beyond -(table +4), times the axle's +0x13D0).
GT_FUNCTION(0x089584F4u, func_089584F4, Float, (Game &game, Ptr<Car> a0, u32 a1, float travel)) {
    const Frame original_frame(game, 0x30u);
    const Ptr<CarRecord> state = a0->record;
    const u32 type = state->f140E;
    const Ptr<Object_089584F4_table> table = 0x08CF3440u + (type << 5u) - (type << 3u);
    const auto axle = static_cast<u32>(static_cast<s32>(a1) >> 1);
    if (table->f0 == 0u) {
        return 0.0f;
    }
    float bump = 0.0f;
    const float below = travel - state->f360[0u].f0[((axle << 5u) - (axle << 2u)) + axle];
    if (below < 0.0f) bump = -hot::psp_mul(hot::psp_mul(below, below), state->f360[0u].f3C[((axle << 5u) - (axle << 2u)) + axle]);
    const float offset = travel - state->f360[0u].f10[((axle << 5u) - (axle << 2u)) + axle];
    const float spring = func_08958410(game, a0, a1);
    const float x = offset + spring;
    float damper = 0.0f;
    if (x < 0.0f) {
        const float limit = -table->f4;
        float rate = table->f8;
        const float scaled = hot::psp_mul(x, rate);
        if (limit < x) rate = scaled / limit;
        damper = hot::psp_mul(hot::psp_mul(rate, state->f13D0[axle]), 0.5f);
    }
    return bump + (damper - hot::psp_mul(spring, state->f360[0u].f10[(((axle << 5u) - (axle << 2u)) + axle) + 1u]));
}

// func_0895861C(this): with the setup's (+0xC) flag +0x140E, each wheel's (func_08955300) +0xCC loses the
// load func_08958410 gives, and half of the sum weighted by the axle's other-end factor (+0x20 / +0x24)
// goes into the car's (+0x8) +0x18; then func_08954870(this).
GT_FUNCTION(0x0895861Cu, func_0895861C, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarRecord> setup = self->record;
    if (setup->f140E == 0u) return;
    {
        Frame frame(game, 0x30u);
        float sum = 0.0f;
        for (u32 i = 0u; i < 4u; ++i) {
            const float load = func_08958410(game, self, i);
            const Ptr<Object_0895861C_wheel> wheel = func_08955300(game, self, i);
            wheel->fCC -= load;
            const float factor = setup->f20[1u - static_cast<u32>(static_cast<s32>(i) >> 1)];
            sum = sum - hot::psp_mul(load, factor);
        }
        const Ptr<CarState> car = self->state;
        car->position[2u] += hot::psp_mul(sum, 0.5f);
    }
    func_08954870(game, self);
}

GT_FUNCTION(0x089588F0u, func_089588F0, Word, (Game &game, Ptr<Car> a0)) {
    Ptr<CarRecord> kept_v1 = 0u;
    kept_v1 = a0->record;
    return (u8_at(game, kept_v1 + 0x52u) ^ 6u) == 0u ? 1u : 0u;
}

// func_08958904(this) -> when func_089588F0(this) holds, whether this->ptr8's byte at +0x780 is set.
GT_FUNCTION(0x08958904u, func_08958904, Word, (Game &game, Ptr<Car> self)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (func_089588F0(game, self) != 0u)
        result = u8_at(game, self->state + 0x780u) != 0u ? 1u : 0u;
    return result;
}

// Calls 0x08958904 on a0; when it reports success, returns word(self+8)+0x77C in f0 and v0, else f0 = 0
// with v0 = 0.
GT_FUNCTION(0x08958940u, func_08958940, Float, (Game &game, Ptr<Car> self)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 result = func_08958904(game, self);
        answer = result;
    }
    if (answer != 0u) {
        const Ptr<CarState> member = self->state;
        return member->f778.f4;
    }
    return 0.0f;
}

// func_08958AD8(this, t): when func_08958904 allows, the +0x8 state's +0x778 moves toward 1 / func_089468C0
// (the context at 0x08CF3514, t) by the step at 0x08CF34D0 times func_0895549C, without overshooting.
GT_FUNCTION(0x08958AD8u, func_08958AD8, Void, (Game &game, Ptr<Car> self, float t)) {
    Frame frame(game, 0x20u);
    if (func_08958904(game, self) == 0u) return;
    const Ptr<CarState> state = self->state;
    const float limit = 1.0f / func_089468C0(game, 0x08CF3514u, t);
    const float base = float_at(game, 0x08CF34D0u);
    const float step = hot::psp_mul(base, func_0895549C(game, self));
    const float current = state->f778.f0;
    float value;
    if (current < limit) {
        value = step + current;
        if (limit < value) value = limit;
    } else {
        value = current - step;
        if (value < limit) value = limit;
    }
    state->f778.f0 = value;
}

// func_08958B94(this, on): when func_089588F0 allows, the feedback byte +0x780 of the car (+0x8) = on.
GT_FUNCTION(0x08958B94u, func_08958B94, Void, (Game &game, Ptr<Car> self, u32 a1)) {
    const u32 on = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        if (func_089588F0(game, self) == 0u) return;
    }
    const Ptr<Object_08958B94_record> record = self->state + 1912u;
    record->f8 = 0u;
    if (on != 0u) record->f8 = 1u;
}

// func_08958BE4(this): +0x5C = -11, +0x28 = +0x24 = 0, the 12 words from +0x2C cleared.
GT_FUNCTION(0x08958BE4u, func_08958BE4, Void, (Game &game, Ptr<World> self)) {
    self->f5C = 0xFFFFFFF5u;
    self->f28 = 0u;
    self->f24 = 0u;
    for (u32 k = 0u; k < 12u; ++k) self->f2C[k] = 0u;
}

GT_FUNCTION(0x08958D40u, func_08958D40, Word, (Game &game, Ptr<World> self)) {
    return self->f24;
}

GT_FUNCTION(0x08958D48u, func_08958D48, Void, (Game &game, Ptr<World> a0, u32 a1)) {
    func_089593DC(game, a0, a1);
}

// 0x08958D50 (a0 = object, a1 = a value passed through): func_0894CFF8(a0) names a record whose byte at +3 is held
// against 4; unless it is 4, when the object at +0x1C exists it is called through the virtual at its vtable +8 with
// a1 = the value and a2 = a 0x34-byte stack block (-1 then zeros). Then func_089593DC(a0, a1) answers.
GT_FUNCTION(0x08958D50u, func_08958D50, Void, (Game &game, Ptr<World> self, u32 value)) {
    Frame frame(game, 0x50u);
    const Ptr<Object_08958D50_record> record = func_0894CFF8(game, self, value);
    const u32 kind = static_cast<u32>(static_cast<s32>(static_cast<s8>((record->f8->f3))));
    if (kind != 4u) {
        const Ptr<Object_088A11F8> object = self->f1C;
        if (object != 0u) {
            put(game, frame.at(0u), 0xFFFFFFFFu);
            for (u32 offset = 4u; offset <= 0x30u; offset += 4u) put(game, frame.at(offset), 0u);
            call_table(game, object->f0, 8u, {object, value, frame.at(0u)});
        }
    }
    func_089593DC(game, self, value);
}

// func_0895900C(this, i): func_0895A050(this, i); then, unless car i (func_0894CFF8) is in state 4, the
// listener (+0x1C) gets its snapshot (func_0895A0D8 with func_08958D40) through its virtual +0x8(i, &snapshot).
GT_FUNCTION(0x0895900Cu, func_0895900C, Void, (Game &game, Ptr<World> self, u32 i)) {
    Frame frame(game, 0x50u);
    (void)func_0895A050(game, self, i);
    const Ptr<Car> car = func_0894CFF8(game, self, i);
    if (static_cast<s8>(u8(car->state->f3)) == 4) return;
    if (self->f1C == 0u) return;
    (void)func_0895A0D8(game, car, frame.at(0u), func_08958D40(game, self));
    const Ptr<Object_088A11F8> listener = self->f1C;
    call_pointer(game, listener->f0->f8, {listener, i, frame.at(0u)});
}

GT_FUNCTION(0x08959180u, func_08959180, Word, (Game &game, Ptr<World> a0, u32 a1)) {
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
GT_FUNCTION(0x089593DCu, func_089593DC, Void, (Game &game, Ptr<World> self, s32 requested)) {
    Frame frame(game, 0x20u);
    const s32 count = signed_of(self->f8);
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
        const Ptr<Object_089593B8> record = func_08959180(game, self, static_cast<u32>(first));
        ++first;
        if (only == -1) (void)gt_libc_memset(game, pointer_cast<u8>(record), 0u, 0xD4u);
        record->f74 = 1u;
        record->f9C = 0xFFFFFFFFu;
        record->f0 = 0xFFFFFFFFu;
        record->f76 = 0u;
        record->f4.f0 = 0xFFFFFFFFu;
        record->f38 = 0xFFFFFFFFu;
        record->f3C.f0 = 0xFFFFFFFFu;
        record->f70 = 0xFFFFFFFFu;
        record->f75 = 0u;
        record->f77 = 0u;
        record->f78 = 0u;  // the delay slot of the jal
        func_089593B8(game, record);
        if (last < first) break;
    }
}

// func_089594D8(): converts byte tables of the static block at 0x08CDE1xx into float tables around 0x08CF35xx. For i below 6: dst[0x08CF3588 + 4i] = (float)byte[0x08CDE218 + i + 8], dst[0x08CF3570 + 4i] = (float)(byte[0x08CDE218 + i] * 10). Then with b = byte[0x08CDE1FC]: word 0x08CF3550 = 6 * b; float 0x08CF354C = (100 - byte[0x08CDE1FD]) / (float)(600 * b) when 6 * b > 0, else 0. The remaining bytes of the block at 0x08CDE1F4 become floats: +0xB / 100 -> 0x08CDE22C; signed +0x1C / +0x1D / +0x1E -> 0x08CF3548 / 0x08CF3544 / 0x08CF3540 (unscaled); +0x10 -> 0x08CF3568, +0x11 -> 0x08CF355C, +0x20 -> 0x08CF3558, +0x21 -> 0x08CF3554, +0x22 -> 0x08CF3560, +0x23 -> 0x08CF356C and signed +0x1F -> 0x08CF3564, each times 0.1f. v0 = the lui of the last store's address pair.
// Branches the routes do not take (checked against the asm by hand): a zero count byte at 0x08CDE1FC (six <= 0: no ratio).
GT_FUNCTION(0x089594D8u, func_089594D8, Void, (Game &game)) {
    const auto as_float = [](u32 integer) { return static_cast<float>(static_cast<s32>(integer)); };
    for (u32 i = 0u; i < 6u; ++i) {
        const u32 low = u8_at(game, 0x08CDE218u + i);
        const u32 high = u8_at(game, 0x08CDE218u + i + 8u);
        put_float(game, 0x08CF3588u + 4u * i, as_float(high));
        put_float(game, 0x08CF3570u + 4u * i, as_float(low * 10u));
    }
    const Ptr<Object_089594D8_base> base = 0x08CDE1F4u;
    const u32 count = base->f8;
    const u32 six = count * 8u - count * 2u;
    put(game, 0x08CF3550u, six);
    put(game, 0x08CF354Cu, 0u);
    if (signed_of(six) > 0) {
        const u32 scaled = count * 600u;
        const u32 remaining = 100u - base->f9;
        put_float(game, 0x08CF354Cu, as_float(remaining) / as_float(scaled));
    }
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);
    const float hundred = 100.0f;
    const float f5 = as_float(static_cast<u32>(static_cast<s32>(static_cast<s8>(base->fB)))) / hundred;
    const float f11 = as_float(static_cast<u32>(static_cast<s32>(static_cast<s8>(base->f1F))));
    const float f4 = as_float(base->f10);
    const float f6 = as_float(base->f11);
    const float f9 = as_float(base->f20);
    const float f7 = as_float(base->f21);
    const float f8 = as_float(base->f22);
    const float f10 = as_float(base->f23);
    const float f12 = as_float(static_cast<u32>(static_cast<s32>(static_cast<s8>(base->f1C))));
    const float f13 = as_float(static_cast<u32>(static_cast<s32>(static_cast<s8>(base->f1D))));
    const float f1 = as_float(static_cast<u32>(static_cast<s32>(static_cast<s8>(base->f1E))));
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

GT_FUNCTION(0x089596B0u, func_089596B0, Void, (Game &game, Ptr<World> a0, u32 a1)) {
    Ptr<Object_089596B0_answer> answer = 0u;
    {
      Frame frame(game, 0x10u);
      {
          const Ptr<Object_089596B0_answer> result = func_08959180(game, a0, a1);
          answer = result;
      }
  }
    answer->f78 = 2u;
}

// func_089596D4(this): decrements the countdown byte at +0x78 of func_08959180(this), if not 0.
GT_FUNCTION(0x089596D4u, func_089596D4, Void, (Game &game, Ptr<World> a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_089596D4_owner> owner = func_08959180(game, a0, a1);
    const u32 count = owner->f78;
    if (count != 0u) owner->f78 = static_cast<u8>(count - 1u);
}

// 0x08959B58 (a0 = the object; v0 = the last record address): for i = 0, 1, 2: a target value (i = 0: 0x089564E4(object); 1: 0x089564D8(object); 2: the float at
// word(object + 8) + 0x6E0) and the record 0x08959180(word(object), byte [word(object + 8)]) + i * 4 whose floats +0x7C (position) and +0x8C (rate) are advanced: with
// the gains g1 = [0x08CF3570 + i * 4] and g2 = [0x08CF3588 + i * 4], d = (g1 * (target - position) - g2 * rate) * k (k = the constant 0x3C88AB7C): rate += d, position += rate * k.
GT_FUNCTION(0x08959B58u, func_08959B58, Void, (Game &game, Ptr<Car> object)) {
    Frame frame(game, 0x40u);
    const float k = std::bit_cast<float>(0x3C88AB7Cu);
    const Ptr<CarState> state = object->state;
    const u32 state_byte = state->f0[0u];
    for (u32 i = 0; i < 3u; ++i) {
        float target = 0.0f;
        if (i == 0u) {
            const float answer = func_089564E4(game, object);
            target = answer;
        } else if (i == 1u) {
            const float answer_2 = func_089564D8(game, object);
            target = answer_2;
        } else {
            target = state->f6E0;
        }
        const u32 record = func_08959180(game, object->world, state_byte) + 4u * i;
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
GT_FUNCTION(0x08959EE4u, func_08959EE4, Void, (Game &game, Ptr<World> a0, u32 a1)) {
    Ptr<Object_08959EE4_answer_2> answer_2 = 0u;
    u32 answer = 0u;
    const auto i = static_cast<s32>(a1);
    if (i < 0) return;
    answer = i < static_cast<s32>(a0->f8) ? 1u : 0u;
    if (answer == 0u) return;
    {
        Frame frame(game, 0x10u);
        answer_2 = func_08959180(game, a0, a1);
    }
    answer_2->fA0 = 1u;
}

GT_FUNCTION(0x08959F1Cu, func_08959F1C, Void, (Game &game, Ptr<World> a0, u32 a1)) {
    Ptr<Object_08959F1C_answer_2> answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    if (static_cast<s32>(a1) < 0) return;
    answer = static_cast<s32>(a1) < static_cast<s32>(a0->f8) ? 1u : 0u;
    if (answer == 0u) return;
    {
                                                                                                                                                                                                                const Ptr<Object_08959F1C_answer_2> result = func_08959180(game, a0, a1);
                                                                                                                                                                                                                answer_2 = result;
                                                                                                                                                                                                            }
    answer_2->fA0 = 3u;
}

// func_08959F54(this, i): for i == -1 (and i below the count +0x8): the 13 words +0xA0..+0xD0 of every record func_08959180(this, k) cleared.
GT_FUNCTION(0x08959F54u, func_08959F54, Void, (Game &game, Ptr<World> self, u32 index)) {
    const u32 count = self->f8;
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
GT_FUNCTION(0x0895A004u, func_0895A004, Void, (Game &game, Ptr<World> self, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    if (i < 0 || !(i < static_cast<s32>(self->f8))) return;
    Frame frame(game, 0x10u);
    const Ptr<Object_0895A004_car> car = func_08959180(game, self, a1);
    const u32 next = car->f76 + 1u;
    car->f76 = static_cast<s32>(next) < 5 ? static_cast<u8>(static_cast<u8>(next)) : 1u;
}

// Fills `record` from the object's state (+8) and its animation: `header` at +0, flag byte, packed angles, positions and two
// clamped halfwords at +0x2C built from the floats of the four entries given by func_08955300.
GT_FUNCTION(0x0895A0D8u, func_0895A0D8, Void, (Game &game, Ptr<Car> object, Ptr<Object_0895A0D8_1> record, u32 header)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_0895A0D8_state> state = pointer_cast<Object_0895A0D8_state>(object->state);
    record->f0 = header;
    const Ptr<Object_0895A0D8_animation> animation = func_08959180(game, object->world, state->f0);
    record->f4 = 0u;
    record->f7 = animation->f76;
    const u32 level = state->f5F8;
    record->f4 = level < 0x10u ? level : 0xFu;
    const u32 extra = func_08955990(game, object);
    u32 flags = record->f4;
    if (extra != 0u) {
        flags |= 0x10u;
        record->f4 = flags;
    }
    flags = (u32(state->f5F9) << 5) | flags;
    record->f4 = flags;
    record->f30 = state->f58E;
    const float fifteen = 15.0f;
    const float half_degree = float_of(0x3C0EFA35u);  // in radians
    const u32 first_angle = truncated_word(psp_mul(state->f534, fifteen));
    const u32 second_angle = truncated_word(psp_mul(state->f538, fifteen));
    record->f5 = (first_angle << 4) | second_angle;
    const float divided = state->f520 / half_degree;
    record->f6 = truncated_word(divided);
    for (u32 i = 0u; i != 2u; ++i) {
        record->f8[i] = state->f10[i];
        record->f14[i] = state->f6CC[i];
    }
    record->f10 = state->f704;
    record->f1C = state->f6F8;
    record->f20 = animation->f7C;
    record->f24 = animation->f80;
    record->f28 = animation->f84;
    put(game, frame.at(4u), 0u);
    put(game, frame.at(0u), 0u);
    for (u32 i = 0u; i != 4u; ++i) {
        const Ptr<Object_0895A0D8_entry> entry = func_08955300(game, object, i);
        const float second = entry->f8C;
        const float first = entry->f88;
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
        record->f2C[i] = value;
    }
}

// func_0895B58C(this) -> whether the byte at +0x1 is 7.
GT_FUNCTION(0x0895B58Cu, func_0895B58C, Word, (Game &game, Ptr<Object_088A6068_1> a0)) {
    return a0->f1 == 7u ? 1u : 0u;
}

// func_0895B59C(this) -> whether the byte at +0x52 of the object at +0xC is 7.
GT_FUNCTION(0x0895B59Cu, func_0895B59C, Word, (Game &game, Ptr<Car> a0)) {
    const Ptr<CarRecord> object = a0->record;
    return object->f52 == 7u ? 1u : 0u;
}

// func_0895B744(this, float *a, float *b) -> whether the slip feedback (settings 0x08CF35A0) applies: from
// the car's slip +0x564 (> 1 over, else under), the record +0x778 gets the weighted excess at +0x10 / +0xC
// and a / b the remainders; 0 for a car in state 2 or flagged, or without a target (+0x778).
GT_FUNCTION(0x0895B744u, func_0895B744, Word, (Game &game, Ptr<Car> self, Ptr<float> a, Ptr<float> b)) {
    constexpr u32 kSettings = 0x08CF35A0u;
    {
        Frame frame(game, 0x10u);
        if (func_0895B59C(game, self) == 0u) return 0u;
    }
    if (word(game, kSettings) == 0u) return 0u;
    const Ptr<CarState> record = self->state;
    if (record->f3 == 2) return 0u;
    if (record->fE != 0u) return 0u;
    const Ptr<Object_089481B8_record> target = record + 1912u;
    const u32 present = bits(record->f778.f0);
    target->fC = 0.0f;
    target->f10 = 0.0f;
    if (present == 0u) return 0u;
    const float slip = record->f564;
    float out_a = 0.0f, out_b;
    if (1.0f < slip) {
        float over = slip - 1.0f;
        if (1.0f < over) over = 1.0f;
        target->f10 = word(game, kSettings + 4u) != 0u ? hot::psp_mul(over, over) : over;
        target->f10 = hot::psp_mul(target->f10, float_at(game, kSettings + 8u));
        float rest = over - float_at(game, kSettings + 12u);
        if (rest < 0.0f) rest = 0.0f;
        out_b = hot::psp_mul(rest, float_at(game, kSettings + 16u));
    } else {
        const float under = 1.0f - slip;
        target->fC = word(game, kSettings + 20u) != 0u ? hot::psp_mul(under, under) : under;
        target->fC = hot::psp_mul(target->fC, float_at(game, kSettings + 24u));
        float rest = under - float_at(game, kSettings + 28u);
        if (rest < 0.0f) rest = 0.0f;
        out_b = 0.0f;
        out_a = hot::psp_mul(rest, float_at(game, kSettings + 32u));
    }
    if (record->f3 == 2) return 0u;
    if (record->fE != 0u) return 0u;
    *a = out_a;
    *b = out_b;
    return 1u;
}

// 0x0895B8C4 (a0 = a state object: +8 and +0xC are two sub-objects; f12 = a value): 0x0895B59C(self) gates
// everything (0 when it answers zero). r = self[8] and q = self[0xC]; r + 0x778 has its words +4 / +8 cleared, and
// 0x08B498AC(sp + 4, sp, r[0x51C]) fills two floats at sp. The global 0x08CF35A0 (all fields in .bss) then selects a
// first weight at r + 0x778 + 4: T[0x2C] nonzero picks t = x when T[0x30] != 0 else r[0x6F8], and the weight is
// 1.0 when T[0x38] <= d, 0.0 when d <= -T[0x34], else (d + T[0x34]) / (T[0x38] + T[0x34]). T[0x3C] does the same for
// a second weight at +8 from q[0x2C] and the [0x34] floats of 0x08955300(self, 2) and (self, 3). v0 = 0 or 1.
GT_FUNCTION(0x0895B8C4u, func_0895B8C4, Void, (Game &game, Ptr<Car> self, float input)) {
    Frame frame(game, 0x40u);
    if (func_0895B59C(game, self) == 0u) {
        return;
    }
    const Ptr<CarState> settings = self->state;
    const Ptr<Object_08954B78_state_at_> weights = settings + 0x778u;
    weights->f4 = 0.0f;
    weights->f8 = 0.0f;
    const Ptr<CarRecord> block = self->record;
    func_08B498AC(game, frame.at(4u), frame.at(0u), settings->f51C);
    const Ptr<Object_0895B8C4_table> table = 0x08CF35A0u;
    const auto band_weight = [](float value, float high, float band) {
        if (high <= value) return 1.0f;
        if (value <= -band) return 0.0f;
        return (value + band) / (high + band);
    };
    if (table->f2C != 0u) {
        const float scale = table->f30 != 0u ? input : float(settings->f6F8);
        const float rate = block->f10[0u];
        const float c = settings->speed;
        const float p = settings->f6C8 - hot::psp_mul(scale, rate);
        const float d = (hot::psp_mul(c, float_at(game, frame.at(0u))) - hot::psp_mul(p, float_at(game, frame.at(4u)))) - c;
        const float left = hot::psp_mul(settings->f5FC[0u], block->f270.fA8[0u]);
        const float right = hot::psp_mul(settings->f5FC[1u], block->f270.fA8[1u]);
        const float slip = (left - right) - d;
        weights->f4 = band_weight(slip, table->f38, table->f34);
    }
    if (table->f3C != 0u) {
        const float scale = table->f40 != 0u ? input : float(settings->f6F8);
        float spread = hot::psp_mul(scale + scale, block->f28[1u]);
        const Ptr<Object_0895B8C4_first> first = func_08955300(game, self, 2u);
        const float before = first->f34;
        const Ptr<Object_0895B8C4_second> second = func_08955300(game, self, 3u);
        float difference = second->f34 - before;
        if (spread < 0.0f) {
            spread = -spread;
            difference = -difference;
        }
        weights->f8 = band_weight(difference - spread, table->f48, table->f44);
    }
}

// func_0895BABC(this) -> whether func_0895B59C allows: then the feedback record (+0x778 of the car +0x8)
// is cleared (+0x4..+0x10).
GT_FUNCTION(0x0895BABCu, func_0895BABC, Void, (Game &game, Ptr<Car> self)) {
    {
        Frame frame(game, 0x10u);
        if (func_0895B59C(game, self) == 0u) {
            return;
        }
    }
    const Ptr<Object_089481B8_record> record = self->state + 1912u;
    for (const u32 at : {16u, 4u, 8u, 12u}) put(game, record + at, 0u);
}

// func_0895BB08(this) -> 1 when func_0895B59C(this) holds, the global flag at 0x08CF35A0 is set and
// this->ptr8's word at +0x778 is set.
GT_FUNCTION(0x0895BB08u, func_0895BB08, Word, (Game &game, Ptr<Car> self)) {
    constexpr u32 kWorldFlag = 0x08CF35A0u;
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (func_0895B59C(game, self) != 0u && word(game, kWorldFlag) != 0u &&
        bits(self->state->f778.f0) != 0u) {
        result = 1u;
    }
    return result;
}

// func_0895BB58(this, on): when func_0895B59C allows, the car's (+0x8) feedback switch +0x778 = on.
GT_FUNCTION(0x0895BB58u, func_0895BB58, Void, (Game &game, Ptr<Car> self, u32 a1)) {
    const u32 on = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        if (func_0895B59C(game, self) == 0u) return;
    }
    const Ptr<CarState> record = self->state;
    record->f778.f0 = 0.0f;
    if (on != 0u) bits(record->f778.f0) = 1u;
}

GT_FUNCTION(0x0895BBA4u, func_0895BBA4, Word, (Game &game, Ptr<Object_0893EB08> a0)) {
    return a0->f11 == 1u ? 1u : 0u;
}

// func_0895BBB4(this) -> whether the byte at +0x11 is 2.
GT_FUNCTION(0x0895BBB4u, func_0895BBB4, Word, (Game &game, Ptr<Object_0893EB08> a0)) {
    return a0->f11 == 2u ? 1u : 0u;
}

// func_0895BBC4(this) -> whether the byte at +0x11 is 1 or 2.
GT_FUNCTION(0x0895BBC4u, func_0895BBC4, Word, (Game &game, Ptr<Object_0893EB08> a0)) {
    return static_cast<u8>(a0->f11 - 1u) < 2u ? 1u : 0u;
}

// func_0895BBD8(this, float *value, float *ratio) -> whether func_0895BBA4 allows: below the floor (+0x48 x
// 0.1047) the ratio is 1; otherwise ratio = floor / value, raised to the gear's minimum (+0x58 + 4 x byte
// +0x10) and value scaled by it.
GT_FUNCTION(0x0895BBD8u, func_0895BBD8, Void, (Game &game, Ptr<Object_0893EB08> self, Ptr<float> value, Ptr<float> ratio)) {
    {
        Frame frame(game, 0x10u);
        if (func_0895BBA4(game, self) == 0u) {
            return;
        }
    }
    const float x = *value;
    const float floor_value =
        hot::psp_mul(static_cast<float>(static_cast<s32>(self->f48[0u])), std::bit_cast<float>(0x3DD67750u));
    if (x < floor_value) {
        *ratio = 1.0f;
    } else {
        const float r = floor_value / x;
        *ratio = r;
        const float minimum = self->f58[self->f10];
        if (r < minimum) *ratio = minimum;
        *value = hot::psp_mul(x, *ratio);
    }
}

// 0x0895BD2C (a0 = object; f12 stays the caller's until the last call): a follow-the-target float. The shared state is word(a0+8) and
// the table base word(a0+0xC) + 0x270. The current value (+0x5F0, kept in f20, starting at 1.0 or the table entry at +0x58 + 4 * kind)
// moves toward a target by factor * f0-of-0x0895549C * the previous step (+0x5F0): the target comes from byte +0x5F8 / +0x5F9 and, when
// 0x0895BBA4 agrees, from a halfword at +0x48 scaled and clamped between the table entry and 1.0; the constants are the floats at
// 0x08CDE4F0 / 4F4 / 4FC / 500. Byte +0x512 is set when it moves and no flag byte (+0xE, +4) forbids it. The result is the stored value
// times 0x089491A0(a0, f12 = the float at +0x534) (f0; v0 = that call's).
GT_FUNCTION(0x0895BD2Cu, func_0895BD2C, Float, (Game &game, Ptr<Car> a0)) {
    const Ptr<Car> self = a0;  // s4
    Frame frame(game, 0x40u);
    float current = 1.0f;  // f20
    const Ptr<Object_0893EB08> table = address_of(self->record->f270);  // s2
    const Ptr<CarState> state = self->state;              // s1
    const float first = func_0895549C(game, a0);
    const float scale = first;  // f24
    func_0895BC94(game);
    const u32 kind = static_cast<u8>(static_cast<u8>(state->f5F8));  // s0
    const float rate = state->f534;  // f23
    const bool small = kind < 2u;                  // s3
    const float gain = state->throttle;  // f22
    if (!small) current = table->f58[kind];
    if (static_cast<u8>(static_cast<u8>(state->f5F9)) == 1u && kind != 0u) {
        const float span = state->f5E8;  // f21
        current = state->f590 / span;
        if (1.0f < current) {
            current = 1.0f;
        } else {
            const float lower = table->f58[static_cast<u8>(static_cast<u8>(table->f10))];
            if (current < lower) current = lower;
        }
        float target;       // f4
        float factor;       // f0
        u32 may_flag;       // v1
        if (func_0895BBA4(game, table) != 0u) {
            const float hundredth = hot::psp_mul(static_cast<float>(static_cast<s32>(static_cast<u16>(table->f48[0u]))), std::bit_cast<float>(0x3DD67750u));  // f3
            const float blend = hot::psp_mul(gain, std::bit_cast<float>(0x3ECCCCCDu)) + std::bit_cast<float>(0x3F19999Au);  // f2
            const float demand = hot::psp_mul(hundredth, blend);  // f3
            target = 1.0f;
            if (demand < span) {
                target = demand / span;
                const float lower = table->f58[static_cast<u8>(static_cast<u8>(table->f10))];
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
            if (!small) target = table->f58[kind];
            factor = (target < current) ? float_at(game, 0x08CDE4F4u) : float_at(game, 0x08CDE4F0u);
            may_flag = 1u;
            if (static_cast<u8>(static_cast<u8>(state->fE)) == 0u) may_flag = (static_cast<u8>(static_cast<u8>(state->f4)) != 0u) ? 0u : 1u;
        }
        const float step = hot::psp_mul(factor, scale);  // f1
        if (!(current == target)) {
            const float previous = hot::psp_mul(step, state->f5F0);  // f0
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
            if (!reached && may_flag != 0u) state->f512 = 1u;
        }
    }
    state->f5F0 = current;
    const float last = func_089491A0(game, self, rate);
    return hot::psp_mul(current, last);
}

// func_0895BFC4(this): for the four indices i = 0..3: s0 = func_08955300(this, i) (the result is kept) and func_089554A8(this, i) answers w. With t = [[this + 0xC] + 0x270 + (i >> 1) * 4 + 0xA8]
// the record s0 gets [s0 + 0x9C] = -t * ([s0 + 0x94] + [s0 + 0x98]) (stored once), then + t * ([w + 4] * [s0 + 0x48] - [w] * [s0 + 0x44]) (stored again); when [s0 + 0x34] is not zero the value
// loses [s0 + 0x90] if [s0 + 0x34] > 0 and gains it otherwise (a NaN takes the second way: both compares are false). v0 = w and v1 = the last table address as the instructions leave them.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a non-zero [s0 + 0x34] that is not above 0 (the `bc1f` taken: [s0 + 0x9C] = sum + [s0 + 0x90], the delay slot of the `bc1f` having loaded it); the routes only take the zero and the positive ones.
GT_FUNCTION(0x0895BFC4u, func_0895BFC4, Void, (Game &game, Ptr<Car> self)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_0893EB08> table = address_of(self->record->f270);
    Ptr<Object_0895BFC4_entry_w> entry_w = 0u;
    for (u32 i = 0; i != 4u; ++i) {
        const Ptr<Object_0895BFC4_s0> s0 = func_08955300(game, self, i);
        entry_w = func_089554A8(game, self, i);
        const float t = table->fA8[i >> 1];
        const float sum = s0->f94 + s0->f98;
        const float neg_t = float_of(bits_of(t) ^ 0x80000000u);
        float result = hot::psp_mul(neg_t, sum);
        const float factor = s0->f34;
        s0->f9C = result;
        const float cross = hot::psp_mul(entry_w->f4, s0->f48) - hot::psp_mul(entry_w->f0, s0->f44);
        result = result + hot::psp_mul(t, cross);
        s0->f9C = result;
        if (!(factor == 0.0f)) {
            if (0.0f < factor) s0->f9C = result - s0->f90;
            else s0->f9C = result + s0->f90;
        }
    }
}

} // namespace gt::game
