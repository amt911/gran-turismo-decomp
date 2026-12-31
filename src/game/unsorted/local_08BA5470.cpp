// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// vector<4-byte item>::insert(position, count, *value); the vector is {begin, end, capacity end}. With room the tail moves up
// and the gap is filled; otherwise max(size, count) more items are allocated and the parts are copied around the gap.
GT_FUNCTION(0x08BA5470u, insert_n_words, Void, (Game &game, Ptr<Object_08BA51C0> vector, Ptr<Object_08BA5240_1> position, u32 count, Ptr<Object_08BA5470_3> value)) {
    GT_FRAME(0x40u);
    put(game, frame.at(0x10u), count);
    if (count == 0u) return;
    const u32 capacity_end = vector->capacity;
    const Ptr<Object_08BA5240_1> end = vector->end;
    if (static_cast<u32>(signed_of(capacity_end - end) >> 2) >= count) {
        const u32 item = value->item;
        const u32 after = end - position;
        const u32 tail = static_cast<u32>(signed_of(after) >> 2);
        put(game, frame.at(8u), item);
        if (count < tail) {
            copy_tail_words_to_new_end(game, end - count * 4u, end, address_of(end->f0));
            const u32 bytes = word(game, frame.at(0x10u)) * 4u;
            const Ptr<Object_08BA5240_1> old_end = vector->end;
            const u32 moved = (end - bytes - position) & ~3u;
            vector->end = old_end + bytes;
            gt_libc_memmove(game, end - moved, pointer_cast<u8>(position), moved);
            fill_word_range(game, address_of(position->f0), position + word(game, frame.at(0x10u)) * 4u, frame.at(8u));
        } else {
            fill_float_slots_2(game, address_of(end->f0), count - tail, frame.at(8u));
            const u32 extra = (word(game, frame.at(0x10u)) - tail) * 4u;
            const Ptr<Object_08BA5240_1> gap_end = vector->end + extra;
            vector->end = gap_end;
            copy_tail_words_to_gap(game, address_of(position->f0), end, address_of(gap_end->f0));
            vector->end = vector->end + tail * 4u;
            fill_word_range(game, address_of(position->f0), end, frame.at(8u));
        }
        return;
    }
    Ptr<u32> begin = vector->begin;
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    put(game, frame.at(8u), size);
    // A length error: the callee throws.
    if (0x3FFFFFFFu - size < count) throw_length_error(game, text_08CA0570);
    const u32 grow = word(game, size < count ? frame.at(0x10u) : frame.at(8u));
    const u32 capacity = size + grow;
    const bool overflow = capacity < size;
    const u32 new_bytes = overflow ? 0xFFFFFFFCu : capacity * 4u;
    Ptr<u32> buffer = 0u;
    if (overflow || capacity != 0u) {
        buffer = static_cast<u32>(gt_libc_malloc(game, new_bytes));
        begin = vector->begin;
    }
    const Ptr<u32> gap = copy_words_skipping_null(game, begin, position, buffer);
    fill_float_slots(game, gap, word(game, frame.at(0x10u)), address_of(value->item));
    const Ptr<Object_08BA5240_1> new_end = copy_words_skipping_null(game, address_of(position->f0), vector->end, address_of(gap[word(game, frame.at(0x10u))]));
    const Ptr<u32> first = vector->begin;
    func_08B9A574(game, first, vector->end);
    const Ptr<u32> old_buffer = vector->begin;
    const u32 new_capacity_end = buffer + new_bytes;
    if (old_buffer != 0u) gt_libc_free(game, old_buffer);
    vector->capacity = new_capacity_end;
    vector->end = new_end;
    vector->begin = buffer;
}

// vector<char>::insert of one byte: vector {begin, end, capacity end}, position, pointer to the byte. With spare room the
// tail moves up in place; otherwise the size is doubled into a new buffer and the old one is freed.
GT_FUNCTION(0x08C24AECu, insert_byte, Word, (Game &game, Ptr<Object_08C24AEC> vector, Ptr<u8> position, Ptr<u8> source)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A70D40_begin> end = vector->end;
    if (end != vector->capacity) {
        Ptr<Object_08A70D40_begin> old_end = end;
        if (old_end != 0u) {
            old_end->f0 = u8_at(game, old_end - 1u);
            old_end = vector->end;
        }
        vector->end = old_end + 1u;
        const u32 count = old_end - 1u - position;
        const u32 byte = *source;
        const u32 moved_to = gt_libc_memmove(game, old_end - count, position, count);
        *position = byte;
        return moved_to;
    }
    const u32 size = end - vector->begin;
    u32 bytes = 1u;
    if (size == 0xFFFFFFFFu) {
        // A length error: the callee throws. Should it return, the new size comes from the a0 it was given.
        throw_length_error(game, text_08CB09FC);
        const u32 left = text_08CB09FC;
        bytes = left * 2u;
    } else if (size != 0u) {
        const u32 doubled = size * 2u;
        bytes = doubled < size ? 0xFFFFFFFFu : doubled;
    }
    const Ptr<u8> buffer = allocate_memory(game, bytes, 4u);
    const Ptr<Object_08C24AEC_gap> gap = copy_bytes_skipping_null(game, vector->begin, position, buffer);
    if (gap != 0u) gap->f0 = *source;
    const Ptr<Object_08A70D40_begin> new_end = copy_bytes_skipping_null(game, position, vector->end, address_of(gap->f1));
    const Ptr<u8> first = vector->begin;
    destroy_byte_range_2(game, first, address_of(vector->end->f0));
    const Ptr<u8> old_buffer = vector->begin;
    if (old_buffer != 0u) free_memory(game, old_buffer);
    const u32 capacity_end = buffer + bytes;
    vector->capacity = capacity_end;
    vector->end = new_end;
    vector->begin = buffer;
    return capacity_end;
}

// Reserves room for `count` 16-bit elements in the vector {begin, end, capacity end}: moves them to a new block and frees
// the old one. A negative count raises the length error.
GT_FUNCTION(0x08C4A4ACu, reserve_halfword_capacity, Void, (Game &game, Ptr<Object_08C4A4AC> vector, u32 count)) {
    GT_FRAME(0x30u);
    Ptr<Object_08C4A4AC> source = vector;  // where the capacity and the elements are read from
    if (signed_of(count) < 0) {
        // The length error throws. Should it return, the checks go on with the a0 and a1 it leaves.
        count = call_address(game, 0x08B5ADDCu, {text_08CB4AEC}).a1;
        source = pointer_cast<Object_08C4A4AC>(text_08CB4AEC);
    }
    const u32 capacity_end = source->capacity_end;
    const u32 begin = source->begin;
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 1);
    if (!(capacity < count)) return;
    const u32 end = source->end;
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 1);
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * 2u;
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    uninitialized_copy_halfwords_2(game, begin, end, block);
    const u32 old_begin = vector->begin;
    func_08C499B0(game, old_begin, vector->end);
    const u32 old_block = vector->begin;
    if (old_block != 0u) gt_libc_free(game, old_block);
    vector->capacity_end = block + bytes;
    vector->end = block + size * 2u;
    vector->begin = block;
}

} // namespace gt::game
