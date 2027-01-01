// Functions from 08B28000 on, in address order.
#include "gt/globals/08C93.hpp"
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Class_08CD9678_free_work_block(this): frees +0xA4 (gt_libc_free) when set and clears it.
GT_FUNCTION(0x08B28030u, Class_08CD9678_free_work_block, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    const Ptr<Object_08B27F4C_1> block = self->work_block;
    if (block == 0u) return;
    GT_FRAME(0x10u);
    (void)gt_libc_free(game, block);
    self->work_block = 0u;
}

// 0x08B28470 (a0 = object with a buffer at +0x5C and a length at +0x64, a1 = a value): init_all_tree_nodes(a0, a1),
// reset_symbol_buffer(a0) and func_08B27460(a0) start it; while bytes remain, compress_lz77_step(a0, cursor, remaining)
// consumes them (a negative answer answers 0); then append_halfword(a0, 0x100) gates count_literal_symbol / build_dynamic_huffman_trees /
// write_dynamic_block, whose non-zero answer is 1. v0 = 0 or 1.
GT_FUNCTION(0x08B28470u, compress_buffer, Word, (Game &game, Ptr<Object_08B272A0> self)) {
    GT_FRAME(0x10u);
    init_all_tree_nodes(game, self);
    reset_symbol_buffer(game, self);
    func_08B27460(game, self);
    u32 remaining = self->input_remaining;
    Ptr<u8> cursor = self->input_cursor;
    while (remaining != 0u) {
        const s32 got = static_cast<s32>(compress_lz77_step(game, self, cursor, remaining));
        remaining -= static_cast<u32>(got);
        if (got < 0) {
            return 0u;
        }
        cursor += static_cast<u32>(got);
    }
    u32 result = 0u;
    if (append_halfword(game, self, 0x100u) != 0u) {
        count_literal_symbol(game, self, 0x100u);
        build_dynamic_huffman_trees(game, self);
        result = write_dynamic_block(game, self) != 0u ? 1u : 0u;
    }
    return result;
}

// 0x08B28524 (a0 = object): the +4 count must be positive; 0x08B28470 answering non-zero gives 1. Otherwise, when +0x64 is
// above 0xFFFF it is clamped and 0x8000 bytes from the buffer at +0x5C (starting 0x7FFF in) are pushed through
// 0x08B272D4 one at a time. v0 = 0x08B279BC's answer, or 1 on the early exit.
GT_FUNCTION(0x08B28524u, compress_or_store_block, Word, (Game &game, Ptr<Object_08B272A0> self)) {
    GT_FRAME(0x10u);
    u32 result;
    if (static_cast<s32>(self->compression_mode) > 0 && compress_buffer(game, self) != 0u) {
        result = 1u;
    } else {
        if (static_cast<s32>(self->compression_mode) > 0 && 0xFFFFu < self->input_remaining) {
            self->input_remaining = 0xFFFFu;
            self->final_block_flag = 0u;
            reset_match_table(game, self);
            u32 cursor = self->input_cursor + 0x7FFFu;
            for (u32 remaining = 0x8000u; remaining != 0u; --remaining) {
                insert_window_byte(game, self, *Ptr<u8>{cursor});
                ++cursor;
            }
        }
        result = write_stored_block(game, self);
    }
    return result;
}

// Class_08CD9678_allocate_work_buffers(this) -> 1 when gt_libc_malloc(get_block_size_bound(this, n) + 0x2D1C) gives a block (stored at +0xA4; then set_work_buffers(this, block) and
// set_up_work_buffers(this, block + 0x2D1C, n)), else 0; n = the word +0x6C, or (byte +0x57 clear) +0x60 clamped to 65535.
GT_FUNCTION(0x08B28628u, Class_08CD9678_allocate_work_buffers, Word, (Game &game, Ptr<Object_08B272A0> self)) {
    u32 n = self->input_length;
    if (self->input_flag == 0u) {
        n = self->size_limit;
        if (65533u < n - 1u) n = 65535u;
    }
    GT_FRAME(0x10u);
    const u32 size = get_block_size_bound(game, self, n);
    const Ptr<Object_08B27F4C_1> block = static_cast<u32>(gt_libc_malloc(game, size + 11548u));
    self->work_block = block;
    if (block == 0u) return 0u;
    (void)set_work_buffers(game, self, block);
    (void)set_up_work_buffers(game, self, address_of(self->work_block->f2D1C), n);
    return 1u;
}

// Writes a four-byte tag (0xC5, 0xEE, 0xF7, 0xFF) at a1, then the negated flags word at self + 0x6C big-endian at
// a1 + 4; v0 is that negated value.
GT_FUNCTION(0x08B286BCu, write_tagged_trailer, Void, (Game &game, Ptr<Object_08B272A0> self, Ptr<Object_08B286BC_1> out)) {
    out->tag_byte_0 = 0xFFFFFFC5u;
    out->tag_byte_1 = 0xFFFFFFEEu;
    out->tag_byte_2 = 0xFFFFFFF7u;
    out->tag_byte_3 = 0xFFFFFFFFu;
    const u32 value = 0u - self->input_length;
    out->value_byte_0 = value;
    out->value_byte_1 = value >> 8;
    out->value_byte_2 = value >> 16;
    out->value_byte_3 = value >> 24;
}

// Writes the 25-byte record at a1 from the value word a2: bytes 4..7 hold a2's bytes, byte 8 is the kind of the tag word
// at self+4 (0 -> 4, 9 -> 2, anything else -> 3), and bytes 0..3 and 9 are fixed. Leaves v0 = 0xFFFFFF8B and v1 = 8.
GT_FUNCTION(0x08B28704u, write_gzip_header, Void, (Game &game, Ptr<Object_08B272A0> self, Ptr<Object_08B28704_1> record, u32 value)) {
    const u32 tag = self->compression_mode;
    u32 kind = 4u;
    if (tag != 0u) kind = (tag == 9u) ? 2u : 3u;
    record->f9 = 0xFFu;
    record->magic_byte_0 = 0x1Fu;
    record->f1 = 0x8Bu;
    record->f2 = 8u;
    record->flags = 0u;
    record->value_byte_0 = value;
    record->value_byte_1 = (value >> 8) & 0xFFu;
    record->value_byte_2 = (value >> 16) & 0xFFu;
    record->value_byte_3 = value >> 24;
    record->kind = kind;
}

// One read step of the platform's binary stream reader: consumes buffered bytes into records, updates checksums and
// returns 1 when progress was made, 0 when a virtual check or the buffer space fails. Argument: self (the reader).
GT_FUNCTION(0x08B28768u, compress_next_chunk, Word, (Game &game, Ptr<Object_08B272A0> self)) {
    GT_FRAME(0x20u);
    self->f98 = 0u;
    u32 pending = self->f56;
    if (pending != 0u) {
        if (call_virtual(game, self, 8u, {self}).v0 == 0u) return 0u;
        reset_match_table(game, self);
        pending = self->f56;
    }
    const u32 mode_entry = table_compression_mode_entries[self->compression_mode];
    const Ptr<u8> buffer = self->buffer_start;
    const u32 end = buffer + self->buffer_length;
    self->budget = mode_entry;
    Ptr<u8> consumed = self->input_start;
    u32 left = self->input_length;
    Ptr<u8> at = buffer;
    if ((pending & 0xFFu) != 0u) {
        const u32 state = self->compression_state;
        self->f56 = 0u;
        if (state == 2u) {
            if (signed_of(end - at) < 2) {
                call_virtual(game, self, 0xCu, {self});
                return 0u;
            }
            write_zlib_header(game, self, pointer_cast<Object_08B27E00_1>(at));
            at += 2u;
        } else if (state == 3u) {
            if (signed_of(end - at) < 8) {
                call_virtual(game, self, 0xCu, {self});
                return 0u;
            }
            write_tagged_trailer(game, self, pointer_cast<Object_08B286BC_1>(at));
            at += 8u;
        } else if (state == 1u) {
            if (signed_of(end - at) < 0xA) {
                call_virtual(game, self, 0xCu, {self});
                return 0u;
            }
            write_gzip_header(game, self, pointer_cast<Object_08B28704_1>(at), self->fC);
            at += 0xAu;
        }
    }
    for (;;) {
        u32 credit = self->size_limit;
        if (0xFFFDu < credit - 1u) credit = 0xFFFFu;  // 0 or above 0xFFFE
        const bool fits = !(credit < left);
        const u32 remaining = end - at;
        self->input_cursor = consumed;
        self->final_block_flag = 0u;
        if (self->input_flag != 0u) {
            if (fits) {
                self->final_block_flag = 1u;
                credit = left;
            }
        } else {
            credit = left;
        }
        self->input_remaining = credit;
        self->output_limit = remaining;
        self->output_base = at;
        if (compress_or_store_block(game, self) == 0u) {
            call_virtual(game, self, 0xCu, {self});
            return 0u;
        }
        const u32 taken = self->input_remaining;
        self->bit_flags = self->bit_position;
        at = self->output_cursor;
        left -= taken;
        consumed += taken;  // the delay slot of the loop test
        if (left != 0u) continue;
        break;
    }
    self->total_input_length += self->input_length;
    self->output_limit = end - at;
    self->output_base = at;
    left = at;
    if (self->final_block_flag != 0u) {
        set_output_window(game, self, 0u);
        if (pad_to_byte_boundary(game, self) == 0u) {
            call_virtual(game, self, 0xCu, {self});
            return 0u;
        }
        at = self->output_cursor;
        left = at;
    }
    const u32 state = self->compression_state;
    if (state == 1u) {
        const u32 answer = gt_game_crc32(game, self->crc32_checksum, self->input_start, self->input_length);
        self->crc32_checksum = answer;
        if (self->final_block_flag != 0u) {
            if (signed_of(end - left) < 8) {
                call_virtual(game, self, 0xCu, {self});
                return 0u;
            }
            *at = answer & 0xFFu;
            at[1u] = (answer >> 8u) & 0xFFu;
            at[2u] = (answer >> 16u) & 0xFFu;
            at[3u] = answer >> 24u;
            const u32 total = self->total_input_length;
            at[4u] = total & 0xFFu;
            at[5u] = (total >> 8u) & 0xFFu;
            at[6u] = (total >> 16u) & 0xFFu;
            at[7u] = total >> 24u;
            at += 8u;
        }
    } else if (state == 2u) {
        const u32 answer = update_adler32(game, self->adler32_checksum, self->input_start, self->input_length);
        self->adler32_checksum = answer;
        if (self->final_block_flag != 0u) {
            if (signed_of(end - left) < 4) {
                call_virtual(game, self, 0xCu, {self});
                return 0u;
            }
            *at = answer >> 24u;
            at[1u] = (answer >> 16u) & 0xFFu;
            at[2u] = (answer >> 8u) & 0xFFu;
            at[3u] = answer & 0xFFu;
            at += 4u;
        }
    }
    if (self->final_block_flag != 0u) call_virtual(game, self, 0xCu, {self});
    const u32 written = at - self->buffer_start;
    self->f98 = 1u;
    self->compressed_size = written;
    return 1u;
}

