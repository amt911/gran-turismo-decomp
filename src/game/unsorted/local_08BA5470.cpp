// Functions that share the helpers of this file.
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
GT_FUNCTION(0x08BA5470u, func_08BA5470, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    Frame frame(game, 0x40u);
    put(game, frame.at(0x10u), count);
    if (count == 0u) return;
    const u32 capacity_end = word(game, vector + 8u);
    const u32 end = word(game, vector + 4u);
    if (static_cast<u32>(signed_of(capacity_end - end) >> 2) >= count) {
        const u32 item = word(game, value);
        const u32 after = end - position;
        const u32 tail = static_cast<u32>(signed_of(after) >> 2);
        put(game, frame.at(8u), item);
        if (count < tail) {
            func_08BA5264(game, end - count * 4u, end, end);
            const u32 bytes = word(game, frame.at(0x10u)) * 4u;
            const u32 old_end = word(game, vector + 4u);
            const u32 moved = (end - bytes - position) & ~3u;
            put(game, vector + 4u, old_end + bytes);
            gt_libc_memmove(game, end - moved, position, moved);
            func_08BA5240(game, position, position + word(game, frame.at(0x10u)) * 4u, frame.at(8u));
        } else {
            func_08BA52E8(game, end, count - tail, frame.at(8u));
            const u32 extra = (word(game, frame.at(0x10u)) - tail) * 4u;
            const u32 gap_end = word(game, vector + 4u) + extra;
            put(game, vector + 4u, gap_end);
            func_08BA52B8(game, position, end, gap_end);
            put(game, vector + 4u, word(game, vector + 4u) + tail * 4u);
            func_08BA5240(game, position, end, frame.at(8u));
        }
        return;
    }
    u32 begin = word(game, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    put(game, frame.at(8u), size);
    // A length error: the callee throws.
    if (0x3FFFFFFFu - size < count) func_08B5ADDC(game, 0x08CA0570u);
    const u32 grow = word(game, size < count ? frame.at(0x10u) : frame.at(8u));
    const u32 capacity = size + grow;
    const bool overflow = capacity < size;
    const u32 new_bytes = overflow ? 0xFFFFFFFCu : capacity * 4u;
    u32 buffer = 0u;
    if (overflow || capacity != 0u) {
        buffer = static_cast<u32>(gt_libc_malloc(game, new_bytes));
        begin = word(game, vector);
    }
    const u32 gap = func_08B9A594(game, begin, position, buffer);
    func_08BA5290(game, gap, word(game, frame.at(0x10u)), value);
    const u32 new_end = func_08B9A594(game, position, word(game, vector + 4u), word(game, frame.at(0x10u)) * 4u + gap);
    const u32 first = word(game, vector);
    func_08B9A574(game, first, word(game, vector + 4u));
    const u32 old_buffer = word(game, vector);
    const u32 new_capacity_end = buffer + new_bytes;
    if (old_buffer != 0u) gt_libc_free(game, old_buffer);
    put(game, vector + 8u, new_capacity_end);
    put(game, vector + 4u, new_end);
    put(game, vector, buffer);
}

// vector<char>::insert of one byte: vector {begin, end, capacity end}, position, pointer to the byte. With spare room the
// tail moves up in place; otherwise the size is doubled into a new buffer and the old one is freed.
GT_FUNCTION(0x08C24AECu, func_08C24AEC, Word, (Game &game, u32 vector, u32 position, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 end = word(game, vector + 4u);
    if (end != word(game, vector + 8u)) {
        u32 old_end = end;
        if (old_end != 0u) {
            put8(game, old_end, u8_at(game, old_end - 1u));
            old_end = word(game, vector + 4u);
        }
        put(game, vector + 4u, old_end + 1u);
        const u32 count = old_end - 1u - position;
        const u32 byte = u8_at(game, source);
        const u32 moved_to = gt_libc_memmove(game, old_end - count, position, count);
        put8(game, position, byte);
        return moved_to;
    }
    const u32 size = end - word(game, vector);
    u32 bytes = 1u;
    if (size == 0xFFFFFFFFu) {
        // A length error: the callee throws. Should it return, the new size comes from the a0 it was given.
        func_08B5ADDC(game, 0x08CB09FCu);
        const u32 left = 0x08CB09FCu;
        bytes = left * 2u;
    } else if (size != 0u) {
        const u32 doubled = size * 2u;
        bytes = doubled < size ? 0xFFFFFFFFu : doubled;
    }
    const u32 buffer = func_08A5BC20(game, bytes, 4u);
    const u32 gap = func_08C24A38(game, word(game, vector), position, buffer);
    if (gap != 0u) put8(game, gap, u8_at(game, source));
    const u32 new_end = func_08C24A38(game, position, word(game, vector + 4u), gap + 1u);
    const u32 first = word(game, vector);
    func_08C24A18(game, first, word(game, vector + 4u));
    const u32 old_buffer = word(game, vector);
    if (old_buffer != 0u) func_08A5BC54(game, old_buffer);
    const u32 capacity_end = buffer + bytes;
    put(game, vector + 8u, capacity_end);
    put(game, vector + 4u, new_end);
    put(game, vector, buffer);
    return capacity_end;
}

// Reserves room for `count` 16-bit elements in the vector {begin, end, capacity end}: moves them to a new block and frees
// the old one. A negative count raises the length error.
GT_FUNCTION(0x08C4A4ACu, func_08C4A4AC, Void, (Game &game, u32 vector, u32 count)) {
    Frame frame(game, 0x30u);
    u32 source = vector;  // where the capacity and the elements are read from
    if (signed_of(count) < 0) {
        // The length error throws. Should it return, the checks go on with the a0 and a1 it leaves.
        count = call_address(game, 0x08B5ADDCu, {0x08CB4AECu}).a1;
        source = 0x08CB4AECu;
    }
    const u32 capacity_end = word(game, source + 8u);
    const u32 begin = word(game, source);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 1);
    if (!(capacity < count)) return;
    const u32 end = word(game, source + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 1);
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * 2u;
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    func_08C499C0(game, begin, end, block);
    const u32 old_begin = word(game, vector);
    func_08C499B0(game, old_begin, word(game, vector + 4u));
    const u32 old_block = word(game, vector);
    if (old_block != 0u) gt_libc_free(game, old_block);
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, block + size * 2u);
    put(game, vector, block);
}

} // namespace gt::game
