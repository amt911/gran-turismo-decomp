// Functions from 08C48000 on, in address order.
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// erase_record_list_node(out, cache, source): cache[4] is decremented; source[8] is an entry whose halfword +0xE8 (signed) is `index`, source[0xC] a second object. A second object gets the index too (halfword +0xE8) and,
// for index == -1, cache[2] (halfword) = ((object - *cache[8]) >> 4) * 0xEEEEEEEF; without one the cache's halfword 0 takes the index and, for -1, halfword 2 too. out = { +4 = source[4], +8 = the
// element address *cache[8] + index * 0xF0 (0 for a negative index), +0xC = the second object }. v0 = out.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): index != -1 on every compared case: the element address (index * 0xF0, `bltz` not taken) is never computed (the answer's +8 is always 0), and the `bne` of the second-object case that skips the `(object - base) >> 4` fixup is not taken either.
GT_FUNCTION(0x08C48120u, erase_record_list_node, Void, (Game &game, Ptr<Object_08C48120> out, Ptr<Object_08C48120_1> cache, Ptr<Object_08C48120_2> source)) {
    const Ptr<Object_08C48120_entry> entry = source->entry;
    const u32 counter = cache->count;
    const Ptr<Object_08C48120_second> second = source->fC;
    const s32 index = static_cast<s16>(entry->fE8);
    cache->count = counter - 1u;
    if (second != 0u) {
        second->index = static_cast<u16>(index);
        if (index == -1) {
            const u32 base = cache->table->record_base;
            const u32 quotient = static_cast<u32>(signed_of(second - base) >> 4);
            cache->position = static_cast<u16>(quotient * 0xEEEEEEEFu);
        }
    } else {
        cache->index = static_cast<u16>(index);
        if (index == -1) cache->position = static_cast<u16>(index);
    }
    u32 element = 0u;
    if (index >= 0) element = cache->table->record_base + (static_cast<u32>(index) << 8) - (static_cast<u32>(index) << 4);
    const u32 kept = source->kept;
    out->fC = second;
    out->kept = kept;
    out->element = element;
}

// 0x08C481C8 (a0 = first record, a1 = end pointer, a2 = destination): copies the 0xF0-byte records from a0 up to (not
// including) a1 into a2, both walking by 0xF0. A null destination skips the record it lands on — the test is made every
// iteration, so a walk that starts null copies from the second record to 0xF0. v0 = the destination after the last
// record, i.e. a2 itself when a1 == a0.
GT_FUNCTION(0x08C481C8u, copy_240_byte_record_range, Word, (Game &game, u32 source, Ptr<Object_08C46E38_1> end, Ptr<Object_08AFD524> destination)) {
    if (end == source) {
        return destination;
    }
    do {
        if (destination != 0u) {
            for (u32 offset = 0u; offset < 0xF0u; offset += 4u) put(game, destination + offset, word(game, source + offset));
        }
        source += 0xF0u;
        ++destination;
    } while (end != source);
    return destination;
}

