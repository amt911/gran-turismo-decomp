// Functions from 08C1C000 on, in address order.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C1C66Cu, func_08C1C66C, Word, (Game &)) {
    return 0x08C8E840u;
}

GT_FUNCTION(0x08C1C678u, func_08C1C678, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C1C744u, func_08C1C744, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C1C754u, func_08C1C754, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C1C854u, func_08C1C854, Word, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8E85Cu + 4u), static_lo = word(game, 0x08C8E85Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08C1C790(game, a0, a1, frame.at(0u), frame.at(8u));
}

// 0x08C1C8F0 (a1 = destination, a2 = source, a3 = byte count; a0 unused): base64 of the count bytes at a2, written to a1 as four characters
// per three bytes through the table at word 0x08CE1298. One or two left bytes give a last group padded with '='. v0 = characters written.
GT_FUNCTION(0x08C1C8F0u, func_08C1C8F0, Word, (Game &game, u32, u32 out, u32 in, u32 remaining)) {
    u32 written = 0u;
    while (remaining >= 3u) {
        const u32 table = word(game, 0x08CE1298u);
        const u32 bits = (u32(u8_at(game, in)) << 16) | (u32(u8_at(game, in + 1u)) << 8) | u32(u8_at(game, in + 2u));
        put8(game, out, u8_at(game, table + (bits >> 18)));
        put8(game, out + 1u, u8_at(game, table + ((bits >> 12) & 0x3Fu)));
        put8(game, out + 2u, u8_at(game, table + ((bits >> 6) & 0x3Fu)));
        put8(game, out + 3u, u8_at(game, table + (bits & 0x3Fu)));
        remaining -= 3u;
        in += 3u;
        out += 4u;
        written += 4u;
    }
    if (remaining != 0u) {
        u32 bits = static_cast<u32>(s8_at(game, in)) << 16;
        if (remaining == 2u) bits |= static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (in + 1u))))) << 8;
        const u32 table = word(game, 0x08CE1298u);
        put8(game, out, u8_at(game, table + ((bits >> 18) & 0x3Fu)));
        put8(game, out + 1u, u8_at(game, table + ((bits >> 12) & 0x3Fu)));
        if (remaining == 2u) put8(game, out + 2u, u8_at(game, table + ((bits >> 6) & 0x3Fu)));
        else put8(game, out + 2u, '=');
        put8(game, out + 3u, '=');
        written += 4u;
    }
    return written;
}

// Base64 decode (output, text, length; argument 0 is not read), with '=' padding in the last quad. Returns the number of
// bytes written, or -1.
GT_FUNCTION(0x08C1CA2Cu, func_08C1CA2C, Word, (Game &game, u32, u32 output, u32 input, u32 remaining)) {
    u32 written = 0u;
    constexpr u32 failed = 0xFFFFFFFFu;
    while (remaining >= 5u) {
        const s32 first = s8_at(game, 0x08CE129Cu + static_cast<u32>(s8_at(game, input)));
        if (first == -1) return failed;
        const s32 second = s8_at(game, 0x08CE129Cu + static_cast<u32>(s8_at(game, input + 1u)));
        if (second == -1) return failed;
        const s32 third = s8_at(game, 0x08CE129Cu + static_cast<u32>(s8_at(game, input + 2u)));
        if (third == -1) return failed;
        const s32 fourth = s8_at(game, 0x08CE129Cu + static_cast<u32>(s8_at(game, input + 3u)));
        if (fourth == -1) return failed;
        const u32 bits = static_cast<u32>(first) << 18 | static_cast<u32>(second) << 12 | static_cast<u32>(third) << 6 |
                         static_cast<u32>(fourth);
        put8(game, output, bits >> 16);
        put8(game, output + 1u, bits >> 8);
        put8(game, output + 2u, bits);
        remaining -= 4u;
        input += 4u;
        written += 3u;
        output += 3u;
    }
    if (remaining != 4u) return failed;
    const s32 first = s8_at(game, 0x08CE129Cu + static_cast<u32>(s8_at(game, input)));
    if (first == -1) return failed;
    const s32 second = s8_at(game, 0x08CE129Cu + static_cast<u32>(s8_at(game, input + 1u)));
    if (second == -1) return failed;
    u32 bits = static_cast<u32>(first) << 18 | static_cast<u32>(second) << 12;
    u32 count = 3u;
    const s32 third_char = s8_at(game, input + 2u);
    if (third_char == '=') {
        if (s8_at(game, input + 3u) != '=') return failed;
        count = 1u;
    } else {
        const s32 third = s8_at(game, 0x08CE129Cu + static_cast<u32>(third_char));
        if (third == -1) return failed;
        const s32 fourth_char = s8_at(game, input + 3u);
        bits |= static_cast<u32>(third) << 6;
        if (fourth_char == '=') {
            count = 2u;
        } else {
            const s32 fourth = s8_at(game, 0x08CE129Cu + static_cast<u32>(fourth_char));
            if (fourth == -1) return failed;
            bits |= static_cast<u32>(fourth);
        }
    }
    put8(game, output, bits >> 16);
    if (count != 1u) {
        put8(game, output + 1u, bits >> 8);
        if (count != 2u) put8(game, output + 2u, bits);
    }
    return written + count;
}

