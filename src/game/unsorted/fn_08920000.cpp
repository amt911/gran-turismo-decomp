// Functions from 08920000 on, in address order.
#include "gt/functions/0892.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// func_08920018(this): a table indexed by this[0x7F] (0x1FC) answers 0..3; indexes of 0x22 and above answer 3. The jump table at 0x08C8A6D0 (read from
// the ELF) selects among four constant returns.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an index of 0x22 or more (the `beqz` lands on `jr ra` with v0 = 3 from its delay slot).
GT_FUNCTION(0x08920018u, func_08920018, Word, (Game &game, u32 a0)) {
    static constexpr u8 kAnswers[34] = {0, 2, 3, 3, 3, 2, 3, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 1, 3, 3, 3, 3, 3, 3, 2};
    const u32 index = word(game, a0 + 0x1FCu);
    return index < 0x22u ? kAnswers[index] : 3u;
}

GT_FUNCTION(0x089200CCu, func_089200CC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        put(game, self + 0x244u, func_08920064(game, self, a1, a2));
    }
}

// Passes on the member at +0xC with 0.0.
GT_FUNCTION(0x089201B4u, func_089201B4, Void, (Game &game, u32 a0)) {
    const float next_f0 = 0.0f;
    const u32 next_a0 = a0 + (0xCu);
    func_08926384(game, next_a0, next_f0);
}

// func_0891FC94 with other constants:
GT_FUNCTION(0x089201C0u, func_089201C0, Void, (Game &game, u32 self, u32 a1, u32 b)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08925FE4(game, self, a1);
    }
    put(game, self + 8u, b);
    put(game, self, 0x08CC5F00u);
    put8(game, self + 12u, 0u);
}

GT_FUNCTION(0x08920204u, func_08920204, Void, (Game &game, u32 self)) {
    put8(game, self + 12u, 0u);
}

// Initialisers: func_0892020C (the byte at +0x10 and the word at +0xC cleared), func_08B2EE10(this, a,
// b) (a, flag, 0, b, -1), func_08B24D20(this, a, b, c) (a, b, c at +0x10, three cleared words),
// func_08B055EC (1.0 at +0x4, cleared elsewhere).
GT_FUNCTION(0x0892020Cu, func_0892020C, Void, (Game &game, u32 a0)) {
    put8(game, a0 + 0x10u, 0u);
    put(game, a0 + 0xCu, 0u);
}

// func_08920218(this, a, v): func_08925FE4(this, a), vtable 0x08CC5F60, +0x8 = v, then func_0892020C(this) (tail call).
GT_FUNCTION(0x08920218u, func_08920218, Void, (Game &game, u32 self, u32 a1, u32 value)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08925FE4(game, self, a1);
    }
    put(game, self, 0x08CC5F60u);
    put(game, self + 8u, value);
    func_0892020C(game, self);
}

GT_FUNCTION(0x0892025Cu, func_0892025C, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    {
        Frame frame(game, 0x10u);
        const u32 extra = a2;
        func_08925FE4(game, self, a1);
        put(game, self, 0x08CC5F60u);
        put(game, self + 8u, extra);
    }
    func_0892020C(game, self);
}

// func_08920418 (a0 = object, a2 -> +0xC, a3 -> +8): func_08925FE4(object, a1) stores the vtable and the inherited a1,
// then 0x08CC5FE0 replaces the vtable; v0 ends as that vtable.
GT_FUNCTION(0x08920418u, func_08920418, Word, (Game &game, u32 self, u32 inherited, u32 at_0c, u32 at_08)) {
    Frame frame(game, 0x10u);
    func_08925FE4(game, self, inherited);
    put(game, self + 8u, at_08);
    put(game, self, 0x08CC5FE0u);
    put(game, self + 0xCu, at_0c);
    return 0x08CC5FE0u;
}

GT_FUNCTION(0x08920468u, func_08920468, Void, (Game &)) {
}

// func_0892074C(this, i) -> whether slot i (0..34) is usable: slots 30..34 only need func_089200F4(this, i); below 30 the virtual +0xC4 of the object
// +0x244 (when set) must agree first.
GT_FUNCTION(0x0892074Cu, func_0892074C, Word, (Game &game, u32 self, u32 index)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    if (static_cast<s32>(index) < 0 || !(static_cast<s32>(index) < 35)) return 0u;
    const u32 object = word(game, self + 580u);
    if (object == 0u) {
        return 1u;
    }
    if (static_cast<s32>(index) < 30) {
        if ((result = call_pointer(game, word(game, word(game, object) + 196u), {object, index}).v0) == 0u) return result;
    }
    return func_089200F4(game, self, index) != 0u ? 1u : 0u;
}

// func_089207D4(this, x): smooths the value at +0xC towards the virtual +0x14 (this, x) by 12 * the factor
// at 0x08CDDD68, then func_08B4F3B0(x, it) — unless the owner's flag +0x24C is set.
GT_FUNCTION(0x089207D4u, func_089207D4, Void, (Game &game, u32 self, u32 x)) {
    float target;
    {
        Frame frame(game, 0x10u);
        target = call_pointer(game, word(game, word(game, self) + 0x14u), {self, x}).f0;
    }
    float_before(game, target);
    if (u8_at(game, word(game, self + 0x8u) + 0x24Cu) != 0u) return;
    const float current = float_at(game, self + 0xCu);
    const float delta = hot::psp_mul(target - current, hot::psp_mul(float_at(game, 0x08CDDD68u), 12.0f));
    const float next = current + delta;
    put(game, self + 0xCu, std::bit_cast<u32>(next));
    float_before(game, delta);  // the original returns with the step still in f0
    func_08B4F3B0(game, x, next);
}

// func_0892085C(_, object): func_08B4E648(object), then func_08B4E9D4(object, object + 0xC0 / + 0x100 /
// + 0x140).
GT_FUNCTION(0x0892085Cu, func_0892085C, Void, (Game &game, u32, u32 object)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B4E648(game, object);
        (void)func_08B4E9D4(game, object, object + 0xC0u);
        func_08B4E9D4(game, object, object + 0x100u);
    }
    func_08B4E9D4(game, object, object + 0x140u);
}

// func_089208A4(this, out): the camera roll (func_08B4F2E4) from the car's lateral acceleration (+0x8's
// +0x244 object, virtual +0x24): a log-like curve (func_08B67418 of |a / 9.81| + 1) signed, scaled per side
// and clamped to ±0.1745, smoothed by func_0892690C(+0xC).
GT_FUNCTION(0x089208A4u, func_089208A4, Void, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x30u);
    const u32 source = word(game, word(game, self + 8u) + 580u);
    call_pointer(game, word(game, word(game, source) + 0x24u), {frame.at(0u), source});
    const float lateral = float_at(game, frame.at(8u));
    const float magnitude = std::bit_cast<float>(std::bit_cast<u32>(lateral / std::bit_cast<float>(0x411CF5C3u)) & 0x7FFFFFFFu) + 1.0f;
    float curve = func_08B67418(game, magnitude);
    if (lateral < 0.0f) curve = -curve;
    float roll = hot::psp_mul(curve, std::bit_cast<float>(0x3D0EFA35u));
    if (!(0.0f <= curve)) roll = hot::psp_mul(curve, std::bit_cast<float>(0x3D8EFA35u));
    const float low = std::bit_cast<float>(0xBE32B8C2u), high = std::bit_cast<float>(0x3E32B8C2u);
    if (roll < low) roll = low;
    else if (high < roll) roll = high;
    const float smoothed = func_0892690C(game, self + 12u, roll);
    func_08B4F2E4(game, out, smoothed);
}

// func_089209A8(this): the 13 handles +0x250.. released (func_089262EC) and the camera state reset — two
// vectors +0x200 / +0x20C cleared, the distance +0x218 = 50, +0x21C and the flag +0x24E cleared.
GT_FUNCTION(0x089209A8u, func_089209A8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        for (u32 k = 0u; k < 13u; ++k) (void)func_089262EC(game, word(game, self + 592u + 4u * k));
    }
    for (const u32 at : {512u, 516u, 520u, 524u, 532u, 528u}) put(game, self + at, 0u);
    put_float(game, self + 536u, 50.0f);
    put(game, self + 540u, 0u);
    put8(game, self + 590u, 0u);
}

