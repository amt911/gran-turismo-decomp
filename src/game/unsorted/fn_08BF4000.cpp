// Functions from 08BF4000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BF4020u, func_08BF4020, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE540u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF4030u, func_08BF4030, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE540u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF406Cu, func_08BF406C, Word, (Game &)) {
    return 0x08C8C460u;
}

GT_FUNCTION(0x08BF4078u, func_08BF4078, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08BF4080u, func_08BF4080, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A34D34(game);
    return value;
}

GT_FUNCTION(0x08BF409Cu, func_08BF409C, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76C28u));
        put(game, 0x08D76C28u, node);
    }
    return word(game, 0x08D76C28u);
}

GT_FUNCTION(0x08BF40B8u, func_08BF40B8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_0899D5D4(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BF40C0u, func_08BF40C0, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BF409C(game, self);
}

GT_FUNCTION(0x08BF40DCu, func_08BF40DC, Word, (Game &)) {
    return 0x08C8C460u;
}

GT_FUNCTION(0x08BF40E8u, func_08BF40E8, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF4188u, func_08BF4188, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF4318u, func_08BF4318, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76C20u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76C20u)) != 0u) {
            put(game, 0x08D76C2Cu + 16u, 0x08D76C2Cu + 4u);
            put(game, 0x08D76C2Cu + 20u, 0u);
            put(game, 0x08D76C2Cu + 4u, 0u);
            put(game, 0x08D76C2Cu + 8u, 0u);
            put(game, 0x08D76C2Cu + 12u, 0x08D76C2Cu + 4u);
            (void)func_08B64494(game, 0x08D76C20u);
            (void)func_08B77B1C(game, 0x0899E198u);
        }
    }
    return 0x08D76C2Cu;
}

GT_FUNCTION(0x08BF4398u, func_08BF4398, Word, (Game &game, u32 a0)) {
    return func_0899E1A8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF43A0u, func_08BF43A0, Word, (Game &game, u32 a0)) {
    return func_0899E2A8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF43A8u, func_08BF43A8, Void, (Game &game, u32 a0)) {
    func_0899E304(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF452Cu, func_08BF452C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF453Cu, func_08BF453C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF4644u, func_08BF4644, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE6E0u);
    return func_089D6684(game, self);
}

GT_FUNCTION(0x08BF4654u, func_08BF4654, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE6E0u);
    {
        Frame frame(game, 0x10u);
        func_089D6684(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BF4688u, func_08BF4688, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76C58u));
        put(game, 0x08D76C58u, node);
    }
    return word(game, 0x08D76C58u);
}

GT_FUNCTION(0x08BF46A4u, func_08BF46A4, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089A0738(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BF46ACu, func_08BF46AC, Void, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    func_08BF4688(game, self);
}

GT_FUNCTION(0x08BF46C8u, func_08BF46C8, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76C5Cu));
        put(game, 0x08D76C5Cu, node);
    }
    return word(game, 0x08D76C5Cu);
}

GT_FUNCTION(0x08BF46E4u, func_08BF46E4, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BF46C8(game, self);
}

GT_FUNCTION(0x08BF4700u, func_08BF4700, Word, (Game &)) {
    return 0x08C8C4E4u;
}

GT_FUNCTION(0x08BF470Cu, func_08BF470C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF4714u, func_08BF4714, Word, (Game &)) {
    return 0x08C8C4E4u;
}

