// Functions from 08C48000 on, in address order.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// func_08C48120(out, cache, source): cache[4] is decremented; source[8] is an entry whose halfword +0xE8 (signed) is `index`, source[0xC] a second object. A second object gets the index too (halfword +0xE8) and,
// for index == -1, cache[2] (halfword) = ((object - *cache[8]) >> 4) * 0xEEEEEEEF; without one the cache's halfword 0 takes the index and, for -1, halfword 2 too. out = { +4 = source[4], +8 = the
// element address *cache[8] + index * 0xF0 (0 for a negative index), +0xC = the second object }. v0 = out.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): index != -1 on every compared case: the element address (index * 0xF0, `bltz` not taken) is never computed (the answer's +8 is always 0), and the `bne` of the second-object case that skips the `(object - base) >> 4` fixup is not taken either.
GT_FUNCTION(0x08C48120u, func_08C48120, Void, (Game &game, u32 out, u32 cache, u32 source)) {
    const u32 entry = word(game, source + 8u);
    const u32 counter = word(game, cache + 4u);
    const u32 second = word(game, source + 0xCu);
    const s32 index = static_cast<s16>(u16_at(game, (entry + 0xE8u)));
    put(game, cache + 4u, counter - 1u);
    if (second != 0u) {
        put16(game, second + 0xE8u, static_cast<u16>(index));
        if (index == -1) {
            const u32 base = word(game, word(game, cache + 8u));
            const u32 quotient = static_cast<u32>(signed_of(second - base) >> 4);
            put16(game, cache + 2u, static_cast<u16>(quotient * 0xEEEEEEEFu));
        }
    } else {
        put16(game, cache, static_cast<u16>(index));
        if (index == -1) put16(game, cache + 2u, static_cast<u16>(index));
    }
    u32 element = 0u;
    if (index >= 0) element = word(game, word(game, cache + 8u)) + (static_cast<u32>(index) << 8) - (static_cast<u32>(index) << 4);
    const u32 kept = word(game, source + 4u);
    put(game, out + 0xCu, second);
    put(game, out + 4u, kept);
    put(game, out + 8u, element);
}

// 0x08C481C8 (a0 = first record, a1 = end pointer, a2 = destination): copies the 0xF0-byte records from a0 up to (not
// including) a1 into a2, both walking by 0xF0. A null destination skips the record it lands on — the test is made every
// iteration, so a walk that starts null copies from the second record to 0xF0. v0 = the destination after the last
// record, i.e. a2 itself when a1 == a0.
GT_FUNCTION(0x08C481C8u, func_08C481C8, Word, (Game &game, u32 source, u32 end, u32 destination)) {
    if (end == source) {
        return destination;
    }
    do {
        if (destination != 0u) {
            for (u32 offset = 0u; offset < 0xF0u; offset += 4u) put(game, destination + offset, word(game, source + offset));
        }
        source += 0xF0u;
        destination += 0xF0u;
    } while (end != source);
    return destination;
}

