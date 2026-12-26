// Functions from 088F0000 on, in address order.
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// Stores byte a2 at index a1 of the array at +0xD4 when in range, then 088EFC00.
GT_FUNCTION(0x088F0004u, func_088F0004, Void, (Game &game, u32 self, s32 index, u32 a2)) {
    if (index < 0) return;
    if (!(index < static_cast<s32>(word(game, self + 0xD8u)))) {
        return;
    }
    const u32 at = word(game, self + 0xD4u) + static_cast<u32>(index);
    put8(game, at, static_cast<u8>(a2));
    func_088EFC00(game, self, static_cast<u32>(index));
}

// Signed byte at index a1 of the array at +0xD4; 0 out of range.
GT_FUNCTION(0x088F0034u, func_088F0034, Word, (Game &game, u32 self, s32 index)) {
    u32 value = 0u;
    if (index >= 0 && index < static_cast<s32>(word(game, self + 0xD8u))) {
        const u32 at = word(game, self + 0xD4u) + static_cast<u32>(index);
        value = static_cast<u32>(s8_at(game, at));
    }
    return value;
}

// 0x088F0064 (self = a0, value = a1): the description reader. `value` goes into a frame word handed to func_08BB8B40 /
// func_08BB8B98 / func_08BB8B6C together with the four bytes of self + 0xC8, and the byte at self + 0xC9 is copied to
// self + 0xB7. func_08BB8B6C then leaves a count in the frame's second word: for each of that many 0x54-byte slots of the
// table at self + 0xCC's word +0 (or the frame's 0xC word when the index is past that table's word +4) func_088F1278 runs
// on (slot, value); for each of that many 8-byte slots of the same table's word +8 (past its word +0xC it is the frame
// word again) func_088F0FAC runs on (slot, value); and for each of that many bytes of the table at self + 0xD4 (past its
// word +0x4 it is the frame base) func_08BB8B98 runs and func_088EFC00(self, index) follows. v0 is zero when the loops
// run, else the count call's answer.
GT_FUNCTION(0x088F0064u, func_088F0064, Word, (Game &game, u32 self, u32 a1)) {
    u32 result = 0u;
    Frame frame(game, 0x80u);
    const u32 value = frame.at(4u);
    const u32 scratch = frame.at(0xCu);
    put(game, value, a1);
    func_08BB8B40(game, value, self + 0xC8u);
    const u32 answer = func_08BB8B40(game, value, self + 0xC9u);
    const u32 carried = func_08BB8B40(game, answer, self + 0xCAu);
    (void)carried;
    const u32 flag = u8_at(game, self + 0xC9u);
    put8(game, self + 0xB7u, flag);
    func_08BB8B98(game, value, self + 0xCBu);
    result = func_08BB8B6C(game, value, frame.at(8u));
    if (word(game, frame.at(8u)) == 0u) return result;
    u32 count = word(game, frame.at(8u));
    u32 index = 0u;
    u32 offset = 0u;
    while (index < count) {
        const u32 table = word(game, self + 0xCCu);
        if (index < word(game, table + 4u)) {
            func_088F1278(game, word(game, table) + offset, value);
        } else {
            func_088F1310(game, scratch);
            func_088F1278(game, scratch, value);
        }
        index += 1u;
        offset += 0x54u;
        count = word(game, frame.at(8u));
    }
    if (count != 0u) {
        index = 0u;
        for (;;) {
            const u32 table = word(game, self + 0xCCu);
            const u32 step = index << 3;
            if (index < word(game, table + 0xCu)) {
                func_088F0FAC(game, word(game, table + 8u) + step, value);
            } else {
                func_088F0EF4(game, scratch);
                func_088F0FAC(game, scratch, value);
            }
            index += 1u;
            count = word(game, frame.at(8u));
            if (index >= count) break;
        }
    }
    if (count != 0u) {
        index = 0u;
        do {
            if (index < word(game, self + 0xD8u)) {
                func_08BB8B98(game, value, word(game, self + 0xD4u) + index);
                func_088EFC00(game, self, index);
            } else {
                func_08BB8B98(game, value, frame.at(0u));
            }
            index += 1u;
            count = word(game, frame.at(8u));
        } while (index < count);
    }
    return 0u;
}

// Calls 088F0F4C on element a1 (8 bytes) of the list at +0xCC; 0.0 out of range.
GT_FUNCTION(0x088F021Cu, func_088F021C, Float, (Game &game, u32 a0, s32 index)) {
    if (index < 0) {
        return 0.0f;
    }
    const u32 list = word(game, a0 + 0xCCu);
    const bool inside = index < static_cast<s32>(word(game, list + 0xCu));
    if (!inside) {
        return 0.0f;
    }
    return func_088F0F4C(game, word(game, list + 0x8u) + (static_cast<u32>(index) << 3));
}