GT_FUNCTION(0x08C1CC2Cu, func_08C1CC2C, Void, (Game &game, u32 tree, u32 node)) {
    if (node == 0u) return;
    Frame frame(game, 0x10u);
    do {
        (void)func_08C1CC2C(game, tree, word(game, node + 0xCu));
        const u32 next = word(game, node + 8u);
        gt_libc_free(game, node);
        node = next;
    } while (node != 0u);
}

// 0x08C1CC84 (a0 = first entry, a1 = one past the last, a2 = a key pointer; v0 = the entry to insert before): lower bound over
// 32-bit entries; the key is the 16-bit value at a2, compared as a signed word with each entry.
GT_FUNCTION(0x08C1CC84u, func_08C1CC84, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 begin = a0;
    s32 count = static_cast<s32>(a1 - a0) >> 2;
    if (count <= 0) {
        return begin;
    }
    const s32 key = static_cast<s32>(u16_at(game, a2));
    while (count > 0) {
        const s32 half = count >> 1;
        const u32 entry = begin + static_cast<u32>(half) * 4u;
        const bool before = static_cast<s32>(word(game, entry)) < key;
        count = count - half - 1;
        if (before) begin = entry + 4u;
        else count = half;
    }
    return begin;
}

// func_08C1CCD0(a, key, p): with node = func_08C1CC84(a): 0 when key == node, 0 when the halfword *p (zero-extended) is
// below the word at the node, else 1.
// Branches the routes do not take (checked against the asm by hand, then corrected in review): key == node answers 0 —
// the 1 set in the beq's delay slot is overwritten at the branch target (0x08C1CD0C: move a0, zero).
GT_FUNCTION(0x08C1CCD0u, func_08C1CCD0, Word, (Game &game, u32 a0, u32 key, u32 p)) {
    Frame frame(game, 0x10u);
    const u32 node = func_08C1CC84(game, a0, key, p);
    if (key == node) {
        return 0u;
    }
    const bool below = static_cast<s32>(u16_at(game, p)) < static_cast<s32>(word(game, node));
    return below ? 0u : 1u;
}

// 0x08C1CD28 (a0 = first entry, a1 = one past the last, a2 = a key pointer; v0 = the entry to insert before): lower bound over
// 32-bit entries; the key is the word at a2, compared as a signed word with each entry.
GT_FUNCTION(0x08C1CD28u, func_08C1CD28, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 begin = a0;
    s32 count = static_cast<s32>(a1 - a0) >> 2;
    if (count <= 0) {
        return begin;
    }
    const s32 key = static_cast<s32>(word(game, a2));
    while (count > 0) {
        const s32 half = count >> 1;
        const u32 entry = begin + static_cast<u32>(half) * 4u;
        const bool before = static_cast<s32>(word(game, entry)) < key;
        count = count - half - 1;
        if (before) begin = entry + 4u;
        else count = half;
    }
    return begin;
}

// func_08C1CD74(a, key, p) -> 0 when key is the end node func_08C1CD28(a) answers; else whether the signed word *p is not below the word at the node
// (1 / 0). Branches the routes do not take (checked against the asm by hand, reading the branch targets): key == the end node (answers 0).
GT_FUNCTION(0x08C1CD74u, func_08C1CD74, Word, (Game &game, u32 a0, u32 key, u32 p)) {
    Frame frame(game, 0x10u);
    const u32 node = func_08C1CD28(game, a0, key, p);
    if (key == node) {
        return 0u;
    }
    const bool below = static_cast<s32>(word(game, p)) < static_cast<s32>(word(game, node));
    return below ? 0u : 1u;
}

// ---- 0x08C1CE44 ----
// Splices two intrusive list heads (a0 = the destination, a1 = the source): each is a head word at +8, a tail word at
// +0xC, an anchor at +4 and a flag at +0x10; both layouts end by swapping the words at +0x14. Which half is moved
// depends on which head is empty, and when both are full only the link words swap. v0 = the source's +0x14.
GT_FUNCTION(0x08C1CE44u, func_08C1CE44, Void, (Game &game, u32 destination, u32 source)) {
    const u32 destination_anchor = destination + 4u;
    const u32 source_anchor = source + 4u;
    const u32 first = word(game, destination + 8u);
    if (first != 0u) {
        const u32 second = word(game, source + 8u);
        if (second == 0u) {
            put(game, source + 8u, first);
            put(game, source + 0xCu, word(game, destination + 0xCu));
            put(game, source + 0x10u, word(game, destination + 0x10u));
            put(game, first + 4u, source_anchor);
            put(game, destination + 0x10u, destination_anchor);
            put(game, destination + 8u, 0u);
            put(game, destination + 0xCu, destination_anchor);
        } else {
            put(game, destination + 8u, second);
            put(game, source + 8u, first);
            const u32 destination_tail = word(game, destination + 0xCu);
            const u32 source_tail = word(game, source + 0xCu);
            put(game, destination + 0xCu, source_tail);
            put(game, source + 0xCu, destination_tail);
            const u32 source_end = word(game, source + 0x10u);
            const u32 destination_end = word(game, destination + 0x10u);
            put(game, destination + 0x10u, source_end);
            put(game, source + 0x10u, destination_end);
            put(game, word(game, destination + 8u) + 4u, destination_anchor);
            put(game, word(game, source + 8u) + 4u, source_anchor);
        }
    } else {
        const u32 second = word(game, source + 8u);
        if (second != 0u) {
            put(game, destination + 8u, second);
            put(game, destination + 0xCu, word(game, source + 0xCu));
            put(game, destination + 0x10u, word(game, source + 0x10u));
            put(game, second + 4u, destination_anchor);
            put(game, source + 0x10u, source_anchor);
            put(game, source + 8u, 0u);
            put(game, source + 0xCu, source_anchor);
        }
    }
    const u32 destination_extra = word(game, destination + 0x14u);
    const u32 source_extra = word(game, source + 0x14u);
    put(game, destination + 0x14u, source_extra);
    put(game, source + 0x14u, destination_extra);
}