// --- 0x08C48CDC ---------------------------------------------------------------------------------------------------
// (self = a0, first = a1, second = a2): the iterator records *first (frame + 0x10: its words at +0, +4, +8, +0xC) and
// *second (frame + 0: the same) are copied to the frame and nothing else happens when first[2] equals second[2]. With
// self + 0xC set, its entry's index ((first[2] - word(word(self + 4))) >> 4 times 0xEEEEEEEF, truncated to a halfword)
// goes to func_08C46DAC(self + 0xC, index, self, second[1]). func_08C46D74(first[2], frame + 0x10, first[2]) then
// answers a slot whose sign-extended halfword times 0xF0, added to word(first[4]), is the next position (zero when the
// halfword is negative); the loop repeats while that position is not second[2], each round calling
// func_08C46DAC(previous position, its index, self, it) and func_08C46D74(it, frame + 0x10, it) and keeping the position
// in frame +0x18 / +0x1C. At the end func_08C46DAC(position, the index of self's word +8, self, position) runs.
// v0 = its answer, or word(first) on the early exit.
GT_FUNCTION(0x08C48CDCu, func_08C48CDC, Void, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x40u);
    const u32 first_a = word(game, first);
    const u32 first_b = word(game, first + 4u);
    const u32 first_c = word(game, first + 8u);
    const u32 first_d = word(game, first + 0xCu);
    const u32 second_a = word(game, second);
    const u32 second_b = word(game, second + 4u);
    const u32 second_c = word(game, second + 8u);
    const u32 second_d = word(game, second + 0xCu);
    put(game, frame.at(0x10u), first_a);
    put(game, frame.at(0x14u), first_b);
    put(game, frame.at(0x1Cu), first_d);
    put(game, frame.at(0u), second_a);
    put(game, frame.at(4u), second_b);
    put(game, frame.at(0xCu), second_d);
    put(game, frame.at(0x18u), first_c);
    put(game, frame.at(8u), second_c);
    const auto base_of = [&](u32 node) -> u32 {
        const u32 base = word(game, word(game, self + 4u));
        return static_cast<u32>(static_cast<s32>(static_cast<s16>((((node - base) >> 4) * 0xEEEEEEEFu))));
    };
    const auto index_of = [&](u32 node) -> u32 { return node == 0u ? 0xFFFFFFFFu : base_of(node); };
    if (first_c == second_c) {
        return;
    }
    // v0 at every call and on exit follows the original: the callee chain hands back what it does not write.
    const auto offset_left = [&](s32 offset) -> u32 {
        return offset < 0 ? static_cast<u32>(offset) : word(game, frame.at(0x14u));
    };
    u32 node = first_c;
    if (word(game, self + 0xCu) != 0u) {
        func_08C46DAC(game, word(game, self + 0xCu), index_of(first_c), self, second_b);
    }
    const u32 current = word(game, frame.at(0x18u));  // read again after the call above
    put(game, frame.at(0x1Cu), current);  // the step call's delay slot
    const u32 step = func_08C46D74(game, current, frame.at(0x10u), first_c);
    const s32 first_offset = static_cast<s16>(static_cast<u16>(step));
    u32 following = 0u;
    if (first_offset >= 0) {
        const u32 base = word(game, word(game, frame.at(0x14u)));
        following = base + static_cast<u32>(first_offset) * 0xF0u;
    }
    put(game, frame.at(0x18u), following);
    u32 left = offset_left(first_offset);
    if (following != second_c) {
        u32 previous = first_c;
        node = following;
        for (;;) {
            func_08C46DAC(game, previous, index_of(node), self, node);
            const u32 position = word(game, frame.at(0x18u));
            put(game, frame.at(0x1Cu), position);  // the lookup call's delay slot
            const u32 answer = func_08C46D74(game, position, frame.at(0x10u), node);
            const s32 offset = static_cast<s16>(static_cast<u16>(answer));
            u32 next = 0u;
            if (offset >= 0) {
                const u32 base = word(game, word(game, frame.at(0x14u)));
                next = base + static_cast<u32>(offset) * 0xF0u;
            }
            put(game, frame.at(0x18u), next);
            left = offset_left(offset);
            if (next == second_c) break;
            previous = node;
            node = next;
        }
    }
    const u32 end_index = word(game, self + 8u) == 0u ? 0xFFFFFFFFu : base_of(word(game, self + 8u));
    func_08C46DAC(game, node, end_index, self, node);
}

// --- 0x08C48FC4: inserts the halfword index a1 into the sorted run that ends at a0, comparing against the floats at
// +0x98 of the records *(a2) (a count, times four) in the table *(a2 + 4) index by record index. The run is walked
// backwards from a0 - 2, shifting a neighbour up while the new element's float is below it. v0 = the last
// neighbour's record address (table + neighbour * 0xF0 + count * 4), as the original leaves it.
GT_FUNCTION(0x08C48FC4u, func_08C48FC4, Void, (Game &game, u32 end, u32 a1, u32 a2)) {
    const u32 index = static_cast<u32>(static_cast<s32>(static_cast<s16>((a1))));
    const u32 count_offset = word(game, a2) << 2u;
    const u32 table_base = word(game, a2 + 4u);
    const u32 new_offset = (index << 8u) - (index << 4u);  // the asm's `sll 8` / `sll 4` difference
    u32 hole = end;
    u32 position = end - 2u;
    for (;;) {
        const u32 neighbour = static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, position)))));
        const u32 table = word(game, table_base);  // reloaded every pass, as the original does
        const u32 theirs_at = table + ((neighbour << 8u) - (neighbour << 4u)) + count_offset;
        const u32 ours_at = table + new_offset + count_offset;
        const float theirs = float_at(game, theirs_at + 0x98u);
        const float ours = float_at(game, ours_at + 0x98u);
        put16(game, hole, static_cast<u16>(neighbour));  // the branch's delay slot
        if (!(ours < theirs)) break;
        hole = position;
        position -= 2u;
    }
    put16(game, hole, static_cast<u16>(index));  // the jr's delay slot
}

// 0x08C491E4 (a0 = the low end of a range of s16 indices, a1 = the high end, a2 = the pivot index as an s16,
// a3 = a descriptor whose word +0 is a fixed byte offset and whose word +4 holds the record table at its word 0):
// one partition step of a sort over 0xF0-byte records keyed by the float at +0x98. The low index advances while
// its key is below the pivot's and the high one steps back while the pivot's is below its key; when they cross the
// answer is the low end, else the two indices are swapped and the walk repeats (the pivot key and its address stay
// in registers; the table pointer is re-read after the stores). No frame: a leaf.
GT_FUNCTION(0x08C491E4u, func_08C491E4, Word, (Game &game, u32 begin, u32 high, u32 a2, u32 descriptor)) {
    const s32 pivot_index = static_cast<s16>(static_cast<u16>(a2));
    const u32 table_holder = word(game, descriptor + 4u);
    const u32 fixed = word(game, descriptor) << 2;
    u32 table = word(game, table_holder);
    const float pivot = float_at(game, table + static_cast<u32>(pivot_index) * 240u + fixed + 0x98u);
    u32 low = begin;
    for (;;) {
        u32 index;
        for (;;) {
            index = static_cast<u32>(s16_at(game, low));
            if (!(float_at(game, table + index * 240u + fixed + 0x98u) < pivot)) break;
            low += 2u;
        }
        u32 other;
        for (;;) {
            high -= 2u;
            other = u16_at(game, high);
            const s32 other_index = static_cast<s16>(static_cast<u16>(other));
            if (!(pivot < float_at(game, table + static_cast<u32>(other_index) * 240u + fixed + 0x98u))) break;
        }
        if (low >= high) {
            return low;
        }
        put16(game, low, static_cast<u16>(other));
        low += 2u;
        put16(game, high, static_cast<u16>(index));
        table = word(game, table_holder);
    }
}