// func_088F0534(this, i): for a valid entry i of the table (+0xCC: 84-byte entries, count +0x4),
// func_088F12E0 on it, then func_088F0F08 on its 8-byte companion (+0x8).
GT_FUNCTION(0x088F0534u, func_088F0534, Void, (Game &game, u32 self, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    if (i < 0) return;
    const u32 table = word(game, self + 204u);
    if (!(i < static_cast<s32>(word(game, table + 4u)))) return;
    const auto index = static_cast<u32>(i);
    {
        Frame frame(game, 0x10u);
        (void)func_088F12E0(game, word(game, table) + index * 84u);
    }
    func_088F0F08(game, word(game, word(game, self + 204u) + 8u) + (index << 3));
}

// 0x088F05BC: refuses until the seven pointers at +4..+0x1C, the flag byte at +0x24 and the word at +0xE8 are all set;
// then walks the index pairs at +0xDC..+0xE4 twice, once to hand each table record (84 bytes) to 0x088F187C and once to
// expand it through 0x088F13A4 (count) / 0x088EFD54 (per entry).
GT_FUNCTION(0x088F05BCu, func_088F05BC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 first = word(game, self + 4u);
    if (first == 0u) return;
    if (word(game, self + 8u) == 0u) return;
    if (word(game, self + 0xCu) == 0u) return;
    if (word(game, self + 0x10u) == 0u) return;
    if (word(game, self + 0x14u) == 0u) return;
    if (word(game, self + 0x18u) == 0u) return;
    if (word(game, self + 0x1Cu) == 0u) return;
    if (u8_at(game, self + 0x24u) == 0u) return;
    if (word(game, self + 0xE8u) == 0u) return;
    if (func_088D9CCC(game, first) != 0u) return;
    if (func_088DAA84(game, first) == 0u) return;
    for (u32 pair_value = word(game, self + 0xDCu); pair_value != word(game, self + 0xE4u); pair_value += 2u) {
        const u32 index = static_cast<u32>(s16_at(game, pair_value));
        const u32 record = word(game, word(game, self + 0xCCu)) + 84u * index;
        func_088F187C(game, record, self + 4u, index);
    }
    u32 pair_value = word(game, self + 0xDCu);
    if (pair_value == word(game, self + 0xE4u)) return;
    do {
        const u32 index = static_cast<u32>(s16_at(game, pair_value));
        const u32 record = word(game, word(game, self + 0xCCu)) + 84u * index;
        const u32 flag = static_cast<u32>(s8_at(game, word(game, self + 0xD4u) + index));
        const u32 entries = func_088F13A4(game, record, self + 4u, index, flag);
        if (entries != 0u) {
            for (u32 i = 0; i != entries; ++i) {
                const u32 at = word(game, word(game, self + 0xCCu)) + 84u * index + 4u + 8u * i;
                func_088EFD54(game, self, word(game, at + 4u), word(game, at), index);
            }
        }
        const u32 end = word(game, self + 0xE4u);
        pair_value += 2u;
        if (pair_value == end) break;
    } while (true);
}

// Static initialiser: byte-swapped defaults (100, 500, 250) into a global block.
GT_FUNCTION(0x088F0794u, func_088F0794, Word, (Game &game, u32 construct, u32 priority)) {
    if (construct != 1u) {
        return 0u;
    }
    if (priority != 0xFFFFu) {
        return 0xFFFFu;
    }
    const auto swapped = [](u32 value) { return ((value & 0x00FF00FFu) << 8u) | ((value >> 8u) & 0x00FF00FFu); };
    const u16 zero = static_cast<u16>(swapped(0u));
    const u16 hundred = static_cast<u16>(swapped(100u));
    const u16 fiveHundred = static_cast<u16>(swapped(500u));
    const u16 twoFifty = static_cast<u16>(swapped(250u));
    put16(game, 0x08CDD652u, fiveHundred);
    put16(game, 0x08CDD66Au, hundred);
    put16(game, 0x08CDD6B6u, twoFifty);
    put16(game, 0x08CDD6D8u, zero);
    put16(game, 0x08CDD656u, zero);
    put16(game, 0x08CDD65Cu, zero);
    put16(game, 0x08CDD65Eu, hundred);
    put16(game, 0x08CDD662u, zero);
    put16(game, 0x08CDD664u, hundred);
    put16(game, 0x08CDD668u, zero);
    put16(game, 0x08CDD6BEu, zero);
    put16(game, 0x08CDD6C0u, zero);
    put16(game, 0x08CDD6C4u, zero);
    put16(game, 0x08CDD6C6u, zero);
    put16(game, 0x08CDD6CCu, zero);
    put16(game, 0x08CDD6D2u, zero);
    put16(game, 0x08CDD6D4u, zero);
    put16(game, 0x08CDD6D6u, zero);
    return 0x08CE0000u;
}

// Copies a three-word source into the object, registers its callbacks and builds its item ranges.
GT_FUNCTION(0x088F0868u, func_088F0868, Word, (Game &game, u32 self, u32 source)) {
    u64 both_2 = 0u;
    u64 both = 0u;
    Frame frame(game, 0x60u);
    const u32 list = self + 0x24u;
    const u32 head = self + 0x4u;
    const u32 part = self + 0xB6u;
    put(game, self + 0x4u, word(game, source));
    put(game, head + 0x4u, word(game, source + 0x4u));
    const u32 third = word(game, source + 0x8u);
    put(game, head + 0xCu, 0u);
    put(game, head + 0x8u, third);
    put(game, self + 0x20u, 0u);
    put(game, self + 0xC4u, 0u);
    func_088EF828(game, list);
    func_088EF8B0(game, part);
    put8(game, self + 0xC9u, u8_at(game, self + 0xB7u));
    put(game, head + 0x10u, list);
    put(game, head + 0x14u, part);
    put(game, head + 0x18u, self);
    {
        const u32 table = word(game, self + 0xCCu);
        const u32 count = word(game, table + 0x4u);
        const u32 begin = word(game, table);
        put(game, frame.at(0x18u), 0x088F1308u);
        put(game, frame.at(0x1Cu), 0u);
        both = func_08BB8784(game, begin, begin + count * 84u, frame.at(0x18u));
    }
    {
        const u32 first_low = static_cast<u32>(both);
        const u32 first_high = static_cast<u32>(both >> 32);
        const u32 table = word(game, self + 0xCCu);
        put(game, frame.at(0x20u), first_low);
        put(game, frame.at(0x30u), first_low);
        put(game, frame.at(0x24u), first_high);
        put(game, frame.at(0x34u), first_high);
        const u32 count = word(game, table + 0xCu);
        const u32 begin = word(game, table + 0x8u);
        put(game, frame.at(0x8u), 0x088F0F1Cu);
        put(game, frame.at(0xCu), 0u);
        both_2 = func_08BB8838(game, begin, begin + count * 8u, frame.at(0x8u));
    }
    {
        const u32 second_low = static_cast<u32>(both_2);
        const u32 second_high = static_cast<u32>(both_2 >> 32);
        const u32 begin = word(game, self + 0xD4u);
        const u32 count = word(game, self + 0xD8u);
        put(game, frame.at(0x10u), second_low);
        put(game, frame.at(0x14u), second_high);
        put(game, frame.at(0x30u), second_low);
        put(game, frame.at(0x34u), second_high);
        put(game, frame.at(0x4u), 0u);
        func_08BB88EC(game, begin, begin + count, frame.at(0x4u));
    }
    const u32 count = word(game, self + 0xE0u);
    const u32 begin = word(game, self + 0xDCu);
    put(game, self + 0xE8u, 0u);
    put(game, frame.at(0x0u), 0xFFFFFFFFu);
    func_08BB8760(game, begin, begin + count * 2u, frame.at(0x0u));
    const u32 cursor = word(game, self + 0xDCu);
    put(game, self + 0xE4u, cursor);
    return cursor;
}

// func_088F09C0(this, x): for 0 <= x < +0xE0, appends x as a half to the list +0xDC..+0xE4 unless
// func_08BB890C finds it there already.
GT_FUNCTION(0x088F09C0u, func_088F09C0, Void, (Game &game, u32 self, u32 x)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), x);
    if (static_cast<s32>(x) < 0 || !(static_cast<s32>(x) < static_cast<s32>(word(game, self + 224u)))) return;
    const u32 end = word(game, self + 228u);
    const u32 found = func_08BB890C(game, word(game, self + 220u), end, frame.at(0u));
    if (found != word(game, self + 228u)) return;
    put16(game, found, word(game, frame.at(0u)));
    put(game, self + 228u, found + 2u);
}

// Resets the object at self: vtable, releases the two owned sub-objects (+0xDC, +0xD4) through func_08B61FC0, releases
// the handler at +0xCC through its vtable slot 0, finishes with func_088AFB14(self + 0xBC) and the final vtable.
GT_FUNCTION(0x088F0A20u, func_088F0A20, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC3A50u);
    const u32 first = word(game, self + 0xDCu);
    if (first != 0u) {
        func_08B61FC0(game, first);
    }
    put(game, self + 0xE0u, 0u);
    const u32 second = word(game, self + 0xD4u);
    put(game, self + 0xDCu, 0u);
    if (second != 0u) {
        func_08B61FC0(game, second);
    }
    put(game, self + 0xD8u, 0u);
    put(game, self + 0xD4u, 0u);
    const u32 handler = word(game, self + 0xD0u);
    if (handler != 0u) {
        const u32 vtable = word(game, handler);
        call_pointer(game, word(game, vtable), {handler, word(game, self + 0xCCu)});
        put(game, self + 0xD0u, 0u);
        put(game, self + 0xCCu, 0u);
    }
    func_088AFB14(game, self + 0xBCu);
    put(game, self, 0x08CC3AA8u);
    return 0x08CC3AA8u;
}

GT_FUNCTION(0x088F0ED8u, func_088F0ED8, Word, (Game &)) {
    return 8u;
}

// func_088F0F08 with other constants:
GT_FUNCTION(0x088F0EE0u, func_088F0EE0, Void, (Game &game, u32 a0)) {
    for (const u32 offset : {6u, 0u, 2u, 4u}) put16(game, a0 + offset, 0u);
}

GT_FUNCTION(0x088F0EF4u, func_088F0EF4, Void, (Game &game, u32 self)) {
    for (const u32 offset : {6u, 0u, 2u, 4u}) put16(game, self + offset, 0u);
}

