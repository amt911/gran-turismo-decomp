// Functions from 08918000 on, in address order.
#include "gt/functions/088D.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// 0x089180E8: k = 0; loop { n = 0x08917938(a0); if (!(k < n)) return 1; r = 0x08918068(a0, k); k++; if (r == 0) return 0; }
GT_FUNCTION(0x089180E8u, func_089180E8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    s32 k = 0;
    for (;;) {
        const s32 count = static_cast<s32>(func_08917938(game, self));
        if (!(k < count)) {
            return 1u;
        }
        const u32 r = func_08918068(game, self, static_cast<u32>(k));
        ++k;
        if (r == 0u) {
            return 0u;
        }
    }
}

// func_08918298(this, a, b, c): func_08928920(the object +0x8, a, b, c) (bytes), func_08927350(object, 0, 0x08CDDAD0 or, when func_08917840(this) is
// below 2, the same; else 0x08CDDAA8), the bytes +0x18, +0x19, +0x1A = a, b, c, then func_089178A0(this) (tail call).
GT_FUNCTION(0x08918298u, func_08918298, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    const u32 a = a1 & 255u;
    const u32 b = a2 & 255u;
    const u32 c = a3 & 255u;
    {
        Frame frame(game, 0x20u);
        (void)func_08928920(game, word(game, self + 8u), a, b, c);
        const u32 level = func_08917840(game, self);
        const u32 table = static_cast<s32>(level) < 2 ? 0x08CDDAD0u : 0x08CDDAA8u;
        (void)func_08927350(game, word(game, self + 8u), 0u, table);
        put8(game, self + 24u, a);
    }
    put8(game, self + 25u, b);
    put8(game, self + 26u, c);
    func_089178A0(game, self);
}

// 0x08918340 (a0 = object, f12-f15 = four values): the four floats go to sp+0..+0xC, then func_08927758(a0[0xC], &floats).
GT_FUNCTION(0x08918340u, func_08918340, Word, (Game &game, u32 a0, float f0, float f1, float f2, float f3)) {
    Frame frame(game, 0x20u);
    const u32 member = word(game, a0 + 0xCu);
    put_float(game, frame.at(0x0u), f0);
    put_float(game, frame.at(0x4u), f1);
    put_float(game, frame.at(0x8u), f2);
    put_float(game, frame.at(0xCu), f3);
    return func_08927758(game, member, frame.at(0u));
}

// func_08918370(this, x, const float *step): the step at 0x08CDDD68 = *step (0.0167 by default), the freeze
// flag at 0x08CF28AC = func_088D9CC4(x); func_08917B60(this, x) when race_parameter::online_on(x + 4) holds; then
// func_08928A80(+0x8, x, step) when the +0x8 object's byte +0x2180 is set.
GT_FUNCTION(0x08918370u, func_08918370, Void, (Game &game, u32 self, u32 x, u32 step)) {
    u32 answer = 0u;
    put(game, 0x08CDDD68u, step != 0u ? word(game, step) : 0x3C88AB86u);
    put8(game, 0x08CF28ACu, 0u);
    {
        Frame frame(game, 0x20u);
        if (func_088D9CC4(game) != 0u) put8(game, 0x08CF28ACu, 1u);
        if (RaceParameter_online_on(game, x + 0x4u) != 0u) (void)func_08917B60(game, self, x);
    }
    const u32 object = word(game, self + 0x8u);
    answer = u8_at(game, object + 8576u);
    if (answer != 0u) func_08928A80(game, object, x, step);
}

// 0x08918734 (a0 = the object, a constructor): vtable 0x08CC58E0 at +0 and 0x08CC5AD0 at +0x1C, +0xC cleared, +0x20
// pointing at the object; func_08B62344(0x21B0) allocates the record stored at +8 and +0xC, func_08928E24(record)
// constructs it, its byte at +0x2180 is set to 1, the words at +0x10 / +0x14 to 1 and the bytes at +0x18..+0x1B
// cleared; v0 = 1.
GT_FUNCTION(0x08918734u, func_08918734, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC58E0u);
    put(game, self + 0x1Cu, 0x08CC5AD0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x20u, self);  // the jal's delay slot
    const u32 record = static_cast<u32>(func_08B62344(game, 0x21B0u));
    func_08928E24(game, record);
    put(game, self + 8u, record);
    put(game, self + 0xCu, record);
    put8(game, record + 0x2180u, 1u);
    put(game, self + 0x14u, 1u);
    put8(game, self + 0x1Bu, 0u);
    put(game, self + 0x10u, 1u);
    put8(game, self + 0x18u, 0u);
    put8(game, self + 0x19u, 0u);
    put8(game, self + 0x1Au, 0u);
    return 1u;
}

// func_089187BC(this): vtable 0x08CC58E0, +0x1C = 0x08CC5AD0, +0xC = 0, +0x20 = this, a new 8624-byte object (func_08B62344)
// constructed by func_08928E24 becomes +0x8 and +0xC (its byte +0x2180 = 1); flags set.
GT_FUNCTION(0x089187BCu, func_089187BC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC58E0u);
    put(game, self + 28u, 0x08CC5AD0u);
    put(game, self + 12u, 0u);
    put(game, self + 32u, self);
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 8624u));
    (void)func_08928E24(game, object);
    put(game, self + 8u, object);
    put(game, self + 12u, object);
    put8(game, object + 8576u, 1u);
    put(game, self + 20u, 1u);
    put8(game, self + 27u, 0u);
    put(game, self + 16u, 1u);
    put8(game, self + 24u, 0u);
    put8(game, self + 25u, 0u);
    put8(game, self + 26u, 0u);
}

// 0x08918844 (a0 = object): sets its vtable; when the sub-object at +8 exists, sets its vtables and calls the constructors of
// its members, then clears the pointer at +8. Ends with v0 = 0x08CC5A98 and v1 = 0x08CC5A80 on both paths.
GT_FUNCTION(0x08918844u, func_08918844, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC58E0u);
    const u32 inner = word(game, self + 0x8u);
    if (inner != 0u) {
        put(game, inner + 0x2174u, 0x08CC5950u);
        put(game, inner + 0x216Cu, 0x08CC2760u);
        put(game, inner + 0x2164u, 0x08CC5978u);
        put(game, inner + 0x2160u, 0x08CBF428u);
        put(game, inner + 0x2010u, 0x08CC5990u);
        func_08925AE4(game, inner + 0x2010u);
        func_08925B48(game, inner + 0x1FD4u);
        func_0891C6B0(game, inner + 0x1D30u);
        func_0891A724(game, inner + 0x1B20u);
        put(game, inner + 0x1920u, 0x08CC5B40u);
        func_08925FF8(game, inner + 0x1920u);
        put(game, inner + 0x1720u, 0x08CC6020u);
        func_08925FF8(game, inner + 0x1720u);
        put(game, inner + 0x1520u, 0x08CC59D0u);
        func_08925FF8(game, inner + 0x1520u);
        put(game, inner + 0x1320u, 0x08CC5A28u);
        func_08925FF8(game, inner + 0x1320u);
        func_0891A344(game, inner + 0xF00u);
        put(game, inner + 0xD00u, 0x08CC5D18u);
        func_08925FF8(game, inner + 0xD00u);
        func_0891A5B8(game, inner + 0xB00u);
        func_0891A4C4(game, inner + 0x900u);
        func_0891A344(game, inner + 0x4E0u);
        func_0891C588(game, inner + 0x290u);
        func_0891FDE8(game, inner);
        func_08B64654(game, inner);
        put(game, self + 0x8u, 0u);
    }
    put(game, self, 0x08CC5A98u);
    put(game, self + 0x1Cu, 0x08CC5A80u);
    put(game, self + 0xCu, 0u);
    return 0x08CC5A98u;
}

GT_FUNCTION(0x08918AECu, func_08918AEC, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 4u);
    if (member == 0u) return 0u;
    return func_08917938(game, member);
}

// func_08918B0C(this) -> func_08917940(this->ptr4) + 0x2174, or 0 without ptr4.
GT_FUNCTION(0x08918B0Cu, func_08918B0C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 ptr = word(game, a0 + 0x4u);
    u32 result = 0u;
    if (ptr != 0u) {
        Frame frame(game, 0x10u);
        result = func_08917940(game, ptr, a1) + 0x2174u;
    }
    return result;
}

GT_FUNCTION(0x08918B40u, func_08918B40, Void, (Game &)) {
}

// func_08918B84(this): sets the byte at +0x3FC, func_089262EC(the object at +0x204), clears +0x208.
GT_FUNCTION(0x08918B84u, func_08918B84, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    const u32 object = word(game, self + 0x204u);
    put8(game, self + 0x3FCu, 1u);
    {
        Frame frame(game, 0x10u);
        result = func_089262EC(game, object);
    }
    put(game, self + 0x208u, 0u);
    return result;
}

// func_08918C34(this): func_08918BB8(this), the value +0x3CC reset to 0 (func_08926384), the scale +0x3F8
// = 1 with its flag +0x3FC, func_089262EC(+0x204) and +0x208 cleared.
GT_FUNCTION(0x08918C34u, func_08918C34, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    (void)func_08918BB8(game, self);
    (void)func_08926384(game, self + 972u, 0.0f);
    put_float(game, self + 1016u, 1.0f);
    put8(game, self + 1020u, 1u);
    (void)func_089262EC(game, word(game, self + 516u));
    put(game, self + 520u, 0u);
}

