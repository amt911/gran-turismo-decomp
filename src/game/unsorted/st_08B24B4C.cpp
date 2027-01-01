// Structured rewrites of functions from 08B24B4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Reads up to `requested` elements from a ring buffer (+8 read index, +0xC elements held, +0x10 data, +0x14 element size, +0x18 capacity)
// into `destination`, in two copies when the run wraps. Returns how many elements were read.
GT_FUNCTION(0x08B24B4Cu, read_elements, Word, (Game &game, Ptr<Object_08B2432C> ring, u32 destination, u32 requested)) {
    GT_FRAME(0x20u);
    u32 count = ring->count;
    if (requested < count) count = requested;
    if (count != 0u) {
        const Ptr<u8> data = ring->f10;
        const u32 index = ring->index;
        u32 element_size = ring->element_size;
        const u32 capacity = ring->capacity;
        Ptr<u8> source = data + index * element_size;
        u32 end = count + index;
        u32 run = count;
        if (capacity < end) {
            const u32 first_bytes = (capacity - index) * element_size;
            end -= capacity;
            gt_libc_memcpy(game, destination, source, first_bytes);
            destination += first_bytes;
            source = ring->f10;
            element_size = ring->element_size;
            run = end;
        }
        gt_libc_memcpy(game, destination, source, run * element_size);
        ring->index = end;
        ring->count -= count;
    }
    return count;
}

// Writes up to `requested` elements from `source` into a ring buffer (+4 write index, +0xC elements held, +0x10 data, +0x14 element size,
// +0x18 capacity), in two copies when the run wraps. Returns how many elements were written.
GT_FUNCTION(0x08B24C1Cu, write_elements, Word, (Game &game, Ptr<Object_08B2440C> ring, Ptr<u8> source, u32 requested)) {
    GT_FRAME(0x20u);
    const u32 capacity = ring->capacity;
    u32 count = capacity - ring->used_count;
    if (requested < count) count = requested;
    if (count != 0u) {
        const u32 index = ring->write_index;
        const u32 element_size = ring->element_size;
        const Ptr<Object_0880D054_2> data = ring->f10;
        u32 end = count + index;
        const Ptr<Object_0880D054_2> destination = data + index * element_size;
        if (end < capacity) {
            gt_libc_memcpy(game, destination, source, element_size * count);
        } else {
            const u32 first_bytes = element_size * (capacity - index);
            end -= capacity;
            gt_libc_memcpy(game, destination, source, first_bytes);
            source += first_bytes;
            const Ptr<Object_0880D054_2> start = ring->f10;
            if (end != 0u) {
                const u32 bytes = ring->element_size * end;
                gt_libc_memcpy(game, start, source, bytes);
            }
        }
        ring->write_index = end;
        ring->used_count = count + ring->used_count;
    }
    return count;
}

// Elements of a ring buffer (+4 write index, +0xC held, +0x18 capacity) that can be written in one run: the free space, cut at the wrap.
GT_FUNCTION(0x08B24CF0u, get_contiguous_free_count, Word, (Game &game, Ptr<Object_08B24678_1> ring)) {
    const u32 capacity = ring->capacity;
    u32 room = capacity - ring->used_count;
    const u32 end = room + ring->offset;
    if (capacity < end) room -= end - capacity;
    return room;
}

// Calls 0x08B26C84(record, index) on the first `total - 1` records of 16 bytes and numbers each one from 1 at +6;
// the last record gets the same call (as a tail call) without a number.
GT_FUNCTION(0x08B26CA8u, init_tree_nodes, Void, (Game &game, Ptr<Object_08B26C84> record, u32 record_count)) {
    const u32 last = record_count - 1u;
    {
        GT_FRAME(0x10u);
        if (signed_of(last) > 0) {
            u32 index = 0u;
            do {
                init_tree_node(game, record, index);
                ++index;
                record->next = index;
                ++record;
            } while (index != last);
        }
    }
    init_tree_node(game, record, last);
}

// Flushes the pending count at +0x3E of the object in steps: each step is a 0x08B27474 / 0x08B27444 pair with a code (0x11 or 0x12) and a
// 0x08B27474 with the length; the last one or two units are sent with the code at +0x3C. The count ends at 0.
GT_FUNCTION(0x08B27488u, flush_zero_length_run, Void, (Game &game, Ptr<Object_08B272A0> object)) {
    GT_FRAME(0x20u);
    u32 left = object->pending_count;
    while (left > 2u) {
        u32 step = left;
        if (left < 11u) {
            func_08B27474(game, object, 0x11u);
            count_code_length_symbol(game, object, 0x11u);
            func_08B27474(game, object, left - 3u);
        } else {
            func_08B27474(game, object, 0x12u);
            count_code_length_symbol(game, object, 0x12u);
            u32 length = 0x7Fu;
            step = 0x8Au;
            const bool fits = left < 0x8Bu;
            if (fits) {
                step = left;
                length = left - 0xBu;
            }
            func_08B27474(game, object, length);
        }
        const u32 remaining = u32(object->pending_count) - step;
        object->pending_count = remaining;
        left = remaining & 0xFFFFu;
    }
    if (left == 2u) {
        func_08B27474(game, object, object->pending_length);
        count_code_length_symbol(game, object, object->pending_length);
    }
    if (left != 0u) {
        func_08B27474(game, object, object->pending_length);
        count_code_length_symbol(game, object, object->pending_length);
    }
    object->pending_count = 0u;
}