// func_088F0F08(this): the four halfwords +0x6, +0x0, +0x2, +0x4 = 0.
GT_FUNCTION(0x088F0F08u, func_088F0F08, Void, (Game &game, u32 a0)) {
    for (const u32 offset : {6u, 0u, 2u, 4u}) put16(game, a0 + offset, 0u);
}

GT_FUNCTION(0x088F0F1Cu, func_088F0F1C, Void, (Game &game, u32 a0)) {
    func_088F0F08(game, a0);
}

GT_FUNCTION(0x088F0F9Cu, func_088F0F9C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08BB8CFC(game, a1, (a0));
}

GT_FUNCTION(0x088F0FACu, func_088F0FAC, Void, (Game &game, u32 a0, u32 a1)) {
    func_08BB8D28(game, a1, (a0));
}

GT_FUNCTION(0x088F0FBCu, func_088F0FBC, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    result = gt_libc_memset(game, self, 0u, 0x40u);
    for (const u32 offset : {0x34u, 0x1Cu, 0x1Eu}) put16(game, self + offset, 0xFFFFu);
    return result;
}

GT_FUNCTION(0x088F0FF8u, func_088F0FF8, Word, (Game &)) {
    return 64u;
}

// Reads two signed halves into the outputs that are given and returns a byte.
GT_FUNCTION(0x088F1170u, func_088F1170, Word, (Game &game, u32 self, u32 first, u32 second)) {
    if (first != 0u) put(game, first, static_cast<u32>(s16_at(game, self + 0x44u)));
    if (second != 0u) put(game, second, static_cast<u32>(s16_at(game, self + 0x46u)));
    return u8_at(game, self + 0x4Au);
}

// Returns the signed byte at +0x4E and, when asked, the low bit of +0x4F.
GT_FUNCTION(0x088F1198u, func_088F1198, Word, (Game &game, u32 self, u32 flag_out)) {
    if (flag_out != 0u) put(game, flag_out, u8_at(game, self + 0x4Fu) & 1u);
    return static_cast<u32>(s8_at(game, self + 0x4Eu));
}

// 0x088F11B4 (a0 = object, a1 = source; returns a float in f0): f0 = 0; the word at source+4 is the item. When it is set:
// 0x088C50B8(out, item, 6) fills the block at out (sp); the index is object.+0x30 (halfword) - 1 when that is >= 0, else
// word(out) - 1; f0 = |float at 0x088C50C4(out, index) + 0x18|.
GT_FUNCTION(0x088F11B4u, func_088F11B4, Float, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 out = frame.at(0u);
    const u32 item = word(game, source + 4u);
    if (item != 0u) {
        func_088C50B8(game, out, item, 6u);
        s32 index = s16_at(game, self + 0x30u) - 1;
        if (index < 0) index = static_cast<s32>(word(game, out)) - 1;
        const u32 entry = func_088C50C4(game, out, static_cast<u32>(index));
        return std::fabs(float_at(game, entry + 0x18u));
    }
    return 0.0f;
}

GT_FUNCTION(0x088F1268u, func_088F1268, Void, (Game &game, u32 a0, u32 a1)) {
    func_08BB8E14(game, a1, (a0 + 0x14u));
}

GT_FUNCTION(0x088F1278u, func_088F1278, Void, (Game &game, u32 a0, u32 a1)) {
    func_08BB8E40(game, a1, (a0 + 0x14u));
}

// func_088F12E0(this): func_088F1288(this), then func_088F0FBC(this + 0x14) (tail call).
GT_FUNCTION(0x088F12E0u, func_088F12E0, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_088F1288(game, self);
    }
    return func_088F0FBC(game, self + 20u);
}

GT_FUNCTION(0x088F1308u, func_088F1308, Word, (Game &game, u32 a0)) {
    return func_088F12E0(game, a0);
}

GT_FUNCTION(0x088F1310u, func_088F1310, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        for (u32 offset = 4u; offset < 0x14u; offset += 4u) put(game, self + offset, 0u);
        func_088F0FBC(game, self + 0x14u);
    }
    func_088F1308(game, self);
}

// 0x088F1358 (a0 = object): r = 0x088EF910(object+0x18); r < 5 gives 0, else 0x088EF918(object+0x18) == 0 gives 1.
GT_FUNCTION(0x088F1358u, func_088F1358, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 r = func_088EF910(game, word(game, self + 0x18u));
    u32 result = 0u;
    if (r >= 5u) {  // sltiu: r below 5 leaves the result 0
        const u32 s = func_088EF918(game, word(game, self + 0x18u));
        result = (s == 0u) ? 1u : 0u;
    }
    return result;
}

GT_FUNCTION(0x088F187Cu, func_088F187C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_088F1588(game, a0 + 20u, a1, a2);
}

// func_088F1310 with other constants:
GT_FUNCTION(0x088F1884u, func_088F1884, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        for (u32 offset = 4u; offset < 0x14u; offset += 4u) put(game, self + offset, 0u);
        func_088F0FBC(game, self + 0x14u);
    }
    return func_088F1308(game, self);
}

// func_088F18CC(cursor, source, size) -> as func_088BA424 (the same byte writer).
GT_FUNCTION(0x088F18CCu, func_088F18CC, Void, (Game &game, u32 cursor, u32 source, u32 size)) {
    const u32 at = word(game, cursor);
    const auto put_word = [&](u32 to, u32 value) {
        for (u32 i = 0u; i < 4u; ++i) put8(game, to + i, static_cast<u8>(static_cast<u8>((value >> (i * 8u)))));
    };
    switch (size) {
    case 1u:
        put8(game, at, u8_at(game, source));
        break;
    case 2u: {
        const u32 value = u16_at(game, source);
        put8(game, at + 1u, static_cast<u8>(static_cast<u8>((value >> 8))));
        put8(game, at, static_cast<u8>(static_cast<u8>(value)));
        break;
    }
    case 4u:
        put_word(at, word(game, source));
        break;
    case 8u: {
        const u32 low = word(game, source), high = word(game, source + 4u);
        put_word(at, low);
        put_word(at + 4u, high);
        break;
    }
    default: {
        Frame frame(game, 0x10u);
        (void)gt_libc_memcpy(game, at, source, size);
    }
    }
    const u32 moved = word(game, cursor) + size;
    put(game, cursor, moved);
}

GT_FUNCTION(0x088F1AC4u, func_088F1AC4, Void, (Game &game, u32 a0, float f0)) {
    float kept_f0 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a0 + 0x9BCu);
    kept_f2 = float_at(game, a0 + 0x9C0u);
    kept_f0 = float_at(game, a0 + 0x9B8u);
    put(game, a0 + 0x9BCu, bits_of(f0));
    kept_f1 = kept_f1 - kept_f2;
    put(game, a0 + 0x9C0u, 0u);
    kept_f0 = kept_f0 + kept_f1;
    put(game, a0 + 0x9B8u, bits_of(kept_f0));
}

GT_FUNCTION(0x088F1B60u, func_088F1B60, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0x9C8u);
    put(game, a0 + 0x9C8u, a1);
    answer_2 = (answer ^ a1) != 0u ? 1u : 0u;
    put8(game, a0 + 0x9CCu, answer_2);
}

// func_088F1B78(this, x): func_088F5EA0(&this->part (+0x844), x, the byte at +0x9CC), then
// func_088F5F08(&this->part, x).
GT_FUNCTION(0x088F1B78u, func_088F1B78, Word, (Game &game, u32 a0, u32 x)) {
    const u32 part = a0 + 0x844u;
    {
        Frame frame(game, 0x10u);
        (void)func_088F5EA0(game, part, x, u8_at(game, a0 + 0x9CCu));
    }
    return func_088F5F08(game, part, x);
}