// func_08C1CFD0(map, key): insert_unique for the string-keyed tree (header map + 4, root map[2], leftmost map[3], key at node[4]). The key's characters ([[key]]) walk down from the root with
// func_08B35FD8 (a negative answer goes left, node[2], otherwise right, node[3]) to the last node s1. Going left from a node that is not the leftmost moves to its predecessor
// (func_08B5F174); when the node's key then compares below the key's (func_08B35FD8(node chars, key chars) < 0) or the tree is empty / the leftmost was reached,
// func_08C1CF0C(map, 0, s1, key) inserts and the answer is {node, 1}; otherwise {node, 0}. The bool is a byte stored to the frame and read back as a word (v1 = that word, the three upper bytes
// being what the frame held before).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): going left from a node that is not the leftmost (the predecessor func_08B5F174 and the comparison) and an equal key (the comparison not below 0: {node, 0}, no insertion); the compared cases insert after going right and at the leftmost node.
GT_FUNCTION(0x08C1CFD0u, func_08C1CFD0, DoubleWord, (Game &game, u32 map, u32 key)) {
    Frame frame(game, 0x30u);
    u32 node = word(game, map + 8u);
    u32 parent = map + 4u;
    bool went_left = true;  // the empty tree continues at the leftmost test with the header as the parent
    if (node != 0u) {
        const u32 chars = word(game, word(game, key));
        for (;;) {
            const u32 node_chars = word(game, word(game, node + 0x10u));
            const u32 order = gt_libc_strcmp(game, chars, node_chars);
            went_left = (order >> 31) != 0u;
            const u32 child = word(game, node + (went_left ? 8u : 0xCu));
            if (child == 0u) break;
            node = child;
        }
        parent = node;
    }
    bool insert = true;
    if (!went_left || parent != word(game, map + 0xCu)) {
        if (went_left) node = func_08B5F174(game, parent);
        const u32 order = gt_libc_strcmp(game, word(game, word(game, node + 0x10u)), word(game, word(game, key)));
        insert = static_cast<s32>(order) < 0;
    }
    u32 flag = 0u;
    if (insert) {
        node = func_08C1CF0C(game, map, 0u, parent, key);
        flag = 1u;
    }
    put8(game, frame.at(4u), static_cast<u8>(flag));
    return pair(node, word(game, frame.at(4u)));
}

GT_FUNCTION(0x08C1D0C8u, func_08C1D0C8, Word, (Game &)) {
    return 0x08C8E98Cu;
}

GT_FUNCTION(0x08C1D0D4u, func_08C1D0D4, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C1D0DCu, func_08C1D0DC, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 88u);
}

GT_FUNCTION(0x08C1D0E4u, func_08C1D0E4, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 88u, value);
}

GT_FUNCTION(0x08C1D0ECu, func_08C1D0EC, Word, (Game &)) {
    return 0x08C8E98Cu;
}

GT_FUNCTION(0x08C1D0F8u, func_08C1D0F8, Word, (Game &)) {
    return 44u;
}

// Whether the words at +0x10 and +0x14 differ.
GT_FUNCTION(0x08C1D198u, func_08C1D198, Word, (Game &game, u32 a0)) {
    const u32 first = word(game, a0 + 0x10u);
    const u32 second = word(game, a0 + 0x14u);
    return first != second ? 1u : 0u;
}

GT_FUNCTION(0x08C1D204u, func_08C1D204, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD1F30u);
    return gt_core_holder_destroy(game, a0 + 4u);
}

GT_FUNCTION(0x08C1D218u, func_08C1D218, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD1F30u);
    {
        Frame frame(game, 0x10u);
        gt_core_holder_destroy(game, self + 0x4u);
    }
    func_08B64654(game, self);
}

// func_08C1D3AC(first, last): func_08A5B9EC(p) for each word p of [first, last).
GT_FUNCTION(0x08C1D3ACu, func_08C1D3AC, Void, (Game &game, u32 first, u32 last, u32)) {
    if (first == last) return;
    Frame frame(game, 0x10u);
    u32 p = first;
    do {
        gt_core_holder_destroy(game, p);
        p += 4u;
    } while (last != p);
}

// func_08C1D3F0(dest, count, value): `count` times func_08A590CC(p, value) for a non-null p, p from dest advancing by 4 (as func_08C251D0 of batch 63).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): count 0 (returns at once), a null p (the call is skipped, p still advances in the delay slot of the loop's bne; the routes always pass a set p).
GT_FUNCTION(0x08C1D3F0u, func_08C1D3F0, Void, (Game &game, u32 p, u32 count, u32 value)) {
    Frame frame(game, 0x20u);
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (p != 0u) func_08A590CC(game, p, value);
        p += 4u;
    } while (count != done);
}

