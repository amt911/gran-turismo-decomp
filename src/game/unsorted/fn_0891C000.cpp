// Functions from 0891C000 on, in address order.
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// 0x0891C290: the 0x08CC5CA0 vtable at +0, 0x089263EC on the three 0x08CC6178 blocks at +0x2C, +0x58 and +0x84,
// 0x08926488(table, 1) on each, then the tail call to 0x0891AA34 with a0 = this.
GT_FUNCTION(0x0891C290u, func_0891C290, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 first = self + 0x2Cu;
    const u32 second = self + 0x58u;
    const u32 third = self + 0x84u;
    put(game, self + 0x0u, 0x08CC5CA0u);
    put(game, self + 0x4u, 0u);
    func_089263EC(game, first);
    put(game, self + 0x2Cu, 0x08CC6178u);
    func_089263EC(game, second);
    put(game, self + 0x58u, 0x08CC6178u);
    func_089263EC(game, third);
    put(game, self + 0x84u, 0x08CC6178u);
    func_08926488(game, first, 0x08CDDBB8u, 1u);
    func_08926488(game, second, 0x08CDDBD0u, 1u);
    func_08926488(game, third, 0x08CDDBB8u, 1u);
    frame.close();
    return func_0891AA34(game, self);
}

// func_0891C35C(object = a0): object[0] = 0x08CC5CA0 (a vtable), object[4] = 0, three embedded members at +0x2C / +0x58 / +0x84 are constructed with func_089263EC(member) and get the vtable word 0x08CC6178 stored (+0x2C and +0x58 in the delay slots of the calls, +0x84 after the third), then func_08926488(member, name, 1) with the names 0x08CDDBB8 / 0x08CDDBD0 / 0x08CDDBB8; finally the tail jump func_0891AA34(object).
GT_FUNCTION(0x0891C35Cu, func_0891C35C, Word, (Game &game, u32 object)) {
    const Frame original_frame(game, 0x20u);
    const u32 member_a = object + 0x2Cu;
    const u32 member_b = object + 0x58u;
    const u32 member_c = object + 0x84u;
    put(game, object, 0x08CC5CA0u);
    put(game, object + 4u, 0u);  // the delay slot of the first jal
    func_089263EC(game, member_a);
    put(game, member_a, 0x08CC6178u);
    func_089263EC(game, member_b);
    put(game, member_b, 0x08CC6178u);
    func_089263EC(game, member_c);
    put(game, member_c, 0x08CC6178u);
    func_08926488(game, member_a, 0x08CDDBB8u, 1u);
    func_08926488(game, member_b, 0x08CDDBD0u, 1u);
    func_08926488(game, member_c, 0x08CDDBB8u, 1u);
    return func_0891AA34(game, object);
}

GT_FUNCTION(0x0891C428u, func_0891C428, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08926D60(game, self);
    }
    put(game, self, 0x08CC5C48u);
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = static_cast<u32>(func_08B62344(game, 240u));
        (void)func_0891C35C(game, object);
    }
    put(game, self + 504u, object);
    put(game, self + 508u, 0u);
    func_0891A6BC(game, self);
}

// 0x0891C480 (a0 = self): 0x08926D60(self); self's vtable = 0x08CC5C48; block = 0x08B62344(0xF0); 0x0891C35C(block);
// self+0x1F8 = block, self+0x1FC = 0; tail call 0x0891A6BC(self).
GT_FUNCTION(0x0891C480u, func_0891C480, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08926D60(game, self);
    put(game, self, 0x08CC5C48u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0xF0u));
    func_0891C35C(game, block);
    put(game, self + 0x1F8u, block);
    put(game, self + 0x1FCu, 0u);
    frame.close();
    func_0891A6BC(game, self);
}

// func_0891C4D8 / func_0891C428(this): func_08926D60(this), vtable 0x08CC5BF0 / 0x08CC5C48, +0x1F8 = a new 240-byte object
// (func_08B62344) constructed by func_0891C35C; the second also +0x1FC = 0 and func_0891A6BC(this) (tail call).
GT_FUNCTION(0x0891C4D8u, func_0891C4D8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08926D60(game, self);
    }
    put(game, self, 0x08CC5BF0u);
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 240u));
    (void)func_0891C35C(game, object);
    put(game, self + 504u, object);
}