GT_FUNCTION(0x088F1C40u, func_088F1C40, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    const u32 owner = word(game, self + 8u);
    answer = u8_at(game, owner + 0x9C4u);
    if (answer == 0u) {
        const u32 found = func_088F61C0(game, owner + 0x844u, 0x80u);
        if (found != 0u) put8(game, word(game, self + 8u) + 0x9C4u, 1u);
    }
}

GT_FUNCTION(0x088F1C8Cu, func_088F1C8C, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 8u);
    return u8_at(game, inner + 2500u);
}

// func_088F1D30(this, a, _, d): func_088F1B60(+0x8, d's virtual +0x24), func_088F5B6C(+0x8's +0x844,
// a's +0x1C), then func_08AF1DE0(a's +0x4, +0x8, 0x10000).
GT_FUNCTION(0x088F1D30u, func_088F1D30, Void, (Game &game, u32 self, u32 a, u32 a2, u32 d)) {
    {
        Frame frame(game, 0x10u);
        const u32 target = word(game, self + 0x8u);
        const u32 value = call_pointer(game, word(game, word(game, d) + 0x24u), {d, a, a2}).v0;
        (void)func_088F1B60(game, target, value);
        func_088F5B6C(game, word(game, self + 0x8u) + 0x844u, word(game, a + 0x1Cu));
    }
    func_08AF1DE0(game, word(game, a + 0x4u), word(game, self + 0x8u), 0x10000u);
}

