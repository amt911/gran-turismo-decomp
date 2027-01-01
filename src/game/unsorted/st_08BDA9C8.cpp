// Structured rewrites of functions from 08BDA9C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BDA9C8 {

using namespace gt::game::structured;

namespace {

// Copies `count` 2-byte elements byte by byte, front to back.
static void copy_halfwords_147(Game &game, u32 to, u32 from, s32 count) {
    for (s32 index = 0; index != count; ++index, from += 2u, to += 2u) {
        put8(game, to, u8_at(game, from));
        put8(game, to + 1u, u8_at(game, from + 1u));
    }
}

} // namespace

} // namespace st_08BDA9C8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BDA9C8;

// Assignment of a vector (begin, end, capacity end) of 2-byte elements; returns `object`.
static void assign_halfword_vector_147(Game &game, u32 object, u32 other, u32 construct_copy, u32 destroy, u32 destroy_tail) {
    GT_FRAME(0x30u);
    if (other != object) {
        const u32 capacity_end = word(game, object + 8u);
        const u32 source_end = word(game, other + 4u);
        const u32 source = word(game, other);
        const u32 begin = word(game, object);
        const s32 count = signed_of(source_end - source) >> 1;
        const s32 capacity = signed_of(capacity_end - begin) >> 1;
        if (static_cast<u32>(capacity) < static_cast<u32>(count)) {
            u32 bytes = 0u;
            u32 storage = 0u;
            if (count != 0) {
                bytes = static_cast<u32>(count) * 2u;
                storage = static_cast<u32>(gt_libc_malloc(game, bytes));
            }
            call_address(game, construct_copy, {source, source_end, storage, frame.at(0u)});
            const u32 old_begin = word(game, object);
            const u32 old_end = word(game, object + 4u);
            call_address(game, destroy, {old_begin, old_end, frame.at(3u)});
            const u32 old_storage = word(game, object);
            if (old_storage != 0u) gt_libc_free(game, old_storage);
            put(game, object + 8u, storage + bytes);
            put(game, object, storage);
            put(game, object + 4u, word(game, object) + bytes);
        } else {
            const u32 end = word(game, object + 4u);
            const s32 size = signed_of(end - begin) >> 1;
            if (static_cast<u32>(size) >= static_cast<u32>(count)) {
                u32 cursor = begin;
                if (count > 0) {
                    copy_halfwords_147(game, begin, source, count);
                    cursor += static_cast<u32>(count) * 2u;
                }
                const u32 old_end = word(game, object + 4u);
                call_address(game, destroy_tail, {cursor, old_end, frame.at(2u)});
            } else {
                if (size > 0) copy_halfwords_147(game, begin, source, size);
                const u32 from = word(game, other);
                const u32 from_end = word(game, other + 4u);
                const u32 new_begin = word(game, object);
                const u32 new_end = word(game, object + 4u);
                const u32 prefix = (new_end - new_begin) & ~1u;
                call_address(game, construct_copy, {from + prefix, from_end, new_end, frame.at(1u)});
            }
            put(game, object + 4u, word(game, object) + static_cast<u32>(count) * 2u);
        }
    }
}

