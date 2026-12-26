// Functions from 08B20000 on, in address order.
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08B20008: the record at table + (a1 & 0xFF) * 16 (table = the word at a0 + 0x218); which of its four words is returned
// depends on a2 & 0x22 (xor a3 & 2) and on a2 & 0x40: flipped uses +0x4 / +0xC, not flipped +0x0 / +0x8 (the high one for 0x40).
GT_FUNCTION(0x08B20008u, func_08B20008, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 table = word(game, a0 + 0x218u);
    const u32 record = table + ((a1 & 0xFFu) << 4);
    const bool flipped = ((a2 & 0x22u) != 0u) != ((a3 & 0x2u) != 0u);
    const bool high = (a2 & 0x40u) != 0u;
    const u32 offset = flipped ? (high ? 0xCu : 0x4u) : (high ? 0x8u : 0x0u);
    return word(game, record + offset);
}

// Constructor.
GT_FUNCTION(0x08B2008Cu, func_08B2008C, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    put(game, self, 0xFFFFFFFFu);
    put(game, self + 0x234u, 0x14u);
    put(game, self + 0x238u, 0x5u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x110u, 0u);
    result = gt_libc_memset(game, self + 0x214u, 0u, 0x20u);
    put(game, self + 0x24Cu, 0u);
    put(game, self + 0x23Cu, 0u);
    put(game, self + 0x248u, 0u);
    return result;
}

GT_FUNCTION(0x08B200F0u, func_08B200F0, Word, (Game &game)) {
    u32 kept_v1 = 0u;
    kept_v1 = static_cast<u32>(s8_at(game, 0x08D68B40u));
    if (kept_v1 == 0u) {
        Frame frame(game, 0x10u);
        if (static_cast<u32>(func_08B6441C(game, 0x08D68B40u)) != 0u) {
            if (true) put8(game, 0x08D68B48u + 0x4u, static_cast<u8>(1u));
            else put(game, 0x08D68B48u + 0x4u, 1u);
            put(game, 0x08D68B48u, 0x08CD94A8u);
            (void)func_08B64494(game, 0x08D68B40u);
            (void)func_08B77B1C(game, 0x08B20678u);
        }
    }
    return 0x08D68B48u;
}

GT_FUNCTION(0x08B20190u, func_08B20190, Word, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08B200F0(game);
    }
    const u32 target = word(game, word(game, object) + 12u);
    low_word_before(game, object);   // still there, and what an empty method gives back
    return call_address(game, target, {object}).v0;
}

GT_FUNCTION(0x08B201B8u, func_08B201B8, Word, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08B200F0(game);
    }
    const u32 target = word(game, word(game, object) + 16u);
    low_word_before(game, object);   // still there, and what an empty method gives back
    return call_address(game, target, {object}).v0;
}

// Turns a key bitmap into the lists of keys pressed and released since the last one, with key repeat.
GT_FUNCTION(0x08B20480u, func_08B20480, Void, (Game &game, u32 self, u32 keys, u32 now, u32 delta)) {
    const u32 previous = self + 0x214u;
    u32 repeat_key = word(game, self + 0x23Cu);
    put(game, self + 0xCu, 0u);
    u32 candidate = repeat_key;
    bool released = false;
    put(game, self + 0x110u, 0u);
    for (u32 key = 1u; key != 0x100u; ++key) {
        const u32 before = previous + (key >> 3);
        const u32 after = keys + (key >> 3);
        const u32 bit = key & 7u;
        if (((u8_at(game, before) >> bit) & 1u) == 0u && ((u8_at(game, after) >> bit) & 1u) != 0u) {
            const u32 count = word(game, self + 0xCu);
            if (key - 0xE0u >= 8u) candidate = key;
            put8(game, count + self + 0x10u, static_cast<u8>(key));
            put(game, self + 0xCu, count + 1u);
        }
        if (((u8_at(game, before) >> bit) & 1u) != 0u && ((u8_at(game, after) >> bit) & 1u) == 0u) {
            const u32 count = word(game, self + 0x110u);
            released = true;
            put8(game, count + self + 0x114u, static_cast<u8>(key));
            put(game, self + 0x110u, count + 1u);
        }
    }
    if (released) candidate = 0u;
    if (candidate != repeat_key) {
        repeat_key = candidate;
        put(game, self + 0x23Cu, candidate);
        put(game, self + 0x240u, now);
        put(game, self + 0x244u, delta);
        put(game, self + 0x248u, 0u);
    }
    put(game, self + 4u, now);
    put(game, self + 8u, delta);
    if (repeat_key != 0u) {
        const s32 delay = static_cast<s32>(word(game, self + 0x234u));
        if (delay > 0) {
            const s32 ticks = static_cast<s32>(word(game, self + 0x248u) + 1u);
            put(game, self + 0x248u, static_cast<u32>(ticks));
            if (delay < ticks) {
                const s32 period = static_cast<s32>(word(game, self + 0x238u));
                // Division by zero leaves the dividend in HI; a dividend of the minimum never gets here.
                const s32 remainder = period == 0 ? ticks : period == -1 ? 0 : ticks % period;
                if (remainder == 0) {
                    const u32 count = word(game, self + 0xCu);
                    const u32 last_now = word(game, self + 0x240u);
                    const u32 last_delta = word(game, self + 0x244u);
                    put8(game, count + self + 0x10u, static_cast<u8>(repeat_key));
                    put(game, self + 8u, last_delta);
                    put(game, self + 0xCu, count + 1u);
                    put(game, self + 4u, last_now);
                }
            }
        }
    }
    if (previous != keys) {
        u8 copy[32];
        for (u32 i = 0u; i < 32u; ++i) copy[i] = static_cast<u8>(u8_at(game, keys + i));
        for (u32 i = 0u; i < 32u; ++i) put8(game, previous + i, copy[i]);
    }
}

GT_FUNCTION(0x08B20678u, func_08B20678, Word, (Game &game)) {
    put(game, 0x08D68B48u, 0x08CD94D0u);
    return 0x08CD94D0u;
}

// Clamps the cursor at +0 into [low, high) given by +4 and +8 (an empty range sets it to high).
GT_FUNCTION(0x08B20760u, func_08B20760, Void, (Game &game, u32 self)) {
    const u32 high = word(game, self + 0x8u);
    const u32 low = word(game, self + 0x4u);
    if (low == high) {
        put(game, self + 0x0u, high);
        return;
    }
    const s32 cursor = static_cast<s32>(word(game, self + 0x0u));
    const bool below_high = cursor < static_cast<s32>(high);
    if (cursor < static_cast<s32>(low)) {
        put(game, self + 0x0u, low);
        return;
    }
    if (!below_high) put(game, self + 0x0u, high - 1u);
}

// func_08B207A4(object = a0, value = a1): object[0] = a1, then the tail jump func_08B20760 with every argument register as it is (the store sits in the delay slot of the j). v0 untouched. (The other 17 words of the recompiler's span are the entries of sibling functions.)
GT_FUNCTION(0x08B207A4u, func_08B207A4, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0, a1);
    func_08B20760(game, a0);
}

// func_08B207AC(this, a, b): +0x4 = a, +0x8 = max(a, b) (signed), then func_08B20760(this, a, b).
GT_FUNCTION(0x08B207ACu, func_08B207AC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const bool below = static_cast<s32>(a2) < static_cast<s32>(a1);
    put(game, a0 + 0x8u, below ? a1 : a2);
    put(game, a0 + 0x4u, a1);
    func_08B20760(game, a0);
}