// ---- 0x08C496A4 (a0 = first, a1 = last, a2 = depth, a3 = comparator words): the introsort loop over a range of halfword
// indices [first, last) ordered by a float key. comp points at two words copied to sp[0] / sp[4] (the callees get sp);
// the key of the index h (a signed halfword) is the float at (*word(comp+4)) + 240 * h + 4 * word(comp) + 0x98. A range
// of fewer than 17 elements returns v0 = last - first. Otherwise, with remaining = depth and round = 0: when round
// reaches depth the heap fallback 0x08C49524(first, last, last, sp) ends it (v0 = its result); else remaining -= 1, the
// pivot is the median of the keys of first, mid = first + ((n + (n >> 31)) & ~1) and last - 2, p = 0x08C491E4(first,
// last, pivot, sp) partitions, 0x08C496A4(p, last, remaining, sp) sorts the upper part, last = p, round += 1 and the
// loop goes on while the lower part has 17 or more elements (v0 = 1 at that exit).
GT_FUNCTION(0x08C496A4u, func_08C496A4, Void, (Game &game, u32 first, u32 last, u32 depth, u32 comp)) {
    Frame frame(game, 0x40u);
    const u32 object = word(game, comp + 4u);
    const u32 field = word(game, comp);
    put(game, frame.at(4u), object);
    put(game, frame.at(0u), field);
    u32 count = static_cast<u32>(signed_of(last - first) >> 1);
    if (signed_of(count) < 0x11) return;
    const u32 key_offset = field << 2u;
    u32 remaining = depth;
    for (u32 round = 0u;; ++round) {
        if (depth == round) {
            func_08C49524(game, first, last, last, frame.at(0u));
            return;
        }
        const u32 mid = first + ((count + (count >> 31u)) & ~1u);
        const u32 base = word(game, object);
        const auto key = [&](u32 at) {
            const u32 index = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, at))));
            return float_at(game, base + index * 240u + key_offset + 0x98u);
        };
        const float middle = key(mid);
        const float head = key(first);
        --remaining;
        const u32 tail = last - 2u;
        u32 pick;
        if (head < middle) {
            const float back = key(tail);
            if (middle < back) pick = mid;
            else if (head < back) pick = tail;
            else pick = first;
        } else {
            const float back = key(tail);
            if (head < back) pick = first;
            else if (middle < back) pick = tail;
            else pick = mid;
        }
        const u32 pivot = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, pick))));
        const u32 split = func_08C491E4(game, first, last, pivot, frame.at(0u));
        func_08C496A4(game, split, last, remaining, frame.at(0u));
        count = static_cast<u32>(signed_of(split - first) >> 1);
        last = split;
        const bool small = signed_of(count) < 0x11;
        if (small) return;
    }
}

GT_FUNCTION(0x08C498A0u, func_08C498A0, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C498B4u, func_08C498B4, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x70u;
}

GT_FUNCTION(0x08C498C4u, func_08C498C4, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x18u;
}

GT_FUNCTION(0x08C498D4u, func_08C498D4, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C498E4u, func_08C498E4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD79C8u);
    return 0x08CD79C8u;
}

GT_FUNCTION(0x08C498F4u, func_08C498F4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD79C8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C49930u, func_08C49930, Void, (Game &game, u32 self, u32 start, u32 end)) {
    Frame frame(game, 0x30u);
    const u32 masked = (end - start) & ~((1u << 1u) - 1u);
    const u32 tail = word(game, self + 4u) - end;
    gt_libc_memmove(game, start, end, tail);
    func_08C46F94(game, tail + start, word(game, self + 4u));
    put(game, self + 4u, word(game, self + 4u) - masked);
}

GT_FUNCTION(0x08C499B0u, func_08C499B0, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x2u;
}