// func_08920BA8(this): the 4 floats at +0xC..+0x1B come from the virtual +0x24 of the object at +0x8's +0x244
// (zeros without one); then func_08926384(member, 0.0) on the members +0x1C, +0x48, +0x74, +0xA0, +0xCC.
GT_FUNCTION(0x08920BA8u, func_08920BA8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 source = word(game, word(game, self + 8u) + 580u);
    if (source != 0u) {
        (void)call_address(game, word(game, word(game, source) + 36u), {frame.at(0u), source});
        const u32 y = word(game, frame.at(4u)), z = word(game, frame.at(8u)), w = word(game, frame.at(12u));
        put(game, self + 12u, word(game, frame.at(0u)));
        put(game, self + 24u, w);
        put(game, self + 16u, y);
        put(game, self + 20u, z);
    } else {
        put(game, self + 12u, 0u);
        put(game, self + 24u, 0u);
        put(game, self + 16u, 0u);
        put(game, self + 20u, 0u);
    }
    for (const u32 offset : {28u, 72u, 116u, 160u, 204u}) (void)func_08926384(game, self + offset, 0.0f);
}

// 0x08920C68 (a0 = object, a2/a3 = two words): constructor. Runs the sub-object constructors, stores the vtables and the
// fields, calls the vtable slot +8 of nine sub-objects, and returns 5.
GT_FUNCTION(0x08920C68u, func_08920C68, Word, (Game &game, u32 obj, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x30u);
    func_08925FE4(game, obj, a1);
    put(game, obj, 0x08CC5EE0u);
    for (u32 i = 0; i < 3; ++i) func_08926398(game, obj + 0x40u + 0x2Cu * i);
    for (u32 i = 0; i < 3; ++i) func_08926398(game, obj + 0xC4u + 0x2Cu * i);
    for (u32 i = 0; i < 3; ++i) func_08926398(game, obj + 0x148u + 0x2Cu * i);

    put(game, obj + 0x08u, a3);
    put(game, obj + 0x0Cu, a2);
    put(game, obj + 0x10u, 0u);
    put(game, obj + 0x18u, 0u);
    put(game, obj + 0x1Cu, 0u);
    put(game, obj + 0x14u, 0u);
    put(game, obj + 0x20u, 0u);
    put(game, obj + 0x2Cu, 0u);
    put(game, obj + 0x24u, 0u);
    put(game, obj + 0x28u, 0u);
    put(game, obj + 0x30u, 0u);
    put(game, obj + 0x3Cu, 0u);
    put(game, obj + 0x34u, 0u);
    put(game, obj + 0x38u, 0u);

    const u32 pad = obj + 0x30u;
    call_address(game, word(game, word(game, obj + 0x40u) + 8u), {obj + 0x40u, 0x08CDDCC0u, 1u, pad});
    call_address(game, word(game, word(game, obj + 0x6Cu) + 8u), {obj + 0x6Cu, 0x08CDDCC0u, 1u, pad});
    call_address(game, word(game, word(game, obj + 0x98u) + 8u), {obj + 0x98u, 0x08CDDCC0u, 1u, pad});
    call_address(game, word(game, word(game, obj + 0xC4u) + 8u), {obj + 0xC4u, 0x08CDDCA8u, 1u, pad});
    call_address(game, word(game, word(game, obj + 0xF0u) + 8u), {obj + 0xF0u, 0x08CDDCA8u, 1u, pad});
    call_address(game, word(game, word(game, obj + 0x11Cu) + 8u), {obj + 0x11Cu, 0x08CDDCA8u, 1u, pad});
    call_address(game, word(game, word(game, obj + 0x148u) + 8u), {obj + 0x148u, 0x08CDDC90u, 1u, pad});
    call_address(game, word(game, word(game, obj + 0x174u) + 8u), {obj + 0x174u, 0x08CDDC90u, 1u, pad});
    const u32 last = word(game, word(game, obj + 0x1A0u) + 8u);
    call_address(game, last, {obj + 0x1A0u, 0x08CDDC78u, 1u, last});

    put(game, obj + 0x1CCu, 5u);
    return 5u;
}

// func_08920E78(this, a1, a2, a3): a constructor. func_08925FE4(this); this[0] = D_08CC5EE0; func_08926398 builds the nine sub-objects of 0x2C bytes at this + 0x40, 0x6C, 0x98, 0xC4, 0xF0, 0x11C, 0x148, 0x174 and 0x1A0; this[8] = a3, this[0xC] = a2, the words this[0x10..0x3C) are zero; the virtual slot 8 of each sub-object runs with (sub, name, 1): D_08CDDCC0 for the first three,
// D_08CDDCA8 for the next three, D_08CDDC90 for the next two and D_08CDDC78 for the last; this[0x1CC] = 5. v0 = 5.
GT_FUNCTION(0x08920E78u, func_08920E78, Void, (Game &game, u32 self, u32 a1, u32 third, u32 fourth)) {
    Frame frame(game, 0x30u);
    func_08925FE4(game, self, a1);
    put(game, self, 0x08CC5EE0u);
    for (const u32 offset : {0x40u, 0x6Cu, 0x98u, 0xC4u, 0xF0u, 0x11Cu, 0x148u, 0x174u, 0x1A0u}) (void)func_08926398(game, self + offset);
    put(game, self + 8u, fourth);
    put(game, self + 0xCu, third);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x3Cu, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, 0u);
    const auto announce = [&](u32 offset, u32 name) {
        const u32 sub = self + offset;
        call_address(game, word(game, word(game, sub) + 8u), {sub, name, 1u});
    };
    announce(0x40u, 0x08CDDCC0u);
    announce(0x6Cu, 0x08CDDCC0u);
    announce(0x98u, 0x08CDDCC0u);
    announce(0xC4u, 0x08CDDCA8u);
    announce(0xF0u, 0x08CDDCA8u);
    announce(0x11Cu, 0x08CDDCA8u);
    announce(0x148u, 0x08CDDC90u);
    announce(0x174u, 0x08CDDC90u);
    announce(0x1A0u, 0x08CDDC78u);
    put(game, self + 0x1CCu, 5u);
}

// func_08921088(this): clears the three vectors +0x10..+0x3C unless the car (+0xC) is in replay (+0x244),
// resets the nine filters (three rows of three, 44 bytes apart, from +0x40 / +0xC4 / +0x148; virtual +0x10
// with 0) and sets +0x1D0 = 1, +0x1CC = 5.
GT_FUNCTION(0x08921088u, func_08921088, Void, (Game &game, u32 self)) {
    if (word(game, word(game, self + 12u) + 580u) == 0u) {
        for (u32 at = 16u; at <= 60u; at += 4u) put(game, self + at, 0u);
    }
    {
        Frame frame(game, 0x20u);
        for (u32 i = 0u; i < 3u; ++i) {
            for (const u32 base : {64u, 196u, 328u}) {
                const u32 filter = self + base + i * 44u;
                (void)call_address(game, word(game, word(game, filter) + 16u), {filter}, {0.0f});
            }
        }
    }
    put8(game, self + 464u, 1u);
    put(game, self + 460u, 5u);
}

// func_089211A0(this): clears the two 16-byte blocks at +0xC and +0x1C and sets the byte at +0x2C.
GT_FUNCTION(0x089211A0u, func_089211A0, Word, (Game &game, u32 self)) {
    for (u32 offset = 0xCu; offset < 0x2Cu; offset += 0x4u) put(game, self + offset, 0u);
    put8(game, self + 0x2Cu, 1u);
    return 1u;
}

// func_089211D4(this, a, b): func_08925FE4(this, a), vtable 0x08CC5F20, +0x8 = b, func_089211A0(this) (tail call).
GT_FUNCTION(0x089211D4u, func_089211D4, Void, (Game &game, u32 self, u32 a1, u32 b)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08925FE4(game, self, a1);
    }
    put(game, self, 0x08CC5F20u);
    put(game, self + 8u, b);
    func_089211A0(game, self);
}

GT_FUNCTION(0x0892125Cu, func_0892125C, Word, (Game &game, u32 a0)) {
    for (u32 offset = 0xCu; offset < 0x2Cu; offset += 4u) put(game, a0 + offset, 0u);
    put8(game, a0 + 0x2Cu, 1u);
    return 1u;
}