// Sets the position and grows the end past it, then notifies.
GT_FUNCTION(0x08B207CCu, func_08B207CC, Void, (Game &game, u32 self, u32 position)) {
    const u32 end = word(game, self + 8u);
    const u32 next = position + 1u;
    const u32 inside = static_cast<s32>(position) < static_cast<s32>(end) ? 1u : 0u;
    put(game, self + 4u, position);
    if (inside == 0u) put(game, self + 8u, next);
    func_08B20760(game, self);
}

// Sets the end and pulls the position below it, then notifies.
GT_FUNCTION(0x08B207ECu, func_08B207EC, Void, (Game &game, u32 self, u32 end)) {
    const u32 position = word(game, self + 4u);
    const u32 previous = end - 1u;
    const u32 below = static_cast<s32>(position) < static_cast<s32>(end) ? 1u : 0u;
    put(game, self + 8u, end);
    if (below == 0u) put(game, self + 4u, previous);
    func_08B20760(game, self);
}

GT_FUNCTION(0x08B2080Cu, func_08B2080C, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0x4u);
    return word(game, a0 + 0x8u) - kept_v1;
}

GT_FUNCTION(0x08B2081Cu, func_08B2081C, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x08B20824u, func_08B20824, Word, (Game &)) {
    return 1u;
}

// Returns 0 when the byte at +0xC is set. Otherwise 1, and when limit (+4) < first (+0), 1 ^ the callee's answer (low byte).
GT_FUNCTION(0x08B2082Cu, func_08B2082C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (u8_at(game, self + 0xCu) == 0u) {
        result = 1u;  // the delay slot of the test below runs on both paths
        const u32 first = word(game, self);
        const u32 limit = word(game, self + 0x4u);
        if (static_cast<s32>(limit) < static_cast<s32>(first)) {
            const u32 answer = func_08B20824(game);
            result = (answer ^ 1u) & 0xFFu;
        }
    }
    return result;
}

// 0x08B208F0: stores a1 at +0, func_08B208C8(a1) at +4; v0 = the call.
GT_FUNCTION(0x08B208F0u, func_08B208F0, Word, (Game &game, u32 self, u32 value)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    put(game, self, value);
    answer = func_08B208C8(game, value); result = answer;
    put(game, self + 4u, answer);
    return result;
}

// func_08B20920(this, x): +0x0 = x, +0x4 = func_08B208C8(x).
GT_FUNCTION(0x08B20920u, func_08B20920, Word, (Game &game, u32 self, u32 x)) {
    put(game, self, x);
    Frame frame(game, 0x10u);
    const u32 value = func_08B208C8(game, x);
    put(game, self + 0x4u, value);
    return value;
}

GT_FUNCTION(0x08B20950u, func_08B20950, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 4u, first);
    put(game, self, second);
}

GT_FUNCTION(0x08B2095Cu, func_08B2095C, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 4u, first);
    put(game, self, second);
}

// func_08B20968(const map *m, key) -> the value of key among the 8-byte pairs of m (+0x0, count +0x4), else 0.
GT_FUNCTION(0x08B20968u, func_08B20968, Word, (Game &game, u32 map, u32 key)) {
    const u32 count = word(game, map + 4u);
    if (count == 0u) return 0u;
    const u32 pairs = word(game, map);
    for (u32 i = 0; i < count; ++i) {
        if (word(game, pairs + 8u * i) == key) {
            return word(game, pairs + 8u * i + 4u);
        }
    }
    return 0u;
}

// func_08B20A54(a, b, c) -> the word func_08B209C4(a, b, &word) leaves in a local initialised to c.
GT_FUNCTION(0x08B20A54u, func_08B20A54, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a2);
    (void)func_08B209C4(game, a0, a1, frame.at(0u));
    return word(game, frame.at(0u));
}

// func_08B20BA0(u16 header[13]): header = {28, 0 × 12} with header[4] = 1; returns 1.
GT_FUNCTION(0x08B20BA0u, func_08B20BA0, Word, (Game &game, u32 header)) {
    put16(game, header, 28u);
    for (u32 i = 1u; i <= 12u; ++i) put16(game, header + i * 2u, 0u);
    put16(game, header + 0x8u, 1u);
    return 1u;
}

// func_08B3E778 with other constants:
GT_FUNCTION(0x08B20BD0u, func_08B20BD0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    put(game, a0 + 0x8u, a3);
    put(game, a0 + 0x0u, a1);
    put(game, a0 + 0x4u, a2);
}

// func_08B20BE0(this, a, b, c): +0x0 = a, +0x4 = b, +0x8 = c.
GT_FUNCTION(0x08B20BE0u, func_08B20BE0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    put(game, a0 + 8u, a3);
    put(game, a0, a1);
    put(game, a0 + 4u, a2);
}

GT_FUNCTION(0x08B20BF0u, func_08B20BF0, Void, (Game &)) {
}

GT_FUNCTION(0x08B20BF8u, func_08B20BF8, Void, (Game &)) {
}

// func_08B20CAC(x) -> the first non-zero result of the function pointer (+0x4) of the object (+0x4) of each node of
// the chain at 0x08D74F44 called with x; 0x08CB53B4 when the chain is empty, else 0.
GT_FUNCTION(0x08B20CACu, func_08B20CAC, Word, (Game &game, u32 x)) {
    u32 result = 0u;
    u32 answer = 0u;
    u32 node = word(game, 0x08D74F44u);
    if (node == 0u) {
        return 0x08CB53B4u;
    }
    Frame frame(game, 0x10u);
    for (;;) {
        answer = call_pointer(game, word(game, word(game, node + 4u) + 4u), {x}).v0; result = answer;
        if (answer != 0u) return result;
        node = word(game, node);
        if (node == 0u) return result;
    }
}

GT_FUNCTION(0x08B20D5Cu, func_08B20D5C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD94F8u);
    return func_08B22D14(game, self);
}

GT_FUNCTION(0x08B20D6Cu, func_08B20D6C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD94F8u);
    return func_08B22D14(game, self);
}

GT_FUNCTION(0x08B20D7Cu, func_08B20D7C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD94F8u);
    {
        Frame frame(game, 0x10u);
        func_08B22D14(game, self);
    }
    func_08B64654(game, self);
}

// func_08B212B4(i) -> the 16-byte entry i of the table at 0x08D68B50 (entries 0 and 1), 0 for any other index — an
// unsigned test (`sltiu`): a negative index is 0 too (a signed test returned an address; synthetic cases).
GT_FUNCTION(0x08B212B4u, func_08B212B4, Word, (Game &, u32 a0)) {
    return a0 < 2u ? 0x08D68B50u + (a0 << 4) : 0u;
}

GT_FUNCTION(0x08B213F8u, func_08B213F8, Word, (Game &game)) {
    return word(game, 0x08D68B70u);
}

GT_FUNCTION(0x08B21404u, func_08B21404, Void, (Game &game, u32 a0)) {
    put(game, 0x08D68B70u, a0);
}

// func_08B21410(set, i) -> whether bit i of a byte-sized bit set is on: count at +4, bits from +5.
GT_FUNCTION(0x08B21410u, func_08B21410, Word, (Game &game, u32 a0, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    u32 on = 0u;
    if (i >= 0 && i < static_cast<s32>(u8_at(game, a0 + 0x4u))) {
        const u32 bits = u8_at(game, a0 + static_cast<u32>(i >> 3) + 0x5u);
        on = (bits & (1u << (i & 7))) != 0u ? 1u : 0u;
    }
    return on;
}

// 0x08B21458: the byte at self + index + 5, or 0 when the signed index is negative or not below (byte(self + 4) + 7) >> 3.
GT_FUNCTION(0x08B21458u, func_08B21458, Word, (Game &game, u32 self, s32 index)) {
    u32 value = 0u;
    if (index >= 0) {
        const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((u8_at(game, self + 4u) + 7u)) >> 3u));
        if (index < count) value = u8_at(game, self + static_cast<u32>(index) + 5u);
    }
    return value;
}

