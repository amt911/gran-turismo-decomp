// Structured rewrites of functions from 08B24B4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Reads up to `requested` elements from a ring buffer (+8 read index, +0xC elements held, +0x10 data, +0x14 element size, +0x18 capacity)
// into `destination`, in two copies when the run wraps. Returns how many elements were read.
GT_FUNCTION(0x08B24B4Cu, func_08B24B4C, Word, (Game &game, u32 ring, u32 destination, u32 requested)) {
    Frame frame(game, 0x20u);
    u32 count = word(game, ring + 0xCu);
    if (requested < count) count = requested;
    if (count != 0u) {
        const u32 data = word(game, ring + 0x10u);
        const u32 index = word(game, ring + 8u);
        u32 element_size = word(game, ring + 0x14u);
        const u32 capacity = word(game, ring + 0x18u);
        u32 source = data + index * element_size;
        u32 end = count + index;
        u32 run = count;
        if (capacity < end) {
            const u32 first_bytes = (capacity - index) * element_size;
            end -= capacity;
            gt_libc_memcpy(game, destination, source, first_bytes);
            destination += first_bytes;
            source = word(game, ring + 0x10u);
            element_size = word(game, ring + 0x14u);
            run = end;
        }
        gt_libc_memcpy(game, destination, source, run * element_size);
        put(game, ring + 8u, end);
        put(game, ring + 0xCu, word(game, ring + 0xCu) - count);
    }
    return count;
}

// Writes up to `requested` elements from `source` into a ring buffer (+4 write index, +0xC elements held, +0x10 data, +0x14 element size,
// +0x18 capacity), in two copies when the run wraps. Returns how many elements were written.
GT_FUNCTION(0x08B24C1Cu, func_08B24C1C, Word, (Game &game, u32 ring, u32 source, u32 requested)) {
    Frame frame(game, 0x20u);
    const u32 capacity = word(game, ring + 0x18u);
    u32 count = capacity - word(game, ring + 0xCu);
    if (requested < count) count = requested;
    if (count != 0u) {
        const u32 index = word(game, ring + 4u);
        const u32 element_size = word(game, ring + 0x14u);
        const u32 data = word(game, ring + 0x10u);
        u32 end = count + index;
        const u32 destination = data + index * element_size;
        if (end < capacity) {
            gt_libc_memcpy(game, destination, source, element_size * count);
        } else {
            const u32 first_bytes = element_size * (capacity - index);
            end -= capacity;
            gt_libc_memcpy(game, destination, source, first_bytes);
            source += first_bytes;
            const u32 start = word(game, ring + 0x10u);
            if (end != 0u) {
                const u32 bytes = word(game, ring + 0x14u) * end;
                gt_libc_memcpy(game, start, source, bytes);
            }
        }
        put(game, ring + 4u, end);
        put(game, ring + 0xCu, count + word(game, ring + 0xCu));
    }
    return count;
}

// Elements of a ring buffer (+4 write index, +0xC held, +0x18 capacity) that can be written in one run: the free space, cut at the wrap.
GT_FUNCTION(0x08B24CF0u, func_08B24CF0, Word, (Game &game, u32 ring)) {
    const u32 capacity = word(game, ring + 0x18u);
    u32 room = capacity - word(game, ring + 0xCu);
    const u32 end = room + word(game, ring + 4u);
    if (capacity < end) room -= end - capacity;
    return room;
}

// Calls 0x08B26C84(record, index) on the first `total - 1` records of 16 bytes and numbers each one from 1 at +6;
// the last record gets the same call (as a tail call) without a number.
GT_FUNCTION(0x08B26CA8u, func_08B26CA8, Void, (Game &game, u32 record, u32 a1)) {
    const u32 last = a1 - 1u;
    {
        Frame frame(game, 0x10u);
        if (signed_of(last) > 0) {
            u32 index = 0u;
            do {
                func_08B26C84(game, record, index);
                ++index;
                put16(game, record + 6u, index);
                record += 0x10u;
            } while (index != last);
        }
    }
    func_08B26C84(game, record, last);
}