GT_FUNCTION(0x08918EA0u, func_08918EA0, Word, (Game &)) {
    return 3u;
}

// Float of the attached object, -1 without one.
GT_FUNCTION(0x08918EA8u, func_08918EA8, Float, (Game &game, u32 a0)) {
    const u32 attached = word(game, a0 + 0x200u);
    float value = -1.0f;
    if (attached != 0u) value = float_at(game, attached + 8u);
    return value;
}

// Changes the range at +0x414 to f12, rescaling the value at +0x84, and stores f13 at +0x88.
GT_FUNCTION(0x08918EC4u, func_08918EC4, Void, (Game &game, u32 self, float range, float f1)) {
    const float old_range = float_at(game, self + 0x414u);
    if (!(old_range == range)) {
        const float ratio = range / old_range;
        put_float(game, self + 0x84u, hot::psp_mul(float_at(game, self + 0x84u), ratio));
    }
    put_float(game, self + 0x88u, f1);
    put_float(game, self + 0x414u, range);
}

GT_FUNCTION(0x08918EF4u, func_08918EF4, Void, (Game &game, u32 self)) {
    put(game, self + 504u, 0u);
}

// 0x08918EFC: 0x08926D60(a0), the vtable 0x08CC5B40 at +0, then a tail call of 0x08918EF4(a0) (clears the word at +0x1F8).
GT_FUNCTION(0x08918EFCu, func_08918EFC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08926D60(game, self);
    put(game, self, 0x08CC5B40u);
    frame.close();
    func_08918EF4(game, self + 0u);
}

// func_08918F30(this): func_08926D60(this), vtable 0x08CC5B40, func_08918EF4(this) (tail call).
GT_FUNCTION(0x08918F30u, func_08918F30, Void, (Game &game, u32 a0)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08926D60(game, a0);
    }
    put(game, a0, 0x08CC5B40u);
    func_08918EF4(game, a0);
}

// func_0889362C with other constants:
GT_FUNCTION(0x08918F64u, func_08918F64, Word, (Game &game, u32 a0)) {
    put(game, a0 + 0x1F8u, 1u);
    return 1u;
}

// 0x08919114 (a0 = this, a1 = signed index, f12 = float): s0 = max(a1, -1) (Allegrex MAX, signed); the count from
// 0x08907AA0(word(this+0x1F8)) wraps it modulo count+1 when s0 is past it; then the word at +0x24 of that object gives
// the range: f2 = s0 * float(+0x14) + f12 clamped to [+0x18, +4] with a wrap by -float(+0x14). v0 = word(+0x24).
GT_FUNCTION(0x08919114u, func_08919114, Float, (Game &game, u32 self, s32 index, float addend)) {
    if (index < -1) index = -1;
    Frame frame(game, 0x20u);
    const u32 counted = func_08907AA0(game, word(game, self + 0x1F8u));
    if (static_cast<s32>(counted) < index) {
        const u32 count = func_08907AA0(game, word(game, self + 0x1F8u)) + 1u;
        if (count != 0u) index %= static_cast<s32>(count);
    }
    const u32 object = word(game, self + 0x1F8u);
    const float scale = float_at(game, object + 0x14u);
    const u32 range = word(game, object + 0x24u);
    float value = static_cast<float>(index) * scale;
    const float high = float_at(game, range + 4u);
    float sum = value + addend;
    if (sum < high) {
        value = high;
    } else {
        value = float_at(game, object + 0x18u);
        if (!(value < sum)) {
            return sum;
        }
        value = high;
    }
    value = scale + value;
    if (value < addend) {
        sum = addend - scale;
    } else {
        sum = addend;
    }
    return sum;
}