// func_0891C528 (a0 = object): func_08926D60(object) touches the base vtable, 0x08CC5BF0 replaces it, func_08B62344(0xF0)
// allocates the member initialised by func_0891C35C and kept at +0x1F8; v0 is that call's.
GT_FUNCTION(0x0891C528u, func_0891C528, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08926D60(game, self);
    put(game, self, 0x08CC5BF0u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0xF0u));
    result = func_0891C35C(game, block);
    put(game, self + 0x1F8u, block);
    return result;
}

GT_FUNCTION(0x0891C578u, func_0891C578, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5CC0u);
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x0891C588u, func_0891C588, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5CC0u);
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x0891C598u, func_0891C598, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5CC0u);
    {
        Frame frame(game, 0x10u);
        func_08925FF8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x0891C5CCu, func_0891C5CC, Void, (Game &)) {
}

GT_FUNCTION(0x0891C5D4u, func_0891C5D4, Void, (Game &)) {
}

// Constructors with base func_08926D60: func_0891C614 (vtable 0x08CC5D18, +0x1FC = +0x1E0 = 0), func_0891A484 (vtable
// 0x08CC5B98).
GT_FUNCTION(0x0891C614u, func_0891C614, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08926D60(game, self);
    }
    put(game, self, 0x08CC5D18u);
    put(game, self + 508u, 0u);
    put(game, self + 480u, 0u);
}

GT_FUNCTION(0x0891C674u, func_0891C674, Word, (Game &game, u32 self)) {
    return func_089260D8(game, word(game, self + 0x000001FCu));
}

GT_FUNCTION(0x0891C6A0u, func_0891C6A0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5D70u);
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x0891C6B0u, func_0891C6B0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5D70u);
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x0891C6C0u, func_0891C6C0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5D70u);
    {
        Frame frame(game, 0x10u);
        func_08925FF8(game, self);
    }
    func_08B64654(game, self);
}

// func_0891C6F4(this) -> 1 when func_089273B4(the object at +0x1E0) holds, else the word at 0x08C8A87C.
GT_FUNCTION(0x0891C6F4u, func_0891C6F4, Word, (Game &game, u32 a0)) {
    constexpr u32 kFallbackA87C = 0x08C8A87Cu;
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_089273B4(game, word(game, a0 + 0x1E0u));
    }
    return result != 0u ? 1u : word(game, kFallbackA87C);
}

GT_FUNCTION(0x0891C760u, func_0891C760, Void, (Game &)) {
}

// func_0891C768(this, v): the virtual +0x44(this), then +0x230 = v, +0x224 = -1, +0x218 = +0x21C = +0x228 = 0, byte
// +0x22C = 0.
GT_FUNCTION(0x0891C768u, func_0891C768, Void, (Game &game, u32 self, u32 v)) {
    {
        Frame frame(game, 0x10u);
        call_pointer(game, word(game, word(game, self) + 68u), {self, v});
    }
    put(game, self + 560u, v);
    put(game, self + 548u, 0xFFFFFFFFu);
    put(game, self + 536u, 0u);
    put(game, self + 540u, 0u);
    put(game, self + 552u, 0u);
    put8(game, self + 556u, 0u);
}

GT_FUNCTION(0x0891C7BCu, func_0891C7BC, Void, (Game &)) {
}

// func_0891E0F8 with other constants:
GT_FUNCTION(0x0891E058u, func_0891E058, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08926D60(game, self);
    }
    put(game, self, 0x08CC5CC0u);
    for (const u32 offset : {512u, 524u}) put(game, self + offset, 0u);
    put(game, self + 536u, 0x3F800000u);
    for (const u32 offset : {508u, 504u, 520u, 516u, 532u, 528u, 540u, 548u, 544u, 552u, 560u, 556u}) put(game, self + offset, 0u);
    put(game, self + 564u, 0x42380000u);
    put(game, self + 576u, 0u);
    put(game, self + 568u, 0u);
    put(game, self + 572u, 0u);
}

// func_0891E0F8(this): func_08926D60(this), vtable 0x08CC5CC0, members cleared, +0x218 = 1.0, +0x234 = 46.0, ...
GT_FUNCTION(0x0891E0F8u, func_0891E0F8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08926D60(game, self);
    }
    put(game, self, 0x08CC5CC0u);
    for (const u32 offset : {512u, 524u}) put(game, self + offset, 0u);
    put(game, self + 536u, 0x3F800000u);
    for (const u32 offset : {508u, 504u, 520u, 516u, 532u, 528u, 540u, 548u, 544u, 552u, 560u, 556u}) put(game, self + offset, 0u);
    put(game, self + 564u, 0x42380000u);
    put(game, self + 576u, 0u);
    put(game, self + 568u, 0u);
    put(game, self + 572u, 0u);
}