GT_FUNCTION(0x08B28ACCu, construct_and_compress, Word, (Game &game, Ptr<Object_08B272A0> self, Ptr<u8> first, u32 second, Ptr<u8> third, u32 fourth)) {
    {
        GT_FRAME(0x20u);
        func_08B27250(game, pointer_cast<Object_08B27198>(self));
        self->method_table = methods_08CD9678;
        self->work_block = 0u;
    }
    return set_buffers_and_compress(game, self, first, second, third, fourth);
}

GT_FUNCTION(0x08B28B44u, construct_and_compress_copy, Word, (Game &game, Ptr<Object_08B272A0> self, Ptr<u8> first, u32 second, Ptr<u8> third, u32 fourth)) {
    {
        GT_FRAME(0x20u);
        func_08B27250(game, pointer_cast<Object_08B27198>(self));
        self->method_table = methods_08CD9678;
        self->work_block = 0u;
    }
    return set_buffers_and_compress(game, self, first, second, third, fourth);
}

// Stores the byte at +0x57 and the two words at +0x68 and +0x6C of `self`, then 0x08B28768(self) finishes.
GT_FUNCTION(0x08B28BBCu, set_input_and_compress, Word, (Game &game, Ptr<Object_08B272A0> self, Ptr<u8> first, u32 second, u32 byte)) {
    GT_FRAME(0x10u);
    self->input_flag = byte;
    self->input_start = first;
    self->input_length = second;
    return compress_next_chunk(game, self);
}

GT_FUNCTION(0x08B28BE0u, func_08B28BE0, Void, (Game &game)) {
    func_08B346B4(game);
}

// pulse_waiter_or_set_pending(this): pulse_first_waiter(this) when the byte at +0x28 is set, else sets the byte at +0x29.
GT_FUNCTION(0x08B28BE8u, pulse_waiter_or_set_pending, Void, (Game &game, Ptr<Object_08ACD404_1> self)) {
    if (self->is_waiting != 0u) {
        pulse_first_waiter(game, self);
        return;
    }
    self->is_pending = 1u;
}

// wait_for_signal(this): clears the pending byte at +0x29 if set; otherwise wait_releasing_lock(this) with the
// busy byte at +0x28 held.
GT_FUNCTION(0x08B28C04u, wait_for_signal, Void, (Game &game, Ptr<Object_08ACD404_1> self)) {
    const u32 pending = self->is_pending;
    if (pending != 0u) {
        self->is_pending = 0u;
        return;
    }
    self->is_waiting = 1u;
    {
        GT_FRAME(0x10u);
        wait_releasing_lock(game, self);
    }
    self->is_waiting = 0u;
}

GT_FUNCTION(0x08B28C44u, wait_for_signal_locked, Word, (Game &game, Ptr<Object_08ACD404_1> self)) {
    {
        GT_FRAME(0x10u);
        (void)RecursiveLock_acquire(game, self);
        (void)wait_for_signal(game, self);
    }
    return static_cast<u32>(RecursiveLock_release(game, self));
}

GT_FUNCTION(0x08B28C74u, signal_waiter_locked, Word, (Game &game, Ptr<Object_08ACD404_1> self)) {
    {
        GT_FRAME(0x10u);
        (void)RecursiveLock_acquire(game, self);
        (void)pulse_waiter_or_set_pending(game, self);
    }
    return static_cast<u32>(RecursiveLock_release(game, self));
}

// 0x08B28CA4: base constructor, clears +0x28/+0x29, tail func_08B34B1C(this); v0 = the constructor's.
GT_FUNCTION(0x08B28CA4u, construct_base_clearing_flag_bytes, Word, (Game &game, Ptr<Object_08ACD404_1> self)) {
    GT_FRAME(0x10u);
    func_08B34880(game, self);
    self->is_waiting = 0u;
    self->is_pending = 0u;
    frame.close();
    return func_08B34B1C(game, self);
}

GT_FUNCTION(0x08B28D04u, signal_waiter_guarded, Void, (Game &game, Ptr<Object_08ACD404_1> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B34880(game, self);
        (void)pulse_waiter_or_set_pending(game, self);
    }
    func_08B34B1C(game, self);
}

// RecursiveLock_reset(this) -> reset_recursive_lock_record(this), after which the bytes at +0x29 and +0x28 are cleared.
GT_FUNCTION(0x08B28D34u, RecursiveLock_reset, Word, (Game &game, Ptr<Object_08ACD404_1> self)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = reset_recursive_lock_record(game, self);
    }
    self->is_pending = 0u;
    self->is_waiting = 0u;
    return result;
}

GT_FUNCTION(0x08B28D60u, func_08B28D60, Void, (Game &game)) {
    func_08B346B4(game);
}

// RecursiveLock_reset with other constants:
GT_FUNCTION(0x08B28D68u, reset_record_and_flags, Word, (Game &game, Ptr<Object_08ACD404_1> self)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = reset_recursive_lock_record(game, self);
    }
    self->is_pending = 0u;
    self->is_waiting = 0u;
    return result;
}

GT_FUNCTION(0x08B28DC4u, LightMutex_delete_mutex, Word, (Game &game, u32 object)) {
    return func_08B344D8(game, object);
}

GT_FUNCTION(0x08B28DCCu, LightMutex_create, Word, (Game &game, Ptr<Object_08ACD7F4_1> self)) {
    return create_mutex_3(game, self);
}

GT_FUNCTION(0x08B28DD4u, func_08B28DD4, Word, (Game &game, u32 object)) {
    return func_08B344D8(game, object);
}

GT_FUNCTION(0x08B28DDCu, func_08B28DDC, Word, (Game &game, Ptr<Object_08ACD7F4_1> self)) {
    return create_mutex_3(game, self);
}

GT_FUNCTION(0x08B28DE4u, add_scaled_difference, Void, (Game &game, Ptr<Object_08B28DE4> self, float target, float scale)) {
    const float compared = self->compared;
    const float total = self->f0;
    bits(self->f0) = bits_of(total + hot::psp_mul(target - compared, scale));
}

// 0x08B28E38 (a0 = this, input..f15): f13 = f15 - f14, f20 = f14, and 0x08B28E04(1) is asked with input = input - *(this + 8) - f14
// and that f13; f20 = (f14 + its f0) * f13 is added to the float at this. v0 = this.
GT_FUNCTION(0x08B28E38u, accumulate_wrapped_value, Word, (Game &game, Ptr<Object_08B28E38> self, float input, float factor, float low, float high)) {
    GT_FRAME(0x20u);
    const float range = high - low;
    const float base = self->base;
    const float relative_input = input - base - low;
    const float result = compute_float_remainder(game, 1u, relative_input, range);
    const float grown = low + result;
    const float value = self->f0;
    const float new_total = value + hot::psp_mul(grown, factor);
    self->f0 = new_total;
    return self;
}

// Clamps the float at +8 to [f12, f13].
GT_FUNCTION(0x08B28EA0u, clamp_value_2, Word, (Game &game, Ptr<Object_08B28EA0> self, float lower_limit, float upper_limit)) {
    float value = self->f8;
    if (value < lower_limit) {
        value = lower_limit;
        self->f8 = lower_limit;
    }
    if (upper_limit < value) self->f8 = upper_limit;
    return self;
}