GT_FUNCTION(0x08C499ECu, func_08C499EC, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// 0x216 (0x08C49A28, a0 = container with an end pointer at +4, a1 = destination, a2 = source): copies the whole range
// [a2, word(a0+4)) in 240-byte elements (each as fifteen 4-word chunks), appends through 0x08C47014 and shrinks the
// container's size by the copied byte count with the low four bits cleared. The count is the asm's `mult`/`mflo` by
// 0xEEEEEEEF (the low product), so a signed `> 0` test decides. v0 = a1.
GT_FUNCTION(0x08C49A28u, func_08C49A28, Void, (Game &game, u32 self, u32 destination, u32 source)) {
    Frame frame(game, 0x20u);
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(word(game, self + 4u) - source) >> 4) * 0xEEEEEEEFu);
    u32 out = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 index = 0; index < count; ++index) {
            for (u32 offset = 0; offset < 0xF0u; offset += 16u) {
                put(game, out + offset, word(game, from + offset));
                put(game, out + offset + 4u, word(game, from + offset + 4u));
                put(game, out + offset + 8u, word(game, from + offset + 8u));
                put(game, out + offset + 0xCu, word(game, from + offset + 0xCu));
            }
            from += 0xF0u;
            out += 0xF0u;
        }
    }
    func_08C47014(game, out, word(game, self + 4u));
    put(game, self + 4u, word(game, self + 4u) - ((source - destination) & ~15u));
}

// 0x08C49C28 (a0 = container, a1 = destination, a2 = source): copies `count` 0x54-byte records from a2 to a1 with
// count = (*(a0+4) - a2) / 0x54, then releases the tail with 0x08C47024; v0 = a1.
GT_FUNCTION(0x08C49C28u, func_08C49C28, Void, (Game &game, u32 container, u32 destination, u32 source)) {
    Frame frame(game, 0x20u);
    const s32 difference = static_cast<s32>(word(game, container + 4u) - source);
    const s32 count = static_cast<s32>(static_cast<u32>(difference >> 2) * 0x3CF3CF3Du);
    u32 out = destination;
    if (count > 0) {
        u32 in = source;
        s32 index = 0;
        do {
            u32 from = in;
            u32 to = out;
            const u32 block_end = in + 0x50u;
            do {
                // The original loads the whole 0x10 block before storing any of it (four lw, then four sw), which
                // matters when the destination range overlaps the source.
                const u32 word0 = word(game, from);
                const u32 word1 = word(game, from + 4u);
                const u32 word2 = word(game, from + 8u);
                const u32 word3 = word(game, from + 0xCu);
                put(game, to, word0);
                put(game, to + 4u, word1);
                put(game, to + 8u, word2);
                put(game, to + 0xCu, word3);
                from += 0x10u;
                to += 0x10u;
            } while (from != block_end);
            put(game, to, word(game, from));
            ++index;
            in += 0x54u;
            out += 0x54u;
        } while (index != count);
    }
    const u32 end = word(game, container + 4u);
    func_08C47024(game, out, end);
    const u32 delta = (source - destination) & ~3u;
    put(game, container + 4u, word(game, container + 4u) - delta);
}

// 0x08C49D08 (a0 = a vector of 6-byte records with its end word at +4, a1 = destination, a2 = source): the record count is
// ((end - source) >> 1) * 0xAAAAAAAB (the asm's division by 6); each record's three halfwords are copied down;
// 0x08C470A4(cursor, word +4, sp) builds the range and the end word shrinks by (source - destination) rounded down to 2;
// v0 = the destination.
GT_FUNCTION(0x08C49D08u, func_08C49D08, Void, (Game &game, u32 self, u32 destination, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 halved = static_cast<u32>(static_cast<s32>(word(game, self + 4u) - source) >> 1);
    const s32 count = static_cast<s32>(halved * 0xAAAAAAABu);
    u32 at = destination;
    u32 from = source;
    if (count > 0) {
        for (s32 i = 0; i < count; ++i) {
            for (u32 w = 0u; w < 6u; w += 2u) put16(game, at + w, u16_at(game, from + w));
            at += 6u;
            from += 6u;
        }
    }
    func_08C470A4(game, at, word(game, self + 4u));
    put(game, self + 4u, word(game, self + 4u) - ((source - destination) & ~1u));
}

GT_FUNCTION(0x08C49DC0u, func_08C49DC0, Void, (Game &game, u32 self, u32 start, u32 end)) {
    Frame frame(game, 0x30u);
    const u32 masked = (end - start) & ~((1u << 2u) - 1u);
    const u32 tail = word(game, self + 4u) - end;
    gt_libc_memmove(game, start, end, tail);
    func_08C46FD4(game, tail + start, word(game, self + 4u));
    put(game, self + 4u, word(game, self + 4u) - masked);
}

GT_FUNCTION(0x08C49E40u, func_08C49E40, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x54u;
}

GT_FUNCTION(0x08C49EB8u, func_08C49EB8, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x8u;
}

// Same copy as func_08C47104 (records from a0 up to a1 into a2, skipped while the destination is null); v0 = the destination after the last record.
GT_FUNCTION(0x08C49EC8u, func_08C49EC8, Void, (Game &game, u32 a0, u32 end, u32 destination)) {
    for (u32 source = a0; source != end; source += 8u) {
        if (destination != 0u) {
            const u16 h0 = u16_at(game, source);
            const u16 h1 = u16_at(game, source + 2u);
            const u16 h2 = u16_at(game, source + 4u);
            const u16 h3 = u16_at(game, source + 6u);
            put16(game, destination, h0);
            put16(game, destination + 2u, h1);
            put16(game, destination + 4u, h2);
            put16(game, destination + 6u, h3);
        }
        destination += 8u;
    }
}

GT_FUNCTION(0x08C49F14u, func_08C49F14, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x6u;
}

GT_FUNCTION(0x08C49F64u, func_08C49F64, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0xF0u;
}

GT_FUNCTION(0x08C49F74u, func_08C49F74, Void, (Game &game, u32 source, u32 last, u32 target)) {
    constexpr u32 kRecordBytes = 0xF0u;
    if (source != last) {
        do {
            if (target != 0u) {
                for (u32 offset = 0u; offset < kRecordBytes; ++offset) {
                    put8(game, target + offset, static_cast<u8>(u8_at(game, source + offset)));
                }
            }
            source += kRecordBytes;
            target += kRecordBytes;
        } while (source != last);
    }
}

GT_FUNCTION(0x08C4A9ECu, func_08C4A9EC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD79C8u);
    return 0x08CD79C8u;
}