// Flushes the pending count at +0x3E of the object in steps: each step is a 0x08B27474 / 0x08B27444 pair with a code (0x11 or 0x12) and a
// 0x08B27474 with the length; the last one or two units are sent with the code at +0x3C. The count ends at 0.
GT_FUNCTION(0x08B27488u, func_08B27488, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    u32 left = u16_at(game, object + 0x3Eu);
    while (left > 2u) {
        u32 step = left;
        if (left < 11u) {
            func_08B27474(game, object, 0x11u);
            func_08B27444(game, object, 0x11u);
            func_08B27474(game, object, left - 3u);
        } else {
            func_08B27474(game, object, 0x12u);
            func_08B27444(game, object, 0x12u);
            u32 length = 0x7Fu;
            step = 0x8Au;
            const bool fits = left < 0x8Bu;
            if (fits) {
                step = left;
                length = left - 0xBu;
            }
            func_08B27474(game, object, length);
        }
        const u32 remaining = u16_at(game, object + 0x3Eu) - step;
        put16(game, object + 0x3Eu, remaining);
        left = remaining & 0xFFFFu;
    }
    if (left == 2u) {
        func_08B27474(game, object, u16_at(game, object + 0x3Cu));
        func_08B27444(game, object, u16_at(game, object + 0x3Cu));
    }
    if (left != 0u) {
        func_08B27474(game, object, u16_at(game, object + 0x3Cu));
        func_08B27444(game, object, u16_at(game, object + 0x3Cu));
    }
    put16(game, object + 0x3Eu, 0u);
}

// Splits a packed 0xBBGGRR color into three floats in 0..1 and passes them to 0x08B29ECC (RGB to HSV), which writes the hue,
// saturation and value through the three pointers that follow the color.
GT_FUNCTION(0x08B2A034u, func_08B2A034, Void, (Game &game, u32 color, u32 hue_out, u32 saturation_out, u32 value_out)) {
    const u32 red = color & 0xFFu;
    const u32 green = (color >> 8) & 0xFFu;
    const u32 blue = (color >> 16) & 0xFFu;
    func_08B29ECC(game, hue_out, saturation_out, value_out, static_cast<float>(red) / 255.0f, static_cast<float>(green) / 255.0f, static_cast<float>(blue) / 255.0f);
}

// Decodes in place a protected buffer [data, data_end) with a key, an optional extra pass (flag) and two scales, then checks the CRC-32
// of what follows its two header words. Returns data_end - 8 when the checksum matches, else -1.
GT_FUNCTION(0x08B2A680u, func_08B2A680, Word, (Game &game, u32 data, u32 data_end, u32 key, u32 a3, float scale, float first_scale)) {
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0x13E0u);
    const u32 checksum_field = data + 4u;
    const u32 body = data + 8u;
    const u32 length_after_first = data_end - 4u;
    const u32 body_length = data_end - 8u;
    func_08B2A370(game, data, data_end, data, 4u, first_scale);
    if (flag != 0u) {
        func_08B1EDE0(game, frame.at(4u), key ^ __builtin_bswap32(word(game, data)));
        func_08B2A634(game, checksum_field, length_after_first, frame.at(4u), 0u, 0u);
    }
    func_08B2A370(game, checksum_field, length_after_first, checksum_field, 4u, scale);
    const u32 seed_word = word(game, data);
    const u32 seed = __builtin_bswap32(word(game, data + 4u)) + __builtin_bswap32(seed_word);
    put(game, frame.at(4u), seed_word);
    func_08B1EDE0(game, frame.at(0x9CCu), seed);
    const u32 header = word(game, data);
    put(game, frame.at(0u), __builtin_bswap32(word(game, data + 4u)) ^ __builtin_bswap32(header));
    put(game, frame.at(4u), header);
    func_08C4FE98(game, body, body_length, frame.at(0x9CCu), frame.at(0u));
    put(game, checksum_field, __builtin_bswap32(key ^ __builtin_bswap32(word(game, checksum_field))));
    const u32 crc = gt_game_crc32(game, 0u, body, body_length);
    return crc == __builtin_bswap32(word(game, checksum_field)) ? body_length : 0xFFFFFFFFu;
}