// Resets the object's parts, reads a vector from the target (or zeroes it) and resets two arrays of three items.
GT_FUNCTION(0x08921318u, func_08921318, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    func_08926440(game, self + 0x10u, 0.0f, 0.0f);
    func_08926440(game, self + 0x3Cu, 0.0f, 0.0f);
    func_08926440(game, self + 0xC0u, 0.0f, 0.0f);
    func_08926440(game, self + 0xECu, 0.0f, 0.0f);
    func_08926384(game, self + 0x118u, 0.0f);
    func_08926384(game, self + 0x174u, 0.0f);
    const u32 target = word(game, word(game, self + 0x8u) + 0x244u);
    const u32 out = self + 0x1D0u;
    if (target != 0u) {
        call_pointer(game, word(game, word(game, target) + 0x24u), {frame.at(0u), target});
        const u32 y = word(game, frame.at(0x4u));
        const u32 z = word(game, frame.at(0x8u));
        const u32 w = word(game, frame.at(0xCu));
        const u32 x = word(game, frame.at(0x0u));
        put(game, self + 0x1D0u, x);
        put(game, out + 0xCu, w);
        put(game, out + 0x4u, y);
        put(game, out + 0x8u, z);
    } else {
        put(game, self + 0x1D0u, 0u);
        put(game, out + 0xCu, 0u);
        put(game, out + 0x4u, 0u);
        put(game, out + 0x8u, 0u);
    }
    u32 item = self;
    u32 first = self + 0x1E0u;
    u32 second = self + 0x264u;
    for (u32 i = 0; i < 3u; ++i) {
        call_pointer(game, word(game, word(game, item + 0x1E0u) + 0x10u), {first}, {0.0f});
        first += 0x2Cu;
        call_pointer(game, word(game, word(game, item + 0x264u) + 0x10u), {second}, {0.0f});
        second += 0x2Cu;
        item += 0x2Cu;
    }
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08921584 (a0 = the object): the virtual queries and the two clamps described at the top of the file.
GT_FUNCTION(0x08921584u, func_08921584, Void, (Game &game, u32 a0)) {
    const u32 self = a0;   // s1
    Frame frame(game, 0x20u);
    // 0x089260EC answers the object the eight virtual queries go to (a0+8 holds it).
    u32 object = func_089260EC(game, word(game, self + 0x8u));  // s0
    // Slot 0x30: two rate queries; each answer arrives in f0 and is moved into f23/f22 in the *next* call's delay slot,
    // so f23 holds the first answer and f22 the second.
    const float answer_5 = call_pointer(game, word(game, word(game, object) + 0x30u), {object, 0u}).f0;
    const float answer_first = answer_5;   // f23
    const float answer_6 = call_pointer(game, word(game, word(game, object) + 0x30u), {object, 4u}).f0;
    const float answer_second = answer_6;  // f22
    // Slot 0x1C: the four signs (1, 2, 3, 4) become +-0.5 or 0 into f21/f20, then the two flags at 0x13/0x12.
    float scale_x = float_of(0xBF000000u);  // f21 = -0.5
    const u32 answer = call_pointer(game, word(game, word(game, object) + 0x1Cu), {object, 1u}).v0;
    if (answer == 0u) scale_x = 0.0f;
    const u32 answer_2 = call_pointer(game, word(game, word(game, object) + 0x1Cu), {object, 2u}).v0;
    if (answer_2 != 0u) scale_x = float_of(0x3F000000u);
    float scale_y = float_of(0xBF000000u);  // f20 = -0.5, set before the query below
    const u32 answer_3 = call_pointer(game, word(game, word(game, object) + 0x1Cu), {object, 3u}).v0;
    if (answer_3 == 0u) scale_y = 0.0f;
    const u32 answer_4 = call_pointer(game, word(game, word(game, object) + 0x1Cu), {object, 4u}).v0;
    if (answer_4 != 0u) scale_y = float_of(0x3F000000u);
    const u32 flag_13 = call_pointer(game, word(game, word(game, object) + 0x1Cu), {object, 0x13u}).v0;  // s2
    const u32 flag_12 = call_pointer(game, word(game, word(game, object) + 0x1Cu), {object, 0x12u}).v0;  // v1
    if (u8_at(game, self + 0x34u) == 0u) {
        if (flag_13 != 0u) {
            // 0x089216B4: the height at +0x30 follows the rate, clamped into [1e-6, 180]; +0x14 drifts by 0.01 * scale_y.
            const float drift = hot::psp_mul(scale_y, float_of(0xBC23D70Au));  // f20 * -0.01
            const float step = scale_x / float_of(0x40400000u);            // f21 / 3
            put_float(game, self + 0x14u, float_at(game, self + 0x14u) + drift);
            float value = float_at(game, self + 0x30u) + step;
            const float low = float_of(0x358637BDu);   // 1e-6
            const float high = float_of(0x43340000u);  // 180
            if (value < low) value = low;
            if (high < value) value = high;
            put_float(game, self + 0x30u, value);
        } else if (flag_12 != 0u) {
            // 0x0892172C: the two rates move the position at +0x1C/+0x20.
            const float move_x = hot::psp_mul(scale_y + answer_first, float_of(0x3CA3D70Au));   // (f20 + f23) * 0.02
            const float move_y = hot::psp_mul(scale_x + answer_second, float_of(0xBCA3D70Au));  // (f21 + f22) * -0.02
            put_float(game, self + 0x1Cu, float_at(game, self + 0x1Cu) + move_x);
            put_float(game, self + 0x20u, float_at(game, self + 0x20u) + move_y);
        } else {
            // 0x08921770: the idling path: +0x2C drifts and stops at 0, then the two angles wrap into [-pi, pi].
            float speed = float_at(game, self + 0x2Cu) + hot::psp_mul(scale_x, float_of(0x3DCCCCCDu));  // f21 * 0.1
            if (speed < 0.0f) speed = 0.0f;
            put_float(game, self + 0x2Cu, speed);
            const float pi = float_of(0x40490FDBu);
            const float two_pi = float_of(0x40C90FDBu);
            float yaw = float_at(game, self + 0xCu) + hot::psp_mul(answer_second, float_of(0x3CA3D70Au));
            if (pi < yaw) yaw = yaw - two_pi;
            else if (yaw < -pi) yaw = yaw + two_pi;
            put_float(game, self + 0xCu, yaw);
            float pitch = float_at(game, self + 0x10u) + hot::psp_mul(answer_first, float_of(0x3CA3D70Au));
            if (pi < pitch) pitch = pitch - two_pi;
            else if (pitch < -pi) pitch = pitch + two_pi;
            put_float(game, self + 0x10u, pitch);
        }
    }
    // 0x0892189C: slot 0x28 with 0x1C toggles the flag at +0x34; with 0x1B it resets both vectors, the angles and the flag.
    if (call_pointer(game, word(game, word(game, object) + 0x28u), {object, 0x1Cu}).v0 != 0u) {
        put8(game, self + 0x34u, u8_at(game, self + 0x34u) ^ 1u);
    }
    if (call_pointer(game, word(game, word(game, object) + 0x28u), {object, 0x1Bu}).v0 != 0u) {
        for (u32 offset = 0xCu; offset < 0x2Cu; offset += 4u) put(game, self + offset, 0u);
        put_float(game, self + 0x30u, float_of(0x42480000u));  // 50
        put_float(game, self + 0x2Cu, float_of(0x40A00000u));  // 5
        put8(game, self + 0x34u, 0u);
    }
      // v0 = the object at +0xC (0x089218D8, the exit's delay slot)
}

GT_FUNCTION(0x08921944u, func_08921944, Word, (Game &game, u32 construct, u32 priority)) {
    // Static initialiser of five 4-float constants.
    if (construct != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    put(game, 0x08CF287Cu, 0u);
    put_float(game, 0x08CF2864u, 50.0f);
    put(game, 0x08CF286Cu, 0u);
    put_float(game, 0x08CF2854u, 100.0f);
    put(game, 0x08CF285Cu, 0u);
    put_float(game, 0x08CF2840u, 10.0f);
    put_float(game, 0x08CF2844u, 20.0f);
    put(game, 0x08CF284Cu, 0u);
    put_float(game, 0x08CF2870u, 20.0f);
    put_float(game, 0x08CF2874u, 100.0f);
    put(game, 0x08CF2878u, 0u);
    put_float(game, 0x08CF2860u, 10.0f);
    put(game, 0x08CF2868u, 0u);
    put_float(game, 0x08CF2850u, 20.0f);
    put(game, 0x08CF2858u, 0u);
    put(game, 0x08CF2848u, 0u);
    return 0xFFFFu;
}

// Builds the state flag word from the object's mode and option bytes.
GT_FUNCTION(0x089219E8u, func_089219E8, Word, (Game &game, u32 self)) {
    const u32 mode = word(game, self + 0x1FCu);
    u32 flags = word(game, self + 0x21Cu);
    const auto byte = [&game, self](u32 offset) { return static_cast<u32>(u8_at(game, self + offset)); };
    u32 paused;
    if (mode == 0u) {
        flags &= ~1u;
        paused = byte(0x24Cu);
        if (paused != 0u) flags |= 4u;
        else if (byte(0x24Du) != 0u) flags |= 4u;
        else if (byte(0x24Fu) != 0u) flags |= 4u;
        else flags |= 0x14u;
    } else if (mode == 5u) {
        paused = byte(0x24Cu);
        flags &= ~1u;
    } else if (mode == 26u) {
        paused = byte(0x24Cu);
        if (paused != 0u) {
            flags &= ~1u;
        } else if (byte(0x24Du) != 0u) {
            flags = (flags | 0x20u) & ~1u;
        } else if (byte(0x24Fu) != 0u) {
            flags |= 0x20u;
        } else {
            flags |= 0x30u;
        }
        flags |= 0x20u;
    } else {
        if (mode == 28u || mode == 29u || mode == 31u || mode == 32u) flags |= 0x60u;
        paused = byte(0x24Cu);
        if (mode - 0x1Eu < 3u) flags |= 0x800u;
    }
    const u32 kind = word(game, self + 0x284u);
    if (paused != 0u) flags |= 0x400u;
    if ((kind == 3u || kind == 5u) && byte(0x24Eu) != 0u) flags &= ~1u;
    return flags;
}

// func_08921D18(this): the input object func_089260EC(+0x8) gives: buttons 8 / 16 (its virtual +0x8)
// trigger func_08921CA0(+0x8, 10 / 11) and set the owner's byte +0x24D.
GT_FUNCTION(0x08921D18u, func_08921D18, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 input = func_089260EC(game, word(game, self + 0x8u));
    for (const auto [button, action] : {std::pair{8u, 10u}, std::pair{16u, 11u}}) {
        if (call_pointer(game, word(game, word(game, input) + 0x8u), {input, button}).v0 == 0u) continue;
        (void)func_08921CA0(game, word(game, self + 0x8u), action);
        put8(game, word(game, self + 0x8u) + 0x24Du, 1u);
    }
}

// func_08921E24(this, camera): resets the camera's second matrix (+0x100, func_08B4E648) and, for a replay
// view (the object func_089260EC gives answers 2 or 4 to its virtual +0x8), sets up the car's (+0x8) view
// by its kind (+0x1FC: 7, 26 and 5 through func_08921DAC; 26 and others turn both matrices by pi); the flag
// +0xC follows, the camera's +0xB0 is set when it changed, the car's +0x24C while it is on.
GT_FUNCTION(0x08921E24u, func_08921E24, Void, (Game &game, u32 self, u32 camera)) {
    constexpr float kPi = std::bit_cast<float>(0x40490FDBu);
    Frame frame(game, 0x20u);
    const u32 view = func_089260EC(game, word(game, self + 8u));
    const u32 before = u8_at(game, self + 12u);
    put8(game, self + 12u, 0u);
    (void)func_08B4E648(game, camera + 256u);
    if (call_pointer(game, word(game, word(game, view) + 8u), {view, 2u}).v0 != 0u || call_pointer(game, word(game, word(game, view) + 8u), {view, 4u}).v0 != 0u) {
        const u32 car = word(game, self + 8u);
        const u32 kind = word(game, car + 508u);
        if (kind == 7u) {
            (void)func_08921DAC(game, car, 8u);
        } else if (kind == 5u) {
            (void)func_08921DAC(game, car, 9u);
        } else {
            if (kind == 26u) (void)func_08921DAC(game, car, 0u);
            (void)func_08B4F3B0(game, camera + 256u, kPi);
            (void)func_08B4F3B0(game, camera, kPi);
        }
        put8(game, self + 12u, 1u);
    }
    if (u8_at(game, self + 12u) != before) put8(game, camera + 176u, 1u);
    if (u8_at(game, self + 12u) != 0u) put8(game, word(game, self + 8u) + 588u, 1u);
}

// One step of the camera shake applied to `target`: sums wheel slope/bump roughness, random ground kicks filtered at
// self+0x10 / +0x3C, mode-1 slip kicks (+0xC0 / +0xEC), mode-1/2 engine shake (+0x118 / +0x174), and mode-2 body sway
// slerped at 0x08CDDD68 through the filter pairs at +0x1E0 / +0x264; then feeds pitch (func_08B4F3B0) and yaw (func_08B4F2E4).
GT_FUNCTION(0x089223B8u, func_089223B8, Word, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0x110u);
    put(game, frame.at(0xA8u), target);
    const auto f = [&](u32 address) { return float_at(game, address); };
    const auto car = [&] { return word(game, word(game, self + 8u) + 0x244u); };
    const auto random = [&] {
        const u32 generator = func_08B1ED60(game, 0x08CF28A8u);
        return func_08B1EFF8(game, generator);
    };
    const auto copy4 = [&](u32 to, u32 from) {
        for (u32 k = 0u; k < 16u; k += 4u) put(game, to + k, word(game, from + k));
    };
    const float weight = word(game, self + 0xCu) == 1u ? std::bit_cast<float>(0x3F333333u) : std::bit_cast<float>(0x3E99999Au);
    const float quarter_turn = std::bit_cast<float>(0x3FC90FDBu);
    float roughness = 0.0f;
    for (u32 index = 0u;; ++index) {
        const u32 count = call_virtual(game, car(), 0x8Cu, {car()}).v0;
        if (!(signed_of(index) < signed_of(count))) break;
        if (call_virtual(game, car(), 0x9Cu, {car(), index}).v0 == 0u) continue;
        float slope = std::fabs(call_virtual(game, car(), 0xA4u, {car(), index}).f0 / quarter_turn);
        if (1.0f < slope) slope = 2.0f - slope;
        slope = slope + roughness;
        const float bump = call_virtual(game, car(), 0xA8u, {car(), index}).f0;
        roughness = slope + std::fabs(psp_mul(weight, bump));
    }
    float kick_x = 0.0f;
    float kick_y = 0.0f;
    if (random() < 0.5f) {
        kick_x = psp_mul(psp_mul(roughness, random() - 0.5f), 250.0f);
        kick_y = psp_mul(psp_mul(roughness, random() - 0.5f), 250.0f);
    }
    const float ground_x = func_08926A14(game, self + 0x10u, kick_x);
    const float ground_y = func_08926A14(game, self + 0x3Cu, kick_y);
    const float speed = call_virtual(game, car(), 0x14u, {car()}).f0;
    float scale = std::bit_cast<float>(0x3DAAAAABu);
    if (!(speed < 10.0f)) scale = 120.0f < speed ? 1.0f : speed / 120.0f;
    const float yaw_ground = psp_mul(psp_mul(ground_y, 8.0f), scale);
    const float pitch_ground = psp_mul(ground_x + ground_x, scale);
    float pitch_slip = 0.0f;
    float yaw_slip = 0.0f;
    if (word(game, self + 0xCu) == 1u) {
        call_virtual(game, car(), 0xACu, {car(), frame.at(0u), frame.at(4u)});
        float ratio = 0.0f;
        if (!(f(frame.at(4u)) == 0.0f)) ratio = f(frame.at(0u)) / f(frame.at(4u));
        call_virtual(game, car(), 0xB0u, {car(), frame.at(8u), frame.at(0xCu), frame.at(0x10u), frame.at(0x14u), frame.at(0x18u)});
        const float product = psp_mul(f(frame.at(0xCu)), f(frame.at(0x18u)));
        float slip = 0.0f;
        if (1.0f < call_virtual(game, car(), 0xB4u, {car()}).f0) {
            slip = psp_mul(ratio, std::fabs(product / call_virtual(game, car(), 0xB4u, {car()}).f0));
        }
        const float first = random();
        const float second = random();
        const float slip_x = psp_mul(slip, first - 0.5f);
        const float slip_y = psp_mul(slip, second - 0.5f);
        pitch_slip = psp_mul(func_08926A14(game, self + 0xC0u, psp_mul(slip_x, 250.0f)),
                              std::bit_cast<float>(0x3CF5C28Fu));
        yaw_slip = psp_mul(func_08926A14(game, self + 0xECu, psp_mul(slip_y, 250.0f)),
                           std::bit_cast<float>(0x3DCCCCCDu));
    }
    float pitch_engine = 0.0f;
    float yaw_engine = 0.0f;
    if (word(game, self + 0xCu) != 0u) {
        float pitch_weight = std::bit_cast<float>(0x3F666666u);
        float yaw_weight = pitch_weight;
        const float engine = call_virtual(game, car(), 0xB8u, {car()}).f0;
        if (word(game, self + 0xCu) != 2u) {
            pitch_weight = 0.1f;
            yaw_weight = 0.1f;
        }
        const float first = random();
        const float second = random();
        const float shake_x = psp_mul(engine, first - 0.5f);
        const float shake_y = psp_mul(engine, second - 0.5f);
        pitch_engine = func_08926EA0(game, self + 0x118u, psp_mul(pitch_weight, shake_x), 1.0f);
        yaw_engine = func_08926EA0(game, self + 0x174u, psp_mul(yaw_weight, shake_y), 1.0f);
    }
    float pitch_sway = 0.0f;
    float yaw_sway = 0.0f;
    if (word(game, self + 0xCu) == 2u) {
        const u32 object = car();
        const u32 rest = self + 0x1D0u;
        const u32 forces = frame.at(0x58u);
        put(game, frame.at(0xA0u), object);
        put(game, frame.at(0xA4u), rest);
        call_virtual(game, word(game, frame.at(0xA0u)), 0x24u, {forces, word(game, frame.at(0xA0u))});
        copy4(frame.at(0x38u), forces);
        func_08B4A8D4(game, frame.at(0x38u), frame.at(0x38u), word(game, frame.at(0xA4u)));
        copy4(frame.at(0x48u), frame.at(0x38u));
        func_08B4A6D4(game, frame.at(0x48u), f(0x08CDDD68u));
        copy4(frame.at(0x78u), frame.at(0x48u));
        for (u32 axis = 0u; axis < 3u; ++axis) {
            const u32 force = forces + axis * 4u;
            const u32 turn = frame.at(0x78u) + axis * 4u;
            const u32 lean = frame.at(0x68u) + axis * 4u;
            const u32 twist = frame.at(0x88u) + axis * 4u;
            const float g = f(force) / std::bit_cast<float>(0x411CF5C3u);
            put_float(game, lean, g);
            const float lean_value = func_08B67418(game, std::fabs(g) + 1.0f);
            put_float(game, lean, lean_value);
            if (f(force) < 0.0f) put_float(game, lean, -lean_value);
            const float twist_value = func_08B67418(game, psp_mul(std::fabs(f(turn)), 0.5f) + 1.0f);
            put_float(game, twist, twist_value);
            if (f(turn) < 0.0f) put_float(game, twist, -twist_value);
            const u32 first_filter = self + 0x1E0u + axis * 0x2Cu;
            const float sway = call_virtual(game, first_filter, 0x14u, {first_filter},
                                            {psp_mul(f(lean), std::bit_cast<float>(0x3E32B8C2u))}).f0;
            const u32 second_filter = self + 0x264u + axis * 0x2Cu;
            const float roll = call_virtual(game, second_filter, 0x14u, {second_filter},
                                            {psp_mul(f(twist), std::bit_cast<float>(0x3CD67750u))}).f0;
            put_float(game, frame.at(0x1Cu) + axis * 4u, sway + roll);
        }
        pitch_sway = f(frame.at(0x1Cu));
        yaw_sway = f(frame.at(0x20u));
        call_virtual(game, word(game, frame.at(0xA0u)), 0x24u, {frame.at(0x28u), word(game, frame.at(0xA0u))});
        const u32 end_rest = word(game, frame.at(0xA4u));
        put_float(game, end_rest, f(frame.at(0x28u)));
        put_float(game, end_rest + 0xCu, f(frame.at(0x34u)));
        put_float(game, end_rest + 4u, f(frame.at(0x2Cu)));
        put_float(game, end_rest + 8u, f(frame.at(0x30u)));
    }
    const float degree = std::bit_cast<float>(0x3C8EFA35u);
    func_08B4F3B0(game, word(game, frame.at(0xA8u)), psp_mul(pitch_sway + (pitch_engine + (pitch_slip + pitch_ground)), degree));
    return func_08B4F2E4(game, word(game, frame.at(0xA8u)), psp_mul(yaw_sway + (yaw_engine + (yaw_slip + yaw_ground)), degree));
}

// 0x08922AD4: 0x0892025C(a0) then the vtable 0x08CC5F80 at +0.
GT_FUNCTION(0x08922AD4u, func_08922AD4, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    func_0892025C(game, self, a1, a2);
    put(game, self, 0x08CC5F80u);
    return 0x08CC5F80u;
}

// func_08922B04(this): func_0892025C(this), vtable 0x08CC5F80.
GT_FUNCTION(0x08922B04u, func_08922B04, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    {
        Frame frame(game, 0x10u);
        (void)func_0892025C(game, a0, a1, a2);
    }
    put(game, a0, 0x08CC5F80u);
}

// The parent takes this/a1/a2/a3; the vtable at +0, a2 at +0x8, the member at +0xC rebuilt, and the object continues
// through 08926488 with (member, constant, 1).
GT_FUNCTION(0x08922B34u, func_08922B34, Word, (Game &game, u32 self, u32 a1, u32 argument_value)) {
    Frame frame(game, 0x10u);
    func_08925FE4(game, self, a1);
    put(game, self, 0x08CC5EA0u);
    func_08926398(game, self + 0xCu);
    put(game, self + 0x8u, argument_value);
    frame.close();
    return func_08926488(game, self + 0xCu, 0x08CDDD20u, 1u);
}

// func_08922B98(this, a, b): func_08925FE4(this, a), vtable 0x08CC5EA0, func_08926398(this + 0xC), +0x8 = b, then
// func_08926488(this + 0xC, 0x08CDDD20, 1) (tail call).
GT_FUNCTION(0x08922B98u, func_08922B98, Void, (Game &game, u32 self, u32 a1, u32 b)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08925FE4(game, self, a1);
        put(game, self, 0x08CC5EA0u);
        (void)func_08926398(game, self + 12u);
    }
    put(game, self + 8u, b);
    func_08926488(game, self + 12u, 0x08CDDD20u, 1u);
}

