// Structured rewrites of functions from 08B24B4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B24B4C {

using namespace gt::game::structured;

// Reads up to `requested` elements from a ring buffer (+8 read index, +0xC elements held, +0x10 data, +0x14 element size, +0x18 capacity)
// into `destination`, in two copies when the run wraps. Returns how many elements were read.
void func_08B24B4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 ring = argument(ctx, 0);
    u32 destination = argument(ctx, 1);
    const u32 requested = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 count = word(rt, ring + 0xCu);
    if (requested < count) count = requested;
    if (count != 0u) {
        const u32 data = word(rt, ring + 0x10u);
        const u32 index = word(rt, ring + 8u);
        u32 element_size = word(rt, ring + 0x14u);
        const u32 capacity = word(rt, ring + 0x18u);
        u32 source = data + index * element_size;
        u32 end = count + index;
        u32 run = count;
        if (capacity < end) {
            const u32 first_bytes = (capacity - index) * element_size;
            end -= capacity;
            call(rt, ctx, guest::memcpy, {destination, source, first_bytes});
            destination += first_bytes;
            source = word(rt, ring + 0x10u);
            element_size = word(rt, ring + 0x14u);
            run = end;
        }
        call(rt, ctx, guest::memcpy, {destination, source, run * element_size});
        put(rt, ring + 8u, end);
        put(rt, ring + 0xCu, word(rt, ring + 0xCu) - count);
    }
    give(ctx, count);
}

// Writes up to `requested` elements from `source` into a ring buffer (+4 write index, +0xC elements held, +0x10 data, +0x14 element size,
// +0x18 capacity), in two copies when the run wraps. Returns how many elements were written.
void func_08B24C1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 ring = argument(ctx, 0);
    u32 source = argument(ctx, 1);
    const u32 requested = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 capacity = word(rt, ring + 0x18u);
    u32 count = capacity - word(rt, ring + 0xCu);
    if (requested < count) count = requested;
    if (count != 0u) {
        const u32 index = word(rt, ring + 4u);
        const u32 element_size = word(rt, ring + 0x14u);
        const u32 data = word(rt, ring + 0x10u);
        u32 end = count + index;
        const u32 destination = data + index * element_size;
        if (end < capacity) {
            call(rt, ctx, guest::memcpy, {destination, source, element_size * count});
        } else {
            const u32 first_bytes = element_size * (capacity - index);
            end -= capacity;
            call(rt, ctx, guest::memcpy, {destination, source, first_bytes});
            source += first_bytes;
            const u32 start = word(rt, ring + 0x10u);
            if (end != 0u) {
                const u32 bytes = word(rt, ring + 0x14u) * end;
                call(rt, ctx, guest::memcpy, {start, source, bytes});
            }
        }
        put(rt, ring + 4u, end);
        put(rt, ring + 0xCu, count + word(rt, ring + 0xCu));
    }
    give(ctx, count);
}

// Elements of a ring buffer (+4 write index, +0xC held, +0x18 capacity) that can be written in one run: the free space, cut at the wrap.
void func_08B24CF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 ring = argument(ctx, 0);
    const u32 capacity = word(rt, ring + 0x18u);
    u32 room = capacity - word(rt, ring + 0xCu);
    const u32 end = room + word(rt, ring + 4u);
    if (capacity < end) room -= end - capacity;
    give(ctx, room);
}

// Calls 0x08B26C84(record, index) on the first `total - 1` records of 16 bytes and numbers each one from 1 at +6;
// the last record gets the same call (as a tail call) without a number.
void func_08B26CA8(Runtime &rt, AllegrexContext &ctx) {
    u32 record = argument(ctx, 0);
    const u32 last = argument(ctx, 1) - 1u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (signed_of(last) > 0) {
            u32 index = 0u;
            do {
                call(rt, ctx, 0x08B26C84u, {record, index});
                ++index;
                give(ctx, index);
                put16(rt, record + 6u, index);
                record += 0x10u;
            } while (index != last);
        }
    }
    tail_call(ctx, 0x08B26C84u, {record, last});
}