// func_0891E220(this): func_08926D60(this), vtable 0x08CC5D70, members cleared, +0x210 = 46.0 (0x42380000), +0x224 = -1.
GT_FUNCTION(0x0891E220u, func_0891E220, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08926D60(game, self);
    }
    put(game, self, 0x08CC5D70u);
    for (const u32 offset : {504u, 512u, 508u, 516u, 524u, 520u}) put(game, self + offset, 0u);
    put(game, self + 528u, 0x42380000u);
    put(game, self + 548u, 0xFFFFFFFFu);
    for (const u32 offset : {560u, 532u, 536u, 540u, 544u, 552u}) put(game, self + offset, 0u);
    put8(game, self + 556u, 0u);
    put(game, self + 564u, 0u);
    put(game, self + 568u, 0u);
}

GT_FUNCTION(0x0891E2A8u, func_0891E2A8, Void, (Game &game, u32 dest, u32 state, u32 source, float t)) {
    constexpr u32 kWeight = 0x234u;
    constexpr u32 kPhase = 0x238u;
    const u32 kind = word(game, source + 0x40u);
    Frame frame(game, 0x40u);
    for (u32 i = 0u; i < 16u; ++i) put(game, frame.at(i * 4u), word(game, source + i * 4u));
    const auto slot = [&](u32 index) { return float_at(game, frame.at(index * 4u)); };
    const u32 weight_at = state + kWeight;

    if (kind != 1u && kind != 2u) {
        for (u32 i = 0u; i < 3u; ++i) {
            const float a = slot(i);
            const float b = slot(3u + i);
            const float da = slot(8u + i) - a;
            const float db = slot(11u + i) - b;
            put_float(game, dest + i * 4u, a + t * da);
            put_float(game, dest + 0xCu + i * 4u, b + t * db);
        }
        const float a = slot(6u);
        const float b = slot(7u);
        const float da = slot(14u) - a;
        const float db = slot(15u) - b;
        put_float(game, dest + 0x18u, a + t * da);
        put_float(game, dest + 0x1Cu, b + t * db);
        return;
    }

    if (kind == 1u) {
        float phase = float_at(game, state + kPhase);
        if (1.0f - t < 0.5f) {
            phase = phase - 4.0f;
        } else {
            phase = phase + 4.0f;
        }
        put_float(game, state + kPhase, phase);
        float weight = float_at(game, weight_at) + phase;
        put_float(game, weight_at, weight);
        if (weight < 0.0f) {
            weight = 0.0f;
            put_float(game, weight_at, 0.0f);
        }
        if (1.0f < weight) {
            weight = 1.0f;
            put_float(game, weight_at, 1.0f);
        }
        put_float(game, weight_at, weight);
        float factor = weight;
        for (u32 i = 0u; i < 3u; ++i) {
            const float a = slot(i);
            const float b = slot(3u + i);
            const float da = slot(8u + i) - a;
            const float db = slot(11u + i) - b;
            put_float(game, dest + i * 4u, a + da * factor);
            put_float(game, dest + 0xCu + i * 4u, b + db * float_at(game, weight_at));
            factor = float_at(game, weight_at);
        }
    } else {
        const float scale = t * 130.0f;
        const float divisor = (t * 60.0f + 100.0f) - 30.0f;
        put_float(game, weight_at, scale / divisor);
        for (u32 i = 0u; i < 3u; ++i) {
            const float a = slot(i);
            const float da = slot(8u + i) - a;
            const float factor = float_at(game, weight_at);
            const float b = slot(3u + i);
            const float db = slot(11u + i) - b;
            put_float(game, dest + i * 4u, a + da * factor);
            put_float(game, dest + 0xCu + i * 4u, b + db * float_at(game, weight_at));
        }
    }
    const float a = slot(6u);
    const float b = slot(7u);
    const float da = slot(14u) - a;
    const float db = slot(15u) - b;
    put_float(game, dest + 0x18u, a + da * float_at(game, weight_at));
    put_float(game, dest + 0x1Cu, b + db * float_at(game, weight_at));
}

