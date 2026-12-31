// Structured rewrites of functions from 08B27780 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/types/08B2.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Clamps the three settings of the objects at self+0x40, +0x48 and +0x50 and stores them at +0x44 (at least 0x101), +0x4C (at least 1)
// and +0x54 (highest used entry of the byte table + 1, at least 4). Returns 1 when that last value had to be raised to 4.
GT_FUNCTION(0x08B27780u, build_dynamic_huffman_trees, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    GT_FRAME(0x10u);

    s32 first = signed_of(build_huffman_codes(game, self->literal_tree, 0x11Eu, 0xFu) + 1u);
    if (first < 0x101) first = 0x101;
    const Ptr<Object_08B26C84> first_object = self->literal_tree;
    self->literal_code_count = static_cast<u32>(first);
    encode_code_length_runs(game, self, first_object, static_cast<u32>(first));

    s32 second = signed_of(build_huffman_codes(game, self->distance_tree, 0x1Eu, 0xFu) + 1u);
    if (second <= 0) second = 1;
    const Ptr<Object_08B26C84> second_object = self->distance_tree;
    self->distance_code_count = static_cast<u32>(second);
    encode_code_length_runs(game, self, second_object, static_cast<u32>(second));

    func_08B276B4(game, self);
    build_huffman_codes(game, self->code_length_tree, 0x13u, 7u);

    const Ptr<Object_08B26C84> records = self->code_length_tree;
    s32 index = 0x12;
    while (index >= 0 && records[u8_at(game, data_huffman_code_length_order + static_cast<u32>(index))].key == 0u) --index;
    const s32 count = index + 1;
    const bool raised = count < 4;
    self->code_length_count = raised ? 4u : static_cast<u32>(count);
}

// Validates the settings, the table entries and the byte stream [self+0x34, self+0x38) of self with 0x08B278A0(self, value, limit).
// Returns 0 at the first failed check, else what 0x08B27AE8(self) returns.
GT_FUNCTION(0x08B27C28u, write_dynamic_block, Word, (Game &game, Ptr<Object_08B272A0> self)) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    set_output_window(game, self, self->input_remaining + 6u);

    if ((result = write_bits_2(game, self, self->final_block_flag, 1u)) == 0u) return result;
    if ((result = write_bits_2(game, self, 2u, 2u)) == 0u) return result;
    if ((result = write_bits_2(game, self, self->literal_code_count - 0x101u, 5u)) == 0u) return result;
    if ((result = write_bits_2(game, self, self->distance_code_count - 1u, 5u)) == 0u) return result;
    if ((result = write_bits_2(game, self, self->code_length_count - 4u, 4u)) == 0u) return result;

    if (self->code_length_count != 0u) {
        s32 index = 0;
        do {
            const Ptr<Object_08B26C84> record = u8_at(game, data_huffman_code_length_order + static_cast<u32>(index)) * 16u + self->code_length_tree;
            const u32 value = record->code_length;
            const u32 passed = write_bits_2(game, self, value, 3u);
            ++index;
            if (passed == 0u) return passed;
        } while (index < signed_of(self->code_length_count));
    }
      // the failed loop test

    Ptr<Object_08B27460_answer> cursor = self->dynamic_cursor;
    const Ptr<Object_08B27460_answer> end = self->dynamic_end;
    if (cursor != end) {
        do {
            const u32 opcode = cursor->opcode;
            const Ptr<Object_08B26C84> record = self->code_length_tree + opcode * 16u;
            const u32 limit = static_cast<u32>(s8_at(game, record + 0xEu));
            Ptr<Object_08B27460_answer> next = cursor + 1u;
            if ((result = write_bits_2(game, self, record->code, limit)) == 0u) return result;

            u32 operand_limit = 0u;
            if (opcode == 0x11u) operand_limit = 3u;
            else if (opcode == 0x12u) operand_limit = 7u;
            else if (opcode == 0x10u) operand_limit = 2u;
            if (operand_limit != 0u) {
                next = cursor + 2u;
                if ((result = write_bits_2(game, self, cursor->operand, operand_limit)) == 0u) return result;
            }
            cursor = next;
        } while (end != cursor);
    }
    return write_compressed_symbols(game, self);
}