// --- 0x08C48CDC ---------------------------------------------------------------------------------------------------
// (self = a0, first = a1, second = a2): the iterator records *first (frame + 0x10: its words at +0, +4, +8, +0xC) and
// *second (frame + 0: the same) are copied to the frame and nothing else happens when first[2] equals second[2]. With
// self + 0xC set, its entry's index ((first[2] - word(word(self + 4))) >> 4 times 0xEEEEEEEF, truncated to a halfword)
// goes to forward_with_short_argument(self + 0xC, index, self, second[1]). forward_variadic_call(first[2], frame + 0x10, first[2]) then
// answers a slot whose sign-extended halfword times 0xF0, added to word(first[4]), is the next position (zero when the
// halfword is negative); the loop repeats while that position is not second[2], each round calling
// forward_with_short_argument(previous position, its index, self, it) and forward_variadic_call(it, frame + 0x10, it) and keeping the position
// in frame +0x18 / +0x1C. At the end forward_with_short_argument(position, the index of self's word +8, self, position) runs.
// v0 = its answer, or word(first) on the early exit.
GT_FUNCTION(0x08C48CDCu, func_08C48CDC, Void, (Game &game, Ptr<Object_08C48CDC> self, Ptr<Object_08C48CDC_1> first, Ptr<Object_08C48CDC_2> second)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const u32 first_a = first->f0;
    const u32 first_b = first->f4;
    const Ptr<Object_08C46DA4> first_c = first->f8;
    const u32 first_d = first->fC;
    const u32 second_a = second->f0;
    const u32 second_b = second->f4;
    const u32 second_c = second->f8;
    const Ptr<Object_08C46DA4> second_d = second->fC;
    put(game, frame.at(0x10u), first_a);
    put(game, frame.at(0x14u), first_b);
    put(game, frame.at(0x1Cu), first_d);
    local_0 = second_a;
    local_4 = second_b;
    local_C = second_d;
    put(game, frame.at(0x18u), first_c);
    local_8 = second_c;
    const auto base_of = [&](u32 node) -> u32 {
        const u32 base = self->f4->f0;
        return static_cast<u32>(static_cast<s32>(static_cast<s16>((((node - base) >> 4) * 0xEEEEEEEFu))));
    };
    const auto index_of = [&](Ptr<Object_08C46DA4> node) -> u32 { return node == 0u ? 0xFFFFFFFFu : base_of(node); };
    if (first_c == second_c) {
        return;
    }
    // v0 at every call and on exit follows the original: the callee chain hands back what it does not write.
    const auto offset_left = [&](s32 offset) -> u32 {
        return offset < 0 ? static_cast<u32>(offset) : word(game, frame.at(0x14u));
    };
    Ptr<Object_08C46DA4> node = first_c;
    if (self->member_slot != 0u) {
        forward_with_short_argument(game, self->member_slot, index_of(first_c), self, second_b);
    }
    const Ptr<Object_08AFD524> current = word(game, frame.at(0x18u));  // read again after the call above
    put(game, frame.at(0x1Cu), current);  // the step call's delay slot
    const u32 step = forward_variadic_call(game, current, frame.at(0x10u), first_c);
    const s32 first_offset = static_cast<s16>(static_cast<u16>(step));
    Ptr<Object_08C46DA4> following = 0u;
    if (first_offset >= 0) {
        const Ptr<Object_08C46DA4> base = word(game, word(game, frame.at(0x14u)));
        following = base + static_cast<u32>(first_offset) * 0xF0u;
    }
    put(game, frame.at(0x18u), following);
    u32 left = offset_left(first_offset);
    if (following != second_c) {
        Ptr<Object_08C46DA4> previous = first_c;
        node = following;
        for (;;) {
            forward_with_short_argument(game, previous, index_of(node), self, node);
            const Ptr<Object_08AFD524> position = word(game, frame.at(0x18u));
            put(game, frame.at(0x1Cu), position);  // the lookup call's delay slot
            const u32 answer = forward_variadic_call(game, position, frame.at(0x10u), node);
            const s32 offset = static_cast<s16>(static_cast<u16>(answer));
            Ptr<Object_08C46DA4> next = 0u;
            if (offset >= 0) {
                const Ptr<Object_08C46DA4> base = word(game, word(game, frame.at(0x14u)));
                next = base + static_cast<u32>(offset) * 0xF0u;
            }
            put(game, frame.at(0x18u), next);
            left = offset_left(offset);
            if (next == second_c) break;
            previous = node;
            node = next;
        }
    }
    const u32 end_index = self->index == 0u ? 0xFFFFFFFFu : base_of(self->index);
    forward_with_short_argument(game, node, end_index, self, node);
}

// --- 0x08C48FC4: inserts the halfword index inserted_index into the sorted run that ends at a0, comparing against the floats at
// +0x98 of the records *(object) (a count, times four) in the table *(object + 4) index by record index. The run is walked
// backwards from a0 - 2, shifting a neighbour up while the new element's float is below it. v0 = the last
// neighbour's record address (table + neighbour * 0xF0 + count * 4), as the original leaves it.
GT_FUNCTION(0x08C48FC4u, insert_index_sorted_by_key, Void, (Game &game, Ptr<u16> end, u32 inserted_index, Ptr<Object_08C48FC4_2> object)) {
    const u32 index = static_cast<u32>(static_cast<s32>(static_cast<s16>((inserted_index))));
    const u32 count_offset = object->f0 << 2u;
    const Ptr<Object_08C48FC4_table_base> table_base = object->f4;
    const u32 new_offset = (index << 8u) - (index << 4u);  // the asm's `sll 8` / `sll 4` difference
    Ptr<u16> hole = end;
    u32 position = end - 2u;
    for (;;) {
        const u32 neighbour = static_cast<u32>(static_cast<s32>(static_cast<s16>((*Ptr<u16>{position}))));
        const u32 table = table_base->table;  // reloaded every pass, as the original does
        const Ptr<Object_08C48FC4_theirs_at_> theirs_at = table + ((neighbour << 8u) - (neighbour << 4u)) + count_offset;
        const Ptr<Object_08C48FC4_ours_at_> ours_at = table + new_offset + count_offset;
        const float theirs = theirs_at->key;
        const float ours = ours_at->key;
        *hole = static_cast<u16>(neighbour);  // the branch's delay slot
        if (!(ours < theirs)) break;
        hole = position;
        position -= 2u;
    }
    *hole = static_cast<u16>(index);  // the jr's delay slot
}