// 0x08922BFC: constructor — five sub-objects at +0x1C..+0xCC, each initialised then given a name constant; the last is a tail call.
GT_FUNCTION(0x08922BFCu, func_08922BFC, Word, (Game &game, u32 self, u32 a1, u32 third)) {
    Frame frame(game, 0x20u);
    func_08925FE4(game, self, a1);
    put(game, self, 0x08CC5EC0u);
    for (const u32 offset : {0x1Cu, 0x48u, 0x74u, 0xA0u, 0xCCu}) {
        func_08926398(game, self + offset);
    }
    put(game, self + 0x8u, third);
    func_08926488(game, self + 0x1Cu, 0x08CDDD08u, 1u);
    func_08926488(game, self + 0x48u, 0x08CDDCD8u, 1u);
    func_08926488(game, self + 0x74u, 0x08CDDCF0u, 1u);
    func_08926488(game, self + 0xA0u, 0x08CDDCF0u, 1u);
    frame.close();
    return func_08926488(game, self + 0xCCu, 0x08CDDCF0u, 1u);
}

GT_FUNCTION(0x08922EB8u, func_08922EB8, Void, (Game &game, u32, u32 node)) {
    // Builds a translation matrix from +0x40 of the node in a1, then applies the rotations at +0x50.
    Frame frame(game, 0x50u);
    const u32 matrix = frame.at(0u);
    const u32 position = node + 0x40u;
    const u32 angles = node + 0x50u;
    const float x = float_at(game, node + 0x40u);
    const float z = float_at(game, position + 8u);
    const float y = float_at(game, position + 4u);
    put_float(game, matrix + 0x30u, x);
    put_float(game, matrix + 0x34u, y);
    put_float(game, matrix + 0x38u, z);
    put_float(game, matrix + 0x3Cu, 1.0f);
    put_float(game, matrix, 1.0f);
    put_float(game, matrix + 0x14u, 1.0f);
    put_float(game, matrix + 0x28u, 1.0f);
    put(game, matrix + 0x10u, 0u);
    put(game, matrix + 0x20u, 0u);
    put(game, matrix + 4u, 0u);
    put(game, matrix + 0x24u, 0u);
    put(game, matrix + 8u, 0u);
    put(game, matrix + 0x18u, 0u);
    put(game, matrix + 0xCu, 0u);
    put(game, matrix + 0x1Cu, 0u);
    put(game, matrix + 0x2Cu, 0u);
    func_08B4E9D4(game, node, matrix);
    func_08B4F3B0(game, node, float_at(game, angles + 4u));
    func_08B4F2E4(game, node, float_at(game, node + 0x50u));
    func_08B4F47C(game, node, -float_at(game, angles + 8u));
}