// 0x0891E5BC (out = a0, target = a1, pose = a2, index = a3): with two objects looked up at `index` and the next
// stride in the pose's list, builds a matrix from their virtual +0x38 / +0x3C vectors, turns it with the +0x20..
// +0x28 floats, prints it with a 4x4 frame at sp + 0x80 and classifies target->+0x218 into target->+0x224 (1/0/3/2
// above 5, above 0, below -5, below 0), then passes min(target->+0x218 / 30, 1) in f12 and the state's 0x48-byte
// table row (0x08CF213C + state * 72) to func_0891E2A8(out, target, row). Returns out; a missing object stores 0
// first and still reaches the table.
GT_FUNCTION(0x0891E5BCu, func_0891E5BC, Void, (Game &game, u32 out, u32 target, u32 pose, u32 index)) {
    // The original spills only f20 (the `swc1 f20` of the first jal's delay slot, `lwc1 f20` before `jr`).
    Frame frame(game, 0x140u);

    // a0 = pose, a1 = index, and a2 / a3 still hold the pose and the index the prologue never overwrites: the callee
    // reads a3 (its starting index) before writing it.
    const u32 count = func_088DA1C8(game, pose, index);
    const u32 stride = func_088DA170(game, pose, count + 1u);
    const u32 first = func_088DCD90(game, pose, index);
    const u32 second = func_088DCD90(game, pose, stride);
    // The `sw zero, 0x224(target)` sits in the delay slot of the first `beqz`, so both paths reset the state; only the
    // object block overwrites it again, and only when its score leaves 5 < value, 0 < value, value < -5, value < 0.
    put(game, target + 0x224u, 0u);
    if (first != 0u && second != 0u) {
        // first's +0x38 vector (with its w) at sp + 0x10, its +0x3C vector at sp + 0x20, second's +0x38 at sp + 0x30,
        // then the first one again (w = 1) at sp + 0. The original sets f20 = 1.0 before the first virtual call and
        // writes it out as the 1.0 of every w below.
        const u32 first_a = call_virtual(game, first, 0x38u, {first}).v0;
        put_float(game, frame.at(0x10u), float_at(game, first_a));
        put_float(game, frame.at(0x14u), float_at(game, first_a + 4u));
        put_float(game, frame.at(0x18u), float_at(game, first_a + 8u));
        put_float(game, frame.at(0x1Cu), float_at(game, first_a + 12u));
        const u32 first_b = call_virtual(game, first, 0x3Cu, {first}).v0;
        put_float(game, frame.at(0x20u), float_at(game, first_b));
        put_float(game, frame.at(0x24u), float_at(game, first_b + 4u));
        put_float(game, frame.at(0x28u), float_at(game, first_b + 8u));
        put_float(game, frame.at(0x2Cu), float_at(game, first_b + 12u));

        // second's xyz: the original loads all three before the 1.0 stores below, so a second object whose +0x38
        // points into this frame is read as it stands.
        const u32 second_a = call_virtual(game, second, 0x38u, {second}).v0;
        put_float(game, frame.at(0x30u), float_at(game, second_a));
        put_float(game, frame.at(0x34u), float_at(game, second_a + 4u));
        const float second_z = float_at(game, second_a + 8u);
        put_float(game, frame.at(0x1Cu), 1.0f);
        put_float(game, frame.at(0x00u), float_at(game, frame.at(0x10u)));
        put_float(game, frame.at(0x38u), second_z);
        put_float(game, frame.at(0x3Cu), 1.0f);
        put_float(game, frame.at(0x04u), float_at(game, frame.at(0x14u)));
        put_float(game, frame.at(0x08u), float_at(game, frame.at(0x18u)));
        put_float(game, frame.at(0x0Cu), 1.0f);

        func_08B4A8D4(game, frame.at(0x00u), frame.at(0x00u), frame.at(0x30u));
        func_08B4E648(game, frame.at(0x40u));

        // The 4x4 at sp + 0x80: identity with the first object's +0x3C xyz (+0x10 .. +0x18) as its translation.
        put_float(game, frame.at(0xB0u), float_at(game, frame.at(0x10u)));
        put_float(game, frame.at(0xB4u), float_at(game, frame.at(0x14u)));
        put_float(game, frame.at(0xB8u), float_at(game, frame.at(0x18u)));
        put_float(game, frame.at(0x80u), 1.0f);
        put(game, frame.at(0x90u), 0u);
        put(game, frame.at(0xA0u), 0u);
        put(game, frame.at(0x84u), 0u);
        put_float(game, frame.at(0x94u), 1.0f);
        put(game, frame.at(0xA4u), 0u);
        put(game, frame.at(0x88u), 0u);
        put(game, frame.at(0x98u), 0u);
        put_float(game, frame.at(0xA8u), 1.0f);
        put(game, frame.at(0x8Cu), 0u);
        put(game, frame.at(0x9Cu), 0u);
        put(game, frame.at(0xACu), 0u);
        put_float(game, frame.at(0xBCu), 1.0f);
        func_08B4E9D4(game, frame.at(0x40u), frame.at(0x80u));

        // The three turns read their angle at the call (one call between each, as in the original), the last one
        // negated by the `neg.s f12` of its delay slot.
        func_08B4F3B0(game, frame.at(0x40u), float_at(game, frame.at(0x24u)));
        func_08B4F2E4(game, frame.at(0x40u), float_at(game, frame.at(0x20u)));
        func_08B4F47C(game, frame.at(0x40u), -float_at(game, frame.at(0x28u)));
        // func_08B507B8 only forwards: `j func_08B50D70`, which precedes its own shared tail with `j func_08B50C8C`
        // and `a1 = a0` (a2 / a3 are its a0 + 8 / a0 + 0xC, written before any read), so only a0 is passed.
        func_08B507B8(game, frame.at(0x40u));
        put_float(game, frame.at(0x3Cu), 1.0f);
        func_08B4A774(game, frame.at(0x30u), frame.at(0x40u), frame.at(0x30u));

        const float value = float_at(game, frame.at(0x30u));
        if (5.0f < value) put(game, target + 0x224u, 1u);
        else if (0.0f < value) put(game, target + 0x224u, 0u);
        else if (value < -5.0f) put(game, target + 0x224u, 3u);
        else if (value < 0.0f) put(game, target + 0x224u, 2u);
    }

    // scale = min(target->+0x218 / 30, 1) goes to the callee in f12: the `bc1tl` skips its `mov.s f12, f2` (f2 = 1.0)
    // when 1.0 < scale is false, so f12 keeps the quotient.
    const float fraction = float_at(game, target + 0x218u) / 30.0f;
    const float scale = (1.0f < fraction) ? 1.0f : fraction;

    // The state's 0x48-byte row (0x08CF213C + state * 72) is copied to sp + 0xC0 with the row's first 17 words loaded
    // before any store and its +0x44 word only after them, so a row that aliases this frame is copied as the original
    // copies it. The loads of +0x38 / +0x14 / +0x34 also leave f13 / f14 / f15 for the callee: they hold the row's
    // values from before the stores too.
    const u32 row = 0x08CF213Cu + word(game, target + 0x224u) * 72u;
    const u32 source[17] = {word(game, row + 0x00u), word(game, row + 0x04u), word(game, row + 0x08u),
                            word(game, row + 0x0Cu), word(game, row + 0x10u), word(game, row + 0x14u),
                            word(game, row + 0x18u), word(game, row + 0x1Cu), word(game, row + 0x20u),
                            word(game, row + 0x24u), word(game, row + 0x28u), word(game, row + 0x2Cu),
                            word(game, row + 0x30u), word(game, row + 0x34u), word(game, row + 0x38u),
                            word(game, row + 0x3Cu), word(game, row + 0x40u)};
    put(game, frame.at(0xC0u), source[0]);
    put(game, frame.at(0xC4u), source[1]);
    put(game, frame.at(0xC8u), source[2]);
    put(game, frame.at(0xCCu), source[3]);
    put(game, frame.at(0xD0u), source[4]);
    put(game, frame.at(0xD4u), source[5]);
    put(game, frame.at(0xD8u), source[6]);
    put(game, frame.at(0xDCu), source[7]);
    put(game, frame.at(0xE0u), source[8]);
    put(game, frame.at(0xE4u), source[9]);
    put(game, frame.at(0xE8u), source[10]);
    put(game, frame.at(0xECu), source[11]);
    put(game, frame.at(0xF0u), source[12]);
    put(game, frame.at(0xF4u), source[13]);
    put(game, frame.at(0xF8u), source[14]);
    put(game, frame.at(0xFCu), source[15]);
    // The 18th word is a float in the original (`lwc1 f0, 0x44(v1)` between the two stores below), the same bits.
    const u32 last = word(game, row + 0x44u);
    put(game, frame.at(0x100u), source[16]);
    put(game, frame.at(0x104u), last);
    func_0891E2A8(game, out, target, frame.at(0xC0u), scale);
}