GT_FUNCTION(0x08B21484u, func_08B21484, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 index = a1 << 1;
    const u32 low = func_08B21458(game, self, index);
    const u32 high = func_08B21458(game, self, index + 1u);
    return low | (high << 8);
}

// func_08B214D8(this, i) -> the halfwords func_08B21484(this, 2i) | func_08B21484(this, 2i + 1) << 16.
GT_FUNCTION(0x08B214D8u, func_08B214D8, Word, (Game &game, u32 self, u32 a1)) {
    const u32 i = a1 << 1;
    Frame frame(game, 0x10u);
    const u32 low = func_08B21484(game, self, i);
    const u32 high = func_08B21484(game, self, i + 1u);
    return low | (high << 16);
}

// func_08B21590(table, i) -> the signed 16-bit entry i (count at +2, entries from +4), 0 out of range.
GT_FUNCTION(0x08B21590u, func_08B21590, Word, (Game &game, u32 a0, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    u32 value = 0u;
    if (i >= 0 && i < static_cast<s32>(u16_at(game, a0 + 0x2u))) {
        value = static_cast<u32>(static_cast<s32>(
            static_cast<s16>(u16_at(game, a0 + static_cast<u32>(i) * 2u + 0x4u))));
    }
    return value;
}

// Builds a packet in `packet`: header (total size, id) then three length-prefixed fields from `halves` (u16 count of halves),
// `bits` (bit count at +4, padded even) and `text` (u16 byte count, padded even); missing fields get their empty forms.
GT_FUNCTION(0x08B215B8u, func_08B215B8, Word, (Game &game, u32 packet, u32 id, u32 halves, u32 bits, u32 text)) {
    const u32 body = packet + 4u;
    Frame frame(game, 0x30u);
    u32 at;
    if (halves == 0u) {
        put16(game, packet + 4u, 4u);
        put16(game, body + 2u, 0u);
        at = packet + 8u;
    } else {
        const u32 length = u16_at(game, halves + 2u) * 2u + 4u;
        gt_libc_memcpy(game, body, halves, length);
        at = body + length;
        put16(game, packet + 4u, length);
    }
    u32 next;
    if (bits == 0u) {
        put16(game, at, 6u);
        put16(game, at + 2u, 0u);
        put8(game, at + 4u, 0u);
        next = at + 6u;
    } else {
        const u32 bytes = static_cast<u32>(static_cast<s32>(u8_at(game, bits + 4u) + 7u) >> 3);
        const u32 size = (bytes + 6u) & ~1u;
        gt_libc_memset(game, at, 0u, size);
        gt_libc_memcpy(game, at, bits, bytes + 5u);
        next = at + size;
        put16(game, at, size);
    }
    u32 end;
    if (text == 0u || u16_at(game, text) == 0u) {
        put16(game, next, 2u);
        end = next + 2u;
    } else {
        const u32 size = (u16_at(game, text) + 1u) & ~1u;
        gt_libc_memset(game, next, 0u, size);
        gt_libc_memcpy(game, next, text, u16_at(game, text));
        end = next + size;
        put16(game, next, size);
    }
    const u32 total = end - body + 4u;
    put16(game, packet + 2u, id);
    put16(game, packet, total);
    return total;
}

GT_FUNCTION(0x08B21710u, func_08B21710, Void, (Game &game, u32 a0)) {
    gt_libc_memset(game, a0, 0u, 0x82u);
}

GT_FUNCTION(0x08B2171Cu, func_08B2171C, Void, (Game &game, u32 self, u32 source)) {
    {
        Frame frame(game, 0x10u);
        func_08B21710(game, self);
    }
    gt_libc_memcpy(game, self, source, u16_at(game, source));
}

GT_FUNCTION(0x08B21758u, func_08B21758, Void, (Game &game, u32 bitmap, s32 bit, u32 a2)) {
    const u32 on = a2 & 0xFFu;
    if (bit < 0) return;
    const u32 address = bitmap + static_cast<u32>(bit >> 3);
    const u32 limit = u8_at(game, bitmap + 4u);
    const u32 mask = 1u << (static_cast<u32>(bit) & 7u);
    if (!(bit < static_cast<s32>(limit))) return;
    const u32 set = mask | u8_at(game, address + 5u);
    const u32 written = on == 0u ? set - mask : set;
    put8(game, address + 5u, static_cast<u8>(written));
}

GT_FUNCTION(0x08B217A0u, func_08B217A0, Void, (Game &game, u32 a0)) {
    gt_libc_memset(game, a0, 0u, 0x24u);
}

GT_FUNCTION(0x08B21858u, func_08B21858, Void, (Game &game, u32 self, u32 source)) {
    {
        Frame frame(game, 0x10u);
        func_08B217A0(game, self);
    }
    gt_libc_memcpy(game, self, source, u16_at(game, source));
}

GT_FUNCTION(0x08B21894u, func_08B21894, Word, (Game &game, u32 a0)) {
    return a0 + 0x4u + u16_at(game, a0 + 0x4u);
}

GT_FUNCTION(0x08B218C8u, func_08B218C8, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 4u, first);
    put(game, self, second);
}

GT_FUNCTION(0x08B218D4u, func_08B218D4, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 4u, first);
    put(game, self, second);
}

GT_FUNCTION(0x08B218E0u, func_08B218E0, Void, (Game &)) {
}

GT_FUNCTION(0x08B218E8u, func_08B218E8, Void, (Game &)) {
}

GT_FUNCTION(0x08B21928u, func_08B21928, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD9518u);
    return 0x08CD9518u;
}

// func_08B21938(x) -> the first non-zero func_08B218F0(node's object +0x4, x or 0x08CB53BC for 0) over the chain at 0x08D773F0, else 0.
GT_FUNCTION(0x08B21938u, func_08B21938, Word, (Game &game, u32 a0)) {
    const u32 x = a0 != 0u ? a0 : 0x08CB53BCu;
    Frame frame(game, 0x10u);
    for (u32 node = word(game, 0x08D773F0u); node != 0u; node = word(game, node)) {
        const u32 result = func_08B218F0(game, word(game, node + 4u), x);
        if (result != 0u) {
            return result;
        }
    }
    return 0u;
}

// Forwards a1 with a constant name.
GT_FUNCTION(0x08B219A0u, func_08B219A0, Word, (Game &game, u32, u32 a1, u32 a2)) {
    static_cast<void>(game.rt);
    return static_cast<u32>(func_08B7C830(game, a1, 0x08CB53C4u, a2));
}

// func_08B219B0(this): vtable 0x08CD9518.
GT_FUNCTION(0x08B219B0u, func_08B219B0, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD9518u);
}

GT_FUNCTION(0x08B219C0u, func_08B219C0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD9518u);
    return 0x08CD9518u;
}

GT_FUNCTION(0x08B219D0u, func_08B219D0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD9518u);
    return 0x08CD9518u;
}

GT_FUNCTION(0x08B219E0u, func_08B219E0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9518u);
    func_08B64654(game, self);
}

// Constructor with all options zero; answers the object.
GT_FUNCTION(0x08B219F0u, func_08B219F0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B215B8(game, self, 0u, 0u, 0u, 0u);
    return self;
}