// 0x08C491E4 (a0 = the low end of a range of s16 indices, a1 = the high end, raw_pivot_index = the pivot index as an s16,
// a3 = a descriptor whose word +0 is a fixed byte offset and whose word +4 holds the record table at its word 0):
// one partition step of a sort over 0xF0-byte records keyed by the float at +0x98. The low index advances while
// its key is below the pivot's and the high one steps back while the pivot's is below its key; when they cross the
// answer is the low end, else the two indices are swapped and the walk repeats (the pivot key and its address stay
// in registers; the table pointer is re-read after the stores). No frame: a leaf.
GT_FUNCTION(0x08C491E4u, partition_indices_by_key, Word, (Game &game, Ptr<u16> begin, u32 high, u32 raw_pivot_index, Ptr<Object_08C491E4_3> descriptor)) {
    const s32 pivot_index = static_cast<s16>(static_cast<u16>(raw_pivot_index));
    const Ptr<Object_08C491E4_table_holder> table_holder = descriptor->table_holder;
    const u32 fixed = descriptor->f0 << 2;
    u32 table = table_holder->table;
    const float pivot = float_at(game, table + static_cast<u32>(pivot_index) * 240u + fixed + 0x98u);
    Ptr<u16> low = begin;
    for (;;) {
        u32 index;
        for (;;) {
            index = static_cast<u32>(s16(*low));
            if (!(float_at(game, table + index * 240u + fixed + 0x98u) < pivot)) break;
            ++low;
        }
        u32 other;
        for (;;) {
            high -= 2u;
            other = *Ptr<u16>{high};
            const s32 other_index = static_cast<s16>(static_cast<u16>(other));
            if (!(pivot < float_at(game, table + static_cast<u32>(other_index) * 240u + fixed + 0x98u))) break;
        }
        if (low >= high) {
            return low;
        }
        *low = static_cast<u16>(other);
        ++low;
        *Ptr<u16>{high} = static_cast<u16>(index);
        table = table_holder->table;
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
GT_FUNCTION(0x08C496A4u, introsort_indices_by_column, Void, (Game &game, Ptr<u16> first, Ptr<u16> last, u32 depth, Ptr<Object_08C496A4_3> comp)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08C496A4_object> object = comp->f4;
    const u32 field = comp->column;
    put(game, frame.at(4u), object);
    put(game, frame.at(0u), field);
    u32 count = static_cast<u32>(signed_of(last - first) >> 1);
    if (signed_of(count) < 0x11) return;
    const u32 key_offset = field << 2u;
    u32 remaining = depth;
    for (u32 round = 0u;; ++round) {
        if (depth == round) {
            partial_sort_indices_by_column(game, first, pointer_cast<s16>(last), last, frame.at(0u));
            return;
        }
        const Ptr<u16> mid = first + ((count + (count >> 31u)) & ~1u);
        const u32 base = object->base;
        const auto key = [&](Ptr<u16> at) {
            const u32 index = static_cast<u32>(static_cast<s32>(static_cast<s16>(*at)));
            return float_at(game, base + index * 240u + key_offset + 0x98u);
        };
        const float middle = key(mid);
        const float head = key(first);
        --remaining;
        const Ptr<u16> tail = last - 2u;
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
        const u32 pivot = static_cast<u32>(static_cast<s32>(static_cast<s16>(*Ptr<u16>{pick})));
        const Ptr<u16> split = partition_indices_by_key(game, first, last, pivot, frame.at(0u));
        introsort_indices_by_column(game, split, last, remaining, frame.at(0u));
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

GT_FUNCTION(0x08C498C4u, func_08C498C4, Void, (Game &, Ptr<Object_08C498C4> cursor, Ptr<Object_08C498C4_1> last)) {
    while (cursor != last) ++cursor;
}

GT_FUNCTION(0x08C498D4u, func_08C498D4, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C498E4u, func_08C498E4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD79C8;
    return methods_08CD79C8;
}

GT_FUNCTION(0x08C498F4u, func_08C498F4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD79C8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C49930u, erase_halfword_range_2, Void, (Game &game, Ptr<Object_089AFA10_2> self, Ptr<u8> start, Ptr<u8> end)) {
    GT_FRAME(0x30u);
    const u32 masked = (end - start) & ~((1u << 1u) - 1u);
    const u32 tail = self->end - end;
    gt_libc_memmove(game, start, end, tail);
    func_08C46F94(game, tail + start, self->end);
    self->end = self->end - masked;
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
GT_FUNCTION(0x08C49A28u, copy_240_byte_records_and_shrink, Void, (Game &game, Ptr<Object_08AFD994_1> self, Ptr<Object_08AFD524> destination, Ptr<Object_08C46E38_1> source)) {
    GT_FRAME(0x20u);
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(self->record_array.end - source) >> 4) * 0xEEEEEEEFu);
    Ptr<Object_08AFD524> out = destination;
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
            ++out;
        }
    }
    func_08C47014(game, out, pointer_cast<Object_08C46E38_1>(self->record_array.end));
    self->record_array.end = self->record_array.end - ((source - destination) & ~15u);
}

// 0x08C49C28 (a0 = container, a1 = destination, a2 = source): copies `count` 0x54-byte records from a2 to a1 with
// count = (*(a0+4) - a2) / 0x54, then releases the tail with 0x08C47024; v0 = a1.
GT_FUNCTION(0x08C49C28u, erase_large_record_range, Void, (Game &game, Ptr<Object_089AFA10_2> container, Ptr<Object_08C49C28_1> destination, Ptr<Object_08C46E38_1> source)) {
    GT_FRAME(0x20u);
    const s32 difference = static_cast<s32>(container->end - source);
    const s32 count = static_cast<s32>(static_cast<u32>(difference >> 2) * 0x3CF3CF3Du);
    Ptr<Object_08C49C28_1> out = destination;
    if (count > 0) {
        Ptr<Object_08C46E38_1> in = source;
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
            ++in;
            ++out;
        } while (index != count);
    }
    const Ptr<Object_08C46F94_1> end = container->end;
    func_08C47024(game, pointer_cast<Object_08B014BC_1>(out), end);
    const u32 delta = (source - destination) & ~3u;
    container->end = container->end - delta;
}