GT_FUNCTION(0x08C4A9FCu, func_08C4A9FC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD79C8u);
    func_08B64654(game, self);
}

// Deleting destructor of a container of lists: empties each list with its own routine, frees its storage and
// finally the object. `self` is in a1.
GT_FUNCTION(0x08C4AA0Cu, func_08C4AA0C, Void, (Game &game, u32, u32 self)) {
    Frame frame(game, 0x20u);
    if (self == 0u) return;
    const auto release = [&](u32 field) {
        const u32 storage = word(game, field);
        if (storage != 0u) gt_libc_free(game, storage);
    };
    const auto erase = [&](u32 routine, u32 field, u32 slot) {
        const u32 begin = word(game, field);
        const u32 end = word(game, field + 4u);
        call_address(game, routine, {begin, end, frame.at(slot)});
        release(field);
    };
    // A small header (self-linking halfwords and a count) reset before its list is torn down.
    const auto reset = [&](u32 header) {
        put(game, header + 4u, 0u);
        put16(game, header + 2u, 0xFFFFu);
        put16(game, header, 0xFFFFu);
    };
    const auto clear = [&](u32 unlink, u32 destroy, u32 field, u32 slot) {
        const u32 begin = word(game, field);
        const u32 end = word(game, field + 4u);
        call_address(game, unlink, {field, begin, end});
        erase(destroy, field, slot);
    };
    erase(0x08C499B0u, self + 0xECu, 0xAu);
    erase(0x08C498D4u, self + 0xE0u, 0x9u);
    erase(0x08C498C4u, self + 0xD4u, 0x8u);
    erase(0x08C498B4u, self + 0xC8u, 0x7u);
    erase(0x08BBB838u, self + 0xA8u, 0x6u);
    reset(self + 0x88u);
    clear(0x08C49D08u, 0x08C49F14u, self + 0x7Cu, 0x5u);
    reset(self + 0x6Cu);
    clear(0x08C49C28u, 0x08C49E40u, self + 0x60u, 0x4u);
    reset(self + 0x50u);
    clear(0x08C49B00u, 0x08C49EB8u, self + 0x44u, 0x3u);
    erase(0x08C499ECu, self + 0x38u, 0x2u);
    erase(0x08C499B0u, self + 0x2Cu, 0x1u);
    put16(game, self + 0xEu, 0xFFFFu);
    put(game, self + 0x10u, 0u);
    const u32 begin = word(game, self);
    const u32 end = word(game, self + 4u);
    put16(game, self + 0xCu, 0xFFFFu);
    func_08C49A28(game, self, begin, end);
    erase(0x08C49F64u, self, 0x0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C4AC68u, func_08C4AC68, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C4AC70u, func_08C4AC70, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C4AC84u, func_08C4AC84, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C4AC98u, func_08C4AC98, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C4ACACu, func_08C4ACAC, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C4ACC0u, func_08C4ACC0, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C4ACC8u, func_08C4ACC8, Word, (Game &, u32 first)) {
    return first;
}

// func_08C4ACD0(v, s): v x= *s (three floats; *s is read again after each store, as the asm does).
GT_FUNCTION(0x08C4ACD0u, func_08C4ACD0, Void, (Game &game, u32 v, u32 s)) {
    float kept_f0 = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, s);
    kept_f0 = float_at(game, v);
    kept_f2 = float_at(game, v + 4u);
    kept_f3 = float_at(game, v + 8u);
    kept_f0 = hot::psp_mul(kept_f0, kept_f1);
    put_float(game, v, kept_f0);
    kept_f1 = float_at(game, s);
    kept_f2 = hot::psp_mul(kept_f2, kept_f1);
    put_float(game, v + 4u, kept_f2);
    kept_f0 = float_at(game, s);
    kept_f3 = hot::psp_mul(kept_f3, kept_f0);
    put_float(game, v + 8u, kept_f3);
}