// Plays the replay camera `self` along its current shot for the car `car`; a negative `cut` with no timer restarts the chase camera,
// otherwise the shot's curves give position, target, angles, field of view, far plane, lens and the view matrix at self+0x10
// (flags go to self+0x410). The third argument is not read.
GT_FUNCTION(0x089193B8u, func_089193B8, Word, (Game &game, u32 self, u32 car, u32, u32 cut)) {
    Frame frame(game, 0x160u);
    const float kPi = float_of(0x40490FDBu);
    const float kTwoPi = float_of(0x40C90FDBu);
    const float kDegree = float_of(0x3C8EFA35u);
    const u32 director = func_088DCD90(game, car, cut);
    u32 list = word(game, self + 0x400u);
    for (u32 offset = 0x64u; offset <= 0x70u; offset += 4u) put(game, frame.at(offset), 0u);
    for (u32 offset = 0x84u; offset <= 0xA0u; offset += 4u) put(game, frame.at(offset), 0u);
    u32 result = list;
    u32 shot = 0u;
    if (list != 0u) {
        const u32 timer = word(game, self + 0x1FCu);
        if (timer == 0u) {
            if (signed_of(cut) < 0) {
                put(game, word(game, self + 0x204u) + 8u, car);
                put_float(game, self + 0x208u, float_at(game, self + 0x208u) + 0.2f);
                const float speed = func_088D2BC8(game, word(game, car + 0x61Cu), float_at(game, self + 0x208u));
                put_float(game, self + 0x80u, 38.0f);
                put_float(game, self + 0x208u, speed);
                func_0891A6A0(game, word(game, self + 0x204u), speed, 0.0f);
                return func_0892632C(game, word(game, self + 0x204u), self + 0x10u);
            }
            list = 0u;  // no timer and no cut: handled as an empty shot list
        } else {
            const float now = float_at(game, self + 0x40Cu) + float_at(game, timer + 0x14u);
            put_float(game, frame.at(0u), now);
            shot = func_08918C84(game, self, timer, now);
            put_float(game, self + 0x40Cu, float_at(game, self + 0x40Cu) + 0.5f);
            const u32 span = word(game, self + 0x1FCu);
            list = word(game, self + 0x400u);
            result = list;
            if (float_at(game, span + 0x18u) - float_at(game, span + 0x14u) < float_at(game, self + 0x40Cu)) put(game, self + 0x40Cu, 0u);
        }
    }
    if (list == 0u) {
        if (director == 0u) return result;
        const u32 automatic = word(game, self + 0x1F8u);
        if (automatic == 0u) return 0u;
        shot = func_089190BC(game, self, car, cut, frame.at(0u));
        result = shot;
    }
    if (shot == 0u) {
        put8(game, self + 0xCCu, 0u);
        return result;
    }
    const u32 previous = word(game, self + 0x200u);
    const u32 reset_slot = frame.at(0x104u);
    const u32 fresh_slot = frame.at(0x100u);
    put(game, reset_slot, 0u);
    put(game, fresh_slot, 0u);
    if (shot != previous) {
        put(game, self + 0x200u, shot);
        func_08918BB8(game, self);
        put8(game, self + 0xC0u, 1u);
        const u32 generator = func_08B1ED60(game, 0x08CF28A8u);
        put_float(game, self + 0x3F8u, func_08B1EFF8(game, generator));
        put(game, reset_slot, 1u);
        put(game, fresh_slot, 1u);
    }
    if (u8_at(game, self + 0x3FCu) == 1u) {
        put8(game, self + 0x3FCu, 0u);
        put(game, reset_slot, 1u);
    }
    float t;
    const u32 timing = word(game, shot) & 0x30u;
    if (timing == 0u) {
        t = (float_at(game, frame.at(0u)) - float_at(game, shot + 4u)) / (float_at(game, shot + 8u) - float_at(game, shot + 4u));
    } else if (timing == 0x10u) {
        t = psp_mul(static_cast<float>(signed_of(word(game, self + 0x1F4u))) / float_at(game, shot + 8u), 60.0f);
    } else {
        t = 0.0f;
    }
    put8(game, self + 0x408u, 0u);
    if (t < 0.0f) put8(game, self + 0x408u, 1u);
    if (1.0f < t) put8(game, self + 0x408u, 1u);
    if (t < 0.0f) {
        t = 0.0f;
    } else if (1.0f < t) {
        t = 1.0f;
    }
    if (word(game, fresh_slot) != 0u && 0.5f < t) put(game, fresh_slot, 0u);
    const auto curve = [&](u32 offset) { return func_08907A44(game, word(game, shot + offset), u8_at(game, 0x08CF212Cu), t); };
    const float px = curve(0x34u);
    const float py = curve(0x38u);
    const float pz = curve(0x3Cu);
    put_float(game, frame.at(0x6Cu), pz);
    put_float(game, frame.at(0x64u), px);
    put_float(game, frame.at(0x68u), py);
    put(game, frame.at(0x70u), 0u);
    func_08918CDC(game, frame.at(0x54u), self, shot + 0x64u, 2u, t);
    for (u32 k = 0u; k < 16u; k += 4u) put(game, frame.at(0x84u) + k, word(game, frame.at(0x54u) + k));
    func_08918CDC(game, frame.at(0x44u), self, shot + 0x50u, 2u, t);
    for (u32 k = 0u; k < 16u; k += 4u) put(game, frame.at(0x94u) + k, word(game, frame.at(0x44u) + k));
    if (float_at(game, frame.at(0x84u)) < 0.0f) put_float(game, frame.at(0x84u), 0.0f);
    if (float_at(game, frame.at(0x88u)) < 0.0f) put_float(game, frame.at(0x88u), 0.0f);
    const float fov = curve(0x4Cu);
    const float fov_low = float_at(game, shot + 0x5Cu);
    const float fov_high = float_at(game, shot + 0x60u);
    const u32 springs[4] = {self + 0x31Cu, self + 0x348u, self + 0x374u, self + 0x3A0u};
    const u32 spring_values[4] = {frame.at(0x84u), frame.at(0x88u), frame.at(0x94u), frame.at(0x98u)};
    if (word(game, reset_slot) != 0u) {
        for (int k = 0; k < 4; ++k) func_08926384(game, springs[k], float_at(game, spring_values[k]));
    }
    float last_spring = 0.0f;
    for (int k = 0; k < 4; ++k) {
        last_spring = float_at(game, spring_values[k]);
        put_float(game, spring_values[k], func_0892690C(game, springs[k], last_spring));
    }
    for (u32 k = 0u; k < 16u; k += 4u) put_float(game, self + 0x50u + k, float_at(game, frame.at(0x64u) + k));
    const u32 target = frame.at(0xA4u);
    const u32 mode = word(game, shot);
    if (((mode & 0x200u) != 0u && word(game, fresh_slot) != 0u) || (mode & 0xCu) == 0u) {
        const float tx = curve(0x40u);
        const float ty = curve(0x44u);
        const float tz = curve(0x48u);
        put_float(game, target + 8u, tz);
        put_float(game, target, tx);
        put_float(game, target + 4u, ty);
        put(game, target + 0xCu, 0u);
    } else {
        // f12 as the original leaves it at this call.
        const u32 own = call_virtual(game, director, 0x38u, {director}, {(mode & 0x200u) != 0u ? t : last_spring}).v0;
        put_float(game, target, float_at(game, own));
        put_float(game, target + 4u, float_at(game, own + 4u) + float_at(game, 0x08CDDBB4u));
        put_float(game, target + 8u, float_at(game, own + 8u));
        put_float(game, target + 0xCu, float_at(game, own + 0xCu));
    }
    if ((word(game, shot) & 0x400u) != 0u) put_float(game, self + 0x3F8u, 1.0f);
    const u32 view = self + 0x10u;
    func_08918D88(game, self, view, shot);
    const u32 offset_vector = frame.at(4u);
    for (u32 k = 0u; k < 16u; k += 4u) put(game, offset_vector + k, word(game, frame.at(0x64u) + k));
    const u32 yaw_slot = frame.at(0x10Cu);
    const u32 roll_slot = frame.at(0x108u);
    put(game, yaw_slot, self + 0x64u);
    put(game, roll_slot, self + 0x68u);
    func_08B4A8D4(game, offset_vector, offset_vector, target);
    put_float(game, self + 0xA8u, std::sqrt(func_08B4A744(game, offset_vector)));
    const u32 look = frame.at(0x34u);
    for (u32 k = 0u; k < 16u; k += 4u) put(game, look + k, word(game, target + k));
    func_08B4A8D4(game, look, look, frame.at(0x64u));
    const u32 direction = frame.at(0x74u);
    for (u32 k = 0u; k < 16u; k += 4u) put(game, direction + k, word(game, look + k));
    const float distance = std::sqrt(func_08B4A744(game, direction));
    const float length = std::sqrt(func_08B4A744(game, direction));
    func_08B4A6A0(game, direction, 1.0f / length);
    put_float(game, self + 0x60u, func_08B66E88(game, float_at(game, direction + 4u)));
    put_float(game, self + 0x64u, func_08B66FBC(game, float_at(game, direction), float_at(game, direction + 8u)) - kPi);
    const float sway = float_at(game, self + 0x3F8u);
    func_08918CDC(game, frame.at(0x24u), self, shot + 0x6Cu, 1u, t);
    put_float(game, self + 0x68u, psp_mul(sway, psp_mul(float_at(game, frame.at(0x24u)), kDegree)));
    const float yaw = float_at(game, self + 0x64u);
    if (kPi < yaw) {
        put_float(game, self + 0x64u, yaw - kTwoPi);
    } else if (yaw < -kPi) {
        put_float(game, self + 0x64u, yaw + kTwoPi);
    }
    if ((word(game, shot) & 0x100u) != 0u) {
        const float half = func_08B65F0C(game, 1.0f / ((distance + distance) / fov));
        const float degrees = psp_mul(half + half, float_of(0x42652EE1u));
        put_float(game, self + 0x80u, degrees);
        if (degrees < fov_low) put_float(game, self + 0x80u, fov_low);
        float clamped = float_at(game, self + 0x80u);
        if (fov_high < clamped) {
            clamped = fov_high;
            put_float(game, self + 0x80u, fov_high);
        }
        put_float(game, self + 0x80u, func_08926140(game, clamped));
    } else {
        put_float(game, self + 0x80u, fov);
    }
    if ((word(game, shot) & 0xCu) != 0u) {
        const u32 angles[4] = {self + 0x20Cu, self + 0x268u, self + 0x2C4u, self + 0x2F0u};
        const u32 pitch_field = self + 0x60u;
        if (word(game, reset_slot) != 0u) {
            func_08926384(game, angles[0], float_at(game, pitch_field));
            func_08926384(game, angles[1], float_at(game, word(game, yaw_slot)));
            func_08926384(game, angles[2], float_at(game, word(game, roll_slot)));
            func_08926384(game, angles[3], float_at(game, self + 0x80u));
        }
        put_float(game, pitch_field, func_08926EA0(game, angles[0], float_at(game, pitch_field), float_at(game, frame.at(0x84u))));
        const float yaw_next = func_08926EA0(game, angles[1], float_at(game, word(game, yaw_slot)), float_at(game, frame.at(0x88u)));
        put_float(game, word(game, yaw_slot), yaw_next);
        const float roll_next = func_0892690C(game, angles[2], float_at(game, word(game, roll_slot)));
        put_float(game, word(game, roll_slot), roll_next);
        put_float(game, self + 0x80u, func_0892690C(game, angles[3], float_at(game, self + 0x80u)));
    }
    if ((word(game, shot) & 0xCu) == 4u) {
        const float pitch = float_at(game, self + 0x60u);
        const float lead = func_089260FC(game, pitch, psp_mul(float_at(game, self + 0x80u), kDegree), float_at(game, 0x08CDDBB0u));
        put_float(game, self + 0x60u, pitch + lead);
    }
    const float scale = float_at(game, 0x08C8A88Cu);
    const float fov_now = float_at(game, self + 0x80u);
    const u32 heading = word(game, yaw_slot);
    put_float(game, heading, float_at(game, heading) + psp_mul(psp_mul(psp_mul(float_at(game, frame.at(0x94u)), fov_now), 0.5f), kDegree));
    put_float(game, self + 0x60u,
              float_at(game, self + 0x60u) - psp_mul(psp_mul(psp_mul(float_at(game, frame.at(0x98u)), fov_now), 0.5f), kDegree));
    const float near_limit = float_at(game, self + 0x414u);
    const float angle = psp_mul(float_at(game, self + 0x80u), kDegree);
    const float far_plane = psp_mul(near_limit, scale) / func_08B66604(game, angle);
    put_float(game, self + 0x84u, far_plane);
    if (far_plane < near_limit) put_float(game, self + 0x84u, near_limit);
    if (1000.0f < float_at(game, self + 0x84u)) put_float(game, self + 0x84u, 1000.0f);
    const float tangent = func_08B66604(game, psp_mul(angle, 0.5f));
    const float lens = psp_mul(float_at(game, 0x08C8A888u) / (tangent + tangent), float_at(game, 0x08C8A880u));
    put(game, self + 0x8Cu, truncated_word(lens));
    func_08B4E648(game, view);
    const u32 matrix = frame.at(0xC0u);
    for (u32 k = 0u; k < 0x40u; k += 4u) put(game, matrix + k, 0u);
    put_float(game, matrix + 0x30u, float_at(game, self + 0x50u));
    put_float(game, matrix + 0x34u, float_at(game, self + 0x54u));
    put_float(game, matrix + 0x38u, float_at(game, self + 0x58u));
    put_float(game, matrix, 1.0f);
    put_float(game, matrix + 0x14u, 1.0f);
    put_float(game, matrix + 0x28u, 1.0f);
    put_float(game, matrix + 0x3Cu, 1.0f);
    func_08B4E9D4(game, view, matrix);
    func_08B4F3B0(game, view, float_at(game, word(game, yaw_slot)));
    func_08B4F2E4(game, view, float_at(game, self + 0x60u));
    func_08B4F47C(game, view, -float_at(game, word(game, roll_slot)));
    put_float(game, frame.at(0x20u), 1.0f);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    func_08B4A774(game, self + 0x1E4u, view, frame.at(0x14u));
    const u32 flags = word(game, 0x08C8A87Cu);
    put(game, self + 0x410u, flags);
    if ((word(game, shot) & 0x1000u) != 0u) put(game, self + 0x410u, flags | 0x80u);
    return flags | 0x80u;
}