GT_FUNCTION(0x08B21A28u, func_08B21A28, Void, (Game &)) {
}

GT_FUNCTION(0x08B21A30u, func_08B21A30, Word, (Game &)) {
    return 0x08B219A0u;
}

GT_FUNCTION(0x08B21A3Cu, func_08B21A3C, Void, (Game &)) {
}

GT_FUNCTION(0x08B21A44u, func_08B21A44, Void, (Game &)) {
}

// func_08B21A4C(this): hands the pending item at +0x6C to the sink at +0x2C (its virtual at +0xC)
// and clears it.
GT_FUNCTION(0x08B21A4Cu, func_08B21A4C, Void, (Game &game, u32 self)) {
    const u32 sink = word(game, self + 0x2Cu);
    if (sink == 0u) return;
    const u32 pending = word(game, self + 0x6Cu);
    if (pending == 0u) return;
    Frame frame(game, 0x10u);
    (void)call_slot(game, sink, 0xCu, {sink, pending});
    put(game, self + 0x6Cu, 0u);
}

// func_08B22630 with other constants:
GT_FUNCTION(0x08B21AACu, func_08B21AAC, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0x4u);
        for (u32 node = word(game, self + 0x30u); node != 0u; node = word(game, node + 0x8u)) {
            const u32 object = word(game, node);
            call_pointer(game, word(game, word(game, object) + 0x14u), {object});
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 0x4u));
}

// func_08B21C64 / func_08B21894(record) -> record + 4 + the u16 at +4: the address just past its
// length-prefixed block (two copies).
GT_FUNCTION(0x08B21C64u, func_08B21C64, Word, (Game &game, u32 a0)) {
    return a0 + 0x4u + u16_at(game, a0 + 0x4u);
}

// 0x08B21CE0: 0x08B21C64(caller's a0) answers a base whose halfword at +0 is its length: v0 = base + length (unsigned
// halfword, 32-bit wrap), v1 = the halfword.
GT_FUNCTION(0x08B21CE0u, func_08B21CE0, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 base = func_08B21C64(game, a0);
    const u32 length = u16_at(game, base);
    return base + length;
}

// 08B21D04: two calls to 08B2152C; the answer is the pair of masked xors (first & (second ^ first)) per word, or 0,0 when the flag is clear.
GT_FUNCTION(0x08B21D04u, func_08B21D04, DoubleWord, (Game &game, u32 self, u32 a1)) {
    u32 v0 = 0u;
    u32 v1 = 0u;
    {
        Frame frame(game, 0x20u);
        const u32 state = word(game, word(game, self + 0x60u) + 0xF4u);
        if ((u16_at(game, state + 2u) & 2u) != 0u) {
            const u64 first = func_08B2152C(game, word(game, word(game, self + 0x5Cu) + 0xF4u), a1);
            const u64 second = func_08B2152C(game, state, a1);
            const u32 x0 = static_cast<u32>(second) ^ static_cast<u32>(first);
            const u32 x1 = static_cast<u32>(second >> 32) ^ static_cast<u32>(first >> 32);
            v0 = static_cast<u32>(first) & x0;
            v1 = static_cast<u32>(first >> 32) & x1;
        }
    }
    return pair(v0, v1);
}

// 0x08B21D90 (a0 = object, a1 = key): state = word(word(a0+0x60)+0xF4); if half(state+2) & 2:
// x = 0x08B21410(word(word(a0+0x5C)+0xF4), a1); s = x & 0xFF; y = 0x08B21410(state, a1);
// answer = s & ((y & 0xFF) ^ s) != 0. Otherwise 0.
GT_FUNCTION(0x08B21D90u, func_08B21D90, Word, (Game &game, u32 self, u32 wanted)) {
    Frame frame(game, 0x10u);
    const u32 state = word(game, word(game, self + 0x60u) + 0xF4u);
    u32 result = 0u;
    if ((static_cast<u32>(u16_at(game, (state + 2u))) & 2u) != 0u) {
        const u32 first = func_08B21410(game, word(game, word(game, self + 0x5Cu) + 0xF4u), wanted);
        const u32 mask = first & 0xFFu;
        const u32 second = func_08B21410(game, state, wanted);
        const u32 mixed = mask & ((second & 0xFFu) ^ mask);
        result = mixed != 0u ? 1u : 0u;
    }
    return result;
}

// 0x08B21E00 (a0 = object, a1 = argument): when bit 2 of the halfword at +2 of the record (object +0x60 -> +0xF4) is set,
// first = 0x08B21458(other record: object +0x5C -> +0xF4) & 0xFF and second = 0x08B21458(record, a1); v0 = (first ^ second) & first.
// Otherwise v0 = 0.
GT_FUNCTION(0x08B21E00u, func_08B21E00, Word, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x10u);
    const u32 record = word(game, word(game, self + 0x60u) + 0xF4u);
    u32 result = 0u;
    if ((u16_at(game, record + 2u) & 0x2u) != 0u) {
        const u32 other = word(game, word(game, self + 0x5Cu) + 0xF4u);
        const u32 first = func_08B21458(game, other, argument_value) & 0xFFu;
        const u32 second = func_08B21458(game, record, argument_value);
        result = (first ^ second) & first;
    }
    return result;
}

// 0x08B21E68 (same shape as 0x08B21ED8 with 0x08B21484): state as above with flag bit 2; x = 0x08B21484(other, a1);
// y = 0x08B21484(state, a1); answer = x & (y ^ x). Otherwise 0.
GT_FUNCTION(0x08B21E68u, func_08B21E68, Word, (Game &game, u32 self, u32 wanted)) {
    Frame frame(game, 0x10u);
    const u32 state = word(game, word(game, self + 0x60u) + 0xF4u);
    u32 result = 0u;
    if ((static_cast<u32>(u16_at(game, (state + 2u))) & 2u) != 0u) {
        const u32 first = func_08B21484(game, word(game, word(game, self + 0x5Cu) + 0xF4u), wanted);
        const u32 second = func_08B21484(game, state, wanted);
        result = first & (second ^ first);
    }
    return result;
}

// 0x08B21ED8: as 0x08B21E68 with 0x08B214D8.
GT_FUNCTION(0x08B21ED8u, func_08B21ED8, Word, (Game &game, u32 self, u32 wanted)) {
    Frame frame(game, 0x10u);
    const u32 state = word(game, word(game, self + 0x60u) + 0xF4u);
    u32 result = 0u;
    if ((static_cast<u32>(u16_at(game, (state + 2u))) & 2u) != 0u) {
        const u32 first = func_08B214D8(game, word(game, word(game, self + 0x5Cu) + 0xF4u), wanted);
        const u32 second = func_08B214D8(game, state, wanted);
        result = first & (second ^ first);
    }
    return result;
}

// 08B21F48: two lookups through the same helper; returns the bits both pointers keep (two-word result, v0/v1).
GT_FUNCTION(0x08B21F48u, func_08B21F48, DoubleWord, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    u32 keep_low = 0u;
    u32 keep_high = 0u;
    const u32 owner = word(game, self + 0x60u);
    const u32 record = word(game, owner + 0xF4u);
    if ((u16_at(game, record + 2u) & 1u) != 0u) {
        const u64 first = func_08B2152C(game, record, a1);
        const u32 first_low = static_cast<u32>(first);
        const u32 first_high = static_cast<u32>(first >> 32);
        const u32 other = word(game, word(game, self + 0x5Cu) + 0xF4u);
        const u64 second = func_08B2152C(game, other, a1);
        keep_low = first_low & (first_low ^ static_cast<u32>(second));
        keep_high = first_high & (first_high ^ static_cast<u32>(second >> 32));
    }
    return pair(keep_low, keep_high);
}