// Float 8 of this is moved by the callee's float result (f0), with the argument vector (f12 - low, f13 - low); v0 = this.
GT_FUNCTION(0x08B28ED4u, update_float_member_through_range_callee, Word, (Game &game, Ptr<Object_08B28ED4> self, float low, float high)) {
    const float x = self->f8 - low;
    const float y = high - low;
    GT_FRAME(0x20u);
    const float r = call_pointer(game, 0x08B28E04u, {1u}, {x, y}).f0;
    const float updated = low + r;
    self->f8 = updated;
    return self;
}

// Adds a float to the value at a0; returns a0.
GT_FUNCTION(0x08B28F20u, func_08B28F20, Word, (Game &game, Ptr<float> self, float amount)) {
    const float sum = *self + amount;
    *self = sum;
    return self;
}

// value -= rate * step; returns the object.
GT_FUNCTION(0x08B28F34u, subtract_scaled_rate, Word, (Game &game, Ptr<Object_08B28F34> self, float step)) {
    const float rate = self->rate;
    const float value = self->f0;
    const float change = hot::psp_mul(rate, step);
    self->f0 = value - change;
    return self;
}

// Damped step on the three floats at a0 (x, y, z), k = f12, damping = f13: x is cleared, s = y + x*k,
// y' = s - s*(k*f13) is stored at +4, z' = z + k*y' at +8. v0 = a0.
GT_FUNCTION(0x08B28F50u, step_damped_motion, Void, (Game &game, Ptr<Vector3> record, float k, float damping)) {
    const float x = record->x;
    float y = record->y;
    float z = record->z;
    record->x = 0.0f;
    const float xk = hot::psp_mul(x, k);
    const float sum = y + xk;
    const float scale = hot::psp_mul(k, damping);
    const float product = hot::psp_mul(sum, scale);
    y = sum - product;
    const float travel = hot::psp_mul(k, y);
    z = z + travel;
    bits(record->y) = bits_of(y);
    bits(record->z) = bits_of(z);
}

// One damped integration step of a three-float state.
GT_FUNCTION(0x08B28F8Cu, integrate_damped_state, Word, (Game &game, Ptr<Vector3> self, float step, float damping_rate, float stiffness)) {
    const float gain = hot::psp_mul(step, stiffness);
    const float input = self->x;
    const float velocity = self->y;
    const float damping = hot::psp_mul(step, damping_rate);
    const float push = hot::psp_mul(input, gain);
    const float position = self->z;
    self->x = 0.0f;
    float next = velocity + push;
    next = next - hot::psp_mul(next, damping);
    const float travel = hot::psp_mul(step, next);
    self->y = next;
    self->z = position + travel;
    return self;
}

// linear interpolation from `start` to `end` by `weight`
GT_FUNCTION(0x08B28FCCu, func_08B28FCC, Float, (Game &, float start, float end, float weight)) {
    return start + hot::psp_mul(weight, end - start);
}

// 0x08B28FDC (f12..f16 arguments, one float answer): x = (f13 - f12) - f15; e = f16 - f15;
// r = 0x08B28E04(1; x, e, f14, f15, f16); result = f12 + f14 * (f15 + r), with the entry values of f12 / f14 / f15.
GT_FUNCTION(0x08B28FDCu, wrap_and_scale_value, Float, (Game &game, float saved22, float input, float saved21, float saved20, float high)) {
    float low_copy = 0.0f;
    float scale_copy = 0.0f;
    float base_copy = 0.0f;
    const float x = (input - saved22) - saved20;
    const float e = high - saved20;
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(float, local_18, 0x18u);
    // The prologue spills ra, f20, f21 and f22 (the caller's values, before any move) to the frame before the call.
    local_10 = low_copy;
    local_14 = scale_copy;
    local_18 = base_copy;
    // The asm moves f22 = f12, f21 = f14, f20 = f15 before the call: the callee sees those.
    base_copy = saved22;
    scale_copy = saved21;
    low_copy = saved20;
    const float r = compute_float_remainder(game, 1u, x, e);
    const float total = saved20 + r;
    return saved22 + hot::psp_mul(saved21, total);
}

// blend_value_toward_target(a in $f12, b in $f13, this) -> this, after this->float8 = func_08B28FCC(this->float8, a, b).
GT_FUNCTION(0x08B29034u, blend_value_toward_target, Word, (Game &game, Ptr<Object_08B29034> self, float a, float b)) {
    GT_FRAME(0x10u);
    const float blended = func_08B28FCC(game, self->z_position, a, b);
    self->z_position = blended;
    return self;
}

// Sets two values and clears the two after them.
GT_FUNCTION(0x08B292B0u, func_08B292B0, Void, (Game &game, Ptr<Object_08B292B0> self, u32, u32 value, u32 a3)) {
    self->f1C = a3;
    self->f24 = 0u;
    self->f18 = value;
    self->f20 = 0u;
}

GT_FUNCTION(0x08B292C4u, func_08B292C4, Word, (Game &game, Ptr<u8> dest)) {
    return gt_libc_memset(game, dest, 0u, 64u);
}

GT_FUNCTION(0x08B292D0u, func_08B292D0, Word, (Game &game, Ptr<u8> dest)) {
    return gt_libc_memset(game, dest, 0u, 64u);
}

// copy_record_bytes with other constants:
GT_FUNCTION(0x08B292DCu, copy_64_bytes, Word, (Game &game, u32 dst, u32 src)) {
    for (u32 offset = 0u; offset < 64u; offset += 4u) put(game, dst + offset, word(game, src + offset));
    return dst;
}

// The 64-bit value kept at +0x20.
GT_FUNCTION(0x08B29320u, get_64bit_value, DoubleWord, (Game &game, Ptr<Object_08B29320> self)) {
    const u32 high = self->high;
    const u32 low = self->low;
    return pair(low, high);
}

GT_FUNCTION(0x08B2933Cu, func_08B2933C, Void, (Game &game, Ptr<Object_08B2933C> self, Ptr<u8>, u32 low, u32 high)) {
    self->counter_high = high;
    self->f20 = low;
}

GT_FUNCTION(0x08B29348u, increment_64bit_counter, Void, (Game &game, Ptr<Object_08B2933C> self)) {
    const u32 answer = self->f20 + 1u;
    self->f20 = answer;
    if (answer != 0u) return;
    const u32 answer_2 = self->counter_high + 1u;
    self->counter_high = answer_2;
}

GT_FUNCTION(0x08B29798u, apply_salsa20_keystream, Void, (Game &game, Ptr<Object_08B2933C> self, u32 data, u32 length)) {
    GT_FRAME(0x50u);
    const u32 stream = frame.at(0u);
    // XORs `data` with the key stream the callee leaves at frame + 0 (0x40 bytes per block); the last block may be shorter.
    for (;;) {
        compute_salsa20_block(game, address_of(self->salsa20_state), stream);
        increment_64bit_counter(game, self);
        if (length < 0x41u) {
            for (u32 index = 0u; index < length; ++index) {
                put8(game, data + index, u8_at(game, data + index) ^ u8_at(game, stream + index));
            }
            return;
        }
        for (u32 index = 0u; index < 0x40u; ++index) {
            const u32 answer = u8_at(game, data + index) ^ u8_at(game, stream + index);
            put8(game, data + index, answer);
        }
        data += 0x40u;
        length -= 0x40u;
    }
}

// xors `count` bytes of `in` with the frame's key into `out` in 64-byte blocks, each block after the two calls on `self`; the tail
// (under 0x41 bytes) is done the same way. Returns 1 for an empty tail, else the last byte written.
GT_FUNCTION(0x08B29858u, copy_with_salsa20_xor, Word, (Game &game, Ptr<Object_08B2933C> self, u32 out, u32 in, u32 count)) {
    GT_FRAME(0x60u);
    const u32 key = frame.at(0u);
    for (;;) {
        compute_salsa20_block(game, address_of(self->salsa20_state), key);
        increment_64bit_counter(game, self);
        if (count < 0x41u) break;
        for (u32 i = 0u; i < 0x40u; ++i) put8(game, out + i, u8_at(game, in + i) ^ u8_at(game, key + i));
        in += 0x40u;
        out += 0x40u;
        count -= 0x40u;
    }
    u32 last = 1u;
    for (u32 i = 0u; i < count; ++i) {
        last = u8_at(game, in + i) ^ u8_at(game, key + i);
        put8(game, out + i, last);
    }
    return last;
}