// 0x08C49D08 (a0 = a vector of 6-byte records with its end word at +4, a1 = destination, a2 = source): the record count is
// ((end - source) >> 1) * 0xAAAAAAAB (the asm's division by 6); each record's three halfwords are copied down;
// 0x08C470A4(cursor, word +4, sp) builds the range and the end word shrinks by (source - destination) rounded down to 2;
// v0 = the destination.
GT_FUNCTION(0x08C49D08u, erase_six_byte_range, Void, (Game &game, Ptr<Object_089AFA10_2> self, Ptr<Object_08C470A4> destination, u32 source)) {
    GT_FRAME(0x20u);
    const u32 halved = static_cast<u32>(static_cast<s32>(self->end - source) >> 1);
    const s32 count = static_cast<s32>(halved * 0xAAAAAAABu);
    Ptr<Object_08C470A4> at = destination;
    u32 from = source;
    if (count > 0) {
        for (s32 i = 0; i < count; ++i) {
            for (u32 w = 0u; w < 6u; w += 2u) put16(game, at + w, u16_at(game, from + w));
            ++at;
            from += 6u;
        }
    }
    func_08C470A4(game, at, self->end);
    self->end = self->end - ((source - destination) & ~1u);
}

GT_FUNCTION(0x08C49DC0u, erase_byte_range_by_memmove, Void, (Game &game, Ptr<Object_089AFA10_2> self, Ptr<u8> start, Ptr<u8> end)) {
    GT_FRAME(0x30u);
    const u32 masked = (end - start) & ~((1u << 2u) - 1u);
    const u32 tail = self->end - end;
    gt_libc_memmove(game, start, end, tail);
    func_08C46FD4(game, tail + start, self->end);
    self->end = self->end - masked;
}

GT_FUNCTION(0x08C49E40u, func_08C49E40, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x54u;
}

GT_FUNCTION(0x08C49EB8u, func_08C49EB8, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x8u;
}

// Same copy as copy_eight_byte_records_2 (records from value up to a1 into a2, skipped while the destination is null); v0 = the destination after the last record.
GT_FUNCTION(0x08C49EC8u, uninitialized_copy_eight_byte_records, Void, (Game &game, Ptr<Object_08C49EC8> value, u32 end, Ptr<Object_08C49EC8_2> destination)) {
    for (Ptr<Object_08C49EC8> source = value; source != end; ++source) {
        if (destination != 0u) {
            const u16 h0 = source->f0;
            const u16 h1 = source->f2;
            const u16 h2 = source->f4;
            const u16 h3 = source->f6;
            destination->f0 = h0;
            destination->f2 = h1;
            destination->f4 = h2;
            destination->f6 = h3;
        }
        ++destination;
    }
}

GT_FUNCTION(0x08C49F14u, func_08C49F14, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x6u;
}

GT_FUNCTION(0x08C49F64u, func_08C49F64, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0xF0u;
}

GT_FUNCTION(0x08C49F74u, uninitialized_copy_240_byte_records, Void, (Game &game, Ptr<u8> source, u32 last, Ptr<u8> target)) {
    constexpr u32 kRecordBytes = 0xF0u;
    if (source != last) {
        do {
            if (target != 0u) {
                for (u32 offset = 0u; offset < kRecordBytes; ++offset) {
                    target[offset] = static_cast<u8>(source[offset]);
                }
            }
            source += kRecordBytes;
            target += kRecordBytes;
        } while (source != last);
    }
}

GT_FUNCTION(0x08C4A9ECu, func_08C4A9EC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD79C8;
    return methods_08CD79C8;
}

GT_FUNCTION(0x08C4A9FCu, func_08C4A9FC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD79C8;
    operator_delete(game, self);
}