// 0x0891EB20(self = a0, ramp = a1, flag = a2): advances the four-phase ramp held on `ramp` (float value at +0x218,
// phase at +0x21C, "started" flag at +0x220, row at +0x224, table selector at +0x228), clamps the progress to 1.0 and
// calls 0x0891E2A8(self, ramp, &copy, progress) with one 0x48-byte row of the table the selector picks
// (1: 0x08CF2604, 2: 0x08CF252C, 3: 0x08CF2454, else 0x08CF26DC), row `ramp->+0x224`, copied onto the frame. Phase 0
// with a negative row first draws a seed (0x08B1ED60(0x08CF28A8) -> 0x08B1EFF8 -> x4, trunc.w.s) into +0x228, or 3 when
// the flag byte is set; phase 3 clears the ramp's +0x1E0 side (0x089281E4) and moves to phase 4. v0 = self.
// The compared cases need a1 = a ramp object whose +0x218..+0x228 and +0x1E0 live in guest memory (shapes: a1 struct 576).
GT_FUNCTION(0x0891EB20u, func_0891EB20, Void, (Game &game, u32 self, u32 ramp, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x70u);
    const u32 state = word(game, ramp + 0x21Cu);
    float progress = 0.0f;
    if (state == 0u) {
        const float value = float_at(game, ramp + 0x218u);
        progress = value / 180.0f;
        if (static_cast<s32>(word(game, ramp + 0x224u)) < 0) {
            put(game, ramp + 0x224u, 0u);
            const u32 seed = func_08B1ED60(game, 0x08CF28A8u);
            const float scaled = func_08B1EFF8(game, seed) * 4.0f;
            put(game, ramp + 0x228u, truncated_word(scaled));
            if (flag != 0u) put(game, ramp + 0x228u, 3u);
        }
        if (180.0f <= value) {
            put(game, ramp + 0x220u, 0u);
            put(game, ramp + 0x21Cu, state + 1u);
        }
    } else if (state == 1u) {
        if (word(game, ramp + 0x220u) == 0u) {
            put(game, ramp + 0x220u, 1u);
            put8(game, ramp + 0xC0u, 1u);
        }
        const float value = float_at(game, ramp + 0x218u);
        put(game, ramp + 0x224u, 1u);
        if (240.0f <= value) {
            put(game, ramp + 0x21Cu, 2u);
            put(game, ramp + 0x220u, 0u);
        }
        progress = (value - 180.0f) / 60.0f;
    } else if (state == 2u) {
        if (word(game, ramp + 0x220u) == 0u) {
            put(game, ramp + 0x220u, 1u);
            put8(game, ramp + 0xC0u, 1u);
        }
        const float value = float_at(game, ramp + 0x218u);
        put(game, ramp + 0x224u, 2u);
        if (300.0f <= value) {
            put(game, ramp + 0x21Cu, 3u);
            put(game, ramp + 0x220u, 0u);
        }
        progress = (value - 240.0f) / 60.0f;
    } else if (state == 3u) {
        if (word(game, ramp + 0x220u) == 0u) {
            put(game, ramp + 0x220u, 1u);
            put8(game, ramp + 0xC0u, 1u);
        }
        func_089281E4(game, word(game, ramp + 0x1E0u), 0u);
        put(game, ramp + 0x220u, 0u);
        put(game, ramp + 0x21Cu, word(game, ramp + 0x21Cu) + 1u);
    }
    if (1.0f < progress) progress = 1.0f;
    const u32 selector = word(game, ramp + 0x228u);
    u32 base = 0x08CF26DCu;
    if (selector == 1u) base = 0x08CF2604u;
    else if (selector == 2u) base = 0x08CF252Cu;
    else if (selector == 3u) base = 0x08CF2454u;
    const u32 entry = base + word(game, ramp + 0x224u) * 72u;
    for (u32 offset = 0u; offset <= 0x44u; offset += 4u) put(game, frame.at(offset), word(game, entry + offset));
    func_0891E2A8(game, self, ramp, frame.at(0u), progress);
}