GT_FUNCTION(0x08C1D6E0u, func_08C1D6E0, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C1D728u, func_08C1D728, Void, (Game &game, u32 owner, u32 node)) {
    if (node == 0u) return;
    Frame frame(game, 0x20u);
    do {
        (void)func_08C1D728(game, owner, word(game, node + 0xCu));
        const u32 left = word(game, node + 8u);
        (void)gt_core_holder_destroy(game, node + 0x14u);
        (void)func_08A69D68(game, node + 0x10u);
        func_08A5BC54(game, node);
        node = left;
    } while (node != 0u);
}

// func_08C1D7A4(a, _, c): func_08A535A4(a, value, c, -1, 0) with the value func_08A6972C makes, then destroyed.
GT_FUNCTION(0x08C1D7A4u, func_08C1D7A4, Void, (Game &game, u32 first, u32 a1, u32 third)) {
    Frame frame(game, 0x20u);
    (void)func_08A6972C(game, frame.at(0u), a1);
    (void)func_08A535A4(game, first, frame.at(0u), third, 0xFFFFFFFFu, 0u);
    func_08A69D68(game, frame.at(0u));
}

// func_08C1DA0C(first, last): destroys the 8-byte entries [first, last) (nothing when they are equal: v0 stays): the holder at +4 (func_08A5B9EC) and the string at +0, released
// unless it is the shared empty one (func_08B60804(data - 4, -1) <= 0 frees it with func_08B8542C(rep, &frame)).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty range (v0 stays), the shared empty string, and a release that frees the string (func_08B60804 answering 0 or less: func_08B8542C(rep, &frame)).
GT_FUNCTION(0x08C1DA0Cu, func_08C1DA0C, Void, (Game &game, u32 entry, u32 last, u32)) {
    constexpr u32 kStringEmpty = 0x08D74FD0u;
    Frame frame(game, 0x30u);
    if (entry == last) return;
    do {
        gt_core_holder_destroy(game, entry + 4u);
        const u32 chars = word(game, entry);
        entry += 8u;
        const u32 rep = chars - 0xCu;
        if (rep != kStringEmpty) {
            const u32 count = func_08B60804(game, chars - 4u, 0xFFFFFFFFu);
            if (!(static_cast<s32>(count) > 0)) (void)func_08B8542C(game, rep);
        }
    } while (last != entry);
}

// func_08C1DA98(first, count, source): count times (a null element only advances): func_08B88F44(element, source), then
// func_08A52A98(element + 4, source + 4); element += 8. v0 = the last result of the second call (v0 as it came when nothing was called).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): count == 0 (beqz to the epilogue, v0 untouched) and a null element (beqz lands on the loop's bne, the delay slot `move a1, source` is dead there; r17 was already incremented and the element still advances 8 in the bne's delay slot).
GT_FUNCTION(0x08C1DA98u, func_08C1DA98, Void, (Game &game, u32 element, u32 count, u32 source)) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (element != 0u) {
            Frame frame(game, 0x20u);
            (void)func_08B88F44(game, element, source);
            func_08A52A98(game, element + 4u, source + 4u);
        }
        element += 8u;
    } while (count != done);
}

GT_FUNCTION(0x08C1DB0Cu, func_08C1DB0C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD1F48u);
    {
        Frame frame(game, 0x10u);
        gt_core_holder_destroy(game, self + 0xCu);
    }
    return func_08A5BB5C(game, self);
}

// func_08C1DB44(this): vtable 0x08CD1F48, func_08A5B9EC(this + 12), func_08A5BB5C(this), the free of 24 bytes.
GT_FUNCTION(0x08C1DB44u, func_08C1DB44, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD1F48u);
    {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_destroy(game, self + 12u);
        (void)func_08A5BB5C(game, self);
    }
    func_08A5BC54(game, self);
}

// func_XXXXXXXX (two-holder destructor): see two_holder_destructor.
GT_FUNCTION(0x08C1DD4Cu, func_08C1DD4C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD1F18u);
    {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_destroy(game, self + 8u);
        put(game, self, 0x08CD1F30u);
        gt_core_holder_destroy(game, self + 4u);
    }
    func_08B64654(game, self);
}