// Splits a packed 0xBBGGRR color into three floats in 0..1 and passes them to 0x08B29ECC (RGB to HSV), which writes the hue,
// saturation and value through the three pointers that follow the color.
GT_FUNCTION(0x08B2A034u, convert_packed_color_to_hsv, Void, (Game &game, u32 color, Ptr<float> hue_out, Ptr<float> saturation_out, Ptr<float> value_out)) {
    const u32 red = color & 0xFFu;
    const u32 green = (color >> 8) & 0xFFu;
    const u32 blue = (color >> 16) & 0xFFu;
    convert_rgb_to_hsv(game, hue_out, saturation_out, value_out, static_cast<float>(red) / 255.0f, static_cast<float>(green) / 255.0f, static_cast<float>(blue) / 255.0f);
}

// Decodes in place a protected buffer [data, data_end) with a key, an optional extra pass (flag) and two scales, then checks the CRC-32
// of what follows its two header words. Returns data_end - 8 when the checksum matches, else -1.
GT_FUNCTION(0x08B2A680u, decrypt_and_verify_buffer, Word, (Game &game, Ptr<Object_08B2A680> data, u32 data_end, u32 key, u32 flag_word, float scale, float first_scale)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x13E0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08B1EDE8, local_4, 4u);
    GT_LOCAL(Object_08B1EDE8, local_9CC, 0x9CCu);
    const Ptr<Object_08B2A634> checksum_field = address_of(data->checksum);
    const Ptr<u8> body = address_of(data->body);
    const u32 length_after_first = data_end - 4u;
    const u32 body_length = data_end - 8u;
    swap_ranges_at_scaled_offset(game, data, data_end, pointer_cast<u8>(data), 4u, first_scale);
    if (flag != 0u) {
        func_08B1EDE0(game, address_of(local_4), key ^ __builtin_bswap32(data->encrypted_key));
        unshuffle_elements_2(game, checksum_field, length_after_first, &local_4, 0u, 0u);
    }
    swap_ranges_at_scaled_offset(game, checksum_field, length_after_first, pointer_cast<u8>(checksum_field), 4u, scale);
    const u32 seed_word = data->encrypted_key;
    const u32 seed = __builtin_bswap32(data->checksum.checksum) + __builtin_bswap32(seed_word);
    local_4.state[0] = seed_word;
    func_08B1EDE0(game, address_of(local_9CC), seed);
    const u32 header = data->encrypted_key;
    local_0 = __builtin_bswap32(data->checksum.checksum) ^ __builtin_bswap32(header);
    local_4.state[0] = header;
    decode_bytes_add_then_xor(game, body, body_length, &local_9CC, address_of(local_0));
    checksum_field->checksum = __builtin_bswap32(key ^ __builtin_bswap32(checksum_field->checksum));
    const u32 crc = gt_game_crc32(game, 0u, body, body_length);
    return crc == __builtin_bswap32(checksum_field->checksum) ? body_length : 0xFFFFFFFFu;
}

// Puts a free block (+4 end, +8 previous, +0xC next) into the pool's list for its size class (heads at +0x10), kept sorted by size
// and then address; the block at +0x50 is replaced when it goes last in the highest used class.
GT_FUNCTION(0x08B2C504u, insert_free_block_by_size, Void, (Game &game, Ptr<Object_08B2C2E0> pool, Ptr<Object_08B2C42C_1> block)) {
    GT_FRAME(0x10u);
    const s32 size = signed_of(block->next - block);
    const u32 index = get_size_class_index(game, pool, static_cast<u32>(size));
    const u32 slot = pool + index * 4u;
    Ptr<Object_08B2C42C_1> previous = 0u;
    Ptr<Object_08B2C42C_1> current = pool->free_lists[index];
    u32 left_in_result = slot;
    while (current != 0u) {
        const u32 current_end = current->next;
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
        current = current->next_free;
    }
    if (previous != 0u) previous->next_free = block;
    else pool->free_lists[index] = block;
    block->previous_free = previous;
    block->next_free = current;
    if (current != 0u) {
        current->previous_free = block;
        return;
    }
    for (s32 level = 15; level >= 0; --level) {
        const u32 head = pool->free_lists[level];
        if (head != 0u) {
            if (index == static_cast<u32>(level)) pool->boundary_block = block;
            break;
        }
    }
}