GT_FUNCTION(0x08922F70u, func_08922F70, Word, (Game &game, u32, u32 object)) {
    Frame frame(game, 0x50u);
    {
        u32 at_given = frame.at(0u);
        float x = float_at(game, object + 0x40u);
        float y = float_at(game, object + 0x44u);
        float z = float_at(game, object + 0x48u);
        for (u32 i = 0; i < 16u; ++i) put(game, at_given + 4u * i, 0u);
        const u32 one = std::bit_cast<u32>(1.0f);
        put(game, at_given + 0x0u, one);
        put(game, at_given + 0x14u, one);
        put(game, at_given + 0x28u, one);
        put(game, at_given + 0x3Cu, one);
        put(game, at_given + 0x30u, std::bit_cast<u32>(x));
        put(game, at_given + 0x34u, std::bit_cast<u32>(y));
        put(game, at_given + 0x38u, std::bit_cast<u32>(z));
        (void)func_08B4E9D4(game, object, at_given);
    }
    (void)func_08B4F3B0(game, object, float_at(game, object + 0x54u));
    return func_08B4F2E4(game, object, float_at(game, object + 0x50u));
}

// Camera matrices: func_0892300C(_, object) (translation (0, 4, 10), then
// func_08B4F2E4(object, -0.349)), func_08922F70(_, object) (translation object's +0x40, then
// func_08B4F3B0(+0x54) and func_08B4F2E4(+0x50)).
GT_FUNCTION(0x0892300Cu, func_0892300C, Word, (Game &game, u32, u32 object)) {
    Frame frame(game, 0x50u);
    {
        u32 at_given = frame.at(0u);
        for (u32 i = 0; i < 16u; ++i) put(game, at_given + 4u * i, 0u);
        const u32 one = std::bit_cast<u32>(1.0f);
        put(game, at_given + 0x0u, one);
        put(game, at_given + 0x14u, one);
        put(game, at_given + 0x28u, one);
        put(game, at_given + 0x3Cu, one);
        put(game, at_given + 0x30u, std::bit_cast<u32>(0.0f));
        put(game, at_given + 0x34u, std::bit_cast<u32>(4.0f));
        put(game, at_given + 0x38u, std::bit_cast<u32>(10.0f));
        (void)func_08B4E9D4(game, object, at_given);
    }
    return func_08B4F2E4(game, object, std::bit_cast<float>(0xBEB2B8C2u));
}