// Deleting destructor of a container of lists: empties each list with its own routine, frees its storage and
// finally the object. `self` is in a1.
GT_FUNCTION(0x08C4AA0Cu, Class_08CD79B0_destroy, Void, (Game &game, u32, Ptr<Object_08AFD994_1> self)) {
    GT_FRAME(0x20u);
    if (self == 0u) return;
    const auto release = [&](Ptr<Object_089AFA10_2> field) {
        const Ptr<Object_08B00E90_base> storage = pointer_cast<Object_08B00E90_base>(field->begin);
        if (storage != 0u) gt_libc_free(game, storage);
    };
    const auto erase = [&](u32 routine, Ptr<Object_089AFA10_2> field, u32 slot) {
        const Ptr<Object_08B00E90_base> begin = pointer_cast<Object_08B00E90_base>(field->begin);
        const Ptr<Object_08C46F94_1> end = field->end;
        call_address(game, routine, {begin, end, frame.at(slot)});
        release(field);
    };
    // A small header (self-linking halfwords and a count) reset before its list is torn down.
    const auto reset = [&](Ptr<Object_08C46CB0_1> header) {
        header->count = 0u;
        header->index = 0xFFFFu;
        header->next = 0xFFFFu;
    };
    const auto clear = [&](u32 unlink, u32 destroy, Ptr<Object_089AFA10_2> field, u32 slot) {
        const Ptr<Object_08B00E90_base> begin = pointer_cast<Object_08B00E90_base>(field->begin);
        const Ptr<Object_08C46F94_1> end = field->end;
        call_address(game, unlink, {field, begin, end});
        erase(destroy, field, slot);
    };
    erase(0x08C499B0u, self + 0xECu, 0xAu);
    erase(0x08C498D4u, self + 0xE0u, 0x9u);
    erase(0x08C498C4u, self + 0xD4u, 0x8u);
    erase(0x08C498B4u, address_of(self->constraints), 0x7u);
    erase(0x08BBB838u, self + 0xA8u, 0x6u);
    reset(self + 0x88u);
    clear(0x08C49D08u, 0x08C49F14u, self + 0x7Cu, 0x5u);
    reset(self + 0x6Cu);
    clear(0x08C49C28u, 0x08C49E40u, address_of(self->node_array), 0x4u);
    reset(self + 0x50u);
    clear(0x08C49B00u, 0x08C49EB8u, self + 0x44u, 0x3u);
    erase(0x08C499ECu, self + 0x38u, 0x2u);
    erase(0x08C499B0u, self + 0x2Cu, 0x1u);
    put16(game, self + 0xEu, 0xFFFFu);
    self->record_array.f10 = 0u;
    const Ptr<Object_08AFD524> begin = pointer_cast<Object_08AFD524>(self->record_array.begin);
    const Ptr<Object_08C46E38_1> end = pointer_cast<Object_08C46E38_1>(self->record_array.end);
    put16(game, self + 0xCu, 0xFFFFu);
    copy_240_byte_records_and_shrink(game, self, begin, end);
    erase(0x08C49F64u, address_of(self->record_array), 0x0u);
    operator_delete(game, self);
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

GT_FUNCTION(0x08C4ACC0u, func_08C4ACC0, Word, (Game &, Ptr<Object_08C4ACC0> first)) {
    return first;
}

GT_FUNCTION(0x08C4ACC8u, func_08C4ACC8, Word, (Game &, Ptr<Object_08C4ACC8> first)) {
    return first;
}

// scale_vector3_in_place(v, s): v x= *s (three floats; *s is read again after each store, as the asm does).
GT_FUNCTION(0x08C4ACD0u, scale_vector3_in_place, Void, (Game &game, Ptr<Object_08BAE2B0> v, Ptr<float> s)) {
    float factor = *s;
    float x_component = v->x;
    float y_component = v->y;
    float z_component = v->z;
    x_component = hot::psp_mul(x_component, factor);
    v->x = x_component;
    factor = *s;
    y_component = hot::psp_mul(y_component, factor);
    v->y = y_component;
    x_component = *s;
    z_component = hot::psp_mul(z_component, x_component);
    v->z = z_component;
}

// 0x08C4AD04 (a0 = source, a1 = end, a2 = destination): copies records of 0x70 bytes from [a0, a1) to a2 and answers the end of
// the destination. A null destination skips its first record (the asm tests the destination at the loop head only once) and
// writes from 0x70 on; v0 = a2 + records * 0x70.
GT_FUNCTION(0x08C4AD04u, copy_112_byte_records, Void, (Game &game, u32 source, u32 end, u32 destination)) {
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
GT_FUNCTION(0x08C4AD60u, copy_halfword_pairs_for_shift_up, Void, (Game &game, Ptr<Object_08C4AD60> src, Ptr<Object_08BF0C9C_1> end, Ptr<Object_08C4AD60_2> dst)) {
    while (src != end) {
        if (dst != 0u) {
            dst->f0 = src->f0;
            dst->f2 = src->f2;
        }
        ++src;
        ++dst;
    }
}

// Fills the 0x18-byte records from position up to a1 (exclusive) with the six words at a2 (the same block in every record).
// Does nothing when position == a1. v1 = the block's first word, v0 = its last (sixth) word, as last read.
GT_FUNCTION(0x08C4AF5Cu, fill_24_byte_record_range, Void, (Game &game, Ptr<Object_08C4AF5C> position, Ptr<Object_08C498C4_1> end, Ptr<Object_08C4AF5C_2> block)) {
    if (end == position) return;
    Ptr<Object_08C4AF5C> record = position;
    do {
        const u32 first = block->f0;
        const u32 second = block->f4;
        const u32 third = block->f8;
        const u32 fourth = block->fC;
        const u32 fifth = block->f10;
        const u32 sixth = block->f14;
        record->records[0u].f0[0u] = first;
        record->records[0u].f0[1u] = second;
        record->records[0u].f0[2u] = third;
        record->records[0u].f0[3u] = fourth;
        record->records[0u].f0[4u] = fifth;
        record->records[0u].f0[5u] = sixth;
        ++record;
    } while (record != end);
}

GT_FUNCTION(0x08C4AFB4u, copy_24_byte_records_2, Void, (Game &game, Ptr<Object_08C4AF5C> src, Ptr<Object_08C498C4_1> end, Ptr<Object_08C4AFB4_2> dst)) {
    if (src != end) {
        do {
            const Ptr<Object_08C4AF5C> next = src + 0x18u;
            if (dst != 0u) {
                const u32 w0 = src->records[0u].f0[0u];
                const u32 w1 = src->records[0u].f0[1u];
                const u32 w2 = src->records[0u].f0[2u];
                const u32 w3 = src->records[0u].f0[3u];
                const u32 w4 = src->records[0u].f0[4u];
                const u32 w5 = src->records[0u].f0[5u];
                dst->f0 = w0;
                dst->f4 = w1;
                dst->f8 = w2;
                dst->fC = w3;
                dst->f10 = w4;
                dst->f14 = w5;
            }
            src = next;
            ++dst;
        } while (src != end);
    }
}

GT_FUNCTION(0x08C4B014u, fill_halfword_pair_range, Void, (Game &game, Ptr<Object_08C4B014> dest, Ptr<Object_08BF0C9C_1> end, Ptr<Object_08C4B014_2> source)) {
    while (dest != end) {
        const u32 answer = source->answer;
        const u32 value = source->f2;
        dest->first_half = answer;
        dest->second_half = value;
        ++dest;
    }
}

GT_FUNCTION(0x08C4B164u, func_08C4B164, Void, (Game &, Ptr<Object_08C4B164> cursor, Ptr<Object_08C4B014> last)) {
    while (cursor != last) ++cursor;
}

GT_FUNCTION(0x08C4B274u, func_08C4B274, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x70u;
}

// 0x08C4B284 (a0 = container with its end pointer at +4, a1 = destination, a2 = source): copies the range
// [a2, word(a0+4)) in 112-byte elements (each in 7 chunks of four words), appends through 0x08C4B274 and shrinks the
// container's size by the copied byte count with the low four bits cleared. v0 = a1, v1 = the new size.
GT_FUNCTION(0x08C4B284u, erase_112_byte_records, Void, (Game &game, Ptr<Object_08B05DC4> self, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((self->end - source)) >> 4) * 0xB6DB6DB7u);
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
    func_08C4B274(game, out, self->end);
    const u32 size = self->end;
    const u32 new_size = size - ((source - destination) & ~15u);
    self->end = new_size;
}

GT_FUNCTION(0x08C4B42Cu, func_08C4B42C, Void, (Game &, Ptr<Object_08C4B42C> cursor, Ptr<Object_08C4AF5C> last)) {
    while (cursor != last) ++cursor;
}

// 0x08C4B43C (a0 = container with its end at +4, a1 = destination, a2 = source): copies the whole range
// [a2, word(a0+4)) in 0x18-byte records onto the destination, appends it through func_08C4B42C and shrinks the
// container's size by the copied byte count with the low three bits cleared. v0 = a1.
GT_FUNCTION(0x08C4B43Cu, erase_24_byte_records, Void, (Game &game, Ptr<Object_08C4B43C> self, Ptr<Object_08C4B42C> destination, Ptr<Object_08C4AF5C> source)) {
    GT_FRAME(0x20u);
    // The record count is the low word of ((end - source) >> 3) times 0xAAAAAAAB, the modular inverse of 3 (0x18 is
    // 8 * 3); the asm keeps the low `mult` word, never a high word or a shift of it.
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((self->end - source)) >> 3) * 0xAAAAAAABu);
    Ptr<Object_08C4B42C> out = destination;
    if (count > 0) {
        Ptr<Object_08C4AF5C> in = source;
        // `bne $t3, $t2`: the counter runs 0 .. count-1, one 0x18-byte record per trip. The asm loads all six words
        // of a record (v0, v1, a0..a3) before it stores any of them, so a destination that overlaps the source
        // copies the values the record had at the start of the trip.
        for (s32 done = 0; done != count; ++done) {
            const u32 record0 = in->records[0u].f0[0u];
            const u32 record1 = in->records[0u].f0[1u];
            const u32 record2 = in->records[0u].f0[2u];
            const u32 record3 = in->records[0u].f0[3u];
            const u32 record4 = in->records[0u].f0[4u];
            const u32 record5 = in->records[0u].f0[5u];
            out->f0 = record0;
            out->f4 = record1;
            out->f8 = record2;
            out->fC = record3;
            out->f10 = record4;
            out->f14 = record5;
            ++in;
            ++out;
        }
    }
    // The end is read again for the call (the copy may have written it), then once more after the call; the size
    // drops by the copied byte count with the low three bits cleared (`ins $v0, $zero, 0, 3`).
    func_08C4B42C(game, out, pointer_cast<Object_08C4AF5C>(self->end));
    const Ptr<Object_08C4AF5C> end = pointer_cast<Object_08C4AF5C>(self->end);
    const Ptr<Object_08C4AF5C> shrunk = end - ((source - destination) & ~7u);
    self->end = address_of(shrunk->records[0u]);
    ;  // the asm leaves the new size in v1
}