// Constructor: runs the base constructor 0x08B27250, sets the vtable 0x08CD9678 and clears the word at +0xA4.
GT_FUNCTION(0x08B27F74u, Class_08CD9678_construct, Word, (Game &game, Ptr<Object_08B272A0> self)) {
    GT_FRAME(0x10u);
    func_08B27250(game, pointer_cast<Object_08B27198>(self));
    self->method_table = methods_08CD9678;
    self->work_block = 0u;
    return methods_08CD9678;
}

// Size bound for a block of at most 0x8000 bytes (second argument): built from that length and what 0x08B28068(a0, a1) returns.
GT_FUNCTION(0x08B285C8u, get_block_size_bound, Word, (Game &game, Ptr<Object_08B272A0> object, u32 length)) {
    GT_FRAME(0x10u);
    const u32 limited = length > 0x8000u ? 0x8000u : length;
    const u32 value = clamp_to_size_limit(game, object, length);
    return (((value * 4u + 2u) / 3u + 1u + limited * 2u) * 2u) + limited;
}

// Keeps the four arguments after self (+0x68, +0x6C, +0x88, +0x8C) and passes them all on to 0x08B28768.
GT_FUNCTION(0x08B28AA4u, set_buffers_and_compress, Word, (Game &game, Ptr<Object_08B272A0> self, Ptr<u8> first, u32 second, Ptr<u8> third, u32 fourth)) {
    GT_FRAME(0x10u);
    self->buffer_length = fourth;
    self->input_start = first;
    self->input_length = second;
    self->buffer_start = third;
    return compress_next_chunk(game, self);
}

// Runs 0x08B34880 and 0x08B28C04 on the object, then tail-calls 0x08B34B1C on it.
GT_FUNCTION(0x08B28CD4u, wait_for_signal_guarded, Void, (Game &game, Ptr<Object_08ACD404_1> object)) {
    {
        GT_FRAME(0x10u);
        func_08B34880(game, object);
        wait_for_signal(game, object);
    }
    func_08B34B1C(game, object);
}

// XORs the `length` bytes at `start` (a1, a2) in place with the 0x40-byte keystream of the cipher, from position key_offset (t0),
// key half t1. Returns the stack address of the next keystream byte, or 0 for an empty range.
GT_FUNCTION(0x08B296C8u, xor_salsa20_in_place, Word, (Game &game, Ptr<Object_08B2933C> self, Ptr<u8> start, u32 length, u32, u32 key_offset, u32 key_high)) {
    GT_FRAME(0x60u);
    const u32 end = start + length;
    func_08B2933C(game, self, key_high << 26, (key_high << 26) | (key_offset >> 6), key_high >> 6);
    compute_salsa20_block(game, address_of(self->salsa20_state), frame.at(0u));
    u32 index = key_offset & 0x3Fu;
    if (!(start < end)) {
        return 0u;
    }
    u32 cursor = start;
    do {
        const u32 key = u8_at(game, frame.at(0u) + index);
        const u32 data = *Ptr<u8>{cursor};
        ++index;
        *Ptr<u8>{cursor} = data ^ key;
        ++cursor;
        if (index >= 0x40u) {
            increment_64bit_counter(game, self);
            compute_salsa20_block(game, address_of(self->salsa20_state), frame.at(0u));
            index = 0u;
        }
    } while (end != cursor);
    return frame.at(0u) + index;
}