// 0x08B21FDC(self, other): the flag at +0x2 of *(*(self + 0x60) + 0xF4) gates everything. Bit 0 clear answers 0;
// set, it answers the bits both func_08B214D8 answers agree on (s0 = first, s0 & (s0 ^ second)), where the second
// call is func_08B214D8(*(*(self + 0x5C) + 0xF4), other).
GT_FUNCTION(0x08B21FDCu, func_08B21FDC, Word, (Game &game, u32 self, u32 other)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 object = word(game, word(game, self + 0x60u) + 0xF4u);
    if ((u16_at(game, object + 2u) & 1u) != 0u) {
        const u32 first = func_08B214D8(game, object, other);
        const u32 second = func_08B214D8(game, word(game, word(game, self + 0x5Cu) + 0xF4u), other);
        result = first & (first ^ second);
    }
    return result;
}

// 0x08B22054(self, other): the same shape as func_08B21FDC over func_08B21484.
GT_FUNCTION(0x08B22054u, func_08B22054, Word, (Game &game, u32 self, u32 other)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 object = word(game, word(game, self + 0x60u) + 0xF4u);
    if ((u16_at(game, object + 2u) & 1u) != 0u) {
        const u32 first = func_08B21484(game, object, other);
        const u32 second = func_08B21484(game, word(game, word(game, self + 0x5Cu) + 0xF4u), other);
        result = first & (first ^ second);
    }
    return result;
}

// 0x08B220CC (a0 = object, a1 = key): state as above with flag bit 1; mask = 0x08B21458(state, a1) & 0xFF;
// y = 0x08B21458(word(word(a0+0x5C)+0xF4), a1); answer = (mask ^ y) & mask. Otherwise 0.
GT_FUNCTION(0x08B220CCu, func_08B220CC, Word, (Game &game, u32 self, u32 wanted)) {
    Frame frame(game, 0x10u);
    const u32 state = word(game, word(game, self + 0x60u) + 0xF4u);
    u32 result = 0u;
    if ((static_cast<u32>(u16_at(game, (state + 2u))) & 1u) != 0u) {
        const u32 first = func_08B21458(game, state, wanted);
        const u32 mask = first & 0xFFu;
        const u32 second = func_08B21458(game, word(game, word(game, self + 0x5Cu) + 0xF4u), wanted);
        result = (mask ^ second) & mask;
    }
    return result;
}

// func_08B221B4(this, other): under the lock +0x4 (func_08B344E0 / func_08B3457C): func_08B1FBEC(this + 0x2C,
// other + 0x34).
GT_FUNCTION(0x08B221B4u, func_08B221B4, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 4u);
        (void)func_08B1FBEC(game, self + 44u, a1 + 52u);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 4u));
}

// 0x08B2235C (a0 = object, a1 = another object): under 0x08B344E0 / 0x08B3457C on the lock at +4, the words at
// +0x2C of a0 and +0x34 of a1 go through 0x08B1FCD4.
GT_FUNCTION(0x08B2235Cu, func_08B2235C, Word, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, self + 4u);
    func_08B1FCD4(game, self + 0x2Cu, other + 0x34u);
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 4u));
}

// Stores *(a0+0x30) = a1, after releasing the old value through 08B2235C; a non-zero a1 is tail-called.
GT_FUNCTION(0x08B223ACu, func_08B223AC, Word, (Game &game, u32 self, u32 value)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 old = word(game, self + 0x30u);
        result = old;
        if (old != 0u) result = func_08B2235C(game, old, self);
        put(game, self + 0x30u, value);
        if (value == 0u) return result;
    }
    return func_08B221B4(game, value, self);
}

GT_FUNCTION(0x08B2250Cu, func_08B2250C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9560u);
    {
        Frame frame(game, 0x10u);
        func_08B224BC(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B22540u, func_08B22540, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9560u);
    return func_08B224BC(game, self);
}

GT_FUNCTION(0x08B22550u, func_08B22550, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9560u);
    return func_08B224BC(game, self);
}

// func_08884AC8 with other constants:
GT_FUNCTION(0x08B22560u, func_08B22560, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08B222B0u, {self, a1, a2});
        put(game, self, 0x08CD9560u);
    }
    func_08B21A98(game, self);
}

GT_FUNCTION(0x08B22594u, func_08B22594, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B222B0(game, self, a1, a2);
    }
    put(game, self, 0x08CD9560u);
    if (0x08B21A98u != 0u) func_08B21A98(game, self);
}

GT_FUNCTION(0x08B225C8u, func_08B225C8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B21B8C(game, self);
    }
    put(game, self, 0x08CD9560u);
    if (0x08B21A98u != 0u) func_08B21A98(game, self);
}

// func_08B225FC / func_08B225C8 / func_08B22594(this): the base func_08B21B8C / func_08B21B8C / func_08B222B0,
// vtable 0x08CD9560, then func_08B21A98(this) (tail call).
GT_FUNCTION(0x08B225FCu, func_08B225FC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B21B8C(game, self);
    }
    put(game, self, 0x08CD9560u);
    if (0x08B21A98u != 0u) func_08B21A98(game, self);
}

// func_08B22630(this): the virtual +0xC of every entry's object in the list at +0x30 (next at +0x8),
// under the mutex at +0x4.
GT_FUNCTION(0x08B22630u, func_08B22630, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0x4u);
        for (u32 node = word(game, self + 0x30u); node != 0u; node = word(game, node + 0x8u)) {
            const u32 object = word(game, node);
            call_pointer(game, word(game, word(game, object) + 0xCu), {object});
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 0x4u));
}

// --- 0x08B22894: advance a block list by copying 248-byte records (a0 = this) -------------------------------------------
// word(+0x64) null returns 0; the lock at +4 is taken with 0x08B344E0 and given back by the tail call 0x08B3457C. The
// iteration count is word(+0x4C); each pass over the node at +0x64 (its +0x18 differs from +0xC -> 0x08B24A60(node, 1))
// computes an address as word(node+0x10) + word(node+4) * word(node+0x14) and a source as word(+0x50) + word(+0x48) *
// word(+0x54) (both 32-bit signed madd) and copies 0xF8 bytes from the source to the address, then 0x08B21C74(address),
// 0x08B24A60(this+0x40, 1) and 0x08B24A8C(node, 1). The last address is stored at +0x60 and the previous one (or, with a
// single pass, word(node+0xC) >= 2 ? 0x08B24AB8(node, count-1) : the address) at +0x5C.
GT_FUNCTION(0x08B22894u, func_08B22894, Word, (Game &game, u32 self)) {
    const u32 lock = self + 4u;
    const u32 info = self + 0x40u;
    u32 stored = 0u;
    u32 last = 0u;
    {
        Frame frame(game, 0x30u);
        if (word(game, self + 0x64u) == 0u) {
            return 0u;
        }
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 iterations = word(game, info + 0xCu);
        u32 node = word(game, self + 0x64u);
        u32 previous = 0u;
        u32 counter = 0u;
        while (counter != iterations) {
            if (word(game, node + 0x18u) == word(game, node + 0xCu)) func_08B24A60(game, node, 1u);
            const u32 destination = word(game, node + 0x10u) +
                static_cast<u32>(static_cast<s32>(word(game, node + 4u)) * static_cast<s32>(word(game, node + 0x14u)));
            const u32 source = word(game, info + 0x10u) +
                static_cast<u32>(static_cast<s32>(word(game, info + 8u)) * static_cast<s32>(word(game, info + 0x14u)));
            for (u32 offset = 0u; offset < 0xF0u; offset += 0x10u) {
                put(game, destination + offset, word(game, source + offset));
                put(game, destination + offset + 4u, word(game, source + offset + 4u));
                put(game, destination + offset + 8u, word(game, source + offset + 8u));
                put(game, destination + offset + 0xCu, word(game, source + offset + 0xCu));
            }
            put(game, destination + 0xF0u + 4u, word(game, source + 0xF0u + 4u));
            put(game, destination + 0xF0u, word(game, source + 0xF0u));
            func_08B21C74(game, destination);
            func_08B24A60(game, info, 1u);
            func_08B24A8C(game, node, 1u);
            ++counter;
            last = destination;
            if (iterations == counter) {
                stored = previous;
                break;
            }
            previous = destination;
        }
        if (previous == 0u && iterations == counter) {
            const u32 remaining = word(game, node + 0xCu);
            stored = remaining < 2u ? last : func_08B24AB8(game, node, remaining - 1u);
        }
        put(game, self + 0x60u, last);
        put(game, self + 0x5Cu, stored);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

GT_FUNCTION(0x08B22A3Cu, func_08B22A3C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD9588u);
        func_08B28DCC(game, self + 0x4u);
    }
    return func_08C4FB94(game, self + 0x2Cu);
}