// func_089230A4(self, obj): builds the view of a camera. flags = self[0xC]; the position p = self[0x10] (words at +0, +4, +8: the sp[0], sp[4], sp[8] it is copied to when flags & 2 / flags & 1). An identity 4x4 matrix at sp + 0x20 gets the translation {sp[0], sp[4], sp[8], 1.0f} in its last row (sp + 0x50..0x5C) and is handed to func_08B4E9D4(obj + 0x140, matrix); when self[8][0x1FC] == 1 the matrix is rebuilt with the translation {0, 0x3E851EB8, 0x40266666, 1.0f} and handed again.
// The floats sp[0xC], sp[0x10], sp[0x14] = p[0xC], p[0x10], p[0x14] (sp[0xC] = 0xBD23D70A when self[8][0x1FC] == 1; negated when flags & 0x10 and the byte self[8][0x24C] is set). flags & 4 runs func_08B4F3B0(obj + 0x140, f12 = sp[0x10]), func_08B4F2E4(.., sp[0xC]) and func_08B4F47C(.., sp[0x14]); flags & 8 func_08B4F2E4(.., sp[0xC]) (flags re-read after each group); flags & 0x20 sets obj[0x70] = 2 * func_08B65F0C(f12 = 1.0f / p[0x18]) * 0x42652EE1. func_08B4E9D4(obj, obj + 0x140) ends: the result is its v0.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if ((flags & 1u) != 0u) {`; `if (word(rt, scene + 0x1FCu) == 1u) {`; `if (word(rt, scene + 0x1FCu) == 1u) put(rt, frame.at(0xCu), 0xBD23D70Au);`; `if ((flags & 0x10u) != 0u && byte_u(rt, scene + 0x24Cu) != 0u) put_float(rt, frame.at(0xCu), -float_at...`
GT_FUNCTION(0x089230A4u, func_089230A4, Void, (Game &game, u32 self, u32 obj)) {
    const u32 view = obj + 0x140u;
    Frame frame(game, 0x90u);
    u32 flags = word(game, self + 0xCu);
    for (u32 offset = 0u; offset != 0x18u; offset += 4u) put(game, frame.at(offset), 0u);
    if ((flags & 1u) != 0u) {
        const u32 position = word(game, self + 0x10u);
        put(game, frame.at(4u), word(game, position + 4u));
        put(game, frame.at(8u), word(game, position + 8u));
    }
    if ((flags & 2u) != 0u) put(game, frame.at(0u), word(game, word(game, self + 0x10u)));
    const u32 matrix = frame.at(0x20u);
    const auto build = [&](u32 x, u32 y, u32 z) {
        put_float(game, frame.at(0x20u), 1.0f);
        put(game, frame.at(0x30u), 0u);
        put(game, frame.at(0x40u), 0u);
        put(game, frame.at(0x24u), 0u);
        put_float(game, frame.at(0x34u), 1.0f);
        put(game, frame.at(0x44u), 0u);
        put(game, frame.at(0x28u), 0u);
        put(game, frame.at(0x38u), 0u);
        put_float(game, frame.at(0x48u), 1.0f);
        put(game, frame.at(0x2Cu), 0u);
        put(game, frame.at(0x3Cu), 0u);
        put(game, frame.at(0x4Cu), 0u);
        put(game, frame.at(0x50u), x);
        put(game, frame.at(0x54u), y);
        put(game, frame.at(0x58u), z);
        put_float(game, frame.at(0x5Cu), 1.0f);
    };
    build(word(game, frame.at(0u)), word(game, frame.at(4u)), word(game, frame.at(8u)));
    func_08B4E9D4(game, view, matrix);
    u32 scene = word(game, self + 8u);
    if (word(game, scene + 0x1FCu) == 1u) {
        build(0u, 0x3E851EB8u, 0x40266666u);
        func_08B4E9D4(game, view, matrix);
        scene = word(game, self + 8u);
    }
    const u32 position = word(game, self + 0x10u);
    put(game, frame.at(0xCu), word(game, position + 0xCu));
    put(game, frame.at(0x14u), word(game, position + 0x14u));
    put(game, frame.at(0x10u), word(game, position + 0x10u));
    if (word(game, scene + 0x1FCu) == 1u) put(game, frame.at(0xCu), 0xBD23D70Au);
    flags = word(game, self + 0xCu);
    if ((flags & 0x10u) != 0u && u8_at(game, scene + 0x24Cu) != 0u) put_float(game, frame.at(0xCu), -float_at(game, frame.at(0xCu)));
    if ((flags & 4u) != 0u) {
        func_08B4F3B0(game, view, float_at(game, frame.at(0x10u)));
        func_08B4F2E4(game, view, float_at(game, frame.at(0xCu)));
        func_08B4F47C(game, view, float_at(game, frame.at(0x14u)));
        flags = word(game, self + 0xCu);
    }
    if ((flags & 8u) != 0u) {
        func_08B4F2E4(game, view, float_at(game, frame.at(0xCu)));
        flags = word(game, self + 0xCu);
    }
    if ((flags & 0x20u) != 0u) {
        const float focal = 1.0f / float_at(game, word(game, self + 0x10u) + 0x18u);
        const float half_angle = func_08B65F0C(game, focal);
        put_float(game, obj + 0x70u, hot::psp_mul(half_angle + half_angle, std::bit_cast<float>(0x42652EE1u)));
    } else {
          // the andi v0, v1, 0x20 of the asm: the last call sees v0 = 0
    }
    func_08B4E9D4(game, obj, view);
}

