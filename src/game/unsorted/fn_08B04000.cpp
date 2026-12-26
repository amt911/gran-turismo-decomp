// Functions from 08B04000 on, in address order.
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B046B8u, func_08B046B8, Void, (Game &game, u32 self, float f0)) {
    func_08B044C0(game, word(game, self), f0);
}

// func_08B04908: a2 < 0 or a1 < a2 or not, calls func_08B01804 on *a0; on a non-zero answer tail-calls one of three
// callees with the scaled values (240 * a1 or 240 * a2 added to the field at **a0).
GT_FUNCTION(0x08B04908u, func_08B04908, Word, (Game &game, u32 holder, u32 a1, u32 a2, u32 a3)) {
    u32 result = 0u;
    u32 target = 0u;
    u32 next[5] = {0u, 0u, 0u, 0u, 0u};
    bool with_t0 = true;
    {
        Frame frame(game, 0x20u);
        if (static_cast<s32>(a2) < 0) {
            const u32 r = func_08B01804(game, word(game, holder), a1, a2); result = r;
            if (r == 0u) return result;
            target = 0x08B046C0u;
            next[0] = word(game, holder);
            next[1] = word(game, word(game, holder)) + a1 * 240u;
            next[2] = r;
            next[3] = a3;
            with_t0 = false;
        } else if (static_cast<s32>(a1) < static_cast<s32>(a2)) {
            const u32 r = func_08B01804(game, word(game, holder), a1, a2); result = r;
            if (r == 0u) return result;
            target = 0x08B047D0u;
            next[0] = word(game, holder);
            next[1] = word(game, word(game, holder)) + a1 * 240u;
            next[2] = a2;
            next[3] = r;
            next[4] = a3;
        } else {
            const u32 r = func_08B01804(game, word(game, holder), a2, a1); result = r;
            if (r == 0u) return result;
            target = 0x08B03CE4u;
            next[0] = word(game, holder);
            next[1] = a1;
            next[2] = word(game, word(game, holder)) + a2 * 240u;
            next[3] = r;
            next[4] = a3;
        }
    }
    if (with_t0) {
        return call_address(game, target, {next[0], next[1], next[2], next[3], next[4]}).v0;
    } else {
        return call_address(game, target, {next[0], next[1], next[2], next[3]}).v0;
    }
}

// 0x228 (0x08B04C78, a0 = object with an element array at +0x44, a1 = an index record with a halfword at +0xEC, a2, a3):
// a negative index answers the word at +0x44 unchanged. Otherwise the entry at word(object+0x44) + 8 * halfword(a1+0xEC)
// is walked: each one with a negative halfword at +2 goes through 0x08B046C0(object, a1, entry, a2) first, a negative
// halfword at +6 ends the walk and otherwise the next entry is word(object+0x44) + 8 * it. The frame's words at +0 ...
// +0x3C are four copies of (the word already at sp+0x10, this+0x44, the entry, 0) - the original reads that slot before
// writing it, and the copies are dead but written, so they are kept. v0 = the word at +0x44, or the halfword at +6.
GT_FUNCTION(0x08B04C78u, func_08B04C78, Void, (Game &game, u32 self, u32 index_record, u32 arg2)) {
    Frame frame(game, 0x60u);
    const s32 index = s16_at(game, index_record + 0xECu);
    if (index < 0) return;
    const u32 base = self + 0x44u;
    u32 stored = word(game, self + 0x44u);
    u32 current = stored + static_cast<u32>(index) * 8u;
    const u32 value = word(game, frame.at(0x10u));
    put(game, frame.at(0x30u), value);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x18u), current);
    put(game, frame.at(0x14u), base);
    put(game, frame.at(0x20u), value);
    put(game, frame.at(0x24u), base);
    put(game, frame.at(0x28u), current);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(0u), value);
    put(game, frame.at(4u), base);
    put(game, frame.at(8u), current);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x34u), base);
    put(game, frame.at(0x38u), current);
    put(game, frame.at(0x3Cu), 0u);
    for (;;) {
        if (current == 0u) {
            return;
        }
        if (s16_at(game, current + 2u) < 0) func_08B046C0(game, self, index_record, current, arg2);
        const s32 next = s16_at(game, current + 6u);
        if (next < 0) {
            return;
        }
        stored = word(game, self + 0x44u);
        current = stored + static_cast<u32>(next) * 8u;
    }
}