// fill_24_byte_records_2(dest, count, source): `count` times (a non-null dest) copies the six words at source to dest (all read first), dest advancing by 0x18.
// v0 = the first word read last (untouched when nothing was copied).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): count 0 (returns at once), a null dest (skipped, the counter and dest still advance in the delay slots; the routes always pass a set dest).
GT_FUNCTION(0x08C4B50Cu, fill_24_byte_records_2, Void, (Game &game, u32 p, u32 count, Ptr<u32> source)) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (p != 0u) {
            u32 w[6];
            for (unsigned i = 0; i < 6u; ++i) w[i] = source[i];
            for (unsigned i = 0; i < 6u; ++i) put(game, p + 4u * i, w[i]);
        }
        p += 0x18u;
    } while (count != done);
}

// 0x08C4B568 (a0 = first record, a1 = end, a2 = destination or 0): copies records of 0x18 bytes from [a0, a1) to a2 (a null
// destination skips the copy of its first record) and answers the end of the destination.
GT_FUNCTION(0x08C4B568u, copy_24_byte_records_3, Word, (Game &game, Ptr<Object_08C498C4> source, u32 end, Ptr<Object_08C498C4> destination)) {
    if (source != end) {
        for (;;) {
            const Ptr<Object_08C498C4> next = source + 0x18u;
            if (destination != 0u) {
                const u32 w0 = source->f0[0u].f0;
                const u32 w1 = source->f0[0u].f4;
                const u32 w2 = source->f0[0u].f8;
                const u32 w3 = source->f0[0u].fC;
                const u32 w4 = source->f0[0u].f10;
                const u32 w5 = source->f0[0u].f14;
                destination->f0[0u].f0 = w0;
                destination->f0[0u].f4 = w1;
                destination->f0[0u].f8 = w2;
                destination->f0[0u].fC = w3;
                destination->f0[0u].f10 = w4;
                destination->f0[0u].f14 = w5;
            }
            source = next;
            ++destination;
            if (end == next) break;
        }
    }
    return destination;
}