// Copy-constructs the 16-byte records of [a0, a1) at a2 onward: a halfword key and a vector of words at +4.
// Returns the destination past the last record.
static u32 construct_records_147(Game &game, u32 source, u32 last, u32 destination) {
    GT_FRAME(0x30u);
    for (; source != last; source += 0x10u, destination += 0x10u) {
        if (destination == 0u) continue;
        put16(game, destination, u16_at(game, source));
        const u32 source_begin = word(game, source + 4u);
        const u32 source_end = word(game, source + 8u);
        put(game, destination + 4u, 0u);
        const s32 count = signed_of(source_end - source_begin) >> 2;
        put(game, destination + 8u, 0u);
        put(game, destination + 0xCu, 0u);
        u32 block = 0u;
        u32 bytes = 0u;
        if (count != 0) {
            bytes = static_cast<u32>(count) * 4u;
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        put(game, destination + 8u, block);
        put(game, destination + 4u, block);
        const u32 end = word(game, source + 8u);
        const u32 begin = word(game, source + 4u);
        put(game, destination + 0xCu, block + bytes);
        const u32 copied_end = relocate_records_4(game, begin, end, block);
        put(game, destination + 8u, copied_end);
    }
    return destination;
}

// Heap sort of the 8-byte pairs in [first, last): the top goes to the end and 0x08BDA87C sifts the pair it displaced into the smaller heap.
GT_FUNCTION(0x08BDA9C8u, sort_heap_by_string, Void, (Game &game, Ptr<Object_08BDA784> first, u32 last)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BDA87C_3, local_0, 0u);
    s32 bytes = signed_of(last - first);
    while (bytes >= 16) {
        const Ptr<u8> top_low = first->key;
        const u32 top_high = first->f4;
        last -= 8u;
        const u32 low = word(game, last);
        const u32 high = word(game, last + 4u);
        put(game, last, top_low);
        put(game, last + 4u, top_high);
        bytes -= 8;
        local_0.f4 = high;
        local_0.key = low;
        adjust_heap_by_string(game, first, 0u, static_cast<u32>(bytes >> 3), &local_0, last + 4u);
    }
}

// Sifts the pair (a2 = low, a3 = high) up from the slot a0: earlier pairs that are greater (high signed, then low) move up one slot.
GT_FUNCTION(0x08BDB52Cu, insert_int64_in_order, Void, (Game &game, u32 hole, Ptr<Object_08BDB52C_1>, u32 low, u32 high)) {
    while (true) {
        const u32 previous_high = word(game, hole - 4u);
        const u32 previous_low = word(game, hole - 8u);
        const bool before = signed_of(high) < signed_of(previous_high) || (high == previous_high && low < previous_low);
        if (!before) break;
        Ptr<Object_08BDB52C>(hole)->low = previous_low;
        Ptr<Object_08BDB52C>(hole)->f4 = previous_high;
        hole -= 8u;
    }
    Ptr<Object_08BDB52C>(hole)->low = low;
    Ptr<Object_08BDB52C>(hole)->f4 = high;
}

// Insertion sort of the 8-byte pairs in [first, last), ordered by the high word (signed), then the low word.
GT_FUNCTION(0x08BDB8A0u, insertion_sort_int64, Void, (Game &game, Ptr<Object_08BDB52C_1> first, Ptr<Object_08BDB740_1> last)) {
    GT_FRAME(0x20u);
    if (first == last) return;
    for (Ptr<Object_08BDB52C> current = address_of(first->f8); current != last; ++current) {
        const u32 high = current->f4;
        const u32 first_high = word(game, first + 4u);
        const u32 span = (current - first) & ~7u;
        const u32 low = current->low;
        if (signed_of(high) < signed_of(first_high) || (first_high == high && low < word(game, first))) {
            gt_libc_memmove(game, current + 8u - span, address_of(first->f0[0u].f0), span);
            put(game, first, low);
            put(game, first + 4u, high);
        } else {
            insert_int64_in_order(game, current, first, low, high);
        }
    }
}

// Partial sort of the pairs in [first, last) up to middle: a heap of [first, middle) keeps the smallest, then is sorted.
GT_FUNCTION(0x08BDBA80u, partial_sort_int64, Void, (Game &game, Ptr<Object_08BDB740> first, Ptr<Object_08BDB740_1> middle, Ptr<Object_08BDB740_1> last)) {
    {
        GT_FRAME(0x20u);
        make_heap_int64(game, first, middle);
        if (middle < last) {
            const s32 count = signed_of(middle - first) >> 3;
            for (Ptr<Object_08BDB740_1> current = middle; current < last; ++current) {
                const u32 high = current->high;
                const u32 top_high = first->high;
                const u32 low = current->low;
                const u32 top_low = first->low;
                if (signed_of(high) < signed_of(top_high) || (high == top_high && low < top_low)) {
                    current->low = top_low;
                    current->high = top_high;
                    adjust_heap_int64(game, pointer_cast<Object_08BDB598>(first), 0u, static_cast<u32>(count), 0u, low, high);
                }
            }
        }
    }
    sort_heap_int64(game, first, middle);
}