// 0x08B04D5C: inner = *this (read before the call); v = func_2FFB98(a0..a3); tail func_300C78(inner, v, a2, a3).
GT_FUNCTION(0x08B04D5Cu, func_08B04D5C, Void, (Game &game, u32 a0, u32 a1, u32 third)) {
    const u32 inner = word(game, a0);
    u32 value;
    {
        Frame frame(game, 0x10u);
        value = func_08B03B98(game, a0, a1);
    }
    func_08B04C78(game, inner, value, third);
}

// 0x08B053E8 (a0 = a container): 0x08B05370 on each of the lhu(+0x7E) elements of 0x200 bytes starting at +0x80 (v0 = 0).
GT_FUNCTION(0x08B053E8u, func_08B053E8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 count = u16_at(game, self + 0x7Eu);
    if (count == 0u) {
        return;
    }
    u32 element = self + 0x80u;
    for (u32 index = 0u;;) {
        func_08B05370(game, element);
        const u32 elements = u16_at(game, self + 0x7Eu);
        index += 1u;
        if (index >= elements) {
            return;
        }
        element += 0x200u;
    }
}

GT_FUNCTION(0x08B055ECu, func_08B055EC, Void, (Game &game, u32 self)) {
    put(game, self + 0x4u, std::bit_cast<u32>(1.0f));
    for (const u32 offset : {0x1Cu, 0xCu, 0x8u, 0x0u, 0x10u, 0x14u, 0x18u}) put(game, self + offset, 0u);
}

// Stores the squares of two floats.
GT_FUNCTION(0x08B05618u, func_08B05618, Void, (Game &game, u32 a0, float f0, float f1)) {
    const float next_f0 = hot::psp_mul(f0, f0);
    const float next_f1 = hot::psp_mul(f1, f1);
    put_float(game, a0 + 0x44u, next_f0);
    put_float(game, a0 + 0x48u, next_f1);
}

GT_FUNCTION(0x08B05788u, func_08B05788, Word, (Game &game, u32 object, u32 entry, u32 value)) {
    const s32 current = s16_at(game, entry + 0xE4u);
    if (current >= 0) { return static_cast<u32>(current);  }
    const u32 index = word(game, object + 0x34u);
    put(game, object + 0x34u, index + 1u);
    put16(game, entry + 0xE4u, index);
    put16(game, word(game, object + 0x24u) + (index << 1), value);
    const u32 record = word(game, object + 0xCu) + index * 24u;
    put(game, record, 0u);
    put(game, record + 0x4u, 0u);
    put(game, record + 0x8u, 0u);
    put(game, record + 0xCu, 0u);
    put(game, record + 0x10u, 0u);
    put(game, record + 0x14u, 0u);
    return index;
}

// 0x08B05DC4 (a0 = this, a1, a2): four vectors resized to a size derived from a1 / a2: after 0x08C4B740(this), 0x08C4B7A0(this + 0xC),
// 0x08C4B800(this + 0x18), 0x08C4B860(this + 0x24) and the word +0x30 = a2, the vector at +0 (0x70-byte elements) gets a1 + 6 elements, the
// one at +0xC (24-byte) a2 + 2, the one at +0x18 (4-byte) a1 + 6 and the one at +0x24 (2-byte) a2 + 2: a larger one is cut
// (erase calls 0x08C4B284 / 0x08C4B43C / 0x08C4B174 / 0x08C49930), a smaller one grown with the frame's fill block (0x08C4C0A0 /
// 0x08C4BD80 / 0x08C4BB10 / 0x08C4B8C0). The element counts come from the byte differences. v0 = the last call's result.
GT_FUNCTION(0x08B05DC4u, func_08B05DC4, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0xB0u);
    const u32 second = self + 0xCu;
    const u32 third = self + 0x18u;
    const u32 fourth = self + 0x24u;
    func_08C4B740(game, self);
    func_08C4B7A0(game, second);
    func_08C4B800(game, third);
    func_08C4B860(game, fourth);
    const u32 end = word(game, self + 4u);
    const u32 begin = word(game, self);
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 4) * 0xB6DB6DB7u;
    const u32 wanted = a1 + 6u;
    put(game, self + 0x30u, a2);
    if (wanted < size) func_08C4B284(game, self, begin + wanted * 0x70u, end);
    else func_08C4C0A0(game, self, end, wanted - size, frame.at(0x20u));
    u32 second_end = word(game, second + 4u);
    u32 second_begin = word(game, second);
    const u32 second_size = static_cast<u32>(static_cast<s32>(second_end - second_begin) >> 3) * 0xAAAAAAABu;
    const u32 second_wanted = a2 + 2u;
    if (second_wanted < second_size) func_08C4B43C(game, second, second_begin + second_wanted * 24u, second_end);
    else func_08C4BD80(game, second, second_end, second_wanted - second_size, frame.at(8u));
    u32 third_end = word(game, third + 4u);
    const u32 third_begin = word(game, third);
    const u32 third_size = static_cast<u32>(static_cast<s32>(third_end - third_begin) >> 2);
    put16(game, frame.at(2u), 0u);
    put16(game, frame.at(4u), 0u);
    // The asm loaded a3 = the end word before this call (lw a3, 4(s3)), so a3 is passed too.
    if (wanted < third_size) func_08C4B174(game, third, third_begin + wanted * 4u, third_end);
    else func_08C4BB10(game, third, third_end, wanted - third_size, frame.at(2u));
    const u32 fourth_end = word(game, fourth + 4u);
    const u32 fourth_begin = word(game, fourth);
    const u32 fourth_size = static_cast<u32>(static_cast<s32>(fourth_end - fourth_begin) >> 1);
    put16(game, frame.at(0u), 0u);
    // The asm loaded a3 = the end word before this call (lw a3, 4(s4)), so a3 is passed too.
    if (second_wanted < fourth_size) func_08C49930(game, fourth, fourth_begin + second_wanted * 2u, fourth_end);
    else func_08C4B8C0(game, fourth, fourth_end, second_wanted - fourth_size, frame.at(0u));
}