// One camera update for `self` from `car`, `info` and `index`: adds info+0xC to the float self+0x218, picks a pose from the
// camera mode self+0x230 (checking the car name against five strings), builds the object/look matrices and view self+0x10,
// clamps the field of view self+0x80 and fills self+0x1E4 / +0x50 / +0x60. Returns self+0x1E4.
GT_FUNCTION(0x0891F6CCu, func_0891F6CC, Word, (Game &game, u32 self, u32 car, u32 info, u32 index)) {
    Frame frame(game, 0x1C0u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const float pi = std::bit_cast<float>(0x40490FDBu);
    const float two_pi = std::bit_cast<float>(0x40C90FDBu);
    put_float(game, self + 0x218u, float_at(game, self + 0x218u) + static_cast<float>(signed_of(word(game, info + 0xCu))));
    for (u32 i = 0u; i < 5u; ++i) put(game, at(0x2Cu + i * 4u), word(game, 0x08C8A620u + i * 4u));
    u32 listed = 0u;
    for (u32 i = 0u; i < 5u; ++i) {
        const u32 name = func_088DA458(game, car);
        if (static_cast<u32>(gt_libc_strcmp(game, name, word(game, at(0x2Cu + i * 4u)))) == 0u) listed = 1u;
    }
    u32 pose;
    const u32 mode = word(game, self + 0x230u);
    if (mode == 1u) {
        pose = at(0x60u);
        func_0891E93C(game, pose, self, car);
    } else if (mode == 2u) {
        pose = at(0x40u);
        func_0891E5BC(game, pose, self, car, index);
    } else if (func_089273B4(game, word(game, self + 0x1E0u)) != 0u) {
        pose = at(0xA0u);
        func_0891EB20(game, pose, self, listed);
    } else {
        pose = at(0x80u);
        func_0891EE68(game, pose, self, listed);
    }
    const u32 eye = self + 0x1F8u;
    for (u32 i = 0u; i < 6u; ++i) put(game, eye + i * 4u, word(game, pose + i * 4u));
    put(game, self + 0x210u, word(game, pose + 0x1Cu));
    put(game, self + 0x214u, word(game, pose + 0x18u));
    const u32 view = self + 0x10u;
    const u32 object_matrix = at(0xC0u);
    const u32 look_matrix = at(0x100u);
    func_08B4E648(game, view);
    func_08B4E648(game, object_matrix);
    func_08B4E648(game, look_matrix);
    const u32 out = self + 0x1E4u;
    const auto clear = [&] {
        put(game, out, 0u);
        put(game, out + 0xCu, 0u);
        put(game, out + 4u, 0u);
        put(game, out + 8u, 0u);
    };
    if (signed_of(index) < 0 || func_088DC90C(game, car, index) != 1u) {
        clear();
        return out;
    }
    const u32 point = func_088DCD90(game, car, index);
    if (point == 0u) {
        clear();
        return out;
    }
    const u32 position = call_virtual(game, point, 0x38u, {point}).v0;
    for (u32 i = 0u; i < 4u; ++i) put(game, at(0xCu + i * 4u), word(game, position + i * 4u));
    const u32 direction = call_virtual(game, point, 0x3Cu, {point}).v0;
    for (u32 i = 0u; i < 4u; ++i) put(game, at(0x1Cu + i * 4u), word(game, direction + i * 4u));
    const u32 translate = at(0x140u);
    const auto translation = [&](u32 x, u32 y, u32 z) {
        put(game, at(0x170u), x);
        put(game, at(0x174u), y);
        put(game, at(0x178u), z);
        for (const u32 one : {0x140u, 0x154u, 0x168u, 0x17Cu}) put_float(game, at(one), 1.0f);
        for (const u32 zero : {0x150u, 0x160u, 0x144u, 0x164u, 0x148u, 0x158u, 0x14Cu, 0x15Cu, 0x16Cu})
            put(game, at(zero), 0u);
    };
    translation(word(game, at(0xCu)), word(game, at(0x10u)), word(game, at(0x14u)));
    func_08B4E9D4(game, object_matrix, translate);
    func_08B4F3B0(game, object_matrix, float_at(game, at(0x20u)));
    func_08B4F2E4(game, object_matrix, float_at(game, at(0x1Cu)));
    func_08B4F47C(game, object_matrix, -float_at(game, at(0x24u)));
    const u32 delta = at(0u);
    put(game, delta + 4u, word(game, self + 0x208u));
    put(game, delta + 8u, word(game, self + 0x20Cu));
    put(game, delta, word(game, self + 0x204u));
    func_08B4AA68(game, delta, delta, eye);
    const float length = func_08B4A720(game, delta);
    func_08B4A5E8(game, delta, 1.0f / std::sqrt(length));
    put_float(game, at(0x1Cu), func_08B66E88(game, float_at(game, delta + 4u)));
    const float heading = func_08B66FBC(game, float_at(game, delta), float_at(game, delta + 8u)) - pi;
    put_float(game, at(0x20u), heading);
    put_float(game, at(0x24u), psp_mul(float_at(game, self + 0x214u), std::bit_cast<float>(0x3C8EFA35u)));
    if (pi < heading) put_float(game, at(0x20u), heading - two_pi);
    else if (heading < -pi) put_float(game, at(0x20u), heading + two_pi);
    const float roll = float_at(game, self + 0x210u);
    put_float(game, self + 0x80u, roll);
    if (roll < std::bit_cast<float>(0x3DCCCCCDu)) put(game, self + 0x80u, 0x3DCCCCCDu);
    if (80.0f < float_at(game, self + 0x80u)) put_float(game, self + 0x80u, 80.0f);
    translation(word(game, eye), word(game, eye + 4u), word(game, eye + 8u));
    func_08B4E9D4(game, look_matrix, translate);
    func_08B4F3B0(game, look_matrix, float_at(game, at(0x20u)));
    func_08B4F2E4(game, look_matrix, float_at(game, at(0x1Cu)));
    func_08B4F47C(game, look_matrix, float_at(game, at(0x24u)));
    func_08B4E9D4(game, view, object_matrix);
    func_08B4E9D4(game, view, look_matrix);
    for (u32 i = 0u; i < 4u; ++i) put(game, out + i * 4u, word(game, view + 0x30u + i * 4u));
    for (u32 i = 0u; i < 4u; ++i) put(game, self + 0x50u + i * 4u, word(game, out + i * 4u));
    put(game, self + 0x60u, word(game, at(0x1Cu)));
    put(game, self + 0x64u, word(game, at(0x20u)));
    put(game, self + 0x68u, word(game, at(0x24u)));
    put(game, self + 0x6Cu, 0u);
    return out;
}

// func_0891FC94(this, a, b): constructor — base func_08925FE4(this, a, b), vtable 0x08CC5F00, +0x8 = b,
// +0xC cleared.
GT_FUNCTION(0x0891FC94u, func_0891FC94, Void, (Game &game, u32 self, u32 a1, u32 b)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08925FE4(game, self, a1);
    }
    put(game, self + 8u, b);
    put(game, self, 0x08CC5F00u);
    put8(game, self + 12u, 0u);
}