GT_FUNCTION(0x08BF4720u, func_08BF4720, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF49C0u, func_08BF49C0, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF4A08u, func_08BF4A08, Void, (Game &game, u32 a0)) {
    func_089A1180(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF4A10u, func_08BF4A10, Word, (Game &game, u32 a0)) {
    return func_089A1214(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF4B20u, func_08BF4B20, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8C528u + 4u), static_lo = word(game, 0x08C8C528u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08BF4A18(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BF4C68u, func_08BF4C68, Word, (Game &game, u32 a0)) {
    return func_089A1628(game, a0 + 0xFFFFFFC8u);
}

// 0x08BF4C70 (a0 = begin, a1 = end of 0x28-byte records, a2 = a destination): each record is copied (words +4 / +8, floats
// +0xC..+0x1C, +0x20 / +0x24) with the vtable word 0x08CCE6E0 at +0; a null destination skips the copy. v0 = the destination
// after the last record.
GT_FUNCTION(0x08BF4C70u, func_08BF4C70, Void, (Game &game, u32 source, u32 end, u32 destination)) {
    if (source != end) {
        do {
            if (destination != 0u) {
                for (u32 offset = 4u; offset <= 0x1Cu; offset += 4u) put(game, destination + offset, word(game, source + offset));
                put(game, destination, 0x08CCE6E0u);
                put(game, destination + 0x20u, word(game, source + 0x20u));
                put(game, destination + 0x24u, word(game, source + 0x24u));
            }
            source += 0x28u;
            destination += 0x28u;
        } while (source != end);
    }
}

GT_FUNCTION(0x08BF4F38u, func_08BF4F38, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BF4F48u, func_08BF4F48, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF508Cu, func_08BF508C, Word, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8C530u + 4u), static_lo = word(game, 0x08C8C530u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08BF4F84(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BF50D4u, func_08BF50D4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BF50E4u, func_08BF50E4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF5534u, func_08BF5534, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BF5598: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BF5598u, func_08BF5598, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 0x4u);
        const u32 header = characters - 0xCu;
        put(game, self, 0x08CCD990u);
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08BF560Cu, func_08BF560C, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BF5670: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BF5670u, func_08BF5670, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 0x4u);
        const u32 header = characters - 0xCu;
        put(game, self, 0x08CCD990u);
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08BF598Cu, func_08BF598C, Word, (Game &game, u32 a0)) {
    return func_089A2A00(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF5994u, func_08BF5994, Void, (Game &game, u32 a0)) {
    func_089A2A1C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF599Cu, func_08BF599C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CCE7D8u);
    return 0x08CCE7D8u;
}

GT_FUNCTION(0x08BF59ACu, func_08BF59AC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE7D8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BF59BCu, func_08BF59BC, Void, (Game &)) {
}

// func_089660E8 with other constants:
GT_FUNCTION(0x08BF59C4u, func_08BF59C4, Word, (Game &game, u32 a0)) {
    return (word(game, a0 + 0x138u) >> 3) & 1u;
}

// Sets flag bit 3 of the word at +0x138 from a1.
GT_FUNCTION(0x08BF59D0u, func_08BF59D0, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flags = (word(game, self + 0x138u) & ~(1u << 3u)) | ((a1 & 1u) << 3u);
    put(game, self + 0x138u, flags);
    return flags;
}

// Bit field of the word at a0+0x138.
GT_FUNCTION(0x08BF59E4u, func_08BF59E4, Word, (Game &game, u32 a0)) {
    const u32 flags = word(game, a0 + 0x138u);
    return (flags >> 4u) & 0x1u;
}

// func_08BFD1D0 with other constants:
GT_FUNCTION(0x08BF59F0u, func_08BF59F0, Word, (Game &game, u32 self, u32 a1)) {
    const u32 bit = a1 & 1u;
    const u32 value = (word(game, self + 0x138u) & ~(1u << 4)) | (bit << 4);
    put(game, self + 0x138u, value);
    return value;
}

// Bit field of the word at a0+0x138.
GT_FUNCTION(0x08BF5A04u, func_08BF5A04, Word, (Game &game, u32 a0)) {
    const u32 flags = word(game, a0 + 0x138u);
    return (flags >> 5u) & 0x1u;
}

// Sets flag bit 5 of the word at +0x138 from a1.
GT_FUNCTION(0x08BF5A10u, func_08BF5A10, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flags = (word(game, self + 0x138u) & ~(1u << 5u)) | ((a1 & 1u) << 5u);
    put(game, self + 0x138u, flags);
    return flags;
}

// Bit field of the word at a0+0x138.
GT_FUNCTION(0x08BF5A24u, func_08BF5A24, Word, (Game &game, u32 a0)) {
    const u32 flags = word(game, a0 + 0x138u);
    return (flags >> 6u) & 0x1u;
}

// Sets flag bit 6 of the word at +0x138 from a1.
GT_FUNCTION(0x08BF5A30u, func_08BF5A30, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flags = (word(game, self + 0x138u) & ~(1u << 6u)) | ((a1 & 1u) << 6u);
    put(game, self + 0x138u, flags);
    return flags;
}

// Bit field of the word at a0+0x138.
GT_FUNCTION(0x08BF5A44u, func_08BF5A44, Word, (Game &game, u32 a0)) {
    const u32 flags = word(game, a0 + 0x138u);
    return (flags >> 7u) & 0x1u;
}

// Sets flag bit 7 of the word at +0x138 from a1.
GT_FUNCTION(0x08BF5A50u, func_08BF5A50, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flags = (word(game, self + 0x138u) & ~(1u << 7u)) | ((a1 & 1u) << 7u);
    put(game, self + 0x138u, flags);
    return flags;
}

GT_FUNCTION(0x08BF5A64u, func_08BF5A64, Word, (Game &, u32 self)) {
    return self + 296u;
}

GT_FUNCTION(0x08BF5A6Cu, func_08BF5A6C, Word, (Game &game, u32 self)) {
    return word(game, self + 308u);
}

GT_FUNCTION(0x08BF5A74u, func_08BF5A74, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 308u, value);
}

// Bit field of the word at a0+0x138.
GT_FUNCTION(0x08BF5A7Cu, func_08BF5A7C, Word, (Game &game, u32 a0)) {
    const u32 flags = word(game, a0 + 0x138u);
    return (flags >> 8u) & 0x1u;
}

// func_08A4CF58 with other constants:
GT_FUNCTION(0x08BF5A88u, func_08BF5A88, Word, (Game &game, u32 self, u32 a1)) {
    const u32 bit = a1 & 1u;
    const u32 value = (word(game, self + 0x138u) & ~(1u << 8)) | (bit << 8);
    put(game, self + 0x138u, value);
    return value;
}

GT_FUNCTION(0x08BF5A9Cu, func_08BF5A9C, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76C98u));
        put(game, 0x08D76C98u, node);
    }
    return word(game, 0x08D76C98u);
}