// 0x08C4AD04 (a0 = source, a1 = end, a2 = destination): copies records of 0x70 bytes from [a0, a1) to a2 and answers the end of
// the destination. A null destination skips its first record (the asm tests the destination at the loop head only once) and
// writes from 0x70 on; v0 = a2 + records * 0x70.
GT_FUNCTION(0x08C4AD04u, func_08C4AD04, Void, (Game &game, u32 source, u32 end, u32 destination)) {
    if (source == end) {
        return;
    }
    for (;;) {
        const u32 source_end = source + 0x70u;
        if (destination != 0u) {
            for (u32 offset = 0u; offset < 0x70u; offset += 0x10u) {
                const u32 w0 = word(game, source + offset);
                const u32 w1 = word(game, source + offset + 4u);
                const u32 w2 = word(game, source + offset + 8u);
                const u32 w3 = word(game, source + offset + 0xCu);
                put(game, destination + offset, w0);
                put(game, destination + offset + 4u, w1);
                put(game, destination + offset + 8u, w2);
                put(game, destination + offset + 0xCu, w3);
            }
        }
        destination += 0x70u;
        source = source_end;
        if (end == source_end) break;
    }
}

// Copies 4-byte records (two halfwords) from [a0, a1) to a2, advancing the destination even when a2 is null; v0 = the end destination.
GT_FUNCTION(0x08C4AD60u, func_08C4AD60, Void, (Game &game, u32 src, u32 end, u32 dst)) {
    while (src != end) {
        if (dst != 0u) {
            put16(game, dst, u16_at(game, src));
            put16(game, dst + 2u, u16_at(game, src + 2u));
        }
        src += 4u;
        dst += 4u;
    }
}

// Fills the 0x18-byte records from a0 up to a1 (exclusive) with the six words at a2 (the same block in every record).
// Does nothing when a0 == a1. v1 = the block's first word, v0 = its last (sixth) word, as last read.
GT_FUNCTION(0x08C4AF5Cu, func_08C4AF5C, Void, (Game &game, u32 a0, u32 end, u32 block)) {
    if (end == a0) return;
    u32 record = a0;
    do {
        const u32 first = word(game, block);
        const u32 second = word(game, block + 4u);
        const u32 third = word(game, block + 8u);
        const u32 fourth = word(game, block + 0xCu);
        const u32 fifth = word(game, block + 0x10u);
        const u32 sixth = word(game, block + 0x14u);
        put(game, record, first);
        put(game, record + 4u, second);
        put(game, record + 8u, third);
        put(game, record + 0xCu, fourth);
        put(game, record + 0x10u, fifth);
        put(game, record + 0x14u, sixth);
        record += 0x18u;
    } while (record != end);
}

GT_FUNCTION(0x08C4AFB4u, func_08C4AFB4, Void, (Game &game, u32 src, u32 end, u32 dst)) {
    if (src != end) {
        do {
            const u32 next = src + 0x18u;
            if (dst != 0u) {
                const u32 w0 = word(game, src);
                const u32 w1 = word(game, src + 4u);
                const u32 w2 = word(game, src + 8u);
                const u32 w3 = word(game, src + 0xCu);
                const u32 w4 = word(game, src + 0x10u);
                const u32 w5 = word(game, src + 0x14u);
                put(game, dst, w0);
                put(game, dst + 4u, w1);
                put(game, dst + 8u, w2);
                put(game, dst + 0xCu, w3);
                put(game, dst + 0x10u, w4);
                put(game, dst + 0x14u, w5);
            }
            src = next;
            dst += 0x18u;
        } while (src != end);
    }
}

GT_FUNCTION(0x08C4B014u, func_08C4B014, Void, (Game &game, u32 dest, u32 end, u32 source)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    while (dest != end) {
        answer = u16_at(game, source);
        kept_v1 = u16_at(game, source + 2u);
        put16(game, dest, answer);
        put16(game, dest + 2u, kept_v1);
        dest += 4u;
    }
}

GT_FUNCTION(0x08C4B164u, func_08C4B164, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C4B274u, func_08C4B274, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x70u;
}

// 0x08C4B284 (a0 = container with its end pointer at +4, a1 = destination, a2 = source): copies the range
// [a2, word(a0+4)) in 112-byte elements (each in 7 chunks of four words), appends through 0x08C4B274 and shrinks the
// container's size by the copied byte count with the low four bits cleared. v0 = a1, v1 = the new size.
GT_FUNCTION(0x08C4B284u, func_08C4B284, Void, (Game &game, u32 self, u32 destination, u32 source)) {
    Frame frame(game, 0x20u);
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((word(game, self + 4u) - source)) >> 4) * 0xB6DB6DB7u);
    u32 out = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i < count; ++i) {
            for (u32 offset = 0; offset < 0x70u; offset += 16u) {
                const u32 first = word(game, from + offset);
                const u32 second = word(game, from + offset + 4u);
                const u32 third = word(game, from + offset + 8u);
                const u32 fourth = word(game, from + offset + 0xCu);
                put(game, out + offset, first);
                put(game, out + offset + 4u, second);
                put(game, out + offset + 8u, third);
                put(game, out + offset + 0xCu, fourth);
            }
            from += 0x70u;
            out += 0x70u;
        }
    }
    func_08C4B274(game, out, word(game, self + 4u));
    const u32 size = word(game, self + 4u);
    const u32 new_size = size - ((source - destination) & ~15u);
    put(game, self + 4u, new_size);
}