// func_0891FCD8(this, a, b, c): func_08925FE4(this, a), +0x8 = c, vtable 0x08CC5FE0, +0xC = b.
GT_FUNCTION(0x0891FCD8u, func_0891FCD8, Void, (Game &game, u32 self, u32 a1, u32 b, u32 c)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08925FE4(game, self, a1);
    }
    put(game, self + 8u, c);
    put(game, self, 0x08CC5FE0u);
    put(game, self + 12u, b);
}

// func_0891FD28(this, a, b): func_08925FE4(this, a), +0x8 = b, vtable 0x08CC5FA0.
GT_FUNCTION(0x0891FD28u, func_0891FD28, Void, (Game &game, u32 self, u32 a1, u32 b)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08925FE4(game, self, a1);
    }
    put(game, self + 8u, b);
    put(game, self, 0x08CC5FA0u);
}

// 0x0891FEF0: a call on this, then -1 at +0x248.
GT_FUNCTION(0x0891FEF0u, func_0891FEF0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08926C2C(game, self);
    put(game, self + 0x248u, 0xFFFFFFFFu);
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x0891FF1Cu, func_0891FF1C, Void, (Game &)) {
}

// func_0891FF24(this, v): func_089260D8(this), then +0x1FC = v.
GT_FUNCTION(0x0891FF24u, func_0891FF24, Void, (Game &game, u32 self, u32 value)) {
    {
        Frame frame(game, 0x10u);
        (void)func_089260D8(game, self);
    }
    put(game, self + 508u, value);
}

// Classifies the state at +0x1FC through the original's jump table.
GT_FUNCTION(0x0891FFCCu, func_0891FFCC, Word, (Game &game, u32 a0)) {
    const u32 state = word(game, a0 + 0x1FCu);
    u32 result = 2u;
    if (state < 0x22u) {
        const u32 target = word(game, 0x08C8A648u + state * 4u);
        if (target == 0x0891FFF8u) result = 1u;
        else if (target == 0x08920008u) result = 0u;
        else if (target == 0x08920010u) result = 3u;
    }
    return result;
}

} // namespace gt::game