// 0x08919E50 (a0 = object, 0x40-byte frame): constructor. Base 0x08926D60(this); the two vtable words at +0x20C /
// +0x268 and the derived ones at +0x238 / +0x294 / +0x3CC are stored right after their 0x089263EC call (+0x294 before the first
// 0x08926398, in its delay slot); the six
// 0x08926398 members are +0x2C4, +0x2F0, the two frame slots sp+4 / sp+0 (re-read from the stack for the calls, as the
// asm does) which hold +0x31C / +0x348, then +0x374 and +0x3A0. Six 0x08926488 / two 0x08926514 string setters follow
// (the byte global 0x08CF212C = 0 sits in the first one's delay slot), then 0x08B62344(0xF0), 0x0891C35C(that result) —
// its v0 is the function's — and the flags of 0x08C8A87C into +0x410.
GT_FUNCTION(0x08919E50u, func_08919E50, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 member_20C = self + 0x20Cu;
    const u32 member_268 = self + 0x268u;
    const u32 member_2C4 = self + 0x2C4u;
    const u32 member_2F0 = self + 0x2F0u;
    const u32 member_374 = self + 0x374u;
    const u32 member_3A0 = self + 0x3A0u;
    const u32 member_3CC = self + 0x3CCu;
    func_08926D60(game, self);
    put(game, self, 0x08CC5AE8u);
    put(game, self + 0x1F8u, 0u);
    put(game, self + 0x1FCu, 0u);
    put(game, frame.at(4u), self + 0x31Cu);
    put(game, frame.at(0u), self + 0x348u);
    put(game, self + 0x200u, 0u);
    func_089263EC(game, member_20C);
    put(game, self + 0x20Cu, 0x08CC6198u);
    func_089263EC(game, self + 0x238u);
    put(game, self + 0x238u, 0x08CC6150u);
    func_089263EC(game, member_268);
    put(game, self + 0x268u, 0x08CC6198u);
    func_089263EC(game, self + 0x294u);
    put(game, self + 0x294u, 0x08CC6150u);
    func_08926398(game, member_2C4);
    func_08926398(game, member_2F0);
    func_08926398(game, word(game, frame.at(4u)));
    func_08926398(game, word(game, frame.at(0u)));
    func_08926398(game, member_374);
    func_08926398(game, member_3A0);
    func_089263EC(game, member_3CC);
    put(game, self + 0x3CCu, 0x08CC61E0u);
    put8(game, 0x08CF212Cu, 0u);
    func_08926514(game, member_20C, 0x08CDDB38u, 1u);
    func_08926514(game, member_268, 0x08CDDB38u, 1u);
    func_08926488(game, member_2C4, 0x08CDDB68u, 1u);
    func_08926488(game, member_2F0, 0x08CDDB50u, 1u);
    func_08926488(game, word(game, frame.at(4u)), 0x08CDDB98u, 1u);
    func_08926488(game, word(game, frame.at(0u)), 0x08CDDB98u, 1u);
    func_08926488(game, member_374, 0x08CDDB80u, 1u);
    func_08926488(game, member_3A0, 0x08CDDB80u, 1u);
    func_08926488(game, member_3CC, 0x08CDDB20u, 1u);
    const u32 flags = word(game, 0x08C8A87Cu);
    put_float(game, self + 0x3F8u, 1.0f);
    put(game, self + 0x410u, flags);
    put8(game, self + 0x3FCu, 1u);
    put(game, self + 0x400u, 0u);
    put(game, self + 0x404u, 0u);
    put8(game, self + 0x408u, 0u);
    put(game, self + 0x40Cu, 0u);
    const u32 made = static_cast<u32>(func_08B62344(game, 0xF0u));
    const u32 result = func_0891C35C(game, made);
    put_float(game, self + 0x414u, 0.1f);
    put(game, self + 0x204u, made);
    put(game, self + 0x208u, 0u);
    return result;
}

// func_0891A088(this): a constructor. func_08926D60(this); this[0] = D_08CC5AE8; this[0x1F8] = this[0x1FC] = this[0x200] = 0; four sub-objects at this + 0x20C, 0x238, 0x268 and 0x294 are built by func_089263EC and take their vtable words (D_08CC6198 / D_08CC6150) in the delay slots; func_08926398 builds the six at this + 0x2C4, 0x2F0, 0x31C, 0x348, 0x374 and 0x3A0 and func_089263EC the one at
// this + 0x3CC (this[0x3CC] = D_08CC61E0); func_08926514(sub, D_08CDDB38, 1) for the first two, func_08926488(sub, name, 1) for the other seven (names D_08CDDB68, D_08CDDB50, D_08CDDB98 twice, D_08CDDB80 twice and D_08CDDB20); the byte at D_08CF212C is cleared in the delay slot of the first func_08926514; this[0x3F8] = 1.0f, this[0x3FC] = 1, this[0x400] = this[0x404] = 0,
// this[0x408] = 0, this[0x40C] = 0, this[0x410] = the word at D_08C8A87C; o = func_0891C35C(func_08B62344(0xF0)) is stored in this[0x204], this[0x208] = 0, this[0x414] = 0.1f. v0 = func_0891C35C's result.
GT_FUNCTION(0x0891A088u, func_0891A088, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    func_08926D60(game, self);
    put(game, self, 0x08CC5AE8u);
    put(game, self + 0x1F8u, 0u);
    put(game, self + 0x1FCu, 0u);
    put(game, self + 0x200u, 0u);  // the delay slot of the first func_089263EC
    func_089263EC(game, self + 0x20Cu);
    put(game, self + 0x20Cu, 0x08CC6198u);
    func_089263EC(game, self + 0x238u);
    put(game, self + 0x238u, 0x08CC6150u);
    func_089263EC(game, self + 0x268u);
    put(game, self + 0x268u, 0x08CC6198u);
    func_089263EC(game, self + 0x294u);
    put(game, self + 0x294u, 0x08CC6150u);
    for (const u32 offset : {0x2C4u, 0x2F0u, 0x31Cu, 0x348u, 0x374u, 0x3A0u}) (void)func_08926398(game, self + offset);
    func_089263EC(game, self + 0x3CCu);
    put(game, self + 0x3CCu, 0x08CC61E0u);
    put8(game, 0x08CF212Cu, 0u);  // the delay slot of the first func_08926514
    func_08926514(game, self + 0x20Cu, 0x08CDDB38u, 1u);
    func_08926514(game, self + 0x268u, 0x08CDDB38u, 1u);
    func_08926488(game, self + 0x2C4u, 0x08CDDB68u, 1u);
    func_08926488(game, self + 0x2F0u, 0x08CDDB50u, 1u);
    func_08926488(game, self + 0x31Cu, 0x08CDDB98u, 1u);
    func_08926488(game, self + 0x348u, 0x08CDDB98u, 1u);
    func_08926488(game, self + 0x374u, 0x08CDDB80u, 1u);
    func_08926488(game, self + 0x3A0u, 0x08CDDB80u, 1u);
    func_08926488(game, self + 0x3CCu, 0x08CDDB20u, 1u);
    put(game, self + 0x3F8u, 0x3F800000u);
    put(game, self + 0x410u, word(game, 0x08C8A87Cu));
    put8(game, self + 0x3FCu, 1u);
    put(game, self + 0x400u, 0u);
    put(game, self + 0x404u, 0u);
    put8(game, self + 0x408u, 0u);
    put(game, self + 0x40Cu, 0u);  // the delay slot of the jal
    const u32 raw = static_cast<u32>(func_08B62344(game, 0xF0u));
    func_0891C35C(game, raw);
    put(game, self + 0x414u, 0x3DCCCCCDu);
    put(game, self + 0x204u, raw);
    put(game, self + 0x208u, 0u);
}

GT_FUNCTION(0x0891A2C0u, func_0891A2C0, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC5AE8u);
        const u32 child = word(game, self + 0x204u);
        if (child != 0u) {
            const u32 vt = word(game, child);
            call_pointer(game, word(game, vt + 4u), {child});
            put(game, self + 0x204u, 0u);
        }
        const u32 table = 0x08CC6130u;
        put(game, self + 0x20Cu, table);
        put(game, self + 0x3CCu, table);
        put(game, self + 0x3A0u, table);
        put(game, self + 0x374u, table);
        put(game, self + 0x348u, table);
        put(game, self + 0x31Cu, table);
        put(game, self + 0x2F0u, table);
        put(game, self + 0x2C4u, table);
        put(game, self + 0x294u, table);
        put(game, self + 0x268u, table);
        put(game, self + 0x238u, table);
    }
    return func_08925FF8(game, self);
}

// 0x0891A454: 0x08926D60(a0) then the vtable 0x08CC5B98 at +0.
GT_FUNCTION(0x0891A454u, func_0891A454, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08926D60(game, self);
    put(game, self, 0x08CC5B98u);
    return 0x08CC5B98u;
}

GT_FUNCTION(0x0891A484u, func_0891A484, Void, (Game &game, u32 a0)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08926D60(game, a0);
    }
    put(game, a0, 0x08CC5B98u);
}

GT_FUNCTION(0x0891A4B4u, func_0891A4B4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5B98u);
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x0891A4C4u, func_0891A4C4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5B98u);
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x0891A4D4u, func_0891A4D4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5B98u);
    {
        Frame frame(game, 0x10u);
        func_08925FF8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x0891A538u, func_0891A538, Void, (Game &)) {
}

GT_FUNCTION(0x0891A540u, func_0891A540, Void, (Game &)) {
}

GT_FUNCTION(0x0891A548u, func_0891A548, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000080u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x0891A550u, func_0891A550, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 144u, value);
}

// func_08AF4458 with other constants:
GT_FUNCTION(0x0891A558u, func_0891A558, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x000000A8u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x0891A560u, func_0891A560, Word, (Game &)) {
    return 2049u;
}