// 0x08B29930 (a0 = a 16-word output block, a1 = a name, name_length = its length): memsets a 0x20-byte scratch area, copies at most 32
// bytes of the name there and lays the digest out in the 16 words: the words of the name (little-endian, 4 bytes each) go twice
// (a short name fills 4 words at +4..+0x10 and +0x2C..+0x38, 17 bytes or more fills 5 at +4..+0x14 and +0x2C..+0x30 plus
// +0x34/+0x38), and the global words at 0x08C95408 / +0x0C / +0x10 / +0x14 (short) or +0x18 / +0x1C / +0x20 / +0x24 (long) are
// XORed with the global salt at 0x08C95428 into +0, +0x14, +0x28, +0x3C. Whatever the path leaves uncovered at +0x18..+0x24 is
// zeroed. v0 = the salt (short name) or the last packed word (long name).
GT_FUNCTION(0x08B29930u, set_salsa20_key, Void, (Game &game, Ptr<Object_08B29930> output, Ptr<u8> name, u32 name_length)) {
    const u32 length = name_length < 0x21u ? name_length : 0x20u;
    GT_FRAME(0x70u);
    GT_LOCAL(u8[32], scratch, 0u);
    gt_libc_memset(game, &scratch[0], 0u, 0x20u);
    gt_libc_memcpy(game, pointer_cast<Object_0880D054_2>(&scratch[0]), name, length);
    const u32 salt = g_salsa20_salt;
    const Ptr<Object_08B29930_finger> finger = &g_salsa20_finger;

    if (length < 0x11u) {
        const u32 packed0 = ((scratch[0] & 0xFFu) | ((scratch[1] & 0xFFu) << 8) | ((scratch[2] & 0xFFu) << 16) | ((scratch[3] & 0xFFu) << 24));
        const u32 packed1 = ((scratch[4] & 0xFFu) | ((scratch[5] & 0xFFu) << 8) | ((scratch[6] & 0xFFu) << 16) | ((scratch[7] & 0xFFu) << 24));
        const u32 packed2 = ((scratch[8] & 0xFFu) | ((scratch[9] & 0xFFu) << 8) | ((scratch[10] & 0xFFu) << 16) | ((scratch[11] & 0xFFu) << 24));
        const u32 packed3 = ((scratch[12] & 0xFFu) | ((scratch[13] & 0xFFu) << 8) | ((scratch[14] & 0xFFu) << 16) | ((scratch[15] & 0xFFu) << 24));
        const Ptr<Object_08B29930_constants> constants = &g_salsa20_constants;
        output->key_word_0 = salt ^ constants->constant_word_0;
        output->key_word_5 = salt ^ constants->constant_word_1;
        output->f28 = salt ^ constants->constant_word_2;
        output->key_word_11 = packed0;
        output->key_word_12 = packed1;
        output->key_word_13 = packed2;
        output->key_word_14 = packed3;
        output->key_word_15 = salt ^ constants->constant_word_3;
        output->key_word_1 = packed0;
        output->key_word_2 = packed1;
        output->key_word_3 = packed2;
        output->key_word_4 = packed3;
    } else {
        const u32 packed0 = ((scratch[0] & 0xFFu) | ((scratch[1] & 0xFFu) << 8) | ((scratch[2] & 0xFFu) << 16) | ((scratch[3] & 0xFFu) << 24));
        const u32 packed1 = ((scratch[4] & 0xFFu) | ((scratch[5] & 0xFFu) << 8) | ((scratch[6] & 0xFFu) << 16) | ((scratch[7] & 0xFFu) << 24));
        const u32 packed2 = ((scratch[8] & 0xFFu) | ((scratch[9] & 0xFFu) << 8) | ((scratch[10] & 0xFFu) << 16) | ((scratch[11] & 0xFFu) << 24));
        const u32 packed3 = ((scratch[12] & 0xFFu) | ((scratch[13] & 0xFFu) << 8) | ((scratch[14] & 0xFFu) << 16) | ((scratch[15] & 0xFFu) << 24));
        const u32 packed4 = ((scratch[16] & 0xFFu) | ((scratch[17] & 0xFFu) << 8) | ((scratch[18] & 0xFFu) << 16) | ((scratch[19] & 0xFFu) << 24));
        const u32 packed5 = ((scratch[20] & 0xFFu) | ((scratch[21] & 0xFFu) << 8) | ((scratch[22] & 0xFFu) << 16) | ((scratch[23] & 0xFFu) << 24));
        const u32 packed6 = ((scratch[24] & 0xFFu) | ((scratch[25] & 0xFFu) << 8) | ((scratch[26] & 0xFFu) << 16) | ((scratch[27] & 0xFFu) << 24));
        const u32 packed7 = ((scratch[28] & 0xFFu) | ((scratch[29] & 0xFFu) << 8) | ((scratch[30] & 0xFFu) << 16) | ((scratch[31] & 0xFFu) << 24));
        output->key_word_0 = salt ^ finger->finger_word_0;
        output->key_word_1 = packed0;
        output->key_word_2 = packed1;
        output->key_word_3 = packed2;
        output->key_word_4 = packed3;
        output->key_word_5 = salt ^ finger->finger_word_1;
        output->f28 = salt ^ finger->finger_word_2;
        output->key_word_11 = packed4;
        output->key_word_12 = packed5;
        output->key_word_13 = packed6;
        output->key_word_14 = packed7;
        output->key_word_15 = salt ^ finger->finger_word_3;
    }
    output->f24 = 0u;
    output->f18 = 0u;
    output->f1C = 0u;
    output->f20 = 0u;
}

// Table-driven 64-bit checksum of the `byte_count` bytes at a0: the state (lo, hi) starts at 0, and each byte xors in the 8-byte
// entry of the table at 0x08CD9688 indexed by (byte ^ lo) & 0xFF, after shifting the state right by 8 bits.
// Returns v0 = lo and v1 = hi.
GT_FUNCTION(0x08B29D9Cu, compute_crc64, DoubleWord, (Game &game, Ptr<u8> begin, u32 byte_count)) {
    constexpr u32 kTable = data_crc64_table;
    const u32 end = begin + byte_count;
    u32 lo = 0u;
    u32 hi = 0u;
    if (byte_count != 0u) {
        Ptr<u8> p = begin;
        do {
            const u32 index = ((*p ^ lo) % 0x100u) << 3;
            const Ptr<Object_08B29D9C_entry> entry = kTable + index;
            const u32 next_lo = entry->f0 ^ ((lo >> 8) | (hi << 24));
            const u32 next_hi = entry->f4 ^ (hi >> 8);
            lo = next_lo;
            hi = next_hi;
            ++p;
        } while (p != end);
    }
    return pair(lo, hi);
}

// hash_word_crc32(value) -> the table-driven hash of its four bytes (low first), starting from 0:
// h = table[(h ^ byte) & 0xFF] ^ (h >> 8), the CRC-32 update step without the initial inversion.
GT_FUNCTION(0x08B29E40u, hash_word_crc32, Word, (Game &game, u32 value)) {
    constexpr u32 kByteTable = data_crc32_byte_table;
    u32 hash = 0u;
    for (int i = 0; i < 4; ++i, value >>= 8)
        hash = word(game, kByteTable + (((hash ^ value) & 0xFFu) << 2)) ^ (hash >> 8);
    return hash;
}

// RGB to HSV. The value is the largest of r, g, b (with a tie the later one decides, as the compares go), the smallest comes from the other two, the
// saturation is (value - smallest) / value (0 when the value is 0). A zero saturation gives hue 0. Otherwise the hue in sixths: (g - b) / range when the
// value is r, 2 + (b - r) / range when it is g, 4 + (r - g) / range when it is b (else the 0 already stored), times 60, plus 360 when negative, divided by
// 360.
GT_FUNCTION(0x08B29ECCu, convert_rgb_to_hsv, Void, (Game &game, Ptr<float> hue_out, Ptr<float> saturation_out, Ptr<float> value_out, float r, float g, float b)) {
    float value;
    if (g < r) value = b < r ? r : b;
    else value = b < g ? g : b;
    float smallest;
    if (r < g) smallest = r < b ? r : b;
    else smallest = g < b ? g : b;
    const float range = value - smallest;
    *value_out = value;
    float saturation = 0.0f;
    if (!(value == 0.0f)) saturation = range / value;
    *saturation_out = saturation;
    *hue_out = 0.0f;
    float degrees = 0.0f;
    if (!(*saturation_out == 0.0f)) {
        if (value == r) {
            *hue_out = (g - b) / range;
        } else if (value == g) {
            *hue_out = (b - r) / range + 2.0f;
        } else if (value == b) {
            *hue_out = (r - g) / range + 4.0f;
        }
        degrees = hot::psp_mul(*hue_out, 60.0f);
        *hue_out = degrees;
        if (degrees < 0.0f) {
            degrees = degrees + 360.0f;
            *hue_out = degrees;
        }
    }
    *hue_out = degrees / 360.0f;
}

GT_FUNCTION(0x08B2A0ECu, convert_hsv_to_rgb_2, Void, (Game &game, Ptr<float> first, Ptr<float> second, Ptr<float> third, float hue, float saturation, float value)) {
    if (saturation == 0.0f) {  // c.eq.s f13, 0 (false for NaN, like the FPU compare)
        *third = value;
        *second = value;
        *first = value;
        return;
    }
    if (1.0f < hue) hue = hue - 1.0f;
    if (hue < 0.0f) hue = hue + 1.0f;
    const float low = hot::psp_mul(1.0f - saturation, value);
    const float scaled = hot::psp_mul(hue, 6.0f);
    // trunc.w.s then the compiler's divide by 6 (magic 0x2AAAAAAB): the quotient, then the remainder as the sector.
    const s32 whole = std::bit_cast<s32>(truncated_word(scaled));
    const s32 quotient = whole / 6;
    const u32 sector = static_cast<u32>(whole - quotient * 6);
    const float fraction = scaled - static_cast<float>(static_cast<s32>(sector));
    const float complement = 1.0f - fraction;
    const float at_fraction = hot::psp_mul(value, 1.0f - hot::psp_mul(saturation, fraction));
    const float at_complement = hot::psp_mul(value, 1.0f - hot::psp_mul(saturation, complement));
    if (sector >= 6u) {
          // sltiu v0, sector, 6: the sector's entry was never reached
        return;
    }
    switch (sector) {
    case 0u:
        *first = value;
        *second = at_complement;
        *third = low;
        break;
    case 1u:
        *first = at_fraction;
        *second = value;
        *third = low;
        break;
    case 2u:
        *first = low;
        *second = value;
        *third = at_complement;
        break;
    case 3u:
        *first = low;
        *second = at_fraction;
        *third = value;
        break;
    case 4u:
        *first = at_complement;
        *second = low;
        *third = value;
        break;
    default:
        *first = value;
        *second = low;
        *third = at_fraction;
        break;
    }
}