// Flushes the pending count at +0x3E of the object in steps: each step is a 0x08B27474 / 0x08B27444 pair with a code (0x11 or 0x12) and a
// 0x08B27474 with the length; the last one or two units are sent with the code at +0x3C. The count ends at 0.
void func_08B27488(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 left = u16_at(rt, object + 0x3Eu);
    give(ctx, left < 11u ? 1u : 0u);
    while (left > 2u) {
        u32 step = left;
        if (left < 11u) {
            call(rt, ctx, 0x08B27474u, {object, 0x11u});
            call(rt, ctx, 0x08B27444u, {object, 0x11u});
            call(rt, ctx, 0x08B27474u, {object, left - 3u});
        } else {
            call(rt, ctx, 0x08B27474u, {object, 0x12u});
            call(rt, ctx, 0x08B27444u, {object, 0x12u});
            u32 length = 0x7Fu;
            step = 0x8Au;
            const bool fits = left < 0x8Bu;
            give(ctx, fits ? 1u : 0u);
            if (fits) {
                step = left;
                length = left - 0xBu;
            }
            call(rt, ctx, 0x08B27474u, {object, length});
        }
        const u32 remaining = u16_at(rt, object + 0x3Eu) - step;
        put16(rt, object + 0x3Eu, remaining);
        left = remaining & 0xFFFFu;
        give(ctx, left < 11u ? 1u : 0u);
    }
    if (left == 2u) {
        call(rt, ctx, 0x08B27474u, {object, u16_at(rt, object + 0x3Cu)});
        call(rt, ctx, 0x08B27444u, {object, u16_at(rt, object + 0x3Cu)});
    }
    if (left != 0u) {
        call(rt, ctx, 0x08B27474u, {object, u16_at(rt, object + 0x3Cu)});
        call(rt, ctx, 0x08B27444u, {object, u16_at(rt, object + 0x3Cu)});
    }
    put16(rt, object + 0x3Eu, 0u);
}

// Splits a packed 0xBBGGRR color into three floats in 0..1 and passes them to 0x08B29ECC (RGB to HSV), which writes the hue,
// saturation and value through the three pointers that follow the color.
void func_08B2A034(Runtime &rt, AllegrexContext &ctx) {
    const u32 color = argument(ctx, 0);
    const u32 hue_out = argument(ctx, 1);
    const u32 saturation_out = argument(ctx, 2);
    const u32 value_out = argument(ctx, 3);
    const u32 red = color & 0xFFu;
    const u32 green = (color >> 8) & 0xFFu;
    const u32 blue = (color >> 16) & 0xFFu;
    give(ctx, blue >> 1);
    call(rt, ctx, 0x08B29ECCu, {hue_out, saturation_out, value_out, value_out},
         {static_cast<float>(red) / 255.0f, static_cast<float>(green) / 255.0f, static_cast<float>(blue) / 255.0f});
}

// Decodes in place a protected buffer [data, data_end) with a key, an optional extra pass (flag) and two scales, then checks the CRC-32
// of what follows its two header words. Returns data_end - 8 when the checksum matches, else -1.
void func_08B2A680(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = argument(ctx, 0);
    const u32 data_end = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const float scale = float_argument(ctx, 0);
    const float first_scale = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x13E0u);
    const u32 checksum_field = data + 4u;
    const u32 body = data + 8u;
    const u32 length_after_first = data_end - 4u;
    const u32 body_length = data_end - 8u;
    call(rt, ctx, 0x08B2A370u, {data, data_end, data, 4u}, {first_scale});
    if (flag != 0u) {
        call(rt, ctx, 0x08B1EDE0u, {frame.at(4u), key ^ __builtin_bswap32(word(rt, data))});
        call(rt, ctx, 0x08B2A634u, {checksum_field, length_after_first, frame.at(4u), 0u, 0u});
    }
    call(rt, ctx, 0x08B2A370u, {checksum_field, length_after_first, checksum_field, 4u}, {scale});
    const u32 seed_word = word(rt, data);
    const u32 seed = __builtin_bswap32(word(rt, data + 4u)) + __builtin_bswap32(seed_word);
    put(rt, frame.at(4u), seed_word);
    call(rt, ctx, 0x08B1EDE0u, {frame.at(0x9CCu), seed});
    const u32 header = word(rt, data);
    put(rt, frame.at(0u), __builtin_bswap32(word(rt, data + 4u)) ^ __builtin_bswap32(header));
    put(rt, frame.at(4u), header);
    call(rt, ctx, 0x08C4FE98u, {body, body_length, frame.at(0x9CCu), frame.at(0u)});
    put(rt, checksum_field, __builtin_bswap32(key ^ __builtin_bswap32(word(rt, checksum_field))));
    const u32 crc = call(rt, ctx, guest::crc32, {0u, body, body_length});
    give(ctx, crc == __builtin_bswap32(word(rt, checksum_field)) ? body_length : 0xFFFFFFFFu);
}