GT_FUNCTION(0x08BF5AB8u, func_08BF5AB8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089A2BAC(game, a0 + 0xFFFFFFC8u, a1, a2);
}

// func_08BF5ADC(head): frees (func_08A5BC54(node, 12, 4)) each node {next, ...} of the circular list that starts at head[0], up to the head.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a non-empty list (the free loop).
GT_FUNCTION(0x08BF5ADCu, func_08BF5ADC, Void, (Game &game, u32 head)) {
    u32 node = word(game, head);
    if (node == head) return;
    Frame frame(game, 0x10u);
    for (;;) {
        const u32 next = word(game, node);
        func_08A5BC54(game, node);
        node = next;
        if (head == next) break;
    }
}

GT_FUNCTION(0x08BF5B28u, func_08BF5B28, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x10u;
}

GT_FUNCTION(0x08BF5B38u, func_08BF5B38, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x2Cu;
}

GT_FUNCTION(0x08BF5B48u, func_08BF5B48, Word, (Game &)) {
    return 0x08C8C574u;
}

GT_FUNCTION(0x08BF5B54u, func_08BF5B54, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF5B5Cu, func_08BF5B5C, Word, (Game &)) {
    return 0x08C8C574u;
}

GT_FUNCTION(0x08BF5B68u, func_08BF5B68, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF5C08u, func_08BF5C08, Word, (Game &)) {
    return 0x08C8C574u;
}

