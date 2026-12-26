// Functions from 08918000 on, in address order.
#include "gt/functions/088D.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>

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

// 0x08919E50 (a0 = object, 0x40-byte frame): constructor. Base 0x08926D60(this); the two vtable words at +0x20C /
// +0x268 and the derived ones at +0x238 / +0x294 / +0x3CC are stored right after their 0x089263EC call; the six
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
    func_08926398(game, member_2C4);
    put(game, self + 0x294u, 0x08CC6150u);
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
        call_address(game, word(game, word(game, child) + 0x4u), {child});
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
        call_address(game, word(game, word(game, child) + 0x4u), {child});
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

} // namespace gt::game