// Object with a vtable word (0x08CC5BF0) at +0; child at +0x1F8: its vtable slot 4 is called with the child, the field cleared;
// then tail call 0x08925FF8 with this.
GT_FUNCTION(0x0891A568u, func_0891A568, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    low_word_before(game, 0x08CC5BF0u);
    put(game, self, 0x08CC5BF0u);
    const u32 child = word(game, self + 0x1F8u);
    if (child != 0u) {
        call_slot(game, child, 0x4u, {child});
        put(game, self + 0x1F8u, 0u);
    }
    frame.close();
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x0891A5B8u, func_0891A5B8, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 member = word(game, self + 0x1F8u);
        put(game, self, 0x08CC5BF0u);
        if (member != 0u) {
            call_pointer(game, word(game, word(game, member) + 4u), {member});
            put(game, self + 0x1F8u, 0u);
        }
    }
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x0891A608u, func_0891A608, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 member = word(game, self + 0x1F8u);
        put(game, self, 0x08CC5BF0u);
        if (member != 0u) {
            call_pointer(game, word(game, word(game, member) + 4u), {member});
            put(game, self + 0x1F8u, 0u);
        }
        func_08925FF8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x0891A690u, func_0891A690, Void, (Game &)) {
}

GT_FUNCTION(0x0891A698u, func_0891A698, Float, (Game &game, u32 self)) {
    return float_at(game, self + 12u);
}

GT_FUNCTION(0x0891A6A0u, func_0891A6A0, Void, (Game &game, u32 a0, float f0, float f1)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a0 + 0xCu);
    kept_f0 = float_at(game, a0 + 0x10u);
    put(game, a0 + 0xCu, bits_of(f0));
    put(game, a0 + 0x10u, bits_of(f1));
    put(game, a0 + 0x20u, bits_of(kept_f0));
    put(game, a0 + 0x24u, bits_of(kept_f1));
}

// func_0891A6BC(this): +0x204 = 0.08 (0x3DA3D70A), +0x200 = 0.
GT_FUNCTION(0x0891A6BCu, func_0891A6BC, Void, (Game &game, u32 a0)) {
    put(game, a0 + 516u, 0x3DA3D70Au);
    put(game, a0 + 512u, 0u);
}

// The same as func_0891A568 with the vtable word 0x08CC5C48.
GT_FUNCTION(0x0891A6D4u, func_0891A6D4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    low_word_before(game, 0x08CC5C48u);
    put(game, self, 0x08CC5C48u);
    const u32 child = word(game, self + 0x1F8u);
    if (child != 0u) {
        call_slot(game, child, 0x4u, {child});
        put(game, self + 0x1F8u, 0u);
    }
    frame.close();
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x0891A724u, func_0891A724, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 member = word(game, self + 0x1F8u);
        put(game, self, 0x08CC5C48u);
        if (member != 0u) {
            call_pointer(game, word(game, word(game, member) + 4u), {member});
            put(game, self + 0x1F8u, 0u);
        }
    }
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x0891A774u, func_0891A774, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 member = word(game, self + 0x1F8u);
        put(game, self, 0x08CC5C48u);
        if (member != 0u) {
            call_pointer(game, word(game, word(game, member) + 4u), {member});
            put(game, self + 0x1F8u, 0u);
        }
        func_08925FF8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x0891A7CCu, func_0891A7CC, Void, (Game &game, u32 a0, float f0, float f1)) {
    put(game, a0 + 0x18u, bits_of(f1));
    put(game, a0 + 0x14u, bits_of(f0));
}

GT_FUNCTION(0x0891A854u, func_0891A854, Void, (Game &game, u32 a0, u32 a1)) {
    float kept_f0 = 0.0f;
    kept_f0 = static_cast<float>(static_cast<s32>(a1));
    put(game, a0 + 0x200u, bits_of(kept_f0));
}

GT_FUNCTION(0x0891A864u, func_0891A864, Float, (Game &game, u32 self)) {
    return float_at(game, self + 28u);
}

GT_FUNCTION(0x0891A86Cu, func_0891A86C, Float, (Game &game, u32 self)) {
    return func_0891A864(game, word(game, self + 0x000001F8u));
}

GT_FUNCTION(0x0891A874u, func_0891A874, Float, (Game &game, u32 self)) {
    return float_at(game, self + 16u);
}

// Float setters: this->[offset] = f12.
GT_FUNCTION(0x0891A87Cu, func_0891A87C, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x1Cu, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x0891A884u, func_0891A884, Void, (Game &game, u32 a0, float f0, float f1, float f2)) {
    put(game, a0 + 0xE4u, bits_of(f0));
    put(game, (a0 + 0xE4u) + 8u, bits_of(f2));
    put(game, (a0 + 0xE4u) + 4u, bits_of(f1));
}

// 0x0891A898: copy the four floats at source + 0xD4 to dest; f0 ends as the fourth, f1 as the third.
GT_FUNCTION(0x0891A898u, func_0891A898, Void, (Game &game, u32 dest, u32 a1)) {
    const u32 source = a1 + 0xD4u;
    for (u32 i = 0; i < 0x10u; i += 4u) {
        const float value = float_at(game, source + i);
        if (i == 8u) ;
        put(game, dest + i, bits_of(value));
    }
}

GT_FUNCTION(0x0891A8C4u, func_0891A8C4, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_0891A898(game, self, word(game, a1 + 0x1F8u));
    }
}

// func_0892675C with other constants:
GT_FUNCTION(0x0891A98Cu, func_0891A98C, Word, (Game &game, u32 a0, u32 source)) {
    const u32 destination = a0 + 0x60u;
    put(game, destination, word(game, source));
    put(game, destination + 0x4u, word(game, source + 0x4u));
    put(game, destination + 0x8u, word(game, source + 0x8u));
    put(game, destination + 0xCu, word(game, source + 0xCu));
    return destination;
}

// 0x0891A9B4: copy the four floats at source + 0xC4 to dest; f0 ends as the fourth, f1 as the third.
GT_FUNCTION(0x0891A9B4u, func_0891A9B4, Void, (Game &game, u32 dest, u32 a1)) {
    const u32 source = a1 + 0xC4u;
    for (u32 i = 0; i < 0x10u; i += 4u) {
        const float value = float_at(game, source + i);
        if (i == 8u) ;
        put(game, dest + i, bits_of(value));
    }
}

GT_FUNCTION(0x0891A9E0u, func_0891A9E0, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_0891A9B4(game, self, word(game, a1 + 0x1F8u));
    }
}

GT_FUNCTION(0x0891AA0Cu, func_0891AA0C, Word, (Game &game, u32 a0, u32 source)) {
    const u32 destination = a0 + 0x1E4u;
    put(game, destination, word(game, source));
    put(game, destination + 0x4u, word(game, source + 0x4u));
    put(game, destination + 0x8u, word(game, source + 0x8u));
    put(game, destination + 0xCu, word(game, source + 0xCu));
    return destination;
}

// 0x0891AB20 (a0 = object, a1 = value): advance the a0+0x1F8 object's timer by 0.2 and set its float, store a1 at its
// +8, then run 0x0892632C(a0+0x10) and 0x08B4A774(a0+0x1E4, a0+0x10, {0,0,0,1.0f}).
GT_FUNCTION(0x0891AB20u, func_0891AB20, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 inner = word(game, self + 0x1F8u);
    const float f0 = func_0891A698(game, inner);
    const float scale = std::bit_cast<float>(0x3E4CCCCDu);  // 0.2f
    func_0891A6A0(game, inner, f0 + scale, 0.0f);
    const u32 holder = word(game, self + 0x1F8u);
    put(game, holder + 8u, value);
    func_0892632C(game, word(game, self + 0x1F8u), self + 0x10u);
    put(game, frame.at(0), 0u);
    put(game, frame.at(4), 0u);
    put(game, frame.at(8), 0u);
    put_float(game, frame.at(0xCu), 1.0f);
    func_08B4A774(game, self + 0x1E4u, self + 0x10u, frame.at(0));
}