// Puts a free block (+4 end, +8 previous, +0xC next) into the pool's list for its size class (heads at +0x10), kept sorted by size
// and then address; the block at +0x50 is replaced when it goes last in the highest used class.
void func_08B2C504(Runtime &rt, AllegrexContext &ctx) {
    const u32 pool = argument(ctx, 0);
    const u32 block = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const s32 size = signed_of(word(rt, block + 4u) - block);
    const u32 index = call(rt, ctx, 0x08B2C4A4u, {pool, static_cast<u32>(size)});
    const u32 slot = pool + index * 4u;
    u32 previous = 0u;
    u32 current = word(rt, slot + 0x10u);
    u32 left_in_result = slot;
    while (current != 0u) {
        const u32 current_end = word(rt, current + 4u);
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
        current = word(rt, current + 0xCu);
    }
    if (previous != 0u) put(rt, previous + 0xCu, block);
    else put(rt, slot + 0x10u, block);
    put(rt, block + 8u, previous);
    put(rt, block + 0xCu, current);
    if (current != 0u) {
        put(rt, current + 8u, block);
        give(ctx, left_in_result);
        return;
    }
    for (s32 level = 15; level >= 0; --level) {
        const u32 head = word(rt, pool + 0x10u + static_cast<u32>(level) * 4u);
        give(ctx, head);
        if (head != 0u) {
            if (index == static_cast<u32>(level)) put(rt, pool + 0x50u, block);
            break;
        }
    }
}

// Initialises a memory pool over the block at `start` (rounded up to 16) of `bytes` bytes: clears the 16 list heads and files the whole
// block as one free block. Returns the pool's previous first block (+4).
void func_08B2C8A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 pool = argument(ctx, 0);
    const u32 start = argument(ctx, 1);
    const u32 bytes = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 first = (start + 0xFu) & ~0xFu;
    const u32 size = (bytes - (first - start)) & ~0xFu;
    const u32 previous_first = word(rt, pool + 4u);
    put(rt, pool + 8u, first + size);
    put(rt, pool + 0xCu, first);
    put(rt, pool + 4u, first);
    for (u32 level = 0u; level < 16u; ++level) put(rt, pool + 0x10u + level * 4u, 0u);
    put(rt, pool + 0x50u, first);
    put(rt, pool + 0x54u, 0xFFFFFFFFu);
    const u32 index = call(rt, ctx, 0x08B2C4A4u, {pool, size});
    put(rt, pool + index * 4u + 0x10u, first);
    put(rt, first, 0u);
    const u32 end = word(rt, pool + 8u);
    put(rt, word(rt, pool + 4u) + 4u, end);
    put(rt, word(rt, pool + 4u) + 8u, 0u);
    put(rt, word(rt, pool + 4u) + 0xCu, 0u);
    give(ctx, previous_first);
}

// Moves the start of a block so that its payload (block + 0x10) is aligned: a small gap just shifts the header (+0 previous, +4 end),
// a gap of 0x20 or more is split off and filed as a free block. Returns the block to use.
void func_08B2CA08(Runtime &rt, AllegrexContext &ctx) {
    const u32 pool = argument(ctx, 0);
    u32 block = argument(ctx, 1);
    const u32 mask = argument(ctx, 2) - 1u;
    const u32 payload = block + 0x10u;
    const u32 aligned = (mask + payload) & ~mask;
    const u32 gap = aligned - payload;
    GuestFrame frame(ctx, 0x10u);
    if (payload != aligned) {
        const u32 moved = aligned - 0x10u;
        if (gap < 0x20u) {
            const u32 end = word(rt, block + 4u);
            const u32 previous = word(rt, block);
            put(rt, moved + 4u, end);
            put(rt, moved, previous);
            if (previous != 0u) put(rt, previous + 4u, moved);
            else put(rt, pool + 0xCu, moved);
            if (end < word(rt, pool + 8u)) put(rt, end, moved);
            block = moved;
        } else {
            const u32 split = call(rt, ctx, 0x08B2C42Cu, {pool, block, gap, moved, 0u});
            call(rt, ctx, 0x08B2C504u, {pool, block});
            block = split;
        }
    }
    give(ctx, block);
}