// func_08B22A74(this): vtable 0x08CD9588, func_08B28DCC(this + 4), then func_08C4FB94(this + 0x2C) (tail call).
GT_FUNCTION(0x08B22A74u, func_08B22A74, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9588u);
    {
        Frame frame(game, 0x10u);
        (void)func_08B28DCC(game, self + 4u);
    }
    func_08C4FB94(game, self + 44u);
}

GT_FUNCTION(0x08B22BF4u, func_08B22BF4, Void, (Game &)) {
}

GT_FUNCTION(0x08B22BFCu, func_08B22BFC, Void, (Game &)) {
}

// 0x08B22C3C: base 0x08B219B0(this); vtable at this, zero at +4 and +8; v0 = vtable.
GT_FUNCTION(0x08B22C3Cu, func_08B22C3C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B219B0(game, self);
    put(game, self, 0x08CD95C0u);
    put(game, self + 8u, 0u);
    put(game, self + 4u, 0u);
    return 0x08CD95C0u;
}

// func_08B22C74(this, a, b): func_08B219B0(this), +0x8 = b, vtable 0x08CD95C0, +0x4 = a.
GT_FUNCTION(0x08B22C74u, func_08B22C74, Void, (Game &game, u32 self, u32 a, u32 b)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B219B0(game, self);
    }
    put(game, self + 8u, b);
    put(game, self, 0x08CD95C0u);
    put(game, self + 4u, a);
}

// 0x08B22CC4: base constructor, then a2 at +8, the vtable at +0 and a1 at +4; v0 = the vtable.
GT_FUNCTION(0x08B22CC4u, func_08B22CC4, Word, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    func_08B219B0(game, self);
    put(game, self + 8u, second);
    put(game, self, 0x08CD95C0u);
    put(game, self + 4u, first);
    return 0x08CD95C0u;
}

GT_FUNCTION(0x08B22D14u, func_08B22D14, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD95C0u);
    return func_08B219C0(game, self);
}

GT_FUNCTION(0x08B22D24u, func_08B22D24, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD95C0u);
    return func_08B219C0(game, self);
}

GT_FUNCTION(0x08B22D34u, func_08B22D34, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD95C0u);
    {
        Frame frame(game, 0x10u);
        func_08B219C0(game, self);
    }
    func_08B64654(game, self);
}

// Virtual +0x10 of the object at +4, or 08B21A30 when there is none.
GT_FUNCTION(0x08B22D8Cu, func_08B22D8C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    if (object == 0u) {
        return func_08B21A30(game);
    }
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x10u);
    low_word_before(game, target);
    return call_pointer(game, target, {object}).v0;
}

GT_FUNCTION(0x08B22DB8u, func_08B22DB8, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase == 1u) {
        if (priority == 0xFFFFu) return func_08C19C20(game, 0x08D68C74u, 0x08CB53CCu);
        return 0xFFFFu;
    }
    if (phase != 0u) return 1u;
    if (priority == 0xFFFFu) return func_08C19C60(game, 0x08D68C74u);
    return 0xFFFFu;
}