// Per-frame control of the object from the pad: moves its position (+0x1E4) and angles (+0x60..+0x68),
// speed factor (+0xA4) and distance (+0x80), then rebuilds its matrix at +0x10.
GT_FUNCTION(0x0891B028u, func_0891B028, Word, (Game &game, u32 self)) {
    Frame frame(game, 0xB0u);
    const u32 pad = func_089260EC(game, self);
    const auto axis = [&](u32 index) { return call_virtual(game, pad, 0x30u, {pad, index}).f0; };
    const auto button = [&](u32 index) { return call_virtual(game, pad, 0x1Cu, {pad, index}).v0; };

    float stick_x = axis(0u);
    float stick_y = axis(4u);
    float side = -1.0f;
    if (button(1u) == 0u) side = 0.0f;
    float side_squared;
    if (button(2u) != 0u) {
        side_squared = 1.0f;
        side = 1.0f;
    } else {
        side_squared = psp_mul(side, side);
    }
    float vertical = -1.0f;
    if (button(3u) == 0u) vertical = 0.0f;
    float vertical_squared;
    if (button(4u) != 0u) {
        vertical_squared = 1.0f;
        vertical = 1.0f;
    } else {
        vertical_squared = psp_mul(vertical, vertical);
    }
    const u32 orbit = button(0x13u);
    const u32 modifier = button(0x12u);
    float x_curve;
    float y_curve;
    if (button(0x1Au) != 0u) {
        stick_y = 0.0f;
        stick_x = stick_y;
        x_curve = stick_y;
        y_curve = stick_y;
    } else {
        x_curve = psp_mul(stick_x, stick_x);
        y_curve = psp_mul(stick_y, stick_y);
    }
    if (vertical < 0.0f) vertical_squared = -vertical_squared;
    if (side < 0.0f) side_squared = -side_squared;
    if (stick_x < 0.0f) x_curve = -x_curve;
    if (stick_y < 0.0f) y_curve = -y_curve;
    float move_x = 0.0f;
    float move_y = 0.0f;
    if (modifier == 0u) {
        move_y = psp_mul(y_curve, 3.0f);
        move_x = psp_mul(x_curve, 3.0f);
    }
    const float side_speed = psp_mul(side_squared, 3.0f);
    const float vertical_speed = psp_mul(vertical_squared, 3.0f);
    const u32 reset = button(0x1Cu);
    const u32 angles = self + 0x60u;
    if (reset != 0u && orbit != 0u) {
        put_float(game, self + 0x80u, float_of(0x42180000u));
        put(game, angles + 0x8u, 0u);
    }

    const u32 right = frame.at(0x10u);
    const u32 matrix = self + 0x10u;
    put(game, frame.at(0x10u), 0u);
    put_float(game, frame.at(0x14u), 1.0f);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    func_08B4A774(game, right, matrix, right);
    float length = func_08B4A744(game, right);
    func_08B4A6A0(game, right, 1.0f / std::sqrt(length));
    const u32 forward = frame.at(0x20u);
    put(game, frame.at(0x20u), 0u);
    put(game, frame.at(0x24u), 0u);
    put_float(game, frame.at(0x28u), 1.0f);
    put(game, frame.at(0x2Cu), 0u);
    func_08B4A774(game, forward, matrix, forward);
    length = func_08B4A744(game, forward);
    func_08B4A6A0(game, forward, 1.0f / std::sqrt(length));

    float delta_x;
    float delta_y;
    float delta_z;
    if (orbit != 0u) {
        const float yaw = float_at(game, angles + 0x4u);
        const float negated = -vertical_speed;
        const float wave = func_08B662C4(game, yaw);
        const float along_x = psp_mul(vertical_speed, wave);
        const float other = func_08B66524(game, yaw);
        const float along_z = psp_mul(negated, other);
        const float shifted_x = along_x + 0.0f;
        func_08B4A6A0(game, right, -side_speed);
        const float zoom_step = move_y / 3.0f;
        const float distance = float_at(game, self + 0x80u);
        const float right_x = float_at(game, frame.at(0x10u));
        const float minimum = float_of(0x358637BDu);
        const float base_z = along_z + 0.0f;
        delta_x = std::isnan(right_x) ? right_x + right_x : shifted_x + right_x;  // two NaNs: the original keeps the payload of right_x
        const float right_y = float_at(game, frame.at(0x14u));
        const float right_z = float_at(game, frame.at(0x18u));
        delta_y = right_y + 0.0f;
        float zoomed = distance + zoom_step;
        delta_z = base_z + right_z;
        if (zoomed < minimum) {
            zoomed = minimum;
        } else if (180.0f < zoomed) {
            zoomed = 180.0f;
        }
        put_float(game, self + 0x80u, zoomed);
    } else {
        const float pitch = float_at(game, self + 0x60u);
        const float back = -move_y;
        const float wave_pitch = func_08B662C4(game, pitch);
        const float yaw = float_at(game, angles + 0x4u);
        const float scaled = psp_mul(move_y, wave_pitch);
        const float other_yaw = func_08B66524(game, yaw);
        const float forward_x = psp_mul(scaled, other_yaw);
        const float other_pitch = func_08B66524(game, pitch);
        const float height = psp_mul(back, other_pitch);
        const float forward_x_base = forward_x + 0.0f;
        const float strafe_z = psp_mul(move_x, other_yaw);
        const float wave_yaw = func_08B662C4(game, yaw);
        const float forward_z = psp_mul(scaled, wave_yaw);
        const float strafe_x = psp_mul(move_x, wave_yaw);
        delta_y = height + 0.0f;
        const float forward_z_base = forward_z + 0.0f;
        delta_x = forward_x_base + strafe_x;
        delta_z = forward_z_base - strafe_z;
    }

    const u32 position = self + 0x1E4u;
    put_float(game, frame.at(0x0u), delta_x);
    put_float(game, frame.at(0x4u), delta_y);
    put_float(game, frame.at(0x8u), delta_z);
    put(game, frame.at(0xCu), 0u);
    func_08B4A890(game, position, position, frame.at(0x0u));

    float wrapped;
    if (orbit == 0u) {
        const float rate = float_of(0xBC23D70Au);
        const float turn_pitch = psp_mul(side_speed, rate);
        const float turn_yaw = psp_mul(vertical_speed, rate);
        wrapped = float_at(game, self + 0x64u);
        const float old_pitch = float_at(game, self + 0x60u);
        wrapped = wrapped + turn_yaw;
        put_float(game, self + 0x64u, wrapped);
        put_float(game, self + 0x60u, old_pitch + turn_pitch);
    } else {
        const float roll = float_at(game, self + 0x68u);
        const float turn_roll = psp_mul(move_x, float_of(0xBC23D70Au));
        wrapped = float_at(game, self + 0x64u);
        put_float(game, self + 0x68u, roll + turn_roll);
    }
    const u32 yaw_address = self + 0x64u;
    if (float_of(0x40490FDBu) < wrapped) {
        wrapped = wrapped - float_of(0x40C90FDBu);
        put_float(game, self + 0x64u, wrapped);
    } else if (wrapped < float_of(0xC0490FDBu)) {
        put_float(game, self + 0x64u, wrapped + float_of(0x40C90FDBu));
    }
    float pitch_now = float_at(game, angles);
    if (pitch_now < float_of(0xC0490FDBu)) {
        pitch_now = float_of(0xC0490FDBu);
        put_float(game, angles, pitch_now);
    }
    if (float_of(0x40490FDBu) < pitch_now) put_float(game, angles, float_of(0x40490FDBu));

    if (modifier != 0u) {
        float factor = float_at(game, self + 0xA4u);
        const float push = -stick_y;
        if (factor == 0.0f) {
            factor = 1.0f;
            put_float(game, self + 0xA4u, factor);
        }
        float sign = 1.0f;
        if (!(0.0f <= push)) sign = -1.0f;
        const float squared = psp_mul(push, push);
        const float scale = func_08B67720(game, float_of(0x3F828F5Cu), std::isnan(squared) ? squared : psp_mul(sign, squared));
        put_float(game, self + 0xA4u, psp_mul(factor, scale));
    }

    func_08B4E648(game, matrix);
    const float position_z = float_at(game, position + 0x8u);
    const float position_x = float_at(game, position);
    const float position_y = float_at(game, position + 0x4u);
    put_float(game, frame.at(0x50u), position_x);
    put_float(game, frame.at(0x54u), position_y);
    put_float(game, frame.at(0x58u), position_z);
    put_float(game, frame.at(0x5Cu), 1.0f);
    put_float(game, frame.at(0x20u), 1.0f);
    put_float(game, frame.at(0x34u), 1.0f);
    put_float(game, frame.at(0x48u), 1.0f);
    put(game, frame.at(0x30u), 0u);
    put(game, frame.at(0x40u), 0u);
    put(game, frame.at(0x24u), 0u);
    put(game, frame.at(0x44u), 0u);
    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x38u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(0x3Cu), 0u);
    put(game, frame.at(0x4Cu), 0u);
    func_08B4E9D4(game, matrix, forward);
    func_08B4F3B0(game, matrix, float_at(game, yaw_address));
    func_08B4F2E4(game, matrix, float_at(game, angles));
    return func_08B4F47C(game, matrix, float_at(game, angles + 0x8u));
}