// 0x08C4B5C8 (a0 = this, a1 = a 3-float vector, a2 = a 3x3 matrix): the matrix times the vector, row after row
// (`v0 * m[r0] + v1 * m[r1] + v2 * m[r2]`, the first product added to zero), stored into this. The original has two copies
// because this may be the matrix itself: when it is, every element is read before the stores and v0/v1 end as the first
// and third results; otherwise each row is stored before the next row is read and v0/v1 keep the entry values.
GT_FUNCTION(0x08C4B5C8u, multiply_matrix_by_vector, Void, (Game &game, Ptr<float> self, Ptr<Vector3> vector, Ptr<Vector3> matrix)) {
    GT_FRAME(0x30u);
    const float x = vector->x;
    const float y = vector->y;
    const float z = vector->z;
    if (self == matrix) {
        float elements[9];
        for (unsigned index = 0u; index < 9u; ++index) elements[index] = float_at(game, matrix + index * 4u);
        float result[3];
        for (unsigned row = 0u; row < 3u; ++row) {
            float value = hot::psp_mul(x, elements[row * 3u]) + 0.0f;
            value = value + hot::psp_mul(y, elements[row * 3u + 1u]);
            result[row] = value + hot::psp_mul(z, elements[row * 3u + 2u]);
        }
        *self = result[0];
        self[1u] = result[1];
        self[2u] = result[2];
        return;
    }
    for (unsigned row = 0u; row < 3u; ++row) {
        const float a = matrix[row].x;
        const float b = matrix[row].y;
        const float c = matrix[row].z;
        const float px = vector->x;
        const float py = vector->y;
        const float pz = vector->z;
        float value = hot::psp_mul(px, a) + 0.0f;
        value = value + hot::psp_mul(py, b);
        value = value + hot::psp_mul(pz, c);
        self[row] = value;
    }
}