// func_088F1DA0(this, a1, source): without a source whose virtual slots 0x68 and 0x6C both answer non-zero, func_088F1C98(this) is the result. Otherwise func_088F1C40(this) runs and, under the lock at this[8] + 4 (func_08B344E0 / func_08B3457C), i = 1 - this[8][0x2C] picks the buffer b = this[8] + 0x408 * i + 0x30: when the virtual slot 0x2C of the source answers non-zero,
// the object r it gives (slot 0x2C of the source again) has a length n (its slot 8); with the word count b[0x404] + ((n + 3) >> 2) not above 0x100 its slot 0xC gives the bytes that func_08B79A88(b + 4 + 4 * count, bytes, n) copies to the buffer and the count grows. Unless the source's virtual slot 0x7C answers non-zero, two more words {0x00010002, 0x3C888889} are appended at b[0x404] when the count + 2 is not above 0x100.
// v0 = the unlock's result (the result of func_088F1C98 on the first path).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (source != 0u)`; `if (usable) usable = call_set(rt, ctx, slot_of(rt, source, 0x6Cu), {source}) != 0u;`; `if (!usable)`; `if (answered != 0u)`; `if (grown < 0x101u)`; `if (more == 0u)`; `if (used + 2u < 0x101u)`
GT_FUNCTION(0x088F1DA0u, func_088F1DA0, Void, (Game &game, u32 self, u32 a1, u32 source)) {
    Frame frame(game, 0x40u);
    bool usable = false;
    if (source != 0u) {
        usable = call_pointer(game, word(game, word(game, source) + 0x68u), {source, a1}).v0 != 0u;
        if (usable) usable = call_pointer(game, word(game, word(game, source) + 0x6Cu), {source}).v0 != 0u;
    }
    if (!usable) {
        func_088F1C98(game, self);
        return;
    }
    func_088F1C40(game, self);
    const u32 lock = word(game, self + 8u) + 4u;  // s6
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 index = 1u - word(game, word(game, self + 8u) + 0x2Cu);  // s2, the delay slot of the jalr
    const u32 buffer_offset = (index << 3) + (index << 10) + 0x30u;
    const u32 answered = call_pointer(game, word(game, word(game, source) + 0x2Cu), {source}).v0;
    if (answered != 0u) {
        const u32 buffer = word(game, self + 8u) + buffer_offset;  // s3, the delay slot of the jalr
        const u32 object = call_pointer(game, word(game, word(game, source) + 0x2Cu), {source}).v0;
        const u32 length = call_pointer(game, word(game, word(game, object) + 8u), {object}).v0;
        const u32 count = word(game, buffer + 0x404u);
        const u32 grown = count + ((length + 3u) >> 2);
        if (grown < 0x101u) {
            const u32 bytes = call_pointer(game, word(game, word(game, object) + 0xCu), {object}).v0;
            gt_libc_memcpy(game, buffer + (word(game, buffer + 0x404u) << 2) + 4u, bytes, length);
            put(game, buffer + 0x404u, grown);
        }
    }
    const u32 more = call_pointer(game, word(game, word(game, source) + 0x7Cu), {source}).v0;
    if (more == 0u) {
        const u32 b = word(game, self + 8u) + buffer_offset;
        const u32 used = word(game, b + 0x404u);
        if (used + 2u < 0x101u) {
            put(game, b + (used << 2) + 4u, 0x00010002u);
            put(game, b + (used << 2) + 8u, 0x3C888889u);
            put(game, b + 0x404u, used + 2u);
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// func_088F1F84(self), a constructor: func_08B28DCC(self+4), the +0x2C word cleared, two slots at +0x30 and +0x438
// (vtable 0x08CC3BA8, +0x404 cleared), the marker 0x12345678 at +0x840, func_088F5AFC(self+0x844), -1 at +0x9C8 and the
// bytes at +0x9CC / +0x9C4, the words at +0x9B8 / +0x9BC cleared. v0 ends at -1.
GT_FUNCTION(0x088F1F84u, func_088F1F84, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC3B30u);
    func_08B28DCC(game, self + 4u);
    put(game, self + 0x2Cu, 0u);
    u32 slot = self + 0x30u;
    for (u32 i = 2u; i != 0u;) {
        --i;
        put(game, slot, 0x08CC3BA8u);
        put(game, slot + 0x404u, 0u);
        slot += 0x408u;
    }
    put(game, self + 0x840u, 0x12345678u);
    func_088F5AFC(game, self + 0x844u);
    put(game, self + 0x9C8u, 0xFFFFFFFFu);
    put8(game, self + 0x9CCu, 0u);
    put(game, self + 0x9B8u, 0u);
    put(game, self + 0x9BCu, 0u);
    put8(game, self + 0x9C4u, 0u);
    return 0xFFFFFFFFu;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x088F20E4 (a0 = the renderer, a1 = the settings block, f12 = a scale): the point at settings +0/+4/+8 is moved back
// along the direction at +0x1C/+0x20/+0x24 by `scale`; f22 = 1 + byte(+0x42) * 0xBB808081. For each of byte(+0x40)
// slots the phase (halfword +0x46 - 5) / 30 clamped to 0..1 is compared with 0x08BB9130(renderer +0x840, 0, 1); when
// the gate is at or below it, two more 0x08BB9130 reads scale 150 and 0.001 * halfword +0x44 into the two distances
// (f27, f26), and with byte(+0x41) set 0x08B1ED60 / 0x08B1EFF8 give a turn and a radius for 0x08B4C0F8 / 0x08B4BA68 /
// 0x08B4A720 / sqrt / 0x08B4A5E8 / 0x08B4FE74 / 0x08B4BAA8. Both 0x08BB9130 reads with -1 then scale settings
// +0x28..+0x30 and +0x34..+0x3C onto the point, which 0x088F5D20 hands to the renderer's +0x844 with (f27, f26) and
// settings +0xC. v0 = byte(+0x40) when no slot is to be done, 0 after the loop.
GT_FUNCTION(0x088F20E4u, func_088F20E4, Void, (Game &game, u32 a0, u32 a1, float scale)) {
    const u32 renderer = a0;  // s5
    const u32 settings = a1;  // s0
    Frame frame(game, 0xA0u);
    const u32 direction = frame.at(0xCu);  // s3
    const u32 state = frame.at(0x18u);     // s4
    const u32 zero_block = frame.at(0x24u);  // s6
    const u32 matrix = frame.at(0x30u);      // s7
    const u32 rotator = renderer + 0x840u;   // s1
    const float dx = float_at(game, settings + 0x1Cu);
    const float dy = float_at(game, settings + 0x20u);
    const float dz = float_at(game, settings + 0x24u);
    const float sx = hot::psp_mul(dx, scale);
    const float sy = hot::psp_mul(scale, dy);
    const float sz = hot::psp_mul(scale, dz);
    const float px = float_at(game, settings) - sx;
    const float py = float_at(game, settings + 4u) - sy;
    const float pz = float_at(game, settings + 8u) - sz;
    put_float(game, frame.at(0xCu), dx);
    put_float(game, frame.at(4u), py);
    put_float(game, frame.at(8u), pz);
    put_float(game, frame.at(0u), px);
    put_float(game, frame.at(0x10u), dy);
    put_float(game, frame.at(0x14u), dz);
    const float length = std::sqrt(func_08B4A720(game, direction));
    const float f22 = static_cast<float>(u8_at(game, settings + 0x42u)) * float_of(0xBB808081u) + 1.0f;
    func_08B4A5E8(game, direction, 1.0f / length);
    u32 count = u8_at(game, settings + 0x40u);
    if (static_cast<s32>(count) <= 0) {
        return;
    }
    const float zero = 0.0f;
    u32 index = 0u;
    for (;;) {
        const u32 advance = u16_at(game, settings + 0x46u);
        float phase = (static_cast<float>(advance) - 5.0f) / 30.0f;
        if (phase < zero) phase = 0.0f;
        else if (1.0f < phase) phase = 1.0f;
        const float gate = func_08BB9130(game, rotator, 0.0f, 1.0f);
        if (gate <= phase) {
            const float first_read = func_08BB9130(game, rotator, f22, 1.0f);
            const u32 span = u16_at(game, settings + 0x44u);
            const float f27 = hot::psp_mul(first_read, 150.0f) + float_of(0x44834000u);
            const float scaled = hot::psp_mul(static_cast<float>(span), float_of(0x3A83126Fu));
            const float second_read = func_08BB9130(game, rotator, f22, 1.0f);
            const float f26 = hot::psp_mul(scaled, second_read);
            put_float(game, frame.at(0x18u), dx);
            put_float(game, frame.at(0x1Cu), dy);
            put_float(game, frame.at(0x20u), dz);
            if (u8_at(game, settings + 0x41u) != 0u) {
                const float turn_read = func_08BB9130(game, rotator, f22, 1.0f);
                const u32 turn_byte = u8_at(game, settings + 0x41u);
                const float f21 = hot::psp_mul(static_cast<float>(turn_byte), float_of(0x3B808081u));
                put(game, frame.at(0x24u), 0u);
                put_float(game, frame.at(0x28u), hot::psp_mul(length, turn_read));
                put(game, frame.at(0x2Cu), 0u);
                const u32 first_object = func_08B1ED60(game, rotator);
                const float turn = func_08B1EFF8(game, first_object);
                const u32 second_object = func_08B1ED60(game, rotator);
                const float radius = func_08B1EFF8(game, second_object);
                const float angle = hot::psp_mul(f21, hot::psp_mul(turn, float_of(0x40490FDBu)));
                func_08B4C0F8(game, matrix, angle, hot::psp_mul(radius, float_of(0x40C90FDBu)));
                func_08B4BA68(game, matrix, state, zero_block);
                const float turn_length = std::sqrt(func_08B4A720(game, zero_block));
                func_08B4A5E8(game, zero_block, 1.0f / turn_length);
                func_08B4FE74(game, matrix, zero_block, direction);
                func_08B4BAA8(game, matrix, state);
            }
            const float side = func_08BB9130(game, rotator, -1.0f, 1.0f);
            const float ox = float_at(game, frame.at(0u)) + hot::psp_mul(side, float_at(game, settings + 0x28u));
            const float oy = float_at(game, frame.at(4u)) + hot::psp_mul(side, float_at(game, settings + 0x2Cu));
            const float oz = float_at(game, frame.at(8u)) + hot::psp_mul(side, float_at(game, settings + 0x30u));
            put_float(game, frame.at(0u), ox);
            put_float(game, frame.at(4u), oy);
            put_float(game, frame.at(8u), oz);
            const float forward = func_08BB9130(game, rotator, -1.0f, 1.0f);
            const float fx = float_at(game, frame.at(0u)) + hot::psp_mul(forward, float_at(game, settings + 0x34u));
            const float fy = float_at(game, frame.at(4u)) + hot::psp_mul(forward, float_at(game, settings + 0x38u));
            const float fz = float_at(game, frame.at(8u)) + hot::psp_mul(forward, float_at(game, settings + 0x3Cu));
            put_float(game, frame.at(0u), fx);
            put_float(game, frame.at(4u), fy);
            put_float(game, frame.at(8u), fz);
            func_088F5D20(game, renderer + 0x844u, frame.at(0u), state, settings + 0xCu, f27, f26);
        }
        count = u8_at(game, settings + 0x40u);
        ++index;
        if (!(index < count)) break;
    }
}

GT_FUNCTION(0x088F27D8u, func_088F27D8, Void, (Game &)) {
}

GT_FUNCTION(0x088F27E0u, func_088F27E0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x088F27E8u, func_088F27E8, Void, (Game &)) {
}

GT_FUNCTION(0x088F27F0u, func_088F27F0, Void, (Game &)) {
}

// func_088F27F8(this, mode): of the object +0x8, the bytes +0x195 = (mode == 3), +0x196 = (mode == 0), +0x194 = 0.
GT_FUNCTION(0x088F27F8u, func_088F27F8, Void, (Game &game, u32 a0, u32 mode)) {
    const u32 object = word(game, a0 + 8u);
    put8(game, object + 405u, (mode ^ 3u) == 0u ? 1u : 0u);
    put8(game, object + 406u, mode == 0u ? 1u : 0u);
    put8(game, object + 404u, 0u);
}

// Sets the byte at +0x197 of the object at +8.
GT_FUNCTION(0x088F2818u, func_088F2818, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x8u);
    put8(game, object + 0x197u, static_cast<u8>(a1));
}

// func_088F29A8(a, b): func_088F2CEC(a's +0x8, b's +0x1C), then func_08AF1DE0(b's +0x4, a's +0x8, 0x10000).
GT_FUNCTION(0x088F29A8u, func_088F29A8, Void, (Game &game, u32 a, u32 b)) {
    {
        Frame frame(game, 0x10u);
        func_088F2CEC(game, word(game, a + 0x8u), word(game, b + 0x1Cu));
    }
    func_08AF1DE0(game, word(game, b + 0x4u), word(game, a + 0x8u), 0x10000u);
}

// Table init for the record at a0: halfwords +8 = -1 and +0xA = 0. Each of the 255 words of the table at word(self+4), one
// 0x40-byte row apart, keeps its high bits and takes the row index (1..255) in its low 13 bits. The word at table+0x3FC0 gets
// its low 13 bits set, six words at self+0xC..+0x20 are cleared, and self+0x198 = 0x1234 (v0 = 0x1234, v1 = that table word).
GT_FUNCTION(0x088F2BE8u, func_088F2BE8, Word, (Game &game, u32 self)) {
    put16(game, self + 8u, 0xFFFFFFFFu);
    put16(game, self + 0xAu, 0u);
    u32 row = 0u;
    for (u32 index = 1u; index != 0x100u; ++index) {
        const u32 entry_addr = word(game, self + 4u) + row;
        const u32 entry = word(game, entry_addr);
        put(game, entry_addr, ((entry >> 13) << 13) | (index & 0x1FFFu));
        row += 0x40u;
    }
    const u32 slot = word(game, self + 4u) + 0x3FC0u;
    const u32 slot_word = ((word(game, slot) >> 13) << 13) | 0x1FFFu;
    put(game, slot, slot_word);
    for (u32 k = 0u; k != 6u; ++k) put(game, self + 0xCu + 4u * k, 0u);
    put(game, self + 0x198u, 0x1234u);
    return 0x1234u;
}

GT_FUNCTION(0x088F2CECu, func_088F2CEC, Void, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x10u);
    put(game, self + 0x28u, 0xFFFFFFFFu);
    put(game, self + 0x24u, argument_value);
    if (argument_value != 0u) put(game, self + 0x28u, func_08AF6EA8(game, argument_value, 0x08CA0B7Cu));
}

// ---- 0x088F2D98 ----
// a0 = an object whose signed half at +8 is the first record index and whose +4 word is the array of 0x40-byte records;
// f12 = a time delta. Walks the record chain (each record's word 0 bits 0..12 are the next index, negative ends it),
// integrating the object's per-limb velocity into each record's position / rotation, wrapping the angle at +0x14 into
// [0, 360), and relinking the two records it touched. v0 is the last word the finalisation wrote (or the half at +0x1C
// when the last step skipped it); a negative first index returns v0 untouched.
GT_FUNCTION(0x088F2D98u, func_088F2D98, Void, (Game &game, u32 self, float f12)) {
    s32 index = s16_at(game, self + 8u);
    if (index < 0) return;
    const float gravity = std::bit_cast<float>(0xC11CF5C3u);
    const float scaled_gravity = f12 * gravity;
    const u32 table = 0x08C8A364u;
    const float step_small = std::bit_cast<float>(0x3C000000u);
    const float step_neg = std::bit_cast<float>(0xBB800000u);
    const float lift = std::bit_cast<float>(0x3F9A827Au);
    const float turn = std::bit_cast<float>(0x43B40000u);
    s32 previous = -1;
    for (;;) {
        const u32 base = word(game, self + 4u);
        const u32 record = base + (static_cast<u32>(index) << 6);
        const u32 limb_bytes = u8_at(game, record + 3u);
        const u32 record_word = word(game, record);
        const u32 flags = u8_at(game, record + 2u);
        const u32 limb = self + limb_bytes * 56u;
        const s32 next = (static_cast<s32>(record_word << 19) >> 19);
        float f8 = float_at(game, limb + 0x5Cu);
        if ((flags & 0x20u) == 0u) f8 = -f8;
        const float f7 = float_at(game, record + 8u);
        const float divisor = f7 < 1.0f ? 1.0f : f7;
        const float forward = float_at(game, table + (flags & 7u) * 4u) / divisor;
        float angle = float_at(game, record + 0x14u);
        float roll = float_at(game, record + 0xCu);
        const float y_step = static_cast<float>(static_cast<s32>(u8_at(game, record + 0x1Eu))) * step_small;
        const float z_step = static_cast<float>(static_cast<s32>(u16_at(game, record + 0x1Cu))) * step_neg;
        float raise = float_at(game, record + 0x18u);
        angle = angle + (f8 * forward * f12);
        put_float(game, record + 0x14u, angle);
        const bool angle_high = turn < angle;
        const float f0b = f12 * float_at(game, limb + 0x54u) * y_step;
        const float f7b = f7 + f0b;
        put_float(game, record + 8u, f7b);
        const float f0c = f12 * float_at(game, limb + 0x60u) * z_step;
        roll = roll + f0c;
        put_float(game, record + 0xCu, roll);
        const float f0d = float_at(game, limb + 0x6Cu) * scaled_gravity;
        raise = raise + f0d;
        const float f1b = f12 * raise;
        put_float(game, record + 0x18u, raise);
        const float heading = float_at(game, record + 0x24u) + f1b;
        put_float(game, record + 0x24u, heading);
        if (angle_high) {
            angle = angle - turn;
            put_float(game, record + 0x14u, angle);
        }
        if (angle < 0.0f) put_float(game, record + 0x14u, angle + turn);
        bool skip = false;
        if (0.0f < roll) {
            const float test = heading + f7b * lift;
            if (!(test < float_at(game, record + 0x2Cu))) {
                previous = index;
                skip = true;
            }
        }
        if (skip) {
        } else {
            if (previous >= 0) {
                const u32 target = word(game, self + 4u) + (static_cast<u32>(previous) << 6);
                u32 value = word(game, target);
                value = (value & ~0x1FFFu) | (record_word & 0x1FFFu);
                put(game, target, value);
            } else {
                put16(game, self + 8u, static_cast<u32>((static_cast<s32>(record_word << 19) >> 19)));
            }
            const u32 link = u16_at(game, self + 0xAu);
            u32 value = word(game, record);
            value = (value & ~0x1FFFu) | (link & 0x1FFFu);
            put(game, record, value);
            put16(game, self + 0xAu, static_cast<u32>(index));
        }
        if (next < 0) break;
        index = next;
    }
}

// 0x088F32A4 (a0 = an object whose word +0x1AC is a matrix m; a1 = an output; a2 = a vector v): out = v * t with
// t = -m[3] / (v . m[0..2]), the three floats of out written to a1.
GT_FUNCTION(0x088F32A4u, func_088F32A4, Void, (Game &game, u32 a0, u32 out, u32 vector)) {
    const u32 matrix = word(game, a0 + 0x1ACu);
    const float vx = float_at(game, vector);
    const float vy = float_at(game, vector + 4u);
    const float vz = float_at(game, vector + 8u);
    const float m0 = float_at(game, matrix);
    const float m1 = float_at(game, matrix + 4u);
    const float m2 = float_at(game, matrix + 8u);
    const float m3 = float_at(game, matrix + 0xCu);
    const float sum = hot::psp_mul(vx, m0) + hot::psp_mul(vy, m1) + hot::psp_mul(vz, m2);
    const float t = -m3 / sum;
    put_float(game, out, hot::psp_mul(vx, t));
    const float oy = hot::psp_mul(t, float_at(game, vector + 4u));
    put_float(game, out + 4u, oy);
    const float oz = hot::psp_mul(t, float_at(game, vector + 8u));
    put_float(game, out + 8u, oz);
}

// Float shift for a1 = n (n < 4: nothing, v0 = 1). top = a2 + 12n. Copies 3n - 9 floats downwards (source top-16-4k,
// destination top-4-4k), stores f1 = [top-4], f2 = [top-12], f3 = [top-8] at a2 +0x20, +0x18, +0x1C. Then with
// base = a3 + 8n it copies 2n - 6 floats downwards (source base-12-4k, destination base-4-4k) and stores [base-4] and
// [base-8] at a3 +0x14 and +0x10. Left in the registers: v0 = a3 + 24, t0 = a3 + 16 (the a3 + 8n base has moved).
// Leaf: for n = a1 >= 4, shifts two float windows (at a2 + 12n and a3 + 8n) by 3n-9 and 2n-6 entries and stores the four
// window-end floats. v0 is n << 2 when n < 4, else the last window address.
GT_FUNCTION(0x088F3564u, func_088F3564, Void, (Game &game, u32, u32 count, u32 base, u32 aux)) {
    if (static_cast<s32>(count) < 4) return;
    u32 cursor = base + count * 12u;
    const s32 shifts = static_cast<s32>(count * 3u) - 9;
    float f1 = float_at(game, cursor - 4u);
    float f3 = float_at(game, cursor - 8u);
    u32 g2 = cursor - 0xCu;
    float f2 = float_at(game, cursor - 0xCu);
    if (shifts > 0) {
        u32 k = 0u;
        do {
            g2 -= 4u;
            const float f0 = float_at(game, g2);
            cursor -= 4u;
            k += 1u;
            put_float(game, cursor, f0);
        } while (k != static_cast<u32>(shifts));
    }
    g2 = (count << 3) + aux;
    put_float(game, base + 0x20u, f1);
    const s32 shifts2 = static_cast<s32>(count * 2u) - 6;
    u32 g8 = g2 - 8u;
    put_float(game, base + 0x18u, f2);
    put_float(game, base + 0x1Cu, f3);
    f1 = float_at(game, g2 - 4u);
    f2 = float_at(game, g2 - 8u);
    if (shifts2 > 0) {
        u32 k = 0u;
        do {
            g8 -= 4u;
            const float f0 = float_at(game, g8);
            g2 -= 4u;
            k += 1u;
            put_float(game, g2, f0);
        } while (k != static_cast<u32>(shifts2));
    }
    put_float(game, aux + 0x14u, f1);
    put_float(game, aux + 0x10u, f2);
}

// 0x088F3790 (a0 = this): constructor. Vtable, flags at +0x194..+0x198, zeroes +0x2C..+0x190 (memset 0x08B36018), a buffer from
// 0x08B2B4D8(0x40, 0x4000) at +4, floats 4.0 / 1.0 at +0x19C / +0x1A0, then a tail call of 0x088F2BE8(this).
GT_FUNCTION(0x088F3790u, func_088F3790, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC3C58u);
        put8(game, self + 0x196u, 1u);
        put(game, self + 0x198u, 0x12345678u);
        put8(game, self + 0x194u, 0u);
        put8(game, self + 0x195u, 0u);
        put8(game, self + 0x197u, 0u);
        gt_libc_memset(game, self + 0x2Cu, 0u, 0x164u);
        const u32 buffer = func_08B2B4D8(game, 0x40u, 0x4000u);
        put(game, self + 4u, buffer);
        put_float(game, self + 0x19Cu, 4.0f);
        put_float(game, self + 0x1A0u, 1.0f);
        put(game, self + 0x24u, 0u);
    }
    return func_088F2BE8(game, self);
}