// Per-frame orientation update for the driver state (state) and transform (world).
// The frame is 0x2E0 and the callees take addresses of its blocks, so every block is written where the original writes it.
GT_FUNCTION(0x0891B7D0u, func_0891B7D0, Void, (Game &game, u32 state, u32 world)) {
    Frame frame(game, 0x2E0u);
    const u32 incoming = world + 0x50u;  // the incoming orientation
    const u32 angle_x = state + 0x2Cu;
    const u32 angle_z = state + 0x84u;
    const u32 angles = state + 0xB0u;
    const u32 position = world + 0x40u;  // the incoming position
    const auto slot = [&](u32 offset) { return frame.at(offset); };
    const auto load = [&](u32 offset) { return word(game, slot(offset)); };
    const auto store = [&](u32 offset, u32 value) { put(game, slot(offset), value); };
    const auto load_f = [&](u32 offset) { return float_at(game, slot(offset)); };
    const auto store_f = [&](u32 offset, float value) { put_float(game, slot(offset), value); };
    const auto world_f = [&](u32 offset) { return float_at(game, world + offset); };

    // word(state + 8) is the object func_088D351C / func_088D2D10 ask through +0x61C; the original reads the field at
    // each of the three places, so it is read again there.
    func_0891A8F0(game, state, world, word(game, state + 8u));
    func_08B4E648(game, world);
    if (u8_at(game, state + 0x28u) != 0u) {
        func_08926384(game, angle_x, world_f(0x50u));
        func_08926384(game, state + 0x58u, world_f(0x54u));
        func_08926384(game, angle_z, world_f(0x58u));
        put_float(game, angles, world_f(0x50u));
        put_float(game, angles + 4u, world_f(0x54u));
        put_float(game, angles + 8u, world_f(0x58u));
        put_float(game, angles + 0xCu, world_f(0x5Cu));
        put8(game, state + 0x28u, 0u);
    }

    // The transform's position as the fourth row of the matrix at 0x1C0.
    store(0x294u, world + 0x44u);
    store(0x290u, world + 0x48u);
    store_f(0x1F0u, world_f(0x40u));
    store_f(0x1F4u, world_f(0x44u));
    store_f(0x1F8u, world_f(0x48u));
    store_f(0x1FCu, 1.0f);
    store_f(0x1C0u, 1.0f);
    store(0x1D0u, 0u);
    store(0x1E0u, 0u);
    store(0x1C4u, 0u);
    store_f(0x1D4u, 1.0f);
    store(0x1E4u, 0u);
    store(0x1C8u, 0u);
    store(0x1D8u, 0u);
    store_f(0x1E8u, 1.0f);
    store(0x1CCu, 0u);
    store(0x1DCu, 0u);
    store(0x1ECu, 0u);
    func_08B4E9D4(game, world, slot(0x1C0u));

    // Keep the three orientation angles within pi of the incoming ones (the pi and 2*pi constants are the asm's).
    constexpr float kPi = 3.14159274f;     // 0x40490FDB
    constexpr float kTwoPi = 6.28318548f;  // 0x40C90FDB
    for (s32 i = 0; i != 3; ++i) {
        const u32 at = angles + static_cast<u32>(i) * 4u;
        const float target = float_at(game, incoming + static_cast<u32>(i) * 4u);
        const float current = float_at(game, at);
        const float distance = std::fabs(target - current);
        if (kPi < distance) put_float(game, at, target < 0.0f ? current - kTwoPi : current + kTwoPi);
    }

    store_f(0x108u, float_at(game, incoming));
    store_f(0x10Cu, float_at(game, incoming + 4u));
    store_f(0x110u, float_at(game, incoming + 8u));
    store_f(0x114u, float_at(game, incoming + 0xCu));
    func_08B4A8D4(game, slot(0x108u), slot(0x108u), angles);
    store_f(0x118u, load_f(0x108u));
    store_f(0x11Cu, load_f(0x10Cu));
    store_f(0x120u, load_f(0x110u));
    store_f(0x124u, load_f(0x114u));
    func_08B4A6A0(game, slot(0x118u), float_at(game, state + 0xC0u));
    func_08B4A890(game, angles, angles, slot(0x118u));

    const float first = func_08926784(game, angle_x, float_at(game, incoming));
    store_f(0x78u, float_at(game, angles + 4u));
    store_f(0x74u, first);
    const float second = func_08926784(game, angle_z, float_at(game, incoming + 8u));
    store_f(0x7Cu, second);
    func_08B4F3B0(game, world, load_f(0x78u));
    func_08B4F2E4(game, world, load_f(0x74u));
    func_08B4F47C(game, world, load_f(0x7Cu));

    for (u32 at = 0x188u; at <= 0x19Cu; at += 4u) store(at, 0u);
    put8(game, slot(0x1B4u), 0u);
    if (!(float_at(game, state + 0x10u) == 0.0f)) {  // `c.eq.s` against zero on the object's own +0x10 (bc1t skips)
        store_f(0x3Cu, float_at(game, state + 0x20u));
        store_f(0x40u, float_at(game, state + 0x24u));
        func_0891B64C(game, slot(0x68u), state, slot(0x3Cu));
        store_f(0x80u, load_f(0x68u));
        store_f(0x84u, load_f(0x6Cu));
        store_f(0x88u, load_f(0x70u));
        store_f(0x34u, float_at(game, state + 0x10u));
        store_f(0x38u, float_at(game, state + 0xCu));
        func_0891B64C(game, slot(0x5Cu), state, slot(0x34u));
        store_f(0x8Cu, load_f(0x5Cu));
        store_f(0x90u, load_f(0x60u));
        store_f(0x94u, load_f(0x64u));
        func_088D351C(game, slot(0x158u), word(game, word(game, state + 8u) + 0x61Cu), slot(0x80u), slot(0x8Cu));
        store_f(0x188u, load_f(0x158u));
        store_f(0x18Cu, load_f(0x15Cu));
        store_f(0x190u, load_f(0x160u));
        store_f(0x194u, load_f(0x164u));
        store_f(0x198u, load_f(0x168u));
        store_f(0x19Cu, load_f(0x16Cu));
        store_f(0x1A0u, load_f(0x170u));
        store_f(0x1A4u, load_f(0x174u));
        store_f(0x1A8u, load_f(0x178u));
        store_f(0x1ACu, load_f(0x17Cu));
        store_f(0x1B0u, load_f(0x180u));
        put8(game, slot(0x1B4u), u8_at(game, slot(0x184u)));
        if (u8_at(game, slot(0x184u)) == 1u) {
            store_f(0x50u, load_f(0x8Cu));
            store_f(0x54u, load_f(0x90u));
            store_f(0x58u, load_f(0x94u));
            func_08B4AA68(game, slot(0x50u), slot(0x50u), slot(0x1A0u));
            store_f(0xA4u, load_f(0x50u));
            store_f(0xA8u, load_f(0x54u));
            store_f(0xACu, load_f(0x58u));
            func_08B4E648(game, slot(0x200u));
            func_08B4F47C(game, slot(0x200u), -load_f(0x7Cu));
            func_08B4F2E4(game, slot(0x200u), -load_f(0x74u));
            func_08B4F3B0(game, slot(0x200u), -load_f(0x78u));
            // The matrix at 0x240: identity with the negated position in its fourth row.
            store_f(0x270u, -float_at(game, position));
            store_f(0x274u, -world_f(0x44u));
            store_f(0x278u, -world_f(0x48u));
            store_f(0x26Cu, 0.0f);
            store_f(0x240u, 1.0f);
            store(0x250u, 0u);
            store(0x260u, 0u);
            store(0x244u, 0u);
            store_f(0x254u, 1.0f);
            store(0x264u, 0u);
            store(0x248u, 0u);
            store(0x258u, 0u);
            store_f(0x268u, 1.0f);
            store(0x24Cu, 0u);
            store(0x25Cu, 0u);
            store_f(0x27Cu, 1.0f);
            func_08B4E9D4(game, slot(0x200u), slot(0x240u));
            store_f(0x128u, load_f(0xA4u));
            store_f(0x12Cu, load_f(0xA8u));
            store_f(0x130u, load_f(0xACu));
            store_f(0x134u, 1.0f);
            func_08B4A774(game, slot(0x138u), slot(0x200u), slot(0x128u));
        }
        // The matrix at 0x240 again, this time with the angle in its fourth row.
        store_f(0x270u, float_at(game, state + 0x10u));
        store_f(0x26Cu, 0.0f);
        store_f(0x240u, 1.0f);
        store(0x250u, 0u);
        store(0x260u, 0u);
        store(0x244u, 0u);
        store_f(0x254u, 1.0f);
        store(0x264u, 0u);
        store(0x274u, 0u);
        store(0x248u, 0u);
        store(0x258u, 0u);
        store_f(0x268u, 1.0f);
        store(0x278u, 0u);
        store_f(0x27Cu, 1.0f);
        store(0x24Cu, 0u);
        store(0x25Cu, 0u);
        func_08B4E9D4(game, world, slot(0x240u));
        store(0x1F4u, 0xFFFFFFFFu);
        store(0x1F0u, 0u);
        store(0xF8u, 0u);
        store(0xFCu, 0u);
        store(0x100u, 0u);
        store_f(0x104u, 1.0f);
        func_08B4A774(game, position, world, slot(0xF8u));
        store_f(0x98u, float_at(game, position));
        store_f(0x9Cu, world_f(0x44u) + 100.0f);
        store_f(0xA0u, world_f(0x48u));
        if (func_088D2D10(game, word(game, word(game, state + 8u) + 0x61Cu), slot(0x1C0u), slot(0x98u)) != 0u) {
            store_f(0xA4u, load_f(0x1C0u));
            store_f(0xA8u, load_f(0x1C4u));
            store_f(0xACu, load_f(0x1C8u));
            store_f(0x240u, load_f(0x1DCu));
            store_f(0x244u, load_f(0x1E0u));
            store_f(0x248u, load_f(0x1E4u));
            store_f(0x24Cu, load_f(0x1E8u));
            if (1.0f <= load_f(0x1E0u)) {
                store_f(0x148u, 0.0f);
                store_f(0x14Cu, 0.0f);
                store_f(0x150u, 0.0f);
                store_f(0x154u, 1.0f);
            } else {
                // The half-angle pair sqrt((1 - w) / 2), sqrt((w + 1) / 2) and the axis built from the matrix.
                const float low_half = std::sqrt(psp_mul(1.0f - load_f(0x1E0u), 0.5f));
                const float high_half = std::sqrt(psp_mul(load_f(0x1E0u) + 1.0f, 0.5f));
                store_f(0x44u, 0.0f);
                store_f(0x48u, 1.0f);
                store_f(0x4Cu, 0.0f);
                store(0x04u, slot(0x240u));
                const u64 by_value = func_08BDCC84(game, slot(0x44u), slot(0x04u));
                const u32 by_low = static_cast<u32>(by_value);
                const u32 by_high = static_cast<u32>(by_value >> 32);
                store(0x28u, by_high);
                store(0x284u, by_high);
                store(0x24u, by_low);
                store(0x280u, by_low);  // the delay slot of the next call
                const u32 second_pair = func_08BDCC98(game, slot(0x24u));
                store(0x08u, second_pair);
                const u64 with_float = func_08BDCCA0(game, slot(0x08u), low_half);
                const u32 with_low = static_cast<u32>(with_float);
                const u32 with_high = static_cast<u32>(with_float >> 32);
                store(0x30u, with_high);
                store(0x280u, with_low);
                store(0x284u, with_high);
                store(0x2Cu, with_low);
                const u32 pair_pointer = word(game, with_low);  // the pair above: 0x24, whose +4 holds 0x04
                const u32 matrix_pointer = word(game, word(game, pair_pointer + 4u));  // 0x04 holds the matrix at 0x240
                store_f(0xB0u, float_at(game, matrix_pointer));
                store_f(0xB4u, float_at(game, matrix_pointer + 4u));
                store_f(0xB8u, float_at(game, matrix_pointer + 8u));
                func_08BAE2B0(game, slot(0xBCu), word(game, pair_pointer), slot(0xB0u));
                func_08BBBEF8(game, slot(0x138u), slot(0xBCu));
                func_08BBBECC(game, slot(0x128u), slot(0x138u), slot(0x30u));
                store_f(0x148u, load_f(0x128u));
                store_f(0x14Cu, load_f(0x12Cu));
                store_f(0x150u, load_f(0x130u));
                store_f(0x154u, high_half);
            }
            // Both half-angle paths land here.
            const float angle = psp_mul(float_at(game, state + 0x1Cu), 0.5f);
            const u64 rotation = func_08B70F28(game, angle);
            const u32 rot_low = static_cast<u32>(rotation);
            const u32 rot_high = static_cast<u32>(rotation >> 32);
            const u64 sine = func_08B65DE0(game, rot_low, rot_high);
            const u32 sine_low = static_cast<u32>(sine);
            const u32 sine_high = static_cast<u32>(sine >> 32);
            const float sin_half = func_08B71EC8(game, sine_low, sine_high);
            const u64 cosine = func_08B65CB4(game, rot_low, rot_high);
            const u32 cos_low = static_cast<u32>(cosine);
            const u32 cos_high = static_cast<u32>(cosine >> 32);
            const float cos_half = func_08B71EC8(game, cos_low, cos_high);
            store_f(0x20Cu, cos_half);
            store_f(0x204u, sin_half);
            store(0x208u, 0u);
            store_f(0x200u, 0.0f);
            const u64 axis = func_08BAC248(game, slot(0x148u), slot(0x200u));
            const u32 a = static_cast<u32>(axis);
            const u32 b = static_cast<u32>(axis >> 32);
            const float aw = float_at(game, a), ax = float_at(game, a + 4u), ay = float_at(game, a + 8u),
                        az = float_at(game, a + 0xCu);
            const float bw = float_at(game, b), bx = float_at(game, b + 4u), by = float_at(game, b + 8u),
                        bz = float_at(game, b + 0xCu);
            // The quaternion product, in the original's operation order (store order: w, x, y, z).
            const float p_aw_by = psp_mul(aw, by);
            const float p_aw_bw = psp_mul(aw, bw);
            const float p_ay_bx = psp_mul(ay, bx);
            const float p_ax_bw = psp_mul(ax, bw);
            const float p_ax_by = psp_mul(ax, by);
            const float p_az_bz = psp_mul(az, bz);
            const float p_ay_bw = psp_mul(ay, bw);
            const float p_aw_bx = psp_mul(aw, bx);
            float x = p_ax_by - p_ay_bx;
            float w = p_az_bz - p_aw_bw;
            const float p_aw_bz = psp_mul(aw, bz);
            float z = p_aw_bx - p_ax_bw;
            float y = p_ay_bw - p_aw_by;
            const float p_ax_bx = psp_mul(ax, bx);
            const float p_ax_bz = psp_mul(ax, bz);
            const float p_ay_bz = psp_mul(ay, bz);
            const float p_az_bw = psp_mul(az, bw);
            const float p_az_bx = psp_mul(az, bx);
            w = w - p_ax_bx;
            z = z + p_ay_bz;
            const float p_ay_by = psp_mul(ay, by);
            const float p_az_by = psp_mul(az, by);
            x = x + p_aw_bz;
            y = y + p_ax_bz;
            w = w - p_ay_by;
            z = z + p_az_by;
            x = x + p_az_bw;
            y = y + p_az_bx;
            store_f(0x154u, w);
            put_float(game, state + 0xD4u, x);
            put_float(game, state + 0xD8u, y);
            put_float(game, state + 0xDCu, z);
            put_float(game, state + 0xE0u, w);
            store_f(0xB0u, -float_at(game, state + 0xE4u));
            store_f(0xB4u, -float_at(game, state + 0xE8u));
            store_f(0xB8u, -float_at(game, state + 0xECu));
            store_f(0x148u, x);
            store_f(0x14Cu, y);
            store_f(0x150u, z);
            const u64 negated = func_08BAE278(game, slot(0x148u), slot(0xB0u));
            const u32 neg_low = static_cast<u32>(negated);
            const u32 neg_high = static_cast<u32>(negated >> 32);
            func_08BAC284(game, slot(0xBCu), neg_low, neg_high);
            const u64 turned = func_08BDCCB8(game, slot(0xA4u), slot(0xBCu));
            const u32 turned_low = static_cast<u32>(turned);
            const u32 turned_high = static_cast<u32>(turned >> 32);
            store(0x00u, slot(0x240u));
            func_08BAE2FC(game, slot(0x138u), turned_low, turned_high);
            // The pitch correction: world's height above the surface the matrix at 0x240 describes.
            store_f(0x128u, float_at(game, load(0x00u)));
            store_f(0x12Cu, float_at(game, load(0x00u) + 4u));
            store_f(0x130u, float_at(game, load(0x00u) + 8u));
            const float slope = func_08BBBEC4(game, slot(0x138u), slot(0x128u));
            const float numerator = slope + load_f(0x24Cu);
            const float height = load_f(0xA8u) - numerator / load_f(0x244u);
            put_float(game, world + 0x3Cu, 1.0f);
            put_float(game, world + 0x30u, load_f(0xA4u));
            put_float(game, world + 0x38u, load_f(0xACu));
            put_float(game, world + 0x34u, height);
            store_f(0xA8u, height);
        }
    }
    // The tail: the world transform, the orientation, and the angle of the final matrix.
    store(0xE8u, 0u);
    store(0xECu, 0u);
    store(0xF0u, 0u);
    store_f(0xF4u, 1.0f);
    func_08B4A774(game, position, world, slot(0xE8u));
    func_08916468(game, func_08916474(game), position);
    const u32 orientation = func_08916474(game);
    store_f(0xD8u, float_at(game, state + 0xD4u));
    store_f(0xDCu, float_at(game, state + 0xD8u));
    store_f(0xE0u, float_at(game, state + 0xDCu));
    store_f(0xE4u, float_at(game, state + 0xE0u));
    func_089163C4(game, orientation, slot(0xD8u));
    (void)func_08916474(game);
    func_089161DC(game, float_at(game, state + 0xCu), float_at(game, state + 0x10u));
    put_float(game, state + 0xC4u, float_at(game, position));
    put_float(game, state + 0xC8u, world_f(0x44u));
    put_float(game, state + 0xCCu, world_f(0x48u));
    put_float(game, state + 0xD0u, 1.0f);
    if (u8_at(game, state + 0x29u) != 0u) {
        store_f(0x274u, 20.0f);  // 0x41A0
        store_f(0x27Cu, 1.0f);
        store_f(0x240u, 1.0f);
        store(0x250u, 0u);
        store(0x260u, 0u);
        store(0x270u, 0u);
        store(0x244u, 0u);
        store_f(0x254u, 1.0f);
        store(0x264u, 0u);
        store(0x248u, 0u);
        store(0x258u, 0u);
        store_f(0x268u, 1.0f);
        store(0x278u, 0u);
        store(0x24Cu, 0u);
        store(0x25Cu, 0u);
        store(0x26Cu, 0u);
        func_08B4E9D4(game, world, slot(0x240u));
        func_08B4F2E4(game, world, -1.57079637f);  // 0xBFC90FDB
    } else {
        store_f(0x274u, float_at(game, state + 0x14u));
        store_f(0x278u, float_at(game, state + 0x18u));
        store_f(0x27Cu, 1.0f);
        store_f(0x240u, 1.0f);
        store(0x250u, 0u);
        store(0x260u, 0u);
        store(0x270u, 0u);
        store(0x244u, 0u);
        store_f(0x254u, 1.0f);
        store(0x264u, 0u);
        store(0x248u, 0u);
        store(0x258u, 0u);
        store_f(0x268u, 1.0f);
        store(0x24Cu, 0u);
        store(0x25Cu, 0u);
        store(0x26Cu, 0u);
        func_08B4E9D4(game, world, slot(0x240u));
    }
    store(0xC8u, 0u);
    store(0xCCu, 0u);
    store(0xD0u, 0u);
    store_f(0xD4u, 1.0f);
    func_08B4A774(game, position, world, slot(0xC8u));
}

} // namespace gt::game