// func_08B22E94(out, object, params) -> out: builds a derived state from object in two programs, then hands it to
// func_08B215B8(out, object+2, values, bits, func_08B218A4(object)). Values are 16-bit lists {+2 count, +4 values};
// bit arrays are {+2 tag, +4 bit count, +5 bits}. The flag func_08C19BEC(0x08D68C74) picks bit 5 / 6 for targets 0xFE
// and 0xFF.
// Program params+0 (when present) fills a local value list (sp+0x24, cleared by func_08B36018) with words
// {op:4, source:8, target:8, channel:8}: the input (object's value `source`, or for op 4 the local `target`) is
// sign-extended at the channel's bit (params+8, 4-byte {bit, key table}) and mapped through the channel's key table
// (params+0xC, 8-byte {x0, x1, y0, y1} rows up to an all-zero row; the last row whose [x0, x1] holds the input wins:
// identity, constant, or linear with a rounding half span); ops 1/4 store, 2 add, 3 subtract the result, all of them
// extend the local count. Without it the object's own list is used.
// Program params+4 (when present) rewrites a local copy (sp+0) of the bit array func_08B21894 returns, with words
// {op:5, source:8, target:8, extra:8}: op 3 copies `extra` input bits; ops 1/2 clear/set the target bit; ops 4-9
// combine it (and, or, xor, and-not, or-not, xnor; the jump table at 0x08C93780) with an input bit, 10-15 with a local
// bit, 0x10-0x15 / 0x16-0x1B with "object / local value `source` lies within the range params+0x10[extra] (default
// 0x80..0xFF)". Every op extends the local bit count.
GT_FUNCTION(0x08B22E94u, func_08B22E94, Void, (Game &game, u32 out, u32 object, u32 params)) {
    Frame frame(game, 0xE0u);
    // The saved registers' slots: a local value list of more than 63 entries runs into them, and func_08B215B8 copies it all.
    const SavedAndReloaded saved(game, frame, {{16u, 0xB0u}, {17u, 0xB4u}, {18u, 0xB8u}, {19u, 0xBCu},
                                              {20u, 0xC0u}, {21u, 0xC4u}, {22u, 0xC8u}, {23u, 0xCCu},
                                              {30u, 0xD0u}, {31u, 0xD4u}});
    const u32 bits = frame.at(0u);
    const u32 locals = frame.at(0x24u);
    const u32 values = object + 4u;
    const auto half_s = [&](u32 address) { return s16_at(game, address); };
    const auto value_of = [&](u32 list, u32 index) { return half_s(list + 4u + index * 2u); };
    const bool flag = func_08C19BEC(game, 0x08D68C74u) != 0u;
    u32 used_values = values;
    if (u32 command = word(game, params); command != 0u) {
        const u32 channels = word(game, params + 8u);
        const u32 keys = word(game, params + 0xCu);
        gt_libc_memset(game, locals, 0u, 0x82u);
        for (u32 op = word(game, command); (op & 0xFu) != 0u; command += 4u, op = word(game, command)) {
            const u32 kind = op & 0xFu;
            const u32 source = (op >> 4) & 0xFFu;
            const u32 target = (op >> 12) & 0xFFu;
            const u32 channel = channels + ((op >> 20) & 0xFFu) * 4u;
            s32 input = 0;
            if (kind == 4u) {
                input = value_of(locals, target);
            } else if (source < u16_at(game, values + 2u)) {
                input = value_of(values, source);
            }
            const s32 sign_bit = half_s(channel);
            if (static_cast<u32>(sign_bit) < 16u) {
                const s32 mask = 1 << sign_bit;
                if ((input & mask) != 0) input |= -mask;
            }
            s32 output = 0;
            for (u32 row = keys + static_cast<u32>(half_s(channel + 2u)) * 8u;; row += 8u) {
                const s32 x0 = half_s(row);
                const s32 x1 = half_s(row + 2u);
                const s32 y0 = half_s(row + 4u);
                const s32 y1 = half_s(row + 6u);
                if ((x0 | x1 | y0 | y1) == 0) break;
                if (input < x0 || x1 < input) continue;
                if (x0 == y0 && x1 == y1) {
                    output = input;
                } else if (y0 == y1) {
                    output = y1;
                } else {
                    const s32 span = x1 - x0;
                    const u32 scaled = static_cast<u32>(span >> 1) +
                                       static_cast<u32>(y1 - y0) * static_cast<u32>(input - x0);
                    output = y0 + quotient(signed_of(scaled), span);
                }
            }
            const u32 slot = locals + 4u + target * 2u;
            if (kind == 1u || kind == 4u) {
                put16(game, slot, static_cast<u32>(output));
            } else if (kind == 2u) {
                put16(game, slot, u16_at(game, slot) + static_cast<u32>(output));
            } else if (kind == 3u) {
                put16(game, slot, u16_at(game, slot) - static_cast<u32>(output));
            }
            if (target >= u16_at(game, locals + 2u)) put16(game, locals + 2u, target + 1u);
        }
        used_values = locals;
    }
    u32 program = word(game, params + 4u);
    const u32 input_bits = func_08B21894(game, object);
    const u32 ranges = word(game, params + 0x10u);
    u32 used_bits = input_bits;
    if (program != 0u) {
        for (u32 offset = 0u; offset < 0x24u; offset += 4u) put(game, bits + offset, 0u);
        put16(game, bits + 2u, u16_at(game, input_bits + 2u));
        for (u32 op = word(game, program); (op & 0x1Fu) != 0u; program += 4u, op = word(game, program)) {
            const u32 kind = op & 0x1Fu;
            const u32 source = (op >> 8) & 0xFFu;
            u32 target = (op >> 16) & 0xFFu;
            const u32 extra = op >> 24;
            if (kind == 3u) {
                const u32 input_count = u8_at(game, input_bits + 4u);
                for (u32 step = 0u; step < extra; ++step) {
                    const u32 from = source + step;
                    const u32 to = target + step;
                    const u32 bit = from < input_count ? (u8_at(game, input_bits + 5u + (from >> 3)) >> (from & 7u)) & 1u : 0u;
                    const u32 cell = bits + 5u + (to >> 3);
                    put8(game, cell, (u8_at(game, cell) & ~(1u << (to & 7u))) | (bit << (to & 7u)));
                    if (to >= u8_at(game, bits + 4u)) put8(game, bits + 4u, to + 1u);
                }
                continue;
            }
            u32 cell = bits + 5u + (target >> 3);
            u32 bit = target & 7u;
            if (target == 0xFEu || target == 0xFFu) {
                target = (target == 0xFEu) == flag ? 6u : 5u;
                cell = bits + 5u;
                bit = target;
            }
            const u32 count = u8_at(game, bits + 4u);
            u32 operation;
            u32 operand = 0u;
            if (kind == 1u) {
                operation = 4u;
            } else if (kind == 2u) {
                operation = 5u;
                operand = 1u;
            } else if (kind < 0x10u) {
                const u32 array = kind < 0xAu ? input_bits : bits;
                operation = kind < 0xAu ? kind : kind - 6u;
                // the shifted byte, unmasked: only its bit 0 survives the operation
                if (source < u8_at(game, array + 4u)) operand = u8_at(game, array + 5u + (source >> 3)) >> (source & 7u);
            } else {
                const u32 list = kind < 0x16u ? values : locals;
                operation = kind < 0x16u ? kind - 0xCu : kind - 0x12u;
                if (source < u16_at(game, list + 2u)) {
                    const s32 value = value_of(list, source);
                    const s32 low = ranges != 0u ? half_s(ranges + extra * 4u) : 0x80;
                    const s32 high = ranges != 0u ? half_s(ranges + extra * 4u + 2u) : 0xFF;
                    operand = low <= value && value <= high ? 1u : 0u;
                }
            }
            const u32 old = u8_at(game, cell);
            u32 current = old >> bit;
            switch (operation) {
            case 4u: current &= operand; break;
            case 5u: current |= operand; break;
            case 6u: current ^= operand; break;
            case 7u: current &= ~operand; break;
            case 8u: current |= ~operand; break;
            case 9u: current ^= ~operand; break;
            default: break;
            }
            const u32 mask = 1u << bit;
            put8(game, cell, (current & 1u) != 0u ? old | mask : old & ~mask);
            if (target >= count) put8(game, bits + 4u, target + 1u);
        }
        used_bits = bits;
    }
    const u32 tag = u16_at(game, object + 2u);
    const u32 extra = func_08B218A4(game, object);
    func_08B215B8(game, out, tag, used_values, used_bits, extra);
}

// func_08B23778(path) -> path past its leading '/' characters; func_08B237A0(path) -> the next '/' or
// the terminator.
GT_FUNCTION(0x08B23778u, func_08B23778, Word, (Game &game, u32 p)) {
    while (u8_at(game, p) == '/') ++p;
    return p;
}

GT_FUNCTION(0x08B237A0u, func_08B237A0, Word, (Game &game, u32 p)) {
    const u32 first = u8_at(game, p);
    if (first != 0u && first != '/') {
        ++p;
        while (u8_at(game, p) != 0u && u8_at(game, p) != '/') ++p;
    }
    return p;
}

// func_08B237D8(a, b) -> the rest of path b after the leading components it shares with path a (components
// split by func_08B23778 / func_08B237A0, compared with func_08B7C6BC); b itself when a is null.
GT_FUNCTION(0x08B237D8u, func_08B237D8, Word, (Game &game, u32 a, u32 b)) {
    if (a == 0u) {
        return b;
    }
    u32 q;
    {
        Frame frame(game, 0x20u);
        u32 p = func_08B23778(game, a);
        q = func_08B23778(game, b);
        while (u8_at(game, p) != 0u) {
            const u32 p_end = func_08B237A0(game, p);
            const u32 q_end = func_08B237A0(game, q);
            if (p_end - p != q_end - q || func_08B7C6BC(game, p, q, p_end - p) != 0u) break;
            p = func_08B23778(game, p_end);
            q = func_08B23778(game, q_end);
        }
    }
    return func_08B23778(game, q);
}