GT_FUNCTION(0x08BF5C14u, func_08BF5C14, Word, (Game &)) {
    return 44u;
}

// func_08BF5C1C(a, b): returns 0x40000 (left in v0) unless func_08A76F20(b, func_08965B18(a)) answers nonzero and b's word +0xE0 has bit 18 set;
// then func_089A2FCC(a's word +4, b) (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): func_08A76F20 answering nonzero with bit 18 set (the
// tail call).
GT_FUNCTION(0x08BF5C1Cu, func_08BF5C1C, Word, (Game &game, u32 a, u32 b)) {
    u32 answer;
    {
        Frame frame(game, 0x10u);
        const u32 value = func_08965B18(game);
        answer = gt_game_isInstanceOf(game, b, value);
    }
    if (answer == 0u || (word(game, b + 224u) & 0x40000u) == 0u) return 0x40000u;
    return func_089A2FCC(game, word(game, a + 4u), b);
}

GT_FUNCTION(0x08BF5C88u, func_08BF5C88, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF5CD0u, func_08BF5CD0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CCE7D8u);
    return 0x08CCE7D8u;
}

GT_FUNCTION(0x08BF5CE0u, func_08BF5CE0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE7D8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BF64ACu, func_08BF64AC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF64BCu, func_08BF64BC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF64F8u, func_08BF64F8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF6508u, func_08BF6508, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF6544u, func_08BF6544, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDC48u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF6554u, func_08BF6554, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDC48u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF6590u, func_08BF6590, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08B855E0(game, a0 + 0x128u, a1);
}

GT_FUNCTION(0x08BF6DC0u, func_08BF6DC0, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76C90u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76C90u)) != 0u) {
            put(game, 0x08D76C9Cu + 16u, 0x08D76C9Cu + 4u);
            put(game, 0x08D76C9Cu + 20u, 0u);
            put(game, 0x08D76C9Cu + 4u, 0u);
            put(game, 0x08D76C9Cu + 8u, 0u);
            put(game, 0x08D76C9Cu + 12u, 0x08D76C9Cu + 4u);
            (void)func_08B64494(game, 0x08D76C90u);
            (void)func_08B77B1C(game, 0x089A4C08u);
        }
    }
    return 0x08D76C9Cu;
}

GT_FUNCTION(0x08BF6E40u, func_08BF6E40, Word, (Game &game, u32 a0)) {
    return func_089A4C18(game, a0 + 0xFFFFFFC8u);
}

// 0x08BF7980 (a0 = an owner passed on, a1 = a list node): a recursive free of a singly linked list. Each node's chain
// word at +0xC is freed first (the recursive call), then the holder at +0x14 is destroyed. The block at +0x10 is
// released only when its header at -0xC is not the shared empty block 0x08D74FD0: 0x08B60804(block - 4, -1) decides
// (a positive answer skips the release) and 0x08B8542C(header, sp) frees it. 0x08A5BC54(node, 0x18, 4) releases the
// node itself and the walk goes on with the node's word at +8. v0 = that last release (the caller's when there is no
// node).
GT_FUNCTION(0x08BF7980u, func_08BF7980, Void, (Game &game, u32 owner, u32 node)) {
    Frame frame(game, 0x30u);
    while (node != 0u) {
        func_08BF7980(game, owner, word(game, node + 0xCu));
        const u32 next = word(game, node + 8u);
        gt_core_holder_destroy(game, node + 0x14u);
        const u32 block = word(game, node + 0x10u);
        const u32 header = block - 0xCu;
        if (header != 0x08D74FD0u) {
            const u32 kept = func_08B60804(game, block - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(kept) <= 0) func_08B8542C(game, header);
        }
        func_08A5BC54(game, node);
        node = next;
    }
}