GT_FUNCTION(0x08B2A2B0u, swap_bits, Void, (Game &game, u32 base, s32 first, s32 second)) {
    // Swaps two bits of a bit array.
    const u32 first_mask = 1u << (first & 7);
    const u32 second_mask = 1u << (second & 7);
    const Ptr<u8> first_byte = base + static_cast<u32>(first >> 3);
    const Ptr<s8> second_byte = base + static_cast<u32>(second >> 3);
    if (first == second) return;
    const u32 a = static_cast<u32>(s8(*first_byte));
    const u32 b = static_cast<u32>(*second_byte);
    if ((first_mask & a) != 0) {
        *second_byte = (b | second_mask) & 0xFFu;
    } else {
        *second_byte = (b & ~second_mask) & 0xFFu;
    }
    u32 result;
    if ((second_mask & b) != 0) {
        result = first_mask | *first_byte;
    } else {
        result = ~first_mask & *first_byte;
    }
    *first_byte = result & 0xFFu;
}

// The object 8 bytes before the pointer.
GT_FUNCTION(0x08B2A3B0u, func_08B2A3B0, Word, (Game &, u32 size)) {
    return size - 8u;
}

GT_FUNCTION(0x08B2A3B8u, func_08B2A3B8, Word, (Game &, u32 self)) {
    return self + 8u;
}

// Forwards to 08C4FD3C with an 8-byte element size and a callback.
GT_FUNCTION(0x08B2A3C0u, func_08B2A3C0, Void, (Game &game, u32 first, u32 count, Ptr<Object_08B1EDE8> object)) {
    func_08C4FD3C(game, first, count << 3, object, 0x08B2A2B0u);
}

// Swaps the bytes at base+first_offset and base+second_offset.
GT_FUNCTION(0x08B2A3D0u, swap_bytes_2, Word, (Game &game, u32 base, u32 first_offset, u32 second_offset)) {
    const Ptr<s8> first = base + first_offset;
    const Ptr<u8> second = base + second_offset;
    const u32 first_value = static_cast<u32>(*first);
    const u32 second_value = *second;
    *first = static_cast<u8>(second_value);
    *second = static_cast<u8>(first_value);
    return second_value;
}

// Tail-calls 0x08C501D8 with the count times 8 and the callback 0x08B2A2B0.
GT_FUNCTION(0x08B2A624u, func_08B2A624, Void, (Game &game, u32 first, u32 count, Ptr<Object_08B1EDE8> object)) {
    func_08C501D8(game, first, count << 3, object, 0x08B2A2B0u);
}

// find_next_set_bit(bits, start) -> the first set bit at or after start (bits are MSB-first in each word;
// count at +0x0, words at +0x4), or -1.
GT_FUNCTION(0x08B2A868u, find_next_set_bit, Word, (Game &game, Ptr<Object_08B2A868> set, u32 start)) {
    const auto count = static_cast<s32>(set->bit_count);
    Ptr<u32> at = address_of(set->bit_words[static_cast<s32>(start) >> 5]);
    u32 mask = (0xFFFFFFFFu << (start & 31u)) >> (start & 31u);
    auto base = static_cast<s32>(start & ~31u);
    while (base < count) {
        const auto zeros = static_cast<u32>(std::countl_zero(*at & mask));
        ++at;
        if (zeros < 32u) {
            const auto index = base + static_cast<s32>(zeros);
            return index < count ? static_cast<u32>(index) : 0xFFFFFFFFu;
        }
        base += 32;
        mask = 0xFFFFFFFFu;
    }
    return 0xFFFFFFFFu;
}

// clear_all_bits(set) -> set, with every word of its vector (+4..+8) cleared.
GT_FUNCTION(0x08B2A8E0u, clear_all_bits, Word, (Game &game, Ptr<Object_08B2A8E0> self)) {
    const u32 last = self->end - 4u;
    for (Ptr<u32> p = self->f4; !(last < p); ++p) *p = 0u;
    return self;
}

// is_bit_set_3(bitset, i) -> bit i of the word array at +0x4, most significant bit first.
GT_FUNCTION(0x08B2A908u, is_bit_set_3, Word, (Game &game, Ptr<Object_08B2A908> keep, u32 i)) {
    const u32 bits = word(game, keep->storage.f0 + ((i >> 5) << 2));
    return (bits & (1u << (~i & 31u))) != 0u ? 1u : 0u;
}

// set_bit_4(bitset, i, bool on) -> bitset, setting or clearing bit i (most significant first) of the
// word array at +0x4.
GT_FUNCTION(0x08B2A934u, set_bit_4, Void, (Game &game, Ptr<Object_08B2A908> self, u32 i, u32 enabled)) {
    const Ptr<Object_08B2A934_address> address = self->storage.f0 + ((i >> 5) << 2);
    const u32 bits = address->bits[0u];
    const u32 bit = 1u << (~i & 31u);
    address->bits[0u] = (enabled & 0xFFu) != 0u ? (bits | bit) : (bits & ~bit);
}

// Inverts every word of the vector's storage.
GT_FUNCTION(0x08B2A974u, invert_all_bits, Word, (Game &game, Ptr<Object_08B2A974> self)) {
    const u32 end = self->f8;
    Ptr<u32> cursor = self->begin;
    const u32 last = end - 0x4u;
    while (!(last < cursor)) {
        *cursor = ~*cursor;
        ++cursor;
    }
    return self;
}

// Fills the words between the two pointers with -1.
GT_FUNCTION(0x08B2A9A4u, set_all_bits, Word, (Game &game, Ptr<Object_08B2A9A4> self)) {
    const u32 end = self->f8;
    Ptr<u32> cursor = self->begin;
    const u32 last = end - 0x4u;
    while (!(last < cursor)) {
        *cursor = 0xFFFFFFFFu;
        ++cursor;
    }
    return self;
}

// assign_bits(a, b) -> a, after copying b's words into a over their common length and clearing
// the rest of a (bit sets as word vectors at +4..+8).
GT_FUNCTION(0x08B2AABCu, assign_bits, Void, (Game &game, Ptr<Object_08B2AABC> a, Ptr<Object_08B2AABC_1> b)) {
    Ptr<u32> p = a->begin;
    Ptr<u32> q = b->begin;
    const u32 last = a->end - 4u;
    const auto length_a = static_cast<u32>(static_cast<s32>(a->end - p) >> 2);
    const auto length_b = static_cast<u32>(static_cast<s32>(b->f8 - q) >> 2);
    Ptr<u32> copy_end = address_of(p[length_b < length_a ? length_b : length_a]);
    for (; p < copy_end; ++p, ++q) *p = *q;
    for (; !(last < copy_end); ++copy_end) *copy_end = 0u;
}