// func_08C1DD98(this): a string-like object t at sp + 0x10 is made by func_08A98C1C(t, 2); with the owner o = this[0x14] and the parts p = this[8] and q = o[0x14] (a null one calls func_08A5BB7C with its own message, then the original reads through it) the position s6 = p[0x1C] + q[0x10] (or p[0x18][0xC] + q[0x10] when
// p[0x1C] is zero) is computed; a new counted node n (func_08A5BC20(0x18, 4), func_08A76ACC, n[0] = D_08CB6B88, func_08A6972C(n + 0x14, o + 0x10)) is stored through func_08A76AB4 into the slot s2 = t[0x14] with func_08A5BAD8 (when s2 differs from the temporary at sp + 0xC), the temporary is destroyed, func_08A57B54(sp + 4, o[0x14] + 0xC, this[8] + 0x18, s6)
// and func_08A56884(sp + 8, [sp + 4]) follow and s2 = t[0x14] + 4 takes sp[8]; the temporaries are destroyed; this + 4 takes t unless they are the same cell; this[0x14] = func_08B5F16C(this[0x14]); t is destroyed. v0 = the result of the last func_08A5B9EC.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (value == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {message});`; `if (slot != temp_a) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temp_a)});`; `if (second_slot != temp_c) (void)call_set(rt, ctx, 0x08A5BAD8u, {second_slot, word(rt, temp_c)});`; `if (self + 4u != text) (void)call_set(rt, ctx, 0x08A5BAD8u, {self + 4u, word(rt, text)});`
GT_FUNCTION(0x08C1DD98u, func_08C1DD98, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    const u32 text = frame.at(0x10u);
    func_08A98C1C(game, text, 2u);
    const u32 owner = word(game, self + 0x14u);
    u32 part = word(game, self + 8u);  // s1
    const u32 owner_field = owner + 0x14u;  // s5
    const auto check = [&](u32 value, u32 message) {
        if (value == 0u) (void)gt_core_null_object_check(game);
    };
    check(part, 0x08CAF5E0u);
    u32 inner = word(game, owner + 0x14u);  // s0
    check(inner, 0x08CAF594u);
    inner = word(game, inner + 0x10u);
    u32 base = word(game, part + 0x1Cu);  // v0
    u32 position = base + inner;        // s6
    if (base == 0u) {
        part = word(game, part + 0x18u);
        check(part, 0x08CAF540u);
        base = word(game, part + 0xCu);
        position = base + inner;
    }
    const u32 slot_owner = word(game, self + 0x14u);  // s1
    const u32 slot = word(game, word(game, text) + 0x14u);  // s2, the delay slot of the jal
    const u32 block = func_08A5BC20(game, 0x18u, 4u);
    func_08A76ACC(game, block);
    put(game, block, 0x08CB6B88u);  // the delay slot of the next jal
    func_08A6972C(game, block + 0x14u, slot_owner + 0x10u);
    const u32 temp_a = frame.at(0xCu);
    put(game, frame.at(0u), block);  // the delay slot of the jal
    func_08A76AB4(game, temp_a, frame.at(0u));
    if (slot != temp_a) (void)gt_core_holder_reset(game, slot, word(game, temp_a));
    gt_core_holder_destroy(game, temp_a);
    const u32 current = word(game, text);  // v0
    const u32 sink_owner = word(game, owner_field);  // s1
    const u32 second_slot = word(game, current + 0x14u) + 4u;  // s2
    check(sink_owner, 0x08CAF594u);
    const u32 head = word(game, self + 8u);  // s0
    check(head, 0x08CAF5E0u);
    const u32 temp_b = frame.at(4u), temp_c = frame.at(8u);
    func_08A57B54(game, temp_b, sink_owner + 0xCu, head + 0x18u, position);
    const u32 result = word(game, temp_b);
    check(result, 0x08CAF5E0u);
    func_08A56884(game, temp_c, result);
    if (second_slot != temp_c) (void)gt_core_holder_reset(game, second_slot, word(game, temp_c));
    gt_core_holder_destroy(game, temp_c);
    gt_core_holder_destroy(game, temp_b);
    if (self + 4u != text) (void)gt_core_holder_reset(game, self + 4u, word(game, text));
    const u32 renewed = func_08B5F16C(game, word(game, self + 0x14u));
    put(game, self + 0x14u, renewed);
    return gt_core_holder_destroy(game, text);
}

GT_FUNCTION(0x08C1DFA0u, func_08C1DFA0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C1DFB0u, func_08C1DFB0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C1DFECu, func_08C1DFEC, Word, (Game &)) {
    return 0x08C8E9D4u;
}

GT_FUNCTION(0x08C1DFF8u, func_08C1DFF8, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C1E000u, func_08C1E000, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1E008u, func_08C1E008, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08C1E010u, func_08C1E010, Word, (Game &game)) {
    return word(game, 0x08CDF7F8u);
}

GT_FUNCTION(0x08C1E01Cu, func_08C1E01C, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C1E0A0u, func_08C1E0A0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1E0A8u, func_08C1E0A8, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08C1E0B0u, func_08C1E0B0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A72CB4(game);
    return value;
}

GT_FUNCTION(0x08C1E0CCu, func_08C1E0CC, Word, (Game &)) {
    return 0x08C8E9D8u;
}

GT_FUNCTION(0x08C1E0D8u, func_08C1E0D8, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C1E0E0u, func_08C1E0E0, Word, (Game &)) {
    return 0x08C8E9DCu;
}

GT_FUNCTION(0x08C1E0ECu, func_08C1E0EC, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C1E0F4u, func_08C1E0F4, Word, (Game &)) {
    return 0x08C8E9DCu;
}

GT_FUNCTION(0x08C1E100u, func_08C1E100, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C1E108u, func_08C1E108, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C1E21Cu, func_08C1E21C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C1E22Cu, func_08C1E22C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C1E370u, func_08C1E370, Word, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8EA08u + 4u), static_lo = word(game, 0x08C8EA08u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08C1E268(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C1E3B8u, func_08C1E3B8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD2188u);
    return 0x08CD2188u;
}

GT_FUNCTION(0x08C1E3C8u, func_08C1E3C8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD2188u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1E3D8u, func_08C1E3D8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD2188u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1E3E8u, func_08C1E3E8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD2188u);
    return 0x08CD2188u;
}

GT_FUNCTION(0x08C1E3F8u, func_08C1E3F8, Word, (Game &)) {
    return 0x08C8EA34u;
}