GT_FUNCTION(0x08BF7A30u, func_08BF7A30, Void, (Game &game, u32 a0)) {
    func_089A5868(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF7A38u, func_08BF7A38, Word, (Game &game, u32 a0)) {
    return func_089A5AB0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF7A40u, func_08BF7A40, Word, (Game &)) {
    return 0x08C8C6A8u;
}

GT_FUNCTION(0x08BF7A4Cu, func_08BF7A4C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF7A54u, func_08BF7A54, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BF7A5Cu, func_08BF7A5C, Void, (Game &)) {
}

GT_FUNCTION(0x08BF7A64u, func_08BF7A64, Word, (Game &)) {
    return 0x08C8C6A8u;
}

GT_FUNCTION(0x08BF7A70u, func_08BF7A70, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08BF7A78u, func_08BF7A78, Word, (Game &game)) {
    return word(game, 0x0u);
}

GT_FUNCTION(0x08BF7A80u, func_08BF7A80, Word, (Game &)) {
    return 0x08C8C6A8u;
}

GT_FUNCTION(0x08BF7A8Cu, func_08BF7A8C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF7A94u, func_08BF7A94, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BF7A9Cu, func_08BF7A9C, Word, (Game &)) {
    return 0x08C8C6A8u;
}

GT_FUNCTION(0x08BF7AA8u, func_08BF7AA8, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08BF7AB0u, func_08BF7AB0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76ABC(game, self, 0u);
    return self;
}

GT_FUNCTION(0x08BF7ADCu, func_08BF7ADC, Void, (Game &)) {
}

GT_FUNCTION(0x08BF7AE4u, func_08BF7AE4, Word, (Game &)) {
    return 0x08C8C6A8u;
}

GT_FUNCTION(0x08BF7AF0u, func_08BF7AF0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF7AF8u, func_08BF7AF8, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BF7B98u, func_08BF7B98, Word, (Game &)) {
    return 0x08C8C6A8u;
}

GT_FUNCTION(0x08BF7BA4u, func_08BF7BA4, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08BF7BACu, func_08BF7BAC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A0FD38(game, self, 0u);
    return self;
}

GT_FUNCTION(0x08BF7BD8u, func_08BF7BD8, Void, (Game &)) {
}

GT_FUNCTION(0x08BF7BE0u, func_08BF7BE0, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A76ABC(game, self, a1);
}

GT_FUNCTION(0x08BF7C08u, func_08BF7C08, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A0FD80(game, self, a1);
}

// func_08BF7C30(o, x) -> o: func_08A76AAC(o, &x).
GT_FUNCTION(0x08BF7C30u, func_08BF7C30, Void, (Game &game, u32 o, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    (void)func_08A76AAC(game, o, frame.at(0u));
}

// func_08BF7C60(o) -> o: a value func_08A76ABC makes, func_08A76ABC(o, value), the value destroyed.
GT_FUNCTION(0x08BF7C60u, func_08BF7C60, Void, (Game &game, u32 o, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08A76ABC(game, frame.at(0u), a1);
    (void)func_08A76ABC(game, o, frame.at(0u));
    (void)gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08BF7CA0u, func_08BF7CA0, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08A0FD38(game, frame.at(0u), a1);
    (void)func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08BF7CE0u, func_08BF7CE0, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF7D28u, func_08BF7D28, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCEA30u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF7D38u, func_08BF7D38, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCEA30u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF7D74u, func_08BF7D74, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE9A0u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF7D84u, func_08BF7D84, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE9A0u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF7DC0u, func_08BF7DC0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE910u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF7DD0u, func_08BF7DD0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE910u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF7F14u, func_08BF7F14, Word, (Game &game, u32 a0, u32 a1, u32 second, u32)) {
    Frame frame(game, 0x20u);
    const u32 second_hi = word(game, second + 4u);
    const u32 second_lo = word(game, second);
    const u32 static_hi = word(game, 0x08C8C6CCu + 4u);
    const u32 static_lo = word(game, 0x08C8C6CCu);
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08BF7E0C(game, a0, a1, frame.at(0u), frame.at(8u));
}

} // namespace gt::game