// intersect_bits(this, other) -> this: the bit vector ANDed with other's, its tail beyond other cleared.
GT_FUNCTION(0x08B2AB4Cu, intersect_bits, Void, (Game &game, Ptr<Object_08B2A908> self, Ptr<Object_08B2AB4C_1> other)) {
    const Ptr<Object_08B2A934_address> begin = self->storage.f0;
    const u32 end = self->storage.f4;
    Ptr<u32> source = other->bits;
    const auto mine = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    const auto theirs = static_cast<u32>(static_cast<s32>(other->bits_end - source) >> 2);
    const Ptr<Object_08B2A934_address> shared = begin + ((theirs < mine ? theirs : mine) << 2);
    GT_FRAME(0x10u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    local_4 = mine;
    local_0 = theirs;
    for (Ptr<Object_08B2A934_address> at = begin; at < shared; ++at, ++source) at->bits[0u] &= *source;
    for (Ptr<Object_08B2A934_address> at = shared; !(end - 4u < at); ++at) at->bits[0u] = 0u;
}

// unite_bits(a, b) -> a, after a |= b over their common length (bit sets as word vectors at +4..+8).
GT_FUNCTION(0x08B2ABE4u, unite_bits, Void, (Game &game, Ptr<Object_08B2A908> a, Ptr<Object_08B2ABE4_1> b)) {
    Ptr<Object_08B2A934_address> p = a->storage.f0;
    Ptr<u32> q = b->bits;
    const auto length_a = static_cast<u32>(static_cast<s32>(a->storage.f4 - p) >> 2);
    const auto length_b = static_cast<u32>(static_cast<s32>(b->bits_end - q) >> 2);
    const Ptr<Object_08B2A934_address> end = p + (length_b < length_a ? length_b : length_a) * 4u;
    for (; p < end; ++p, ++q) p->bits[0u] |= *q;
}

// XORs another bit set into this one.
GT_FUNCTION(0x08B2AC60u, xor_bits, Word, (Game &game, Ptr<Object_08B2AC60> self, Ptr<Object_08B2AC60_1> other)) {
    GT_FRAME(0x10u);
    const Ptr<u32> begin = self->f4;
    const u32 other_end = other->bits_end;
    Ptr<u32> from = other->f4;
    const u32 end = self->bits_end;
    const u32 other_count = static_cast<u32>(static_cast<s32>(other_end - from) >> 2);
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    const Ptr<u32> shorter = other_count < count ? frame.at(0x0u) : frame.at(0x4u);
    put(game, frame.at(0x4u), count);
    put(game, frame.at(0x0u), other_count);
    const Ptr<u32> stop = address_of(begin[*shorter]);
    for (Ptr<u32> at = begin; at < stop; ++at) {
        const u32 value = *at;
        const u32 mask = *from;
        ++from;
        *at = value ^ mask;
    }
    return self;
}

// subtract_bits(a, b) -> a, after a &= ~b over their common length (bit sets as word vectors at +4..+8).
GT_FUNCTION(0x08B2ACDCu, subtract_bits, Void, (Game &game, Ptr<Object_08B2ACDC> a, Ptr<Object_08B2ACDC_1> b)) {
    Ptr<u32> p = a->f4;
    Ptr<u32> q = b->f4;
    const auto length_a = static_cast<u32>(static_cast<s32>(a->bits_end - p) >> 2);
    const auto length_b = static_cast<u32>(static_cast<s32>(b->bits_end - q) >> 2);
    const Ptr<u32> end = address_of(p[length_b < length_a ? length_b : length_a]);
    for (; p < end; ++p, ++q) *p &= ~*q;
}

// 0x08B2AD5C (a0 = a counted table, a1 = the count): 0x3FFFFFFF < ((a1 + 0x1F) >> 5) reports through 0x08B5A9C8; else the
// count and three zeroed words go in, 0x08B62344 allocates (count + 0x1F) >> 5 words, the end goes at +0xC and the base at
// +4 / +8, 0x08C503D4 fills the range with the frame words at sp + 4 / sp, the end (bytes +
// the base read again from +4) moves to +8 and 0x08B2A8E0(a0) runs.
GT_FUNCTION(0x08B2AD5Cu, construct_counted_bitset_table, Word, (Game &game, Ptr<Object_08B2AD5C> self, u32 count)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08C503AC_2, local_4, 4u);
    const u32 groups = (count + 0x1Fu) >> 5;
    const bool too_big = 0x3FFFFFFFu < groups;
    self->f0 = count;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    if (too_big) throw_bad_alloc(game);
    const u32 bytes = groups << 2;
    const Ptr<u32> base = static_cast<u32>(operator_new(game, bytes));
    self->fC = base + bytes;
    self->f4 = base;
    self->f8 = base;
    local_4.f0 = 0u;
    func_08C503D4(game, base, groups, &local_4);
    self->f8 = bytes + self->f4;
    return clear_all_bits(game, pointer_cast<Object_08B2A8E0>(self));
}

// construct_bitset_for_pool(bitset *this, n): constructor — n bits in words (operator_new, cleared by func_08C503D4),
// clear_all_bits to finish; too many raises throw_bad_alloc.
GT_FUNCTION(0x08B2AE10u, construct_bitset_for_pool, Word, (Game &game, Ptr<Object_08B2A908> self, u32 n)) {
    const u32 words = (n + 31u) >> 5;
    const Ptr<Object_08B2AE10_storage_end> storage_end = address_of(self->storage);
    self->f0 = n;
    self->storage.f0 = 0u;
    storage_end->f4 = 0u;
    storage_end->f8 = 0u;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08C503AC_2, local_4, 4u);
    if (0x3FFFFFFFu < words) (void)throw_bad_alloc(game);
    const u32 bytes = words << 2;
    const Ptr<Object_08B2A934_address> storage = static_cast<u32>(operator_new(game, bytes));
    storage_end->f8 = storage + bytes;
    self->storage.f0 = storage;
    storage_end->f4 = storage;
    local_4.f0 = 0u;
    (void)func_08C503D4(game, address_of(storage->bits[0u]), words, &local_4);
    storage_end->f4 = bytes + self->storage.f0;
    return clear_all_bits(game, pointer_cast<Object_08B2A8E0>(self));
}

// 0x08B2AFB0: base constructor, then vtable 0x08CDA690 at +0; v0 = the vtable.
GT_FUNCTION(0x08B2AFB0u, Class_08CDA690_construct, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CDA6C0_construct_2(game, pointer_cast<Object_08B2B080>(self));
    *self = methods_08CDA690;
    return methods_08CDA690;
}

GT_FUNCTION(0x08B2AFE0u, Class_08CDA690_construct_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CDA6C0_construct_2(game, pointer_cast<Object_08B2B080>(self));
    *self = methods_08CDA690;
    return methods_08CDA690;
}

GT_FUNCTION(0x08B2B010u, func_08B2B010, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDA690;
    return func_08B2B0A8(game, pointer_cast<Object_08B2B080>(self));
}

GT_FUNCTION(0x08B2B020u, Class_08CDA690_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDA690;
    return func_08B2B0A8(game, pointer_cast<Object_08B2B080>(self));
}

GT_FUNCTION(0x08B2B030u, Class_08CDA690_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDA690;
    {
        GT_FRAME(0x10u);
        func_08B2B0A8(game, pointer_cast<Object_08B2B080>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B2B064u, func_08B2B064, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B2B078u, func_08B2B078, Void, (Game &game, Ptr<u32>, u32 ptr)) {
    gt_libc_free(game, ptr);
}

// 0x08B2B0A8: stores the vtable 0x08CDA6C0 at *this; v0 = it (a base constructor).
GT_FUNCTION(0x08B2B0A8u, func_08B2B0A8, Word, (Game &game, Ptr<Object_08B2B080> self)) {
    self->method_table = methods_08CDA6C0;
    return methods_08CDA6C0;
}

GT_FUNCTION(0x08B2B0B8u, Class_08CDA6C0_destroy, Word, (Game &game, Ptr<Object_08B2B080> self)) {
    self->method_table = methods_08CDA6C0;
    return methods_08CDA6C0;
}

GT_FUNCTION(0x08B2B0C8u, Class_08CDA6C0_destroy_and_free, Void, (Game &game, Ptr<Object_08B2B080> self)) {
    self->method_table = methods_08CDA6C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B2B0D8u, func_08B2B0D8, Void, (Game &)) {
}

GT_FUNCTION(0x08B2B0E0u, func_08B2B0E0, Void, (Game &)) {
}

GT_FUNCTION(0x08B2B0E8u, func_08B2B0E8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B2B0F0u, func_08B2B0F0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B2B0F8u, func_08B2B0F8, Void, (Game &)) {
}

GT_FUNCTION(0x08B2B100u, func_08B2B100, Void, (Game &)) {
}

GT_FUNCTION(0x08B2B108u, func_08B2B108, Void, (Game &)) {
}

GT_FUNCTION(0x08B2B110u, func_08B2B110, Void, (Game &)) {
}

// Own body (not forward_to_object): the asm's `jr $t9` sits in the delay slot of `addiu $sp, $sp, 0x10`, so the
// tail call runs with the caller's sp. The frame covers only the jal to find_accepting_listed_object.
GT_FUNCTION(0x08B2B1D0u, forward_call_to_accepting_object, Word, (Game &game, u32 self, u32 arg1)) {
    Ptr<Object_08B2B1D0_object> object = 0u;
    {
        GT_FRAME(0x10u);
        object = find_accepting_listed_object(game, self);
    }
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_08B2B1D0_vtable> vtable = object->f0;
    low_word_before(game, vtable);
    const u32 result = call_address(game, vtable->method, {object, self, arg1}).v0;
    return result;
}

// Same as forward_to_object with slot 0x24, but the asm pops its 0x10 frame before the tail jump (the jr's delay slot is
// the addiu $sp), so the vtable callee runs at the caller's sp. The frame only covers the find_accepting_listed_object call here.
GT_FUNCTION(0x08B2B288u, forward_request_to_accepting_object, Word, (Game &game, u32 self, u32 arg1)) {
    u32 returned = 0u;
    Ptr<Object_08B2B288_object> object = 0u;
    {
        GT_FRAME(0x10u);
        object = (returned = find_accepting_listed_object(game, self));
    }
    if (object == 0u) {
        return returned;
    }
    const Ptr<Object_08B2B288_vtable> vtable = object->f0;
    low_word_before(game, vtable);
    const u32 result = call_address(game, vtable->method, {object, self, arg1}).v0;
    return result;
}

// call_listed_first_hook() / call_listed_objects_slot_8(): the virtual +0x8 of each object of the chains at 0x08D773F4 / 0x08D773EC.
GT_FUNCTION(0x08B2B2E4u, call_listed_first_hook, Void, (Game &game)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08B2B2E4_node> node = g_hook_list_head; node != 0u; node = node->next) {
        const Ptr<Object_08B2B2E4_object> object = node->f4;
        (void)call_pointer(game, object->method_table->f8, {object});
    }
}

GT_FUNCTION(0x08B2B330u, call_listed_second_hook, Void, (Game &game)) {
    GT_FRAME(0x10u);
    {
        for (Ptr<Object_08B2B330_node> node = g_hook_list_head; node != 0u; node = node->next) {
            const Ptr<Object_08B2B330_object> object = node->f4;
            call_pointer(game, object->method_table->fC, {object});
        }
    }
}

GT_FUNCTION(0x08B2B3ECu, func_08B2B3EC, Word, (Game &game, u32 first)) {
    (void)first;
    return query_listed_objects(game, 1u, first);
}

// -1 when the global is set, else 0.
GT_FUNCTION(0x08B2B420u, func_08B2B420, Word, (Game &game)) {
    const u32 flag = g_locked_counter;
    return flag != 0u ? 0xFFFFFFFFu : 0u;
}

// 0x08B34888(0x08D68CC8), then the counter at 0x08D68CF4 grows by a0 and 0x08D68CC8 is tail-called through 0x08B34B24.
GT_FUNCTION(0x08B2B490u, add_to_locked_counter, Void, (Game &game, u32 amount)) {
    constexpr u32 kCounter = &g_locked_counter;
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, &g_locked_counter_lock);
    }
    put(game, kCounter, word(game, kCounter) + amount);
    RecursiveLock_release(game, &g_locked_counter_lock);
}