// Copy-constructs the shared pointers (value, block) of [a0, a1) at a2 onward; returns the destination past the last.
GT_FUNCTION(0x08BDBFE0u, copy_shared_pointer_range, Void, (Game &game, Ptr<Object_08BDBFE0> source, u32 last, Ptr<Object_08BDBFE0_2> destination)) {
    for (; source != last; ++source, ++destination) {
        if (destination == 0u) continue;
        destination->f0 = source->f0;
        const u32 block = source->block;
        destination->block = block;
        retain_block(game, block);
    }
}

// Fills the shared pointers (value, block) of [a0, a1) with the one at a2.
GT_FUNCTION(0x08BDC228u, fill_shared_pointers, Void, (Game &game, Ptr<Object_08BDC228> first, u32 last, Ptr<Object_08BDC228_2> source)) {
    GT_FRAME(0x20u);
    for (Ptr<Object_08BDC228> current = first; current != last; ++current) {
        const u32 value = source->f0;
        const u32 old_block = current->f4;
        current->f0 = value;
        const u32 block = source->block;
        if (block != old_block) {
            retain_block(game, block);
            release_block(game, current->f4);
            current->f4 = block;
        }
    }
}

// Assigns the vector of 2-byte elements at a1 to the one at a0; returns a0.
GT_FUNCTION(0x08BDDFDCu, assign_pair_vector, Void, (Game &game, Ptr<Object_08BDDFDC> object, u32 other)) {
    assign_halfword_vector_147(game, object, other, 0x08BDD8D8u, 0x08BDD7B8u, 0x08B8CF98u);
}

// Assigns the vector of 2-byte elements at a1 to the one at a0 (second element type); returns a0.
GT_FUNCTION(0x08BDEC3Cu, assign_pair_vector_2, Void, (Game &game, Ptr<Object_08BDDFDC> object, u32 other)) {
    assign_halfword_vector_147(game, object, other, 0x08BDD910u, 0x08BDD7C8u, 0x08B8CFE0u);
}

// Fills the 0x1C-byte records of [a0, a1) with the one at a2: a word and two vectors at +4 and +0x10.
GT_FUNCTION(0x08BDEDECu, assign_28byte_record_range, Void, (Game &game, Ptr<Object_08BDE44C> first, u32 last, Ptr<Object_08BDEDEC_2> source)) {
    GT_FRAME(0x20u);
    for (Ptr<Object_08BDE44C> record = first; record != last; ++record) {
        record->f0 = source->f0;
        assign_pair_vector(game, address_of(record->first_pair_vector), source + 4u);
        assign_pair_vector_2(game, address_of(record->second_pair_vector), source + 0x10u);
    }
}

// Copy-constructs the 16-byte records (halfword key, vector of words) of [a0, a1) at a2; returns the destination end.
GT_FUNCTION(0x08BDEF64u, copy_records_for_tail_shift, Void, (Game &game, Ptr<Object_08BDD878_1> source, Ptr<Object_08BDD878_1> last, Ptr<Object_08BDD878_1> destination)) {
    construct_records_147(game, source, last, destination);
}

// Same as 0x08BDEF64 for another record type: copy-constructs [a0, a1) at a2; returns the destination end.
GT_FUNCTION(0x08BDF054u, copy_records_for_reallocation, Word, (Game &game, Ptr<Object_08BDD878_1> source, u32 last, Ptr<Object_0892A58C> destination)) {
    return construct_records_147(game, source, last, destination);
}

// Fills the 16-byte records of [a0, a1) with the one at a2: a halfword key and the member at +4 (assigned by 0x08BDF848).
GT_FUNCTION(0x08BDFB18u, assign_16byte_record_range, Void, (Game &game, Ptr<Object_08BDD878_1> first, Ptr<Object_08BDD878_1> last, Ptr<Object_08BDFB18_2> source)) {
    GT_FRAME(0x20u);
    for (Ptr<Object_08BDD878_1> record = first; record != last; ++record) {
        const u32 key = source->key;
        record->key = key;
        assign_28byte_record_vector(game, address_of(record->record_vector), address_of(source->f4));
    }
}

} // namespace gt::game