// 0x08B05F9C (a0 = object, a1 = other, f12/f13/f14): result = (first + second) - clamp(f14, -f13,
// f13) * f12, where first / second are the two 0x08BBBEC4 samples.
GT_FUNCTION(0x08B05F9Cu, func_08B05F9C, Float, (Game &game, u32 self, u32 object, float f23, float f21, float f22)) {
    Frame frame(game, 0x20u);
    const float first = func_08BBBEC4(game, self, object + 0x38u);
    const float second = func_08BBBEC4(game, self + 0xCu, object + 0x50u);
    const float sum = first + second;
    float clamped = (f22 < -f21) ? -f21 : f22;
    if (!(clamped < f21)) clamped = f21;
    return sum - clamped * f23;
}

// Finishes the transform `self`: converts the float at word(source+0xD8)+0x60 into the record at self+0x30, packs source+0x5C into self+0xC,
// sums the two heights, stores 1/total into both records, scales self+0x64 by it and calls 0x08B057F0 on the entry of `array` that
// bits 12..21 of word(self+0x6C) select.
GT_FUNCTION(0x08B062BCu, func_08B062BC, Void, (Game &game, u32 self, u32 source, u32 array)) {
    Frame frame(game, 0x60u);
    const u64 converted = func_08C45E40(game, self, float_at(game, word(game, source + 0xD8u) + 0x60u));
    const u32 converted_low = static_cast<u32>(converted), converted_high = static_cast<u32>(converted >> 32);
    put(game, frame.at(0xCu), converted_low);
    put(game, frame.at(0x10u), converted_high);
    put(game, frame.at(0x20u), converted_low);
    put(game, frame.at(0x24u), converted_high);
    func_08C46718(game, self + 0x30u, frame.at(0xCu), converted_high);
    const u64 packed = func_08C4AC84(game, self + 0xCu, source + 0x5Cu);
    const u32 packed_low = static_cast<u32>(packed), packed_high = static_cast<u32>(packed >> 32);
    put(game, frame.at(0x20u), packed_low);
    put(game, frame.at(0x24u), packed_high);
    put(game, frame.at(4u), packed_low);
    put(game, frame.at(8u), packed_high);
    func_08C4B5C8(game, self + 0x3Cu, packed_low, packed_high);
    float total = func_08BBBEC4(game, self + 0x30u, self);
    total = total + func_08BBBEC4(game, self + 0x3Cu, self + 0xCu);
    const float scale = 1.0f / total;
    put_float(game, frame.at(0u), scale);
    func_08C4ACD0(game, self + 0x30u, frame.at(0u));
    put_float(game, frame.at(0u), scale);
    func_08C4ACD0(game, self + 0x3Cu, frame.at(0u));
    const float scaled = psp_mul(scale, float_at(game, self + 0x64u));
    const u32 index = bit_field(word(game, self + 0x6Cu), 12u, 10u);
    const float length = float_at(game, self + 0x60u);
    put_float(game, self + 0x64u, scaled);
    func_08B057F0(game, array + index * 24u, self, length);
}