// allocate_aligned_with_retry(alignment, size) -> the block gt_libc_memalign(alignment, size) gives; while it gives none: delay_briefly() and, the first time, the
// retry mode add_to_locked_counter(1) (and add_to_locked_counter(-1) at the end).
GT_FUNCTION(0x08B2B4D8u, allocate_aligned_with_retry, Word, (Game &game, u32 alignment, u32 size)) {
    GT_FRAME(0x20u);
    bool retrying = false;
    u32 block;
    while ((block = static_cast<u32>(gt_libc_memalign(game, alignment, size))) == 0u) {
        (void)delay_briefly(game);
        if (!retrying) {
            retrying = true;
            (void)add_to_locked_counter(game, 1u);
        }
    }
    if (retrying) (void)add_to_locked_counter(game, 0xFFFFFFFFu);
    return block;
}

// allocate_with_retry(size): the same with gt_libc_malloc(size).
GT_FUNCTION(0x08B2B5E0u, allocate_with_retry, Word, (Game &game, u32 size)) {
    GT_FRAME(0x10u);
    bool retrying = false;
    u32 block;
    while ((block = static_cast<u32>(gt_libc_malloc(game, size))) == 0u) {
        (void)delay_briefly(game);
        if (!retrying) {
            retrying = true;
            (void)add_to_locked_counter(game, 1u);
        }
    }
    if (retrying) (void)add_to_locked_counter(game, 0xFFFFFFFFu);
    return block;
}

GT_FUNCTION(0x08B2B654u, Class_08CDA6F0_construct, Void, (Game &game, Ptr<u32> self)) {
    constexpr u32 kVtableA6F0 = methods_08CDA6F0;
    *self = kVtableA6F0;
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 0x4u) put(game, self + offset, 0u);
}

// Class_08CDA6F0_construct with other constants:
GT_FUNCTION(0x08B2B67Cu, Class_08CDA6F0_construct_2, Word, (Game &game, Ptr<u32> self)) {
    constexpr u32 kVtableA6F0 = methods_08CDA6F0;
    *self = kVtableA6F0;
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 0x4u) put(game, self + offset, 0u);
    return kVtableA6F0;
}

// Sets up `self`: vtable 0x08CDA6F0, +0x4 = first, +0x8 = second, +0xC = third, +0x18 = +0x10 = +0x14 = 0.
GT_FUNCTION(0x08B2B6A4u, Class_08CDA6F0_construct_3, Void, (Game &game, Ptr<Object_08AD68C8> self, u32 first, u32 second, u32 third)) {
    self->method_table = pointer_cast<Object_08AD68C8_0>(methods_08CDA6F0);
    self->f4 = first;
    self->f8 = second;
    self->fC = third;
    self->f18 = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
}

// The same body as Class_08CDA6F0_construct_3.
GT_FUNCTION(0x08B2B6CCu, Class_08CDA6F0_construct_4, Void, (Game &game, Ptr<Object_08AD68C8> self, u32 first, u32 second, u32 third)) {
    self->method_table = pointer_cast<Object_08AD68C8_0>(methods_08CDA6F0);
    self->f4 = first;
    self->f8 = second;
    self->fC = third;
    self->f18 = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
}

GT_FUNCTION(0x08B2B6F4u, func_08B2B6F4, Word, (Game &game, Ptr<Object_08AD68C8> self)) {
    const u32 result = self->f4;
    self->f10 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    return result;
}

GT_FUNCTION(0x08B2B70Cu, func_08B2B70C, Word, (Game &game, Ptr<Object_08AD68C8> self)) {
    self->method_table = pointer_cast<Object_08AD68C8_0>(methods_08CDA6F0);
    return func_08B2B6F4(game, self);
}

GT_FUNCTION(0x08B2B71Cu, Class_08CDA6F0_destroy, Word, (Game &game, Ptr<Object_08AD68C8> self)) {
    self->method_table = pointer_cast<Object_08AD68C8_0>(methods_08CDA6F0);
    return func_08B2B6F4(game, self);
}

GT_FUNCTION(0x08B2B72Cu, Class_08CDA6F0_destroy_and_free, Void, (Game &game, Ptr<Object_08AD68C8> self)) {
    self->method_table = pointer_cast<Object_08AD68C8_0>(methods_08CDA6F0);
    {
        GT_FRAME(0x10u);
        func_08B2B6F4(game, self);
    }
    operator_delete(game, self);
}

// initialize_pool_2(this, a, b, c) -> func_08B2B6F4(this, a, b, c); the three kept (+0x4..+0xC), +0x10 cleared,
// then this's virtual +0x8.
GT_FUNCTION(0x08B2B760u, initialize_pool_2, Word, (Game &game, Ptr<Object_08AD68C8> self, u32 a, u32 b, u32 c)) {
    GT_FRAME(0x20u);
    const u32 result = func_08B2B6F4(game, self);
    self->f4 = a;
    self->f8 = b;
    self->fC = c;
    self->f10 = 0u;
    call_pointer(game, self->method_table->f8, {self});
    return result;
}

GT_FUNCTION(0x08B2B800u, push_node_onto_pool_free_list, Void, (Game &game, Ptr<Object_08AD6334> list, Ptr<Object_08B2B800_1> node)) {
    node->next = list->free_head;
    const u32 free_count = list->free_count + 1u;
    const u32 used = list->used_count - 1u;
    list->free_head = node;
    list->free_count = free_count;
    list->used_count = used;
}

// Three-way unsigned compare of the words at object and self: -1, 0 or 1.
GT_FUNCTION(0x08B2B8D0u, compare_first_words, Word, (Game &game, Ptr<Object_08B2B8D0> self, Ptr<Object_08B2B8D0_1> object)) {
    const u32 left = self->f0;
    const u32 right = object->f0;
    const bool less = left < right;
    return less ? 0xFFFFFFFFu : (right < left ? 1u : 0u);
}

// compare_first_words with other constants:
GT_FUNCTION(0x08B2B8ECu, compare_second_words, Word, (Game &game, Ptr<Object_08B2B8EC> self, Ptr<Object_08B2B8EC_1> object)) {
    const u32 left = self->f4;
    const u32 right = object->f4;
    const bool less = left < right;
    return less ? 0xFFFFFFFFu : (right < left ? 1u : 0u);
}

GT_FUNCTION(0x08B2B908u, func_08B2B908, Word, (Game &game, u32 object)) {
    return LightMutex_delete_mutex(game, object);
}

GT_FUNCTION(0x08B2B910u, func_08B2B910, Void, (Game &game, u32 object)) {
    LightMutex_delete_mutex(game, object);
}

// func_08B2B97C(this, x): LightMutex_create(this), +0x2C = +0x30 = 0, then init_range_state(this, x) (tail call).
GT_FUNCTION(0x08B2B97Cu, func_08B2B97C, Void, (Game &game, Ptr<Object_08B2B97C> self, u32 x)) {
    {
        GT_FRAME(0x10u);
        (void)LightMutex_create(game, address_of(self->mutex));
    }
    self->mutex.channel.f4 = 0u;
    self->mutex.channel.head = 0u;
    init_range_state(game, pointer_cast<Object_08B2B918>(self), x);
}

// find_entry_index_for_refcounted_key(this, key) -> the index of key in the sorted 8-byte entries (+0x44, count +0x48), or
// ~(insertion point).
GT_FUNCTION(0x08B2B9BCu, find_entry_index_for_refcounted_key, Word, (Game &game, Ptr<Object_08B2B918> self, u32 key)) {
    u32 high = self->allocator.channel.depth;
    u32 insertion_point = 0u;
    u32 mid = 0u;
    if (high != 0u) {
        const Ptr<Object_08B2B9BC_entries> entries = self->allocator.channel.id;
        u32 low = 0u;
        for (;;) {
            mid = static_cast<u32>(static_cast<s32>(high + low) >> 1);
            const u32 at = entries->entries[mid].id;
            if (at == key) {
                return mid;
            }
            insertion_point = at < key ? 1u : 0u;
            if (mid == low) break;
            if (insertion_point != 0u) {
                low = mid;
                if (mid == high) break;
            } else {
                high = mid;
            }
        }
        insertion_point += mid;
    }
    return ~insertion_point;
}