// func_0892331C(self, matrix): the body-tilt matrix of a car view. The owner (self+8)->+0x244 gives its velocity
// (slot 0x24 into a 4-float vector) and speed (slot 0x14); func_08926488(self+0x48, {0x08CF3668 x/y/z, 0x08CDDD38
// +0xC..+0x14}, 0) and the velocity turned by self+0xC (func_08B4A8D4) and scaled by 0x08CDDD68 (func_08B4A6D4) give
// two vectors whose lanes are compressed by func_08B67418(|v| / 9.81 + 1) and func_08B67418(|v| x 0.5 + 1), sign
// kept. Those drive the filtered angles self+0x1C / +0x48 / +0x74 / +0xA0 / +0xCC (func_0892690C), faded in below
// speed 5 and boosted up to x4 above 100; the matrix gets the two roll offsets, the yaw (func_08B4F47C) and pitch
// (func_08B4F2E4) and the offset back. Ends storing the slot-0x24 vector at self+0xC.
GT_FUNCTION(0x0892331Cu, func_0892331C, Void, (Game &game, u32 self, u32 matrix)) {
    Frame frame(game, 0x130u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const auto copy4 = [&](u32 to, u32 from) {
        for (u32 i = 0u; i < 16u; i += 4u) put(game, at(to + i), word(game, at(from + i)));
    };
    const float gravity = std::bit_cast<float>(0x411CF5C3u);
    const u32 owner = word(game, word(game, self + 8u) + 0x244u);
    const u32 turn = self + 0xCu;
    put(game, at(0xD0u), self + 0x48u);
    call_virtual(game, owner, 0x24u, {at(0x30u), owner});
    const float answer = call_virtual(game, owner, 0x14u, {owner}).f0;
    const float speed = answer;
    const u32 tuning = 0x08CF3668u;
    const u32 table = 0x08CDDD38u;
    put(game, at(0x7Cu), word(game, table + 0xCu));
    put(game, at(0x80u), word(game, table + 0x10u));
    put(game, at(0x84u), word(game, table + 0x14u));
    put(game, at(0x78u), word(game, tuning + 8u));
    const float lift = float_at(game, tuning + 0x18u);
    const float pitch_gain = float_at(game, tuning + 0x28u);
    put(game, at(0x70u), word(game, tuning));
    put(game, at(0x74u), word(game, tuning + 4u));
    func_08926488(game, word(game, at(0xD0u)), at(0x70u), 0u);
    copy4(0x10u, 0x30u);
    func_08B4A8D4(game, at(0x10u), at(0x10u), turn);
    copy4(0x20u, 0x10u);
    func_08B4A6D4(game, at(0x20u), float_at(game, 0x08CDDD68u));
    copy4(0x50u, 0x20u);
    for (u32 i = 0u; i < 3u; ++i) {
        const float a = float_at(game, at(0x30u + i * 4u));
        const float ratio = a / gravity;
        put_float(game, at(0x40u + i * 4u), ratio);
        const float answer_2 = func_08B67418(game, std::fabs(ratio) + 1.0f);
        put_float(game, at(0x40u + i * 4u), a < 0.0f ? -answer_2 : answer_2);
        const float b = float_at(game, at(0x50u + i * 4u));
        const float answer_3 = func_08B67418(game, hot::psp_mul(std::fabs(b), 0.5f) + 1.0f);
        put_float(game, at(0x60u + i * 4u), b < 0.0f ? -answer_3 : answer_3);
    }
    float slope = float_at(game, at(0x48u));
    slope = hot::psp_mul(slope, std::bit_cast<float>(0.0f <= slope ? 0x3D0EFA35u : 0x3D567750u));
    const float pitch_scale = hot::psp_mul(pitch_gain, std::bit_cast<float>(0x3C8EFA35u));
    const float forward = hot::psp_mul(float_at(game, at(0x40u)), pitch_scale);
    float pitch = func_0892690C(game, self + 0x1Cu, slope);
    float yaw = func_0892690C(game, word(game, at(0xD0u)), forward);
    const float roll_input = hot::psp_mul(float_at(game, at(0x68u)), std::bit_cast<float>(0x3C0EFA35u));
    float side = hot::psp_mul(float_at(game, at(0x60u)), std::bit_cast<float>(0xBA83126Fu));
    float lean = hot::psp_mul(float_at(game, at(0x64u)), std::bit_cast<float>(0x3A83126Fu));
    if (100.0f < speed) {
        float boost = speed / 100.0f;
        if (boost < 0.0f) boost = 0.0f;
        else if (4.0f < boost) boost = 4.0f;
        lean = hot::psp_mul(lean, boost);
    }
    pitch = pitch + func_0892690C(game, self + 0x74u, roll_input);
    if (speed < 5.0f) {
        float fade = speed / 5.0f;
        fade = hot::psp_mul(fade, fade);
        lean = hot::psp_mul(lean, fade);
        yaw = hot::psp_mul(yaw, fade);
        pitch = hot::psp_mul(pitch, fade);
        side = hot::psp_mul(side, fade);
    }
    call_virtual(game, owner, 0x24u, {at(0u), owner});
    put(game, turn + 4u, word(game, at(4u)));
    put(game, turn + 8u, word(game, at(8u)));
    put(game, turn + 0xCu, word(game, at(0xCu)));
    put(game, turn, word(game, at(0u)));
    const float side_angle = func_0892690C(game, self + 0xA0u, side);
    const float lean_angle = func_0892690C(game, self + 0xCCu, lean);
    const u32 local = at(0x90u);
    const auto identity_with = [&](u32 c0, u32 c4, u32 c8) {
        for (const u32 one : {0x90u, 0xA4u, 0xB8u, 0xCCu}) put_float(game, at(one), 1.0f);
        for (const u32 zero : {0xA0u, 0xB0u, 0x94u, 0xB4u, 0x98u, 0xA8u, 0x9Cu, 0xACu, 0xBCu}) put(game, at(zero), 0u);
        put(game, at(0xC0u), c0);
        put(game, at(0xC4u), c4);
        put(game, at(0xC8u), c8);
        func_08B4E9D4(game, matrix, local);
    };
    identity_with(std::bit_cast<u32>(side_angle), std::bit_cast<u32>(lean_angle), 0u);
    identity_with(0u, std::bit_cast<u32>(-lift), 0x3D75C28Fu);
    func_08B4F47C(game, matrix, yaw);
    func_08B4F2E4(game, matrix, pitch);
    identity_with(0u, std::bit_cast<u32>(lift), 0xBD75C28Fu);
}

// func_08923E0C(obj = a0, src = a1): a camera orientation pass. The three floats at 0x08CF3668 + 0x58 / 0x60 / 0x54 are copied to 0x08CF2874 / 0x08CF2864 + 0x08CF2860 / 0x08CF2870. (src[0x50], src[0x54]) go to sp[0x60..]; sp[0x68] / sp[0x6C] are read without ever being written by this function (stack garbage the original reads too: the harness gives both runs the same RAM, and the decompiled frame is at the same address).
// When obj[0x2C] == 1 the pair and sp[0x68..0x6C] become obj[0xC..0x18] and obj[0x2C] is cleared. Then func_08B4A8D4(sp + 0x50, sp + 0x50, obj + 0xC) and the two angles sp[0x50] / sp[0x54] are wrapped into [-pi, pi] (3.1415927f = 0x40490FDB, 2 pi = 0x40C90FDB), func_08B4A918(sp + 0x30, ..., 0x08CF2870), the vector obj[0x1C..0x28] is copied to sp + 0x20 and func_08B4A918 / func_08B4A8D4 / func_08B4A6A0(sp + 0x10; f12 = D_08CDDD68) / func_08B4A890 / func_08B4A6A0(sp; ...) / func_08B4A890(obj + 0xC, ...) update both vectors; obj[0xC] and obj[0x10] are wrapped again; the matrix at src + 0xC0 is built from sp + 0x80 (identity-like: 1.0f at +0, +0x14, +0x28, the position src[0x40..0x48] at sp + 0xB0) with func_08B4E9D4(src + 0xC0, sp + 0x80), func_08B4F3B0(src + 0xC0; f12 = obj[0x10]), func_08B4F2E4(src + 0xC0; f12 = obj[0xC]).
GT_FUNCTION(0x08923E0Cu, func_08923E0C, Word, (Game &game, u32 obj, u32 src)) {
    Frame frame(game, 0xF0u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const float kPi = std::bit_cast<float>(0x40490FDBu);
    const float kTwoPi = std::bit_cast<float>(0x40C90FDBu);
    const float kMinusPi = std::bit_cast<float>(0xC0490FDBu);
    constexpr u32 kBase = 0x08CF3668u;
    put_float(game, 0x08CF2874u, float_at(game, kBase + 0x58u));
    const float k60 = float_at(game, kBase + 0x60u);
    const float k54 = float_at(game, kBase + 0x54u);
    put_float(game, 0x08CF2864u, k60);
    put_float(game, 0x08CF2870u, k54);
    put_float(game, 0x08CF2860u, k60);
    float f0 = float_at(game, src + 0x50u);
    float f1 = float_at(game, src + 0x54u);
    const u32 flag = u8_at(game, obj + 0x2Cu);
    put_float(game, at(0x60u), f0);
    put_float(game, at(0x64u), f1);
    const u32 s4 = obj + 0xCu;
    float f3 = float_at(game, at(0x68u));
    float f2 = float_at(game, at(0x6Cu));
    if (flag == 1u) {
        put_float(game, obj + 0xCu, f0);
        put_float(game, s4 + 4u, f1);
        put_float(game, s4 + 8u, f3);
        put_float(game, s4 + 0xCu, f2);
        put8(game, obj + 0x2Cu, 0u);
    }
    f0 = float_at(game, at(0x60u));
    f1 = float_at(game, at(0x64u));
    put_float(game, at(0x50u), f0);
    put_float(game, at(0x54u), f1);
    put_float(game, at(0x5Cu), f2);
    put_float(game, at(0x58u), f3);
    func_08B4A8D4(game, at(0x50u), at(0x50u), s4);
    f2 = float_at(game, at(0x50u));
    f1 = float_at(game, at(0x54u));
    put_float(game, at(0x74u), f1);
    f0 = float_at(game, at(0x58u));
    f1 = float_at(game, at(0x5Cu));
    put_float(game, at(0x70u), f2);
    put_float(game, at(0x78u), f0);
    put_float(game, at(0x7Cu), f1);
    if (kPi < f2) {
        put_float(game, at(0x70u), f2 - kTwoPi);
    } else if (f2 < kMinusPi) {
        put_float(game, at(0x70u), f2 + kTwoPi);
    }
    f1 = float_at(game, at(0x74u));
    if (kPi < f1) {
        f1 = f1 - kTwoPi;
        put_float(game, at(0x74u), f1);
    } else if (f1 < kMinusPi) {
        f1 = f1 + kTwoPi;
        put_float(game, at(0x74u), f1);
    }
    f0 = float_at(game, at(0x70u));
    put_float(game, at(0x34u), f1);
    f1 = float_at(game, at(0x7Cu));
    put_float(game, at(0x30u), f0);
    const u32 s0 = obj + 0x1Cu;
    f0 = float_at(game, at(0x78u));
    put_float(game, at(0x3Cu), f1);
    put_float(game, at(0x38u), f0);
    func_08B4A918(game, at(0x30u), at(0x30u), 0x08CF2870u);
    f2 = float_at(game, s0 + 8u);
    f3 = float_at(game, s0 + 0xCu);
    f0 = float_at(game, obj + 0x1Cu);
    f1 = float_at(game, s0 + 4u);
    put_float(game, at(0x28u), f2);
    put_float(game, at(0x2Cu), f3);
    put_float(game, at(0x20u), f0);
    put_float(game, at(0x24u), f1);
    func_08B4A918(game, at(0x20u), at(0x20u), 0x08CF2860u);
    f0 = float_at(game, at(0x30u));
    f1 = float_at(game, at(0x34u));
    put_float(game, at(0x40u), f0);
    f0 = float_at(game, at(0x38u));
    put_float(game, at(0x44u), f1);
    f1 = float_at(game, at(0x3Cu));
    put_float(game, at(0x48u), f0);
    put_float(game, at(0x4Cu), f1);
    func_08B4A8D4(game, at(0x40u), at(0x40u), at(0x20u));
    f2 = float_at(game, at(0x40u));
    f3 = float_at(game, at(0x44u));
    f0 = float_at(game, at(0x48u));
    f1 = float_at(game, at(0x4Cu));
    const float scale = float_at(game, 0x08CDDD68u);
    put_float(game, at(0x10u), f2);
    put_float(game, at(0x14u), f3);
    put_float(game, at(0x18u), f0);
    put_float(game, at(0x1Cu), f1);
    put_float(game, at(0x70u), f2);
    put_float(game, at(0x74u), f3);
    put_float(game, at(0x78u), f0);
    put_float(game, at(0x7Cu), f1);
    func_08B4A6A0(game, at(0x10u), scale);
    func_08B4A890(game, s0, s0, at(0x10u));
    f0 = float_at(game, s0 + 4u);
    f1 = float_at(game, s0 + 8u);
    f2 = float_at(game, obj + 0x1Cu);
    f3 = float_at(game, s0 + 0xCu);
    const float scale2 = float_at(game, 0x08CDDD68u);
    put_float(game, at(4u), f0);
    put_float(game, at(8u), f1);
    put_float(game, at(0u), f2);
    put_float(game, at(0xCu), f3);
    func_08B4A6A0(game, at(0u), scale2);
    func_08B4A890(game, s4, s4, at(0u));
    f1 = float_at(game, s4);
    if (kPi < f1) {
        put_float(game, s4, f1 - kTwoPi);
    } else if (f1 < kMinusPi) {
        put_float(game, s4, f1 + kTwoPi);
    }
    f1 = float_at(game, s4 + 4u);
    const u32 s1 = s4 + 4u;
    if (kPi < f1) {
        put_float(game, s4 + 4u, f1 - kTwoPi);
    } else if (f1 < kMinusPi) {
        put_float(game, s4 + 4u, f1 + kTwoPi);
    }
    const u32 v0 = src + 0x40u;
    f2 = float_at(game, src + 0x40u);
    f3 = float_at(game, v0 + 8u);
    f1 = float_at(game, v0 + 4u);
    const u32 matrix = src + 0xC0u;
    put_float(game, at(0xB0u), f2);
    put_float(game, at(0xB4u), f1);
    put_float(game, at(0xB8u), f3);
    put_float(game, at(0xBCu), 1.0f);
    put_float(game, at(0x80u), 1.0f);
    put_float(game, at(0x94u), 1.0f);
    put_float(game, at(0xA8u), 1.0f);
    put(game, at(0x90u), 0u);
    put(game, at(0xA0u), 0u);
    put(game, at(0x84u), 0u);
    put(game, at(0xA4u), 0u);
    put(game, at(0x88u), 0u);
    put(game, at(0x98u), 0u);
    put(game, at(0x8Cu), 0u);
    put(game, at(0x9Cu), 0u);
    put(game, at(0xACu), 0u);
    func_08B4E9D4(game, matrix, at(0x80u));
    func_08B4F3B0(game, matrix, float_at(game, s1));
    return func_08B4F2E4(game, matrix, float_at(game, s4));
}

} // namespace gt::game