// Puts a free block (+4 end, +8 previous, +0xC next) into the pool's list for its size class (heads at +0x10), kept sorted by size
// and then address; the block at +0x50 is replaced when it goes last in the highest used class.
GT_FUNCTION(0x08B2C504u, func_08B2C504, Void, (Game &game, u32 pool, u32 block)) {
    Frame frame(game, 0x10u);
    const s32 size = signed_of(word(game, block + 4u) - block);
    const u32 index = func_08B2C4A4(game, pool, static_cast<u32>(size));
    const u32 slot = pool + index * 4u;
    u32 previous = 0u;
    u32 current = word(game, slot + 0x10u);
    u32 left_in_result = slot;
    while (current != 0u) {
        const u32 current_end = word(game, current + 4u);
        const s32 current_size = signed_of(current_end - current);
        if (size < current_size) {
            if (previous != 0u) left_in_result = current_end;
            break;
        }
        if (size == current_size && block < current) {
            if (previous != 0u) left_in_result = 1u;
            break;
        }
        previous = current;
        current = word(game, current + 0xCu);
    }
    if (previous != 0u) put(game, previous + 0xCu, block);
    else put(game, slot + 0x10u, block);
    put(game, block + 8u, previous);
    put(game, block + 0xCu, current);
    if (current != 0u) {
        put(game, current + 8u, block);
        return;
    }
    for (s32 level = 15; level >= 0; --level) {
        const u32 head = word(game, pool + 0x10u + static_cast<u32>(level) * 4u);
        if (head != 0u) {
            if (index == static_cast<u32>(level)) put(game, pool + 0x50u, block);
            break;
        }
    }
}

// Initialises a memory pool over the block at `start` (rounded up to 16) of `bytes` bytes: clears the 16 list heads and files the whole
// block as one free block. Returns the pool's previous first block (+4).
GT_FUNCTION(0x08B2C8A0u, func_08B2C8A0, Word, (Game &game, u32 pool, u32 start, u32 bytes)) {
    Frame frame(game, 0x10u);
    const u32 first = (start + 0xFu) & ~0xFu;
    const u32 size = (bytes - (first - start)) & ~0xFu;
    const u32 previous_first = word(game, pool + 4u);
    put(game, pool + 8u, first + size);
    put(game, pool + 0xCu, first);
    put(game, pool + 4u, first);
    for (u32 level = 0u; level < 16u; ++level) put(game, pool + 0x10u + level * 4u, 0u);
    put(game, pool + 0x50u, first);
    put(game, pool + 0x54u, 0xFFFFFFFFu);
    const u32 index = func_08B2C4A4(game, pool, size);
    put(game, pool + index * 4u + 0x10u, first);
    put(game, first, 0u);
    const u32 end = word(game, pool + 8u);
    put(game, word(game, pool + 4u) + 4u, end);
    put(game, word(game, pool + 4u) + 8u, 0u);
    put(game, word(game, pool + 4u) + 0xCu, 0u);
    return previous_first;
}

// Moves the start of a block so that its payload (block + 0x10) is aligned: a small gap just shifts the header (+0 previous, +4 end),
// a gap of 0x20 or more is split off and filed as a free block. Returns the block to use.
GT_FUNCTION(0x08B2CA08u, func_08B2CA08, Word, (Game &game, u32 pool, u32 block, u32 a2)) {
    const u32 mask = a2 - 1u;
    const u32 payload = block + 0x10u;
    const u32 aligned = (mask + payload) & ~mask;
    const u32 gap = aligned - payload;
    Frame frame(game, 0x10u);
    if (payload != aligned) {
        const u32 moved = aligned - 0x10u;
        if (gap < 0x20u) {
            const u32 end = word(game, block + 4u);
            const u32 previous = word(game, block);
            put(game, moved + 4u, end);
            put(game, moved, previous);
            if (previous != 0u) put(game, previous + 4u, moved);
            else put(game, pool + 0xCu, moved);
            if (end < word(game, pool + 8u)) put(game, end, moved);
            block = moved;
        } else {
            const u32 split = func_08B2C42C(game, pool, block, gap);
            func_08B2C504(game, pool, block);
            block = split;
        }
    }
    return block;
}