// func_08B23928(buffer = a0, path = a1): appends the components of `path` to the buffer object {+0 data, +4 end, +8 position} (remaining = [4] - [8]): a null data pointer or no room answers v0 = buffer. Slashes in `path` are collapsed: func_08B23778 skips them and func_08B237A0 finds the end of a component. s4 starts as "path begins with '/'";
// each component of length v1 is preceded by a '/' when s4, then at most s3 (the remaining room - 1) bytes are copied with func_08B7C830 (strncpy). The loop ends when the path is used up or no room is left; the data gets its zero byte and the function ends in the tail jump func_08B1CB80(buffer).
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (s0 == 0u || capacity == 0u) {`; `u32 s4 = (sext8(byte_u(rt, path)) ^ 0x2Fu) == 0u ? 1u : 0u;`; `if (sext8(byte_u(rt, s2)) == 0u) {`; `if (signed_of(s3) > 0) {`; `if (length == 0u) break;`; `if (fits) {`; `if (!(signed_of(s3) > 0)) break;`.
GT_FUNCTION(0x08B23928u, func_08B23928, Void, (Game &game, u32 buffer, u32 path)) {
    const Frame original_frame(game, 0x20u);
    const u32 capacity = word(game, buffer + 4u) - word(game, buffer + 8u);
    u32 s0 = word(game, buffer);
    if (s0 == 0u || capacity == 0u) {
        return;
    }
    u32 s4 = (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, path)))) ^ 0x2Fu) == 0u ? 1u : 0u;
    u32 s3 = capacity - 1u;
    u32 s2 = func_08B23778(game, path);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, s2)))) == 0u) {
        put8(game, s0, 0u);
        func_08B1CB80(game, buffer);
        return;
    }
    if (signed_of(s3) > 0) {
        for (;;) {
            const u32 s5 = func_08B237A0(game, s2);
            const u32 length = s5 - s2;
            if (length == 0u) break;
            bool fits = signed_of(length) < signed_of(s3);
            if (s4 != 0u) {
                put8(game, s0, 0x2Fu);
                --s3;
                ++s0;
                fits = signed_of(length) < signed_of(s3);
            }
            u32 count;
            if (fits) {
                count = length;
                s3 -= length;
            } else {
                count = s3;
                s3 = 0u;
            }
            func_08B7C830(game, s0, s2, count);
            s0 += count;
            s2 = func_08B23778(game, s5);
            s4 = 1u;
            if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, s2)))) == 0u) break;
            if (!(signed_of(s3) > 0)) break;
        }
    }
    put8(game, s0, 0u);
    func_08B1CB80(game, buffer);
}

// func_08B23A70(obj = a0, text = a1): appends '/'-separated components of `text` to the string described by obj (data pointer at +0, capacity-ish word +4, length word +8, as read below): nothing happens when the data pointer plus length is zero or +4 equals the length. Otherwise room = obj[4] - obj[8] - 1 bytes
// are available: func_08B35F60 gives the length of what is there, then for each component (func_08B237A0 finds its end, func_08B23778 skips to the next one) a '/' and as many bytes as fit are copied with func_08B7C830 (strncpy); the string is closed with a zero byte and obj goes to func_08B1CB80 as a tail call. v0 = obj on the early exits.
// Branches the routes do not take (checked against the asm by hand): data pointer + length == 0 and capacity == length (the two early returns with v0 = obj), a zero-length component (the break before the '/'), a component that does not fit (count = remaining, remaining = 0) and the two loop exits (next component empty, no room left).
GT_FUNCTION(0x08B23A70u, func_08B23A70, Void, (Game &game, u32 obj, u32 text)) {
    u32 answer = 0u;
    const Frame original_frame(game, 0x20u);
    const u32 used = word(game, obj + 8u);
    const u32 data = word(game, obj);
    const u32 capacity = word(game, obj + 4u);
    u32 end = data + used;  // s0
    if (end == 0u) {
        return;
    }
    const u32 room = capacity - used;  // v0 of the delay slot
    if (room == 0u) {
        return;
    }
    s32 remaining = signed_of(room - 1u);  // s3: the delay slot of the jal reads v0 = room
    u32 s1 = func_08B23778(game, text);
    const u32 existing = gt_libc_strlen(game, end);
    end += existing;
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, s1)))) != 0u && remaining > 0) {
        for (;;) {
            const u32 s5 = func_08B237A0(game, s1);
            const s32 after = remaining - 1;  // v1
            const s32 length = signed_of(s5 - s1);
            if (length == 0) {
                break;
            }
            const bool fits = length < after;  // a2 = slt v0, v1
            const u32 s4 = end + 1u;
            put8(game, end, 0x2Fu);
            u32 count = static_cast<u32>(after);
            remaining = 0;
            if (fits) {
                count = static_cast<u32>(length);
                remaining = after - length;
            }
            func_08B7C830(game, s4, s1, count);
            s1 = func_08B23778(game, s5);
            end = s4 + count;
            answer = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, s1))));
            if (answer == 0u) break;
            if (!(remaining > 0)) break;
        }
    }
    put8(game, end, 0u);
    func_08B1CB80(game, obj);
}

// Sets the vtable at self and calls 0x08B1FA64(0x08D68C8C, self + 0x2C) and 0x08B28DC4(self + 4), then tail-calls
// 0x08B64654(self).
GT_FUNCTION(0x08B23BA8u, func_08B23BA8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD95E0u);
        func_08B1FA64(game, 0x08D68C8Cu, self + 0x2Cu);
        func_08B28DC4(game, self + 4u);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B23F3Cu, func_08B23F3C, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return func_08C4FBC4(game, 0x08D68C8Cu);
        return 0xFFFFu;
    }
    if (phase != 0u || priority != 0xFFFFu) return 0xFFFFu;
    put(game, 0x08D68C8Cu, 0x08CD95F0u);
    return func_08B1F878(game, 0x08D68C8Cu);
}

// func_08B23FA0(path = a0, prefix = a1): v0 = 1 when the components of `prefix` are the leading components of `path`, else 0. Both must be non-null and path must start with '/'. func_08B35F60 gives the lengths: a path of length 1 matches at once, a prefix shorter than the path does not.
// Then func_08B23778 skips slashes and func_08B237A0 finds the end of a component; each pair of components must have the same length and an equal func_08B7C6BC (strncmp). A path with nothing left after skipping the slashes answers 1.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (s0 == 0u || s1 == 0u || sext8(byte_u(rt, s0)) != 0x2Fu) {`; `if (prefix_length < s2) {`; `if (sext8(byte_u(rt, s0)) == 0u) {`; `if (length0 != length1) {`; `if (call_set(rt, ctx, 0x08B7C6BCu, {s0, s1, length0}) != 0u) {`; `} while (sext8(byte_u(rt, s0)) != 0u);`.
GT_FUNCTION(0x08B23FA0u, func_08B23FA0, Word, (Game &game, u32 s0, u32 s1)) {
    const Frame original_frame(game, 0x20u);
    if (s0 == 0u || s1 == 0u || static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, s0)))) != 0x2Fu) {
        return 0u;
    }
    const u32 s2 = gt_libc_strlen(game, s0);
    const u32 prefix_length = gt_libc_strlen(game, s1);
    if (s2 == 1u) {
        return 1u;
    }
    if (prefix_length < s2) {
        return 0u;
    }
    s0 = func_08B23778(game, s0);
    s1 = func_08B23778(game, s1);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, s0)))) == 0u) {
        return 1u;
    }
    do {
        const u32 end0 = func_08B237A0(game, s0);
        const u32 end1 = func_08B237A0(game, s1);
        const u32 length0 = end0 - s0;
        const u32 length1 = end1 - s1;
        if (length0 != length1) {
            return 0u;
        }
        if (func_08B7C6BC(game, s0, s1, length0) != 0u) {
            return 0u;
        }
        s0 = func_08B23778(game, end0);
        s1 = func_08B23778(game, end1);
    } while (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, s0)))) != 0u);
    return 1u;
}

} // namespace gt::game