GT_FUNCTION(0x08C1E404u, func_08C1E404, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C1E40Cu, func_08C1E40C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1E414u, func_08C1E414, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C1E41Cu, func_08C1E41C, Word, (Game &game)) {
    return word(game, 0x08CDF7FCu);
}

GT_FUNCTION(0x08C1E428u, func_08C1E428, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C1E4ACu, func_08C1E4AC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1E4B4u, func_08C1E4B4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1E4BCu, func_08C1E4BC, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A95A28(game);
    return value;
}

GT_FUNCTION(0x08C1E4D8u, func_08C1E4D8, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 64u);
}

GT_FUNCTION(0x08C1E4E0u, func_08C1E4E0, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 64u, value);
}

GT_FUNCTION(0x08C1E4E8u, func_08C1E4E8, Word, (Game &)) {
    return 0x08C8EA38u;
}

GT_FUNCTION(0x08C1E4F4u, func_08C1E4F4, Word, (Game &)) {
    return 44u;
}

// Whether the index at +0x10 is below the size the virtual of the object at +8 returns.
GT_FUNCTION(0x08C1E594u, func_08C1E594, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, self + 8u);
    const u32 index = word(game, self + 0x10u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 size = call_pointer(game, word(game, table + 0x7Cu), {object}).v0;
    return index < size ? 1u : 0u;
}

GT_FUNCTION(0x08C1E5ECu, func_08C1E5EC, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C1EB60u, func_08C1EB60, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD22B8u);
    {
        Frame frame(game, 0x10u);
        gt_core_holder_destroy(game, self + 8u);
        put(game, self, 0x08CD1F30u);
        gt_core_holder_destroy(game, self + 4u);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1EBACu, func_08C1EBAC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C1EBBCu, func_08C1EBBC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C1EBF8u, func_08C1EBF8, Word, (Game &)) {
    return 0x08C8EA6Cu;
}

GT_FUNCTION(0x08C1EC04u, func_08C1EC04, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C1EC0Cu, func_08C1EC0C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1EC14u, func_08C1EC14, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A6ACA8(game);
    return value;
}

GT_FUNCTION(0x08C1EC30u, func_08C1EC30, Word, (Game &)) {
    return 0x08C8EA6Cu;
}

GT_FUNCTION(0x08C1EC3Cu, func_08C1EC3C, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C1EC44u, func_08C1EC44, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A60BB0(game);
    return value;
}

GT_FUNCTION(0x08C1F09Cu, func_08C1F09C, Word, (Game &)) {
    return 0x08C8EA74u;
}

GT_FUNCTION(0x08C1F0A8u, func_08C1F0A8, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C1F0B0u, func_08C1F0B0, Word, (Game &)) {
    return 0x08C8EA78u;
}

GT_FUNCTION(0x08C1F0BCu, func_08C1F0BC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C1F188u, func_08C1F188, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C1F198u, func_08C1F198, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C1F298u, func_08C1F298, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8EA8Cu + 4u), static_lo = word(game, 0x08C8EA8Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C1F1D4(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C1F2E0u, func_08C1F2E0, Word, (Game &)) {
    return 0x08C8EBCCu;
}

GT_FUNCTION(0x08C1F2ECu, func_08C1F2EC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C1F3B8u, func_08C1F3B8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C1F3C8u, func_08C1F3C8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C1F4C8u, func_08C1F4C8, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8EBE0u + 4u), static_lo = word(game, 0x08C8EBE0u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C1F404(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C1F570u, func_08C1F570, Word, (Game &)) {
    return 0x08C8ED2Cu;
}

GT_FUNCTION(0x08C1F57Cu, func_08C1F57C, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C1F584u, func_08C1F584, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1F58Cu, func_08C1F58C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A844C4(game);
    return value;
}

GT_FUNCTION(0x08C1F5A8u, func_08C1F5A8, Word, (Game &)) {
    return 0x08C8ED2Cu;
}

GT_FUNCTION(0x08C1F5B4u, func_08C1F5B4, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C1F5BCu, func_08C1F5BC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1F5C4u, func_08C1F5C4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1F5CCu, func_08C1F5CC, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A7AD8C(game);
    return value;
}

GT_FUNCTION(0x08C1F5F8u, func_08C1F5F8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C1F600u, func_08C1F600, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD3638u);
    return 0x08CD3638u;
}

GT_FUNCTION(0x08C1F610u, func_08C1F610, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD3638u);
    func_08A5BB84(game, self);
}

// Replaces the upper 24 bits of the word at +4.
GT_FUNCTION(0x08C1F624u, func_08C1F624, Word, (Game &game, u32 self, u32 a1)) {
    const u32 value = (word(game, self + 0x4u) & 0xFFu) | (a1 << 8);
    put(game, self + 0x4u, value);
    return value;
}

GT_FUNCTION(0x08C1F634u, func_08C1F634, Void, (Game &game, u32 object)) {
    if (object == 0u) return;
    {
        const u32 table = word(game, object);
        const u32 method = word(game, table + 4u);
        call_address(game, method, {object});
    }
}

GT_FUNCTION(0x08C1F654u, func_08C1F654, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C1F65Cu, func_08C1F65C, Word, (Game &)) {
    return 1u;
}

// Copies the word at a0+4 to a1+0x30.
GT_FUNCTION(0x08C1F664u, func_08C1F664, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 value = word(game, a0 + 0x4u);
    put(game, a1 + 0x30u, value);
    return value;
}