// Builds the rotated square of the item `params[3]` around the point in `params`, tests its corners against a plane and
// draws it whole (0x088F3254) or cut into two parts (0x088F2F90). self = the object, params = x, y, z, item index.
GT_FUNCTION(0x088F381Cu, func_088F381C, Void, (Game &game, u32 self, u32 params)) {
    Frame frame(game, 0x160u);
    const u32 sine = frame.at(0x0u), cosine = frame.at(0x4u);
    const u32 plane = frame.at(0x8u);      // four floats: normal and distance
    const u32 corners = frame.at(0x68u);   // four points of three floats
    const u32 cuts = frame.at(0x98u);      // four points of three floats
    const u32 near_side = frame.at(0x18u), far_side = frame.at(0x2Cu);
    const u32 vertices = frame.at(0xC8u), extra = frame.at(0x40u);
    const u32 far_slot = frame.at(0x110u), near_slot = frame.at(0x114u);
    const u32 edges_slot = frame.at(0x118u), material_slot = frame.at(0x11Cu);

    const u32 item_offset = word(game, params + 0xCu) * 0x40u;
    const u32 item = word(game, self + 4u) + item_offset;
    put(game, material_slot, func_088F3084(game, self, params));

    const float angle = float_at(game, item + 0x14u);
    const float half_size = float_at(game, item + 8u);
    const float size = half_size + half_size;
    func_08B580F0(game, sine, cosine, angle);

    const float first = psp_mul(float_at(game, item + 8u), float_at(game, sine));
    const float x = float_at(game, params);
    const float y = float_at(game, params + 4u);
    const float z = float_at(game, params + 8u);
    const float second_factor = float_at(game, cosine);
    put_float(game, sine, first);
    const float radius = float_at(game, item + 8u);
    const float second = std::isnan(radius) ? float_of(bits_of(radius) | 0x00400000u) : psp_mul(radius, second_factor);
    const float sum = first + second;
    const float difference = second - first;
    put_float(game, cosine, second);

    // NaN operands: the radius wins in the product above, the centre in the first two additions, as in the original.
    put_float(game, corners, std::isnan(x) ? float_of(bits_of(x) | 0x00400000u) : difference + x);
    put_float(game, corners + 4u, sum + y);
    put_float(game, corners + 8u, z);
    put_float(game, corners + 0xCu, x - sum);
    put_float(game, corners + 0x10u, std::isnan(y) ? float_of(bits_of(y) | 0x00400000u) : difference + y);
    put_float(game, corners + 0x14u, z);
    put_float(game, corners + 0x18u, x - difference);
    put_float(game, corners + 0x1Cu, y - sum);
    put_float(game, corners + 0x20u, z);
    put_float(game, corners + 0x24u, sum + x);
    put_float(game, corners + 0x28u, y - difference);
    put_float(game, corners + 0x2Cu, z);

    func_08B569A0(game);
    func_08B568DC(game, word(game, self + 0x1B0u));
    func_08B5A7F0(game, plane, item + 0x30u);
    func_08B56940(game);

    const float distance = float_at(game, plane + 0xCu);
    const u32 kind = u8_at(game, item + 2u) >> 6;
    put(game, self + 0x1ACu, plane);
    put(game, self + 0x1A4u, 0x08C8A220u + kind * 0x20u);
    put(game, self + 0x1A8u, corners);

    if (distance < 0.0f) {
        func_088F3254(game, self, corners, word(game, material_slot), kind);
        return;
    }
    u32 behind = 0u;  // one bit per corner behind the plane
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 corner = corners + i * 0xCu;
        const float side = psp_mul(float_at(game, corner), float_at(game, plane)) +
                           psp_mul(float_at(game, corner + 4u), float_at(game, plane + 4u)) +
                           psp_mul(float_at(game, corner + 8u), float_at(game, plane + 8u)) + float_at(game, plane + 0xCu);
        if (side < 0.0f) {
            behind |= 1u << i;
            func_088F32A4(game, self, cuts + i * 0xCu, corner);
        }
    }
    if (behind == 0u || behind == 0xFu) {
        func_088F3254(game, self, corners, word(game, material_slot), kind);
        return;
    }

    put(game, edges_slot, behind << 4);
    put(game, near_slot, 0xFFFFFFFFu);
    put(game, far_slot, 0xFFFFFFFFu);
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 mask = 0x33u << i;
        const u32 hit = word(game, edges_slot) & mask;
        if (hit == 0u || hit == (mask & 0xF0u)) continue;
        if (hit == 0x10u << i) {
            const float t = func_088F3304(game, self, far_side, i);
            put(game, far_slot, i);
            func_088F3400(game, self, far_side, cuts + i * 0xCu, psp_mul(size, t));
        } else {
            const float t = func_088F3304(game, self, near_side, i);
            put(game, near_slot, i);
            func_088F3400(game, self, near_side, cuts + 0xCu + i * 0xCu, psp_mul(size, 1.0f - t));
        }
    }

    const u32 behind_count = func_088F3484(game, self, word(game, near_slot), word(game, far_slot), vertices, extra,
                                           near_side, far_side, cuts);
    func_088F3564(game, self, behind_count, vertices, extra);
    func_088F2F90(game, self, vertices, extra, word(game, material_slot), word(game, item + 4u), behind_count);
    const u32 front_count = func_088F3484(game, self, word(game, far_slot), word(game, near_slot), vertices, extra,
                                          far_side, near_side, corners);
    func_088F3564(game, self, front_count, vertices, extra);
    const u32 material = word(game, material_slot);
    func_088F2F90(game, self, vertices, extra, material, material, front_count);
}