// Initialises a memory pool over the block at `start` (rounded up to 16) of `bytes` bytes: clears the 16 list heads and files the whole
// block as one free block. Returns the pool's previous first block (+4).
GT_FUNCTION(0x08B2C8A0u, init_memory_pool, Word, (Game &game, Ptr<Object_08B2C2E0> pool, u32 start, u32 bytes)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B2C42C_1> first = (start + 0xFu) & ~0xFu;
    const u32 size = (bytes - (first - start)) & ~0xFu;
    const Ptr<Object_08B2C42C_1> previous_first = pool->first_free_block;
    pool->f8 = first + size;
    pool->fC = first;
    pool->first_free_block = first;
    for (u32 level = 0u; level < 16u; ++level) pool->free_lists[level] = 0u;
    pool->boundary_block = first;
    pool->min_block_size = 0xFFFFFFFFu;
    const u32 index = get_size_class_index(game, pool, size);
    pool->free_lists[index] = first;
    first->previous = 0u;
    const Ptr<Object_08B2C42C_1> end = pool->f8;
    pool->first_free_block->next = end;
    pool->first_free_block->previous_free = 0u;
    pool->first_free_block->next_free = 0u;
    return previous_first;
}

// Moves the start of a block so that its payload (block + 0x10) is aligned: a small gap just shifts the header (+0 previous, +4 end),
// a gap of 0x20 or more is split off and filed as a free block. Returns the block to use.
GT_FUNCTION(0x08B2CA08u, align_block_payload, Word, (Game &game, Ptr<Object_08B2C2E0> pool, Ptr<Object_08B2C42C_1> block, u32 alignment)) {
    const u32 mask = alignment - 1u;
    const u32 payload = block + 0x10u;
    const u32 aligned = (mask + payload) & ~mask;
    const u32 gap = aligned - payload;
    GT_FRAME(0x10u);
    if (payload != aligned) {
        const Ptr<Object_08B2C42C_1> moved = aligned - 0x10u;
        if (gap < 0x20u) {
            const Ptr<Object_08B2C42C_1> end = block->next;
            const Ptr<Object_08B2C42C_1> previous = block->previous;
            moved->next = end;
            moved->previous = previous;
            if (previous != 0u) previous->next = moved;
            else pool->fC = moved;
            if (end < pool->f8) end->previous = moved;
            block = moved;
        } else {
            const Ptr<Object_08B2C42C_1> split = split_block_at_offset(game, pool, block, gap);
            insert_free_block_by_size(game, pool, block);
            block = split;
        }
    }
    return block;
}

// Starts the module whose state is at 0x08D68D00 (the second and third arguments are kept at +0x54 / +0x50): creates its channel
// (+0x48) and its 0x14-byte object (+0x44). Returns 0, or 1 (no channel), 3 (start failed) or 2 (registration failed).
GT_FUNCTION(0x08B2D61Cu, start_usb_module, Word, (Game &game, Ptr<u8> name, u32 field_54, u32 field_50)) {
    constexpr Ptr<Object_08B2D61C_state> state = &g_usb_module_state;
    GT_FRAME(0x20u);
    state->f54 = field_54;
    state->f50 = field_50;
    state->f58 = 0u;
    state->f40 = 0u;
    state->f4C = 0u;
    put(game, state - 8u, 0u);
    state->f44 = 0u;
    state->f48 = 0u;
    gt_libc_memset(game, address_of(state->f0), 0u, 0x40u);
    libc_strncpy(game, address_of(state->f0), name, 4u);
    const s32 channel = platform::create_thread(game, text_08CB5438, 0x08B2D314u, 0x20u, 0x1000, 0x200000u, 0u);
    state->f48 = channel;
    if (channel < 0) {
        return 1u;
    }
    const Ptr<Object_08B2EDD4> object = static_cast<u32>(operator_new(game, 0x14u));
    init_module_entry(game, object, 2u, 0x200u);
    state->f44 = object;
    step_module_load(game, object);
    if (signed_of(start_usb_device(game)) < 0) {
        unload_module_2(game, state->f44);
        platform::terminate_delete_thread(game, state->f48);
        return 3u;
    }
    if (platform::devctl(game, text_08CB542C, 0x03415001u, state + 0x48u, 4, 0u, 0) < 0) {
        stop_usb_drivers(game);
        unload_module_2(game, state->f44);
        platform::terminate_delete_thread(game, state->f48);
        return 2u;
    }
    return 0u;
}

// Removes the entry that 0x08B2E13C picks from the table of 12-byte records at 0x08D68DC0 (count at 0x08D68D88), moving the later
// ones down; runs between platform::cpu_suspend_intr and platform::cpu_resume_intr, the second taking what the first returned.
GT_FUNCTION(0x08B2E55Cu, unregister_thread_stack_range, Void, (Game &game)) {
    constexpr Ptr<Object_08B2E55C_count_address> count_address = &g_thread_stack_range_count;
    constexpr u32 table = &g_thread_stack_range_table;
    u32 saved_state;
    {
        GT_SHARED_FRAME(0x10u);
        saved_state = platform::cpu_suspend_intr(game);
        const u32 index = find_range_index(game, frame.at(0u));
        const u32 count = count_address->count;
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
        count_address->count = last;
    }
    platform::cpu_resume_intr(game, saved_state);
}

} // namespace gt::game