GT_FUNCTION(0x08C1F670u, func_08C1F670, Word, (Game &)) {
    return 2u;
}

// Copies the word at +8 into the object a1 refers to.
GT_FUNCTION(0x08C1F678u, func_08C1F678, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 target = word(game, a1 + 0x3Cu);
    const u32 value = word(game, a0 + 0x8u);
    put(game, target + 0x1Cu, value);
    return value;
}

GT_FUNCTION(0x08C1F688u, func_08C1F688, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F690u, func_08C1F690, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F698u, func_08C1F698, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F6A0u, func_08C1F6A0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F6A8u, func_08C1F6A8, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F6B0u, func_08C1F6B0, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F6B8u, func_08C1F6B8, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C1F6C0u, func_08C1F6C0, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F6C8u, func_08C1F6C8, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F6D0u, func_08C1F6D0, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F6D8u, func_08C1F6D8, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C1F6E0u, func_08C1F6E0, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F6E8u, func_08C1F6E8, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F6F0u, func_08C1F6F0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F6F8u, func_08C1F6F8, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F700u, func_08C1F700, Word, (Game &)) {
    return 16u;
}

GT_FUNCTION(0x08C1F708u, func_08C1F708, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C1F710u, func_08C1F710, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F718u, func_08C1F718, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F720u, func_08C1F720, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F728u, func_08C1F728, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F730u, func_08C1F730, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F738u, func_08C1F738, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F740u, func_08C1F740, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F748u, func_08C1F748, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F750u, func_08C1F750, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F758u, func_08C1F758, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F760u, func_08C1F760, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F768u, func_08C1F768, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F770u, func_08C1F770, Word, (Game &)) {
    return 16u;
}

GT_FUNCTION(0x08C1F778u, func_08C1F778, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C1F780u, func_08C1F780, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F788u, func_08C1F788, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F790u, func_08C1F790, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F798u, func_08C1F798, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F7A0u, func_08C1F7A0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F7A8u, func_08C1F7A8, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F7B0u, func_08C1F7B0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F7B8u, func_08C1F7B8, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F7C0u, func_08C1F7C0, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F7C8u, func_08C1F7C8, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F7D0u, func_08C1F7D0, Word, (Game &)) {
    return 12u;
}

// Forwards a1 with the word at +8.
GT_FUNCTION(0x08C1F7D8u, func_08C1F7D8, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 value = word(game, a0 + 0x8u);
    func_08A615D4(game, a1, value);
}

GT_FUNCTION(0x08C1F7E8u, func_08C1F7E8, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F7F0u, func_08C1F7F0, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F7F8u, func_08C1F7F8, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F800u, func_08C1F800, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F808u, func_08C1F808, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F810u, func_08C1F810, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F818u, func_08C1F818, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F820u, func_08C1F820, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F828u, func_08C1F828, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C1F860u, func_08C1F860, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C1F868u, func_08C1F868, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C1F870u, func_08C1F870, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C1F878u, func_08C1F878, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F880u, func_08C1F880, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F888u, func_08C1F888, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F890u, func_08C1F890, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F898u, func_08C1F898, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F8A0u, func_08C1F8A0, Word, (Game &)) {
    return 16u;
}

GT_FUNCTION(0x08C1F8A8u, func_08C1F8A8, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F8B0u, func_08C1F8B0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F8B8u, func_08C1F8B8, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F8C0u, func_08C1F8C0, Word, (Game &)) {
    return 16u;
}

GT_FUNCTION(0x08C1F8C8u, func_08C1F8C8, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F8D0u, func_08C1F8D0, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F8D8u, func_08C1F8D8, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F8E0u, func_08C1F8E0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F8E8u, func_08C1F8E8, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F8F0u, func_08C1F8F0, Word, (Game &)) {
    return 16u;
}

GT_FUNCTION(0x08C1F8F8u, func_08C1F8F8, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F900u, func_08C1F900, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F908u, func_08C1F908, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F910u, func_08C1F910, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F918u, func_08C1F918, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F920u, func_08C1F920, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F928u, func_08C1F928, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F930u, func_08C1F930, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F938u, func_08C1F938, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F940u, func_08C1F940, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F948u, func_08C1F948, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F950u, func_08C1F950, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F958u, func_08C1F958, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F960u, func_08C1F960, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F968u, func_08C1F968, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F970u, func_08C1F970, Word, (Game &)) {
    return 0x08C8ED2Cu;
}

GT_FUNCTION(0x08C1F97Cu, func_08C1F97C, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C1F984u, func_08C1F984, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08AAF4B0(game);
    return value;
}

GT_FUNCTION(0x08C1F9A0u, func_08C1F9A0, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F9A8u, func_08C1F9A8, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F9B0u, func_08C1F9B0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F9B8u, func_08C1F9B8, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F9C0u, func_08C1F9C0, Word, (Game &)) {
    return 16u;
}

GT_FUNCTION(0x08C1F9C8u, func_08C1F9C8, Word, (Game &)) {
    return 16u;
}

GT_FUNCTION(0x08C1F9D0u, func_08C1F9D0, Word, (Game &)) {
    return 0x08C8ED2Cu;
}

GT_FUNCTION(0x08C1F9DCu, func_08C1F9DC, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C1F9E4u, func_08C1F9E4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1F9ECu, func_08C1F9EC, Word, (Game &)) {
    return 10u;
}