GT_FUNCTION(0x08C4B42Cu, func_08C4B42C, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x18u;
}

// 0x08C4B43C (a0 = container with its end at +4, a1 = destination, a2 = source): copies the whole range
// [a2, word(a0+4)) in 0x18-byte records onto the destination, appends it through func_08C4B42C and shrinks the
// container's size by the copied byte count with the low three bits cleared. v0 = a1.
GT_FUNCTION(0x08C4B43Cu, func_08C4B43C, Void, (Game &game, u32 self, u32 destination, u32 source)) {
    Frame frame(game, 0x20u);
    // The record count is the low word of ((end - source) >> 3) times 0xAAAAAAAB, the modular inverse of 3 (0x18 is
    // 8 * 3); the asm keeps the low `mult` word, never a high word or a shift of it.
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((word(game, self + 4u) - source)) >> 3) * 0xAAAAAAABu);
    u32 out = destination;
    if (count > 0) {
        u32 in = source;
        // `bne $t3, $t2`: the counter runs 0 .. count-1, one 0x18-byte record per trip. The asm loads all six words
        // of a record (v0, v1, a0..a3) before it stores any of them, so a destination that overlaps the source
        // copies the values the record had at the start of the trip.
        for (s32 done = 0; done != count; ++done) {
            const u32 record0 = word(game, in);
            const u32 record1 = word(game, in + 4u);
            const u32 record2 = word(game, in + 8u);
            const u32 record3 = word(game, in + 0xCu);
            const u32 record4 = word(game, in + 0x10u);
            const u32 record5 = word(game, in + 0x14u);
            put(game, out, record0);
            put(game, out + 4u, record1);
            put(game, out + 8u, record2);
            put(game, out + 0xCu, record3);
            put(game, out + 0x10u, record4);
            put(game, out + 0x14u, record5);
            in += 0x18u;
            out += 0x18u;
        }
    }
    // The end is read again for the call (the copy may have written it), then once more after the call; the size
    // drops by the copied byte count with the low three bits cleared (`ins $v0, $zero, 0, 3`).
    func_08C4B42C(game, out, word(game, self + 4u));
    const u32 end = word(game, self + 4u);
    const u32 shrunk = end - ((source - destination) & ~7u);
    put(game, self + 4u, shrunk);
    ;  // the asm leaves the new size in v1
}

// func_08C4B50C(dest, count, source): `count` times (a non-null dest) copies the six words at source to dest (all read first), dest advancing by 0x18.
// v0 = the first word read last (untouched when nothing was copied).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): count 0 (returns at once), a null dest (skipped, the counter and dest still advance in the delay slots; the routes always pass a set dest).
GT_FUNCTION(0x08C4B50Cu, func_08C4B50C, Void, (Game &game, u32 p, u32 count, u32 source)) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (p != 0u) {
            u32 w[6];
            for (unsigned i = 0; i < 6u; ++i) w[i] = word(game, source + 4u * i);
            for (unsigned i = 0; i < 6u; ++i) put(game, p + 4u * i, w[i]);
        }
        p += 0x18u;
    } while (count != done);
}

// 0x08C4B568 (a0 = first record, a1 = end, a2 = destination or 0): copies records of 0x18 bytes from [a0, a1) to a2 (a null
// destination skips the copy of its first record) and answers the end of the destination.
GT_FUNCTION(0x08C4B568u, func_08C4B568, Word, (Game &game, u32 source, u32 end, u32 destination)) {
    if (source != end) {
        for (;;) {
            const u32 next = source + 0x18u;
            if (destination != 0u) {
                const u32 w0 = word(game, source);
                const u32 w1 = word(game, source + 4u);
                const u32 w2 = word(game, source + 8u);
                const u32 w3 = word(game, source + 0xCu);
                const u32 w4 = word(game, source + 0x10u);
                const u32 w5 = word(game, source + 0x14u);
                put(game, destination, w0);
                put(game, destination + 4u, w1);
                put(game, destination + 8u, w2);
                put(game, destination + 0xCu, w3);
                put(game, destination + 0x10u, w4);
                put(game, destination + 0x14u, w5);
            }
            source = next;
            destination += 0x18u;
            if (end == next) break;
        }
    }
    return destination;
}