// Starts the module whose state is at 0x08D68D00 (the second and third arguments are kept at +0x54 / +0x50): creates its channel
// (+0x48) and its 0x14-byte object (+0x44). Returns 0, or 1 (no channel), 3 (start failed) or 2 (registration failed).
void func_08B2D61C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state = 0x08D68D00u;
    const u32 name = argument(ctx, 0);
    const u32 field_54 = argument(ctx, 1);
    const u32 field_50 = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    put(rt, state + 0x54u, field_54);
    put(rt, state + 0x50u, field_50);
    put(rt, state + 0x58u, 0u);
    put(rt, state + 0x40u, 0u);
    put8(rt, state + 0x4Cu, 0u);
    put(rt, state - 8u, 0u);
    put(rt, state + 0x44u, 0u);
    put(rt, state + 0x48u, 0u);
    call(rt, ctx, guest::memset, {state, 0u, 0x40u});
    call(rt, ctx, 0x08B7C830u, {state, name, 4u});
    const u32 channel = call(rt, ctx, 0x08C7AA18u, {0x08CB5438u, 0x08B2D314u, 0x20u, 0x1000u, 0x200000u, 0u});
    put(rt, state + 0x48u, channel);
    if (signed_of(channel) < 0) {
        give(ctx, 1u);
        return;
    }
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    call(rt, ctx, 0x08B2EE10u, {object, 2u, 0x200u});
    put(rt, state + 0x44u, object);
    call(rt, ctx, 0x08B2EEB8u, {object});
    if (signed_of(call(rt, ctx, 0x08B2D4E0u)) < 0) {
        call(rt, ctx, 0x08B2EE2Cu, {word(rt, state + 0x44u), 0x03415001u, state + 0x48u, 4u, 0u, 0u});
        call(rt, ctx, 0x08C7AA00u, {word(rt, state + 0x48u)});
        give(ctx, 3u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08C7A820u, {0x08CB542Cu, 0x03415001u, state + 0x48u, 4u, 0u, 0u})) < 0) {
        call(rt, ctx, 0x08B2D45Cu);
        call(rt, ctx, 0x08B2EE2Cu, {word(rt, state + 0x44u)});
        call(rt, ctx, 0x08C7AA00u, {word(rt, state + 0x48u)});
        give(ctx, 2u);
        return;
    }
    give(ctx, 0u);
}

// Removes the entry that 0x08B2E13C picks from the table of 12-byte records at 0x08D68DC0 (count at 0x08D68D88), moving the later
// ones down; runs between 0x08C7A888 and 0x08C7A8A8, the second taking what the first returned.
void func_08B2E55C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 count_address = 0x08D68D88u;
    constexpr u32 table = 0x08D68DC0u;
    u32 saved_state;
    {
        GuestFrame frame(ctx, 0x10u);
        saved_state = call(rt, ctx, 0x08C7A888u);
        const u32 index = call(rt, ctx, 0x08B2E13Cu, {frame.at(0u)});
        const u32 count = word(rt, count_address);
        const u32 last = count - 1u;
        give(ctx, count);
        for (s32 i = signed_of(index); i < signed_of(last); ++i) {
            const u32 destination = table + static_cast<u32>(i) * 12u;
            const u32 source = destination + 12u;
            const u32 first = unaligned_word(rt, source);
            const u32 second = unaligned_word(rt, source + 4u);
            const u32 third = unaligned_word(rt, source + 8u);
            put_unaligned(rt, destination, first);
            put_unaligned(rt, destination + 4u, second);
            put_unaligned(rt, destination + 8u, third);
            give(ctx, destination);
        }
        put(rt, count_address, last);
    }
    tail_call(ctx, 0x08C7A8A8u, {saved_state});
}

} // namespace st_08B24B4C
} // namespace gt::game

GT_DECOMP(0x08B24B4Cu, gt::game::st_08B24B4C::func_08B24B4C, gt::ReturnKind::Word);
GT_DECOMP(0x08B24C1Cu, gt::game::st_08B24B4C::func_08B24C1C, gt::ReturnKind::Word);
GT_DECOMP(0x08B24CF0u, gt::game::st_08B24B4C::func_08B24CF0, gt::ReturnKind::Word);
GT_DECOMP(0x08B26CA8u, gt::game::st_08B24B4C::func_08B26CA8, gt::ReturnKind::Word);
GT_DECOMP(0x08B27488u, gt::game::st_08B24B4C::func_08B27488, gt::ReturnKind::Word);
GT_DECOMP(0x08B2A034u, gt::game::st_08B24B4C::func_08B2A034, gt::ReturnKind::Word);
GT_DECOMP(0x08B2A680u, gt::game::st_08B24B4C::func_08B2A680, gt::ReturnKind::Word);
GT_DECOMP(0x08B2C504u, gt::game::st_08B24B4C::func_08B2C504, gt::ReturnKind::Word);
GT_DECOMP(0x08B2C8A0u, gt::game::st_08B24B4C::func_08B2C8A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B2CA08u, gt::game::st_08B24B4C::func_08B2CA08, gt::ReturnKind::Word);
GT_DECOMP(0x08B2D61Cu, gt::game::st_08B24B4C::func_08B2D61C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2E55Cu, gt::game::st_08B24B4C::func_08B2E55C, gt::ReturnKind::Word);