// func_08B07F6C(a, b, c): func_08B07ACC(a, b, c), then func_08B059D0(a, b, c).
GT_FUNCTION(0x08B07F6Cu, func_08B07F6C, Void, (Game &game, u32 a, u32 b, u32 c, float f0)) {
    {
        Frame frame(game, 0x10u);
        func_08B07ACC(game, a, b, c, f0);
    }
    func_08B059D0(game, a, b, c);
}

// A debug dump of `count` records of 0x70 bytes: the pairwise sums for matching ids, then one value per record.
GT_FUNCTION(0x08B07FB4u, func_08B07FB4, Word, (Game &game, u32 records, u32 count_arg, u32, u32, u32, u32, u32, u32)) {
    const s32 count = static_cast<s32>(count_arg);
    Frame frame(game, 0x50u);
    put(game, frame.at(0u), records);
    func_08B376B4(game, 0x08CB4B14u);
    u32 last_carried = 0;
    if (count > 0) {
        u32 row = word(game, frame.at(0u));
        s32 rows = 0;
        do {
            func_08B376B4(game, 0x08CB4B1Cu);
            u32 column = word(game, frame.at(0u));
            s32 columns = 0;
            do {
                u32 carried = column;
                u32 other = word(game, column + 0x6Cu);
                u32 own = word(game, row + 0x6Cu);
                auto distance = [&](u32 left, u32 right) {
                    const GuestResult result = call_address(game, 0x08BBBEC4u, {left, right});
                    carried = result.a1;
                    return result.f0;
                };
                ++columns;
                float total = 0.0f;
                if ((own & 0x003FF000u) == (other & 0x003FF000u)) {
                    float part = distance(row + 0x30u, column);
                    part = part + distance(row + 0x3Cu, column + 0xCu);
                    other = word(game, column + 0x6Cu);
                    own = word(game, row + 0x6Cu);
                    total = part + total;
                }
                carried = column + 0x18u;
                if (((own >> 12) & 0x3FFu) == (other >> 22)) {
                    float part = distance(row + 0x30u, column + 0x18u);
                    part = part + distance(row + 0x3Cu, column + 0x24u);
                    other = word(game, column + 0x6Cu);
                    own = word(game, row + 0x6Cu);
                    total = total + part;
                }
                carried = column;
                if ((own >> 22) == ((other >> 12) & 0x3FFu)) {
                    float part = distance(row + 0x48u, column);
                    part = part + distance(row + 0x54u, column + 0xCu);
                    total = total + part;
                }
                const u32 other_top = word(game, column + 0x6Cu) >> 22;
                const u32 own_top = word(game, row + 0x6Cu) >> 22;
                carried = column + 0x18u;
                u32 first_arg = row + 0x48u;
                if (own_top == other_top) {
                    float part = distance(row + 0x48u, column + 0x18u);
                    part = part + distance(row + 0x54u, column + 0x24u);
                    total = total + part;
                    first_arg = row + 0x54u;
                }
                last_carried = carried;
                const GuestResult converted = call_address(game, 0x08B70F28u, {first_arg, carried, own, other}, {total});
                column += 0x70u;
                func_08B376B4(game, 0x08CB4B20u, converted.a1, converted.v0, converted.v1);
            } while (count != columns);
            func_08B376B4(game, 0x08CB4B28u);
            ++rows;
            row += 0x70u;
        } while (count != rows);
    }
    func_08B376B4(game, 0x08CB4B2Cu);
    if (count > 0) {
        u32 record = word(game, frame.at(0u));
        s32 index = 0;
        do {
            const float value = float_at(game, record + 0x64u);
            ++index;
            const u32 format = index == 1 ? 0x08CB0000u : 0x08CB4B20u;
            const GuestResult converted = call_address(game, 0x08B70F28u, {format, last_carried}, {value});
            record += 0x70u;
            func_08B376B4(game, 0x08CB4B20u, converted.a1, converted.v0, converted.v1);
        } while (count != index);
    }
    frame.close();
    return func_08B376B4(game, 0x08CB4B34u);
}

} // namespace gt::game