GT_FUNCTION(0x08B2BA1Cu, func_08B2BA1C, Void, (Game &)) {
}

// func_08B2BA24(this) -> the word at +0x44 minus the word at +0x3C.
GT_FUNCTION(0x08B2BA24u, func_08B2BA24, Word, (Game &game, Ptr<Object_08B2B918> heap)) {
    const Ptr<Object_08B2BEE0_1> inner = pointer_cast<Object_08B2BEE0_1>(heap->allocator.channel.last_node);
    return heap->allocator.channel.id - inner;
}

// remove_entry(this, at): removes the 8-byte entry `at` from the array whose start is at +0x44
// (gt_libc_memmove moves the earlier entries up), one less at +0x48.
GT_FUNCTION(0x08B2BA34u, remove_entry, Void, (Game &game, Ptr<Object_08B2B918> self, Ptr<Object_08B2BA34_1> removed_entry)) {
    const Ptr<Object_08B2B9BC_entries> start = self->allocator.channel.id;
    self->allocator.channel.id = start + 8u;
    {
        GT_FRAME(0x10u);
        gt_libc_memmove(game, address_of(start->f8), pointer_cast<u8>(start), (removed_entry - start) & ~7u);
    }
    const u32 value = self->allocator.channel.depth - 1u;
    self->allocator.channel.depth = value;
}

// insert_entry_with_new_id(this) -> a new 8-byte entry {id, 0} inserted in order for the next free id (+0x28, skipping
// 0 and ids already present), the array start (+0x44) moving down by one entry.
GT_FUNCTION(0x08B2BA7Cu, insert_entry_with_new_id, Word, (Game &game, Ptr<Object_08B2B918> self)) {
    GT_FRAME(0x10u);
    u32 id = self->allocator.channel.waiters;
    u32 index;
    for (;;) {
        if (id == 0u) id = 1u;
        self->allocator.channel.waiters = id + 1u;
        index = find_entry_index_for_refcounted_key(game, self, id);
        if (static_cast<s32>(index) < 0) break;
        id = self->allocator.channel.waiters;
    }
    const u32 offset = (~index) << 3;
    const Ptr<Object_08B2B9BC_entries> start = self->allocator.channel.id;
    self->allocator.channel.id = start - 8u;
    (void)gt_libc_memmove(game, start - 8u, pointer_cast<u8>(start), offset);
    self->allocator.channel.depth = self->allocator.channel.depth + 1u;
    const Ptr<Object_08B2BA34_1> entry = self->allocator.channel.id + offset;
    entry->id = id;
    entry->f4 = 0u;
    return entry;
}

// When the flag at a0+0x40 is already 1, returns 1; otherwise sets it and tail-calls 0x08B7A3BC with
// a0 = word(a0+0x44), a1 = word(a0+0x48), a2 = 8 and a3 = 0x08B2B8EC.
GT_FUNCTION(0x08B2BB10u, sort_entries_once, Void, (Game &game, Ptr<Object_08B2BB10> self)) {
    const u32 flag = self->f40;
    if (flag == 1u) {
        return;
    }
    const u32 arg0 = self->arg0;
    const u32 arg1 = self->arg1;
    self->f40 = 1u;
    quick_sort(game, arg0, arg1, 8u, 0x08B2B8ECu);
}

// When the word +0x48 is set: rebuild_free_list(self), then a tail jump to restore_entry_order(self).
GT_FUNCTION(0x08B2BC5Cu, rebuild_free_list_if_set, Void, (Game &game, Ptr<Object_08B2B918> self)) {
    GT_FRAME(0x10u);
    const u32 answer = self->allocator.channel.depth;
    if (answer == 0u) return;
    rebuild_free_list(game, self);
    restore_entry_order(game, self);
}

// 0x08B2BCA0 (a0 = object, a1): 0x08B344E0(a0, a1); 0x08B2BC5C(a0, a1); tail 0x08B3457C(a0, a1).
GT_FUNCTION(0x08B2BCA0u, rebuild_free_list_locked, Word, (Game &game, Ptr<Object_08B2B918> object)) {
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, object);
        rebuild_free_list_if_set(game, object);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, object));
}

// 0x08B2BCD0 (a0 = object): 0x08B28DCC, then the field block reset (+0x28 = -1, +0x40 = 2, the rest zero).
// v0 = -1, v1 = 2.
GT_FUNCTION(0x08B2BCD0u, func_08B2BCD0, Word, (Game &game, Ptr<Object_08B2BCD0> self)) {
    GT_FRAME(0x10u);
    LightMutex_create(game, address_of(self->f0));
    self->f0.channel.waiters = 0xFFFFFFFFu;
    self->f0.channel.owner_thread = 2u;
    self->f0.channel.handover_count = 0u;
    self->f0.channel.f4 = 0u;
    self->f0.channel.head = 0u;
    self->f0.channel.tail = 0u;
    self->f0.channel.first_node = 0u;
    self->f0.channel.last_node = 0u;
    self->f0.channel.id = 0u;
    self->f0.channel.depth = 0u;
    return 0xFFFFFFFFu;
}

// construct_embedded_mutex_block(this): LightMutex_create(this), then +0x28 = -1, +0x40 = 2 and the other members cleared.
GT_FUNCTION(0x08B2BD24u, construct_embedded_mutex_block, Void, (Game &game, Ptr<Object_08B2B918> self)) {
    {
        GT_FRAME(0x10u);
        (void)LightMutex_create(game, address_of(self->allocator));
    }
    self->allocator.channel.waiters = 0xFFFFFFFFu;
    self->allocator.channel.owner_thread = 2u;
    for (const u32 offset : {76u, 44u, 48u, 52u, 56u, 60u, 68u, 72u}) put(game, self + offset, 0u);
}

// Zeroes +0x2C and +0x30 after the call, then tail-calls with this and a1.
GT_FUNCTION(0x08B2BD78u, func_08B2BD78, Word, (Game &game, Ptr<Object_08B2BD78> self, u32 arg)) {
    {
        GT_FRAME(0x10u);
        LightMutex_create(game, address_of(self->mutex));
        self->mutex.channel.f4 = 0u;
        self->mutex.channel.head = 0u;
    }
    return init_range_state(game, pointer_cast<Object_08B2B918>(self), arg);
}

// 0x08B2BDB8 (a0 = an owner, a1 = a size): first-fit allocation from the free list at owner + 0x38 (nodes: size at +0, next at +4, in
// address order). A node at least a1 + 8 bytes big is split: the block is taken from its front and the rest stays listed after it. Otherwise
// the whole node is unlinked. v0 is the node, or 0 when no node is big enough.
GT_FUNCTION(0x08B2BDB8u, allocate_first_fit, Word, (Game &game, Ptr<Object_08B2B918> owner, u32 size)) {
    Ptr<Object_08B2BEE0_1> node = pointer_cast<Object_08B2BEE0_1>(owner->allocator.channel.first_node);
    if (node == 0u) {
        return 0u;
    }
    u32 node_size = node->block_size;
    Ptr<Object_08B2BEE0_1> next = node->next;
    Ptr<Object_08B2BEE0_1> prev = 0u;
    if (node_size < size) {
        // skip the nodes too small for the block; `prev` is the last one passed
        Ptr<Object_08B2BEE0_1> cursor = next;
        for (;;) {
            if (next == 0u) {
                return 0u;
            }
            node_size = cursor->block_size;
            const bool too_small = node_size < size;
            next = next->next;
            if (!too_small) {
                prev = node;
                node = cursor;
                break;
            }
            node = cursor;
            cursor = next;
        }
    }
    if (node_size >= size + 8u) {
        const u32 remainder_size = node_size - size - 4u;
        const Ptr<Object_08B2BEE0_1> rest = node + 4u + (size & ~3u);
        rest->next = next;
        next = rest;
        node->block_size = size;
        rest->block_size = remainder_size;
    }
    const Ptr<Object_08B2BEE0_1> result = node;
    if (prev == 0u) owner->allocator.channel.first_node = pointer_cast<Object_08B34748_answer>(next);
    else prev->next = next;
    return result;
}

// allocate_block_3(this, size) -> a block from allocate_first_fit, else carved from the arena (+0x3C: a size word,
// then the size rounded down to 4) when func_08B2BA24 leaves room; 0 otherwise.
GT_FUNCTION(0x08B2BE68u, allocate_block_3, Word, (Game &game, Ptr<Object_08B2B918> self, u32 size)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B2BEE0_1> block = allocate_first_fit(game, self, size);
    if (block == 0u && func_08B2BA24(game, self) >= size + 4u) {
        block = pointer_cast<Object_08B2BEE0_1>(self->allocator.channel.last_node);
        block->block_size = size;
        self->allocator.channel.last_node = block + 0x4u + (size & ~3u);
    }
    return block;
}

} // namespace gt::game