// Starts the module whose state is at 0x08D68D00 (the second and third arguments are kept at +0x54 / +0x50): creates its channel
// (+0x48) and its 0x14-byte object (+0x44). Returns 0, or 1 (no channel), 3 (start failed) or 2 (registration failed).
GT_FUNCTION(0x08B2D61Cu, func_08B2D61C, Word, (Game &game, u32 name, u32 field_54, u32 field_50)) {
    constexpr u32 state = 0x08D68D00u;
    Frame frame(game, 0x20u);
    put(game, state + 0x54u, field_54);
    put(game, state + 0x50u, field_50);
    put(game, state + 0x58u, 0u);
    put(game, state + 0x40u, 0u);
    put8(game, state + 0x4Cu, 0u);
    put(game, state - 8u, 0u);
    put(game, state + 0x44u, 0u);
    put(game, state + 0x48u, 0u);
    gt_libc_memset(game, state, 0u, 0x40u);
    func_08B7C830(game, state, name, 4u);
    const u32 channel = call_address(game, 0x08C7AA18u, {0x08CB5438u, 0x08B2D314u, 0x20u, 0x1000u, 0x200000u, 0u}).v0;
    put(game, state + 0x48u, channel);
    if (signed_of(channel) < 0) {
        return 1u;
    }
    const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08B2EE10(game, object, 2u, 0x200u);
    put(game, state + 0x44u, object);
    func_08B2EEB8(game, object);
    if (signed_of(func_08B2D4E0(game)) < 0) {
        func_08B2EE2C(game, word(game, state + 0x44u));
        call_address(game, 0x08C7AA00u, {word(game, state + 0x48u)});
        return 3u;
    }
    if (signed_of(call_address(game, 0x08C7A820u, {0x08CB542Cu, 0x03415001u, state + 0x48u, 4u, 0u, 0u}).v0) < 0) {
        func_08B2D45C(game);
        func_08B2EE2C(game, word(game, state + 0x44u));
        call_address(game, 0x08C7AA00u, {word(game, state + 0x48u)});
        return 2u;
    }
    return 0u;
}

// Removes the entry that 0x08B2E13C picks from the table of 12-byte records at 0x08D68DC0 (count at 0x08D68D88), moving the later
// ones down; runs between 0x08C7A888 and 0x08C7A8A8, the second taking what the first returned.
GT_FUNCTION(0x08B2E55Cu, func_08B2E55C, Void, (Game &game)) {
    constexpr u32 count_address = 0x08D68D88u;
    constexpr u32 table = 0x08D68DC0u;
    u32 saved_state;
    {
        Frame frame(game, 0x10u);
        saved_state = call_address(game, 0x08C7A888u, {}).v0;
        const u32 index = func_08B2E13C(game, frame.at(0u));
        const u32 count = word(game, count_address);
        const u32 last = count - 1u;
        for (s32 i = signed_of(index); i < signed_of(last); ++i) {
            const u32 destination = table + static_cast<u32>(i) * 12u;
            const u32 source = destination + 12u;
            const u32 first = unaligned_word(game, source);
            const u32 second = unaligned_word(game, source + 4u);
            const u32 third = unaligned_word(game, source + 8u);
            put_unaligned(game, destination, first);
            put_unaligned(game, destination + 4u, second);
            put_unaligned(game, destination + 8u, third);
        }
        put(game, count_address, last);
    }
    call_address(game, 0x08C7A8A8u, {saved_state});
}

} // namespace gt::game