// XORs `length` bytes of `in` into `out` with the cipher keystream, from position t0, key half t1. Returns the stack address of the
// next keystream byte, or 0 with no bytes.
GT_FUNCTION(0x08B29CBCu, copy_salsa20_xor_at_offset, Word, (Game &game, Ptr<Object_08B2933C> state, Ptr<u8> out, Ptr<u8> in, u32 length, u32 key_offset, u32 key_high)) {
    GT_FRAME(0x60u);
    const u32 end = in + length;
    u32 index = key_offset & 0x3Fu;
    func_08B2933C(game, state, out, (key_high << 26) | (key_offset >> 6), key_high >> 6);
    compute_salsa20_block(game, address_of(state->salsa20_state), frame.at(0u));
    if (!(in < end)) {
        return 0u;
    }
    u32 source = in;
    u32 destination = out;
    do {
        const u32 key = u8_at(game, frame.at(0u) + index);
        const u32 data = *Ptr<u8>{source};
        ++index;
        *Ptr<u8>{destination} = data ^ key;
        ++source;
        ++destination;
        if (index >= 0x40u) {
            index = 0u;
            increment_64bit_counter(game, state);
            compute_salsa20_block(game, address_of(state->salsa20_state), frame.at(0u));
        }
    } while (source != end);
    return frame.at(0u) + index;
}

// Swaps `count` (a3) bytes between the buffer at a2 and the one at base + t0. Returns the last byte taken from the second one.
GT_FUNCTION(0x08B2A330u, swap_byte_ranges, Void, (Game &game, u32 base, u32, u32 buffer, u32 count, u32 offset)) {
    u32 other = base + offset;
    if (count == 0u) return;
    const u32 end = buffer + count;
    do {
        const u32 kept = *Ptr<u8>{buffer};
        const u32 taken = *Ptr<u8>{other};
        *Ptr<u8>{buffer} = taken;
        *Ptr<u8>{other} = kept;
        ++buffer;
        ++other;
    } while (buffer != end);
}

// Scales the unsigned difference a1 - a3 by f12, truncates it, and runs the byte swap 0x08B2A330 with that offset in t0.
GT_FUNCTION(0x08B2A370u, swap_ranges_at_scaled_offset, Void, (Game &game, u32 base, u32 high, Ptr<u8> buffer, u32 low, float scale)) {
    const u32 difference = high - low;
    const float scaled = psp_mul(static_cast<float>(difference), scale);
      // what an empty swap returns
    swap_byte_ranges(game, base, high, buffer, low, static_cast<u32>(gt::trunc_word(scaled)));
}

// With t0 = 0 tail-jumps to 0x08C4FD3C with the callback 0x08B2A3D0; otherwise keeps (a3, t0) on the stack and gives their address to
// 0x08C4FD6C with the same callback.
GT_FUNCTION(0x08B2A3ECu, shuffle_elements_3, Void, (Game &game, Ptr<u8> first, u32 second, Ptr<Object_08B1EDE8> third, u32 context, u32 extra)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08C4FD6C_4> pair = frame.at(0u);
        if (extra != 0u) {
            put(game, frame.at(0u), context);
            put(game, frame.at(4u), extra);
            shuffle_ring_elements(game, first, second, third, 0x08B2A3D0u, pair);
            return;
        }
    }
    func_08C4FD3C(game, first, second, third, 0x08B2A3D0u);
}

// Appends: when limit (a1) has room for length (a3) + 8, copies `source` (a2) to self+8 and runs 0x08B2A438(self, length, extra, 0)
// with two constants. Returns 1, or 0 when there is no room.
GT_FUNCTION(0x08B2A594u, copy_and_mix_data, Word, (Game &game, Ptr<Object_08B2A438> self, u32 limit, Ptr<u8> source, u32 length, u32 extra)) {
    GT_FRAME(0x10u);
    if (limit < length + 8u) {
        return 0u;
    }
    gt_libc_memcpy(game, address_of(self->f8), source, length);
    mix_data_block(game, self, length, extra, 0u, float_of(0x3EA770CAu), float_of(0x3F5BC524u));
    return 1u;
}

} // namespace gt::game