// 0x08C4B5C8 (a0 = this, a1 = a 3-float vector, a2 = a 3x3 matrix): the matrix times the vector, row after row
// (`v0 * m[r0] + v1 * m[r1] + v2 * m[r2]`, the first product added to zero), stored into this. The original has two copies
// because this may be the matrix itself: when it is, every element is read before the stores and v0/v1 end as the first
// and third results; otherwise each row is stored before the next row is read and v0/v1 keep the entry values.
GT_FUNCTION(0x08C4B5C8u, func_08C4B5C8, Void, (Game &game, u32 self, u32 vector, u32 matrix)) {
    Frame frame(game, 0x30u);
    const float x = float_at(game, vector);
    const float y = float_at(game, vector + 4u);
    const float z = float_at(game, vector + 8u);
    if (self == matrix) {
        float elements[9];
        for (unsigned index = 0u; index < 9u; ++index) elements[index] = float_at(game, matrix + index * 4u);
        float result[3];
        for (unsigned row = 0u; row < 3u; ++row) {
            float value = hot::psp_mul(x, elements[row * 3u]) + 0.0f;
            value = value + hot::psp_mul(y, elements[row * 3u + 1u]);
            result[row] = value + hot::psp_mul(z, elements[row * 3u + 2u]);
        }
        put_float(game, self, result[0]);
        put_float(game, self + 4u, result[1]);
        put_float(game, self + 8u, result[2]);
        return;
    }
    for (unsigned row = 0u; row < 3u; ++row) {
        const float a = float_at(game, matrix + row * 0xCu);
        const float b = float_at(game, matrix + row * 0xCu + 4u);
        const float c = float_at(game, matrix + row * 0xCu + 8u);
        const float px = float_at(game, vector);
        const float py = float_at(game, vector + 4u);
        const float pz = float_at(game, vector + 8u);
        float value = hot::psp_mul(px, a) + 0.0f;
        value = value + hot::psp_mul(py, b);
        value = value + hot::psp_mul(pz, c);
        put_float(game, self + row * 4u, value);
    }
}

// func_08C4BD80(vector, position, count, value): the libstdc++ vector<24-byte element>::insert(position, count, value). Nothing
// when count == 0. The value (6 words) is copied to frame +0xC first. With room (capacity +8 - end +4, in elements): the elements
// after the position are moved up by count (func_08C4AD94 for the tail copy, a backward word-by-word copy for the middle,
// func_08C4AF5C fills) or, when fewer than count follow, func_08C4AEAC / func_08C4AFB4 / func_08C4AF5C. Full: a block of size
// + max(size, count) elements (func_08B5ADDC(0x08CB4AFC) beyond the maximum 0x0AAAAAAA; func_08B35DA0 allocates) receives
// the front (func_08C4B568), the new elements (func_08C4B50C) and the back (func_08C4B568); the old range is destroyed
// (func_08C498C4), the old block freed (func_08B35254) and begin / end / capacity updated.
GT_FUNCTION(0x08C4BD80u, func_08C4BD80, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    Frame frame(game, 0x70u);
    put(game, frame.at(0x30u), count);
    if (count == 0u) return;
    u32 end = word(game, vector + 4u);
    const u32 room = (static_cast<u32>(signed_of((word(game, vector + 8u) - end)) >> 3) * 0xAAAAAAABu);
    if (!(room < count)) {
        const u32 before = static_cast<u32>(signed_of(end - position) >> 3);
        const u32 after = before * 0xAAAAAAABu;
        const u32 copy = frame.at(0xCu);
        for (u32 index = 0u; index < 6u; ++index) put(game, copy + index * 4u, word(game, value + index * 4u));
        if (count < after) {
            const u32 bytes = count * 24u;
            func_08C4AD94(game, end - bytes, end, end);
            const u32 source_end = end - bytes;
            const u32 middle = (static_cast<u32>(signed_of((source_end - position)) >> 3) * 0xAAAAAAABu);
            put(game, vector + 4u, word(game, vector + 4u) + bytes);
            u32 source = source_end;
            u32 destination = end;
            for (u32 index = 0u; signed_of(middle) > 0 && index != middle; ++index) {
                source -= 24u;
                destination -= 24u;
                u32 words[6];
                for (u32 k = 0u; k < 6u; ++k) words[k] = word(game, source + k * 4u);
                for (u32 k = 0u; k < 6u; ++k) put(game, destination + k * 4u, words[k]);
            }
            func_08C4AF5C(game, position, position + count * 24u, copy);
            return;
        }
        func_08C4AEAC(game, end, count - after, copy);
        const u32 new_end = word(game, vector + 4u) + (count - after) * 24u;
        put(game, vector + 4u, new_end);
        func_08C4AFB4(game, position, end, new_end);
        put(game, vector + 4u, word(game, vector + 4u) + (before << 3));
        func_08C4AF5C(game, position, end, copy);
        return;
    }
    const u32 begin = word(game, vector);
    const u32 size = (static_cast<u32>(signed_of((end - begin)) >> 3) * 0xAAAAAAABu);
    put(game, frame.at(8u), size);
    if (0x0AAAAAAAu - size < count) func_08B5ADDC(game, 0x08CB4AFCu);
    const u32 grow = size < count ? count : size;
    const u32 total = size + grow;
    u32 block = 0u;
    u32 bytes = 0xFFFFFFF0u;
    if (!(total < size)) {
        bytes = 0u;
        if (total != 0u) bytes = total * 24u;
    }
    if (total < size || total != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
    const u32 front = func_08C4B568(game, word(game, vector), position, block);
    func_08C4B50C(game, front, count, value);
    const u32 back = func_08C4B568(game, position, word(game, vector + 4u), front + count * 24u);
    func_08C498C4(game, word(game, vector), word(game, vector + 4u));
    const u32 old_block = word(game, vector);
    if (old_block != 0u) gt_libc_free(game, old_block);
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, back);
    put(game, vector, block);
}

} // namespace gt::game