// insert_24_byte_copies(vector, position, count, value): the libstdc++ vector<24-byte element>::insert(position, count, value). Nothing
// when count == 0. The value (6 words) is copied to frame +0xC first. With room (capacity +8 - end +4, in elements): the elements
// after the position are moved up by count (copy_24_byte_records for the tail copy, a backward word-by-word copy for the middle,
// fill_24_byte_record_range fills) or, when fewer than count follow, fill_24_byte_records / copy_24_byte_records_2 / fill_24_byte_record_range. Full: a block of size
// + max(size, count) elements (throw_length_error(0x08CB4AFC) beyond the maximum 0x0AAAAAAA; gt_libc_malloc allocates) receives
// the front (copy_24_byte_records_3), the new elements (fill_24_byte_records_2) and the back (copy_24_byte_records_3); the old range is destroyed
// (func_08C498C4), the old block freed (gt_libc_free) and begin / end / capacity updated.
GT_FUNCTION(0x08C4BD80u, insert_24_byte_copies, Void, (Game &game, Ptr<Object_08C4B43C> vector, Ptr<Object_08C4AF5C> position, u32 count, Ptr<u32> value)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_30, 0x30u);
    local_30 = count;
    if (count == 0u) return;
    Ptr<Object_08C498C4_1> end = vector->end;
    const u32 room = (static_cast<u32>(signed_of((vector->capacity - end)) >> 3) * 0xAAAAAAABu);
    if (!(room < count)) {
        const u32 before = static_cast<u32>(signed_of(end - position) >> 3);
        const u32 after = before * 0xAAAAAAABu;
        const u32 copy = frame.at(0xCu);
        for (u32 index = 0u; index < 6u; ++index) put(game, copy + index * 4u, value[index]);
        if (count < after) {
            const u32 bytes = count * 24u;
            copy_24_byte_records(game, end - bytes, end, pointer_cast<Object_08C4AD94_2>(end));
            const Ptr<u32> source_end = end - bytes;
            const u32 middle = (static_cast<u32>(signed_of((source_end - position)) >> 3) * 0xAAAAAAABu);
            vector->end = vector->end + bytes;
            u32 source = source_end;
            u32 destination = end;
            for (u32 index = 0u; signed_of(middle) > 0 && index != middle; ++index) {
                source -= 24u;
                destination -= 24u;
                u32 words[6];
                for (u32 k = 0u; k < 6u; ++k) words[k] = word(game, source + k * 4u);
                for (u32 k = 0u; k < 6u; ++k) Ptr<Object_08C498C4_1>(destination)->f0[k] = words[k];
            }
            fill_24_byte_record_range(game, position, address_of(position->records[count]), copy);
            return;
        }
        fill_24_byte_records(game, end, count - after, copy);
        const Ptr<Object_08C498C4_1> new_end = vector->end + (count - after) * 24u;
        vector->end = new_end;
        copy_24_byte_records_2(game, position, end, pointer_cast<Object_08C4AFB4_2>(new_end));
        vector->end = vector->end + (before << 3);
        fill_24_byte_record_range(game, position, end, copy);
        return;
    }
    const Ptr<Object_08C498C4> begin = vector->begin;
    const u32 size = (static_cast<u32>(signed_of((end - begin)) >> 3) * 0xAAAAAAABu);
    local_8 = size;
    if (0x0AAAAAAAu - size < count) throw_length_error(game, text_08CB4AFC);
    const u32 grow = size < count ? count : size;
    const u32 total = size + grow;
    Ptr<Object_08C498C4> block = 0u;
    u32 bytes = 0xFFFFFFF0u;
    if (!(total < size)) {
        bytes = 0u;
        if (total != 0u) bytes = total * 24u;
    }
    if (total < size || total != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
    const Ptr<Object_08C498C4> front = copy_24_byte_records_3(game, vector->begin, position, block);
    fill_24_byte_records_2(game, front, count, value);
    const Ptr<Object_08C498C4_1> back = copy_24_byte_records_3(game, pointer_cast<Object_08C498C4>(position), vector->end, front + count * 24u);
    func_08C498C4(game, vector->begin, vector->end);
    const Ptr<Object_08C498C4> old_block = vector->begin;
    if (old_block != 0u) gt_libc_free(game, old_block);
    vector->capacity = block + bytes;
    vector->end = back;
    vector->begin = block;
}

} // namespace gt::game