GT_FUNCTION(0x08C1F9F4u, func_08C1F9F4, Word, (Game &game)) {
    return word(game, 0x08CDF7D8u);
}

GT_FUNCTION(0x08C1FA00u, func_08C1FA00, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C1FA30u, func_08C1FA30, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1FA38u, func_08C1FA38, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1FA40u, func_08C1FA40, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A8A7F4(game);
    return value;
}

GT_FUNCTION(0x08C1FA5Cu, func_08C1FA5C, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1FA64u, func_08C1FA64, Void, (Game &)) {
}

GT_FUNCTION(0x08C1FA6Cu, func_08C1FA6C, Void, (Game &)) {
}

GT_FUNCTION(0x08C1FA74u, func_08C1FA74, Word, (Game &)) {
    return 0x08C8ED2Cu;
}

GT_FUNCTION(0x08C1FA80u, func_08C1FA80, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C1FA88u, func_08C1FA88, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1FA90u, func_08C1FA90, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A8A16C(game);
    return value;
}

GT_FUNCTION(0x08C1FAACu, func_08C1FAAC, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1FAB4u, func_08C1FAB4, Void, (Game &)) {
}

GT_FUNCTION(0x08C1FABCu, func_08C1FABC, Void, (Game &)) {
}

GT_FUNCTION(0x08C1FAC4u, func_08C1FAC4, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1FACCu, func_08C1FACC, Void, (Game &)) {
}

GT_FUNCTION(0x08C1FAD4u, func_08C1FAD4, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1FADCu, func_08C1FADC, Void, (Game &)) {
}

GT_FUNCTION(0x08C1FAE4u, func_08C1FAE4, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1FAECu, func_08C1FAEC, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1FAF4u, func_08C1FAF4, Void, (Game &)) {
}

GT_FUNCTION(0x08C1FAFCu, func_08C1FAFC, Void, (Game &)) {
}

// func_08C1F664 with other constants:
GT_FUNCTION(0x08C1FB04u, func_08C1FB04, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 value = word(game, a0 + 0x8u);
    put(game, a1 + 0x14u, value);
    return value;
}

GT_FUNCTION(0x08C1FBC4u, func_08C1FBC4, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C1FC00u, func_08C1FC00, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C1FC40u, func_08C1FC40, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0xCu;
}

// Copies the 12-byte records from a0 up to a1 to the destination a2 (skipped when it is null), both advancing; v0 is the destination's end.
GT_FUNCTION(0x08C1FC50u, func_08C1FC50, Word, (Game &game, u32 source, u32 end, u32 destination)) {
    if (source != end) {
        do {
            const u32 next = source + 0xCu;
            if (destination != 0u) {
                const u32 word_at_8 = word(game, source + 8u);
                const u32 word_at_0 = word(game, source);
                const u32 word_at_4 = word(game, source + 4u);
                put(game, destination + 8u, word_at_8);
                put(game, destination, word_at_0);
                put(game, destination + 4u, word_at_4);
            }
            source = next;
            destination += 0xCu;
        } while (source != end);
    }
    return destination;
}

// func_08C1FE90(this, handle): s = func_08A6158C(handle); o = *func_08A6158C(handle) (null: the assert func_08A5BB7C); the frame gets a holder from o's slot
// 0x70 (frame, o, s), which is handed to func_08A61584(handle, &holder) and released. v0 / v1 / f0 are the release's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the null object (the assert, then the code goes on with a
// null object).
GT_FUNCTION(0x08C1FE90u, func_08C1FE90, Word, (Game &game, u32, u32 handle)) {
    Frame frame(game, 0x20u);
    const u32 first = func_08A6158C(game, handle);
    const u32 second = func_08A6158C(game, handle);
    const u32 object = word(game, second);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 function = word(game, word(game, object) + 0x70u);
    call_pointer(game, function, {frame.at(0u), object, first});
    func_08A61584(game, handle, frame.at(0u));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// func_08C1FF70(this, key): holder = func_08A6159C(key, 2); object = the word at func_08A61594(key) (func_08A5BB7C(0x08CB0284) first when null);
// then vtable[40](object, holder, holder + 4) (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null object (the func_08A5BB7C call, and the
// tail call goes on with the null object).
GT_FUNCTION(0x08C1FF70u, func_08C1FF70, Word, (Game &game, u32, u32 key)) {
    u32 holder, object;
    {
        Frame frame(game, 0x10u);
        holder = func_08A6159C(game, key, 2u);
        object = word(game, func_08A61594(game, key));
        if (object == 0u) (void)gt_core_null_object_check(game);
    }
    return call_address(game, word(game, word(game, object) + 160u), {object, holder, holder + 4u}).v0;
}

GT_FUNCTION(0x08C1FFDCu, func_08C1FFDC, Word, (Game &game, u32, u32 handle)) {
    // Passes the converted value to the target object's virtual +0xE8, then tail-calls on the two.
    Frame frame(game, 0x20);
    const u32 holder = func_08A6158C(game, handle);
    const u32 value = func_08A6158C(game, handle);
    const u32 object = word(game, holder);
    if (object == 0) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    call_pointer(game, word(game, table + 0xE8), {object, value});
    frame.close();
    return func_08A61584(game, handle, holder);
}

} // namespace gt::game