// func_088F3BC4(self, mode, group): nothing when self->+0x24 is 0 (v0 = 0) or self->+0x28 < 0 (v0 = it). Sets +0x1B8 = 0.5,
// +0x1BC = 100.0, +0x1B4 = 0, reads the matrix func_08B567F4(frame +0) and walks the chain of 64-byte entries at self->+4
// from the halfword self->+8 (the next index is the signed 13-bit field of each entry's first word; only entries whose 3-bit
// field at bit 13 equals `group`, or all when group < 0). Each entry's vector (func_08B5A75C(cursor, entry + 0x20)) is projected
// with the matrix and kept in a 16-byte record {x, y, z, index} at frame +0x8C when -z lies within self +0x30 / +0x2C and the
// scaled box (entry float +8 * 1.2071) stays inside [-1, 1] on both axes. Unless self->+0x3C == 0x48 func_088F360C(self,
// records, 0, count - 1) runs. Then a graphics state set-up (the 0x08B5xxxx calls), a draw of the entry chain at +0x24 / +0x28
// (func_08AF6CE0) and, per mode, func_088F3140 / func_088F381C over the records (mode 0 by a distance of 3.0 in the entry's
// float +8, mode 1 for all), closed by the state restore calls.
GT_FUNCTION(0x088F3BC4u, func_088F3BC4, Word, (Game &game, u32 self, u32 mode, u32 group)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10D0u);
    answer = word(game, self + 0x24u); result = answer;
    if (answer == 0u) return result;
    answer_2 = word(game, self + 0x28u); result = answer_2;
    if (signed_of(answer_2) < 0) return result;
    const u32 records = frame.at(0x8Cu);
    put_float(game, self + 0x1B8u, float_of(0x3F000000u));
    put_float(game, self + 0x1BCu, float_of(0x42C80000u));
    u32 cursor = records;
    put(game, self + 0x1B4u, 0u);
    func_08B56A00(game, 1u);
    func_08B567F4(game, frame.at(0u));
    func_08B56A00(game, 0u);
    u32 index = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, self + 8u))));
    const float near = float_at(game, self + 0x30u);
    const float far = float_at(game, self + 0x2Cu);
    if (!(signed_of(index) < 0)) {
        u32 entries = word(game, self + 4u);
        for (;;) {
            const u32 offset = index << 6;
            bool process = signed_of(group) < 0;
            if (!process) process = group == ((word(game, entries + offset) >> 13) & 7u);
            if (process) {
                func_08B5A75C(game, cursor, entries + offset + 0x20u);
                entries = word(game, self + 4u);
                const float f9 = float_at(game, cursor + 8u);
                const float negated = -f9;
                if (near < negated && negated < far) {
                    const float f10 = float_of(0xBF800000u);
                    const float f6 = f10 / f9;
                    float f3 = float_at(game, cursor);
                    float f4 = float_at(game, cursor + 4u);
                    const float f7 = float_at(game, frame.at(0x14u));
                    float f2 = float_at(game, frame.at(4u));
                    float f1 = hot::psp_mul(f4, f7);
                    f2 = hot::psp_mul(f3, f2);
                    float f5 = float_at(game, entries + offset + 8u);
                    const float f8 = float_at(game, frame.at(0u));
                    f5 = hot::psp_mul(f5, float_of(0x3F9A827Au));
                    float f0 = float_at(game, frame.at(0x10u));
                    f2 = f2 + f1;
                    f1 = float_at(game, frame.at(0x24u));
                    f4 = hot::psp_mul(f4, f0);
                    f3 = hot::psp_mul(f3, f8);
                    f1 = hot::psp_mul(f9, f1);
                    f0 = float_at(game, frame.at(0x20u));
                    f3 = f3 + f4;
                    f0 = hot::psp_mul(f9, f0);
                    f2 = f2 + f1;
                    f3 = f3 + f0;
                    f5 = hot::psp_mul(f6, f5);
                    f2 = hot::psp_mul(f6, f2);
                    f3 = hot::psp_mul(f6, f3);
                    f1 = hot::psp_mul(f8, f5);
                    if (f1 < float_of(0x401A827Au)) {
                        const float f6b = hot::psp_mul(f7, f5);
                        const float one = float_of(0x3F800000u);
                        if (f3 - f1 < one && f10 < f3 + f1 && f2 - f6b < one && f10 < f2 + f6b) {
                            put(game, cursor + 0xCu, index);
                            cursor += 0x10u;
                        }
                    }
                }
            }
            index = static_cast<u32>(signed_of(word(game, entries + offset) << 19) >> 19);
            if (signed_of(index) < 0) break;
        }
    }
    const u32 count = static_cast<u32>(signed_of(cursor - records) >> 4);
    if (word(game, self + 0x3Cu) != 0x48u) func_088F360C(game, self, records, 0u, count - 1u);
    func_08B5711C(game, 0x481u);
    func_08B58874(game, 0x6Fu);
    func_08B5877C(game, 6u, 0.0f);
    func_08B54FB8(game, 0x64u);
    func_08B54FB8(game, 0x78u);
    func_08B58874(game, 0x8002u);
    func_08B58874(game, 0x70u);
    func_08B54FB8(game, 0x6Cu);
    func_08B58A74(game, 0u);
    func_08B58AD0(game, 1u, 1u, 1u, 1u);
    func_08B55AAC(game, 0u, 1u);
    func_08B55AAC(game, 2u, 0x8000u);
    func_08B55AAC(game, 1u, 0u);
    func_08B55AAC(game, 5u, 1u);
    func_08B55AAC(game, 6u, 1u);
    func_08B55AAC(game, 4u, 1u);
    func_08B55AAC(game, 3u, 1u);
    func_08B55B90(game);
    const u32 chain = word(game, self + 0x24u);
    if (chain != 0u && !(signed_of(word(game, self + 0x28u)) < 0)) {
        func_08B58874(game, 2u);
        const u32 position = word(game, self + 0x28u);
        const u32 chain_again = word(game, self + 0x24u);
        const u32 base = word(game, chain_again + 0x18u);
        func_08AF6CE0(game, base + position * 152u);
    } else {
        func_08B54FB8(game, 2u);
    }
    if (word(game, self + 0x3Cu) == 0x48u) {
        func_08B584D0(game, 0x400u, 0x302u, 1u);
    } else {
        func_08B584D0(game, 0x400u, 0x302u, 0x303u);
    }
    func_08B569A0(game);
    put(game, self + 0x1B0u, frame.at(0x40u));
    func_08B563C0(game);
    func_08B56434(game);
    func_08B567F4(game, word(game, self + 0x1B0u));
    func_08B56510(game);
    if (mode == 0u) {
        if (signed_of(count) > 0) {
            u32 first = records;
            u32 second = records;
            u32 pointer = frame.at(0x98u);
            const float three = float_of(0x40400000u);
            for (u32 done = 0u; done != count; ++done, first += 0x10u, second += 0x10u, pointer += 0x10u) {
                const u32 entry = (word(game, pointer) << 6) + word(game, self + 4u);
                if (three < float_at(game, entry + 8u)) {
                    func_088F3140(game, self, first);
                } else {
                    func_088F381C(game, self, second);
                }
            }
        }
    } else if (mode == 1u) {
        if (signed_of(count) > 0) {
            u32 at = records;
            for (u32 done = 0u; done != count; ++done, at += 0x10u) func_088F3140(game, self, at);
        }
    }
    func_08B56940(game);
    func_08B54FB8(game, 0x8002u);
    func_08B58A74(game, 1u);
    return func_08B58874(game, 0x6Du);
}

} // namespace gt::game
