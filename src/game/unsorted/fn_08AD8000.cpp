// Functions from 08AD8000 on, in address order.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/memory.hpp"

namespace gt::game {

using namespace structured;

// Whether the second and third arguments are equal.
GT_FUNCTION(0x08AD8068u, func_08AD8068, Word, (Game &, Ptr<Object_08AD7CC0>, u32 left_operand, u32 right_operand)) {
    return left_operand == right_operand ? 1u : 0u;
}

GT_FUNCTION(0x08AD8074u, func_08AD8074, Void, (Game &)) {
}

GT_FUNCTION(0x08AD807Cu, func_08AD807C, Void, (Game &)) {
}

GT_FUNCTION(0x08AD8084u, func_08AD8084, Void, (Game &)) {
}

GT_FUNCTION(0x08AD808Cu, func_08AD808C, Void, (Game &)) {
}

GT_FUNCTION(0x08AD828Cu, func_08AD828C, Void, (Game &)) {
}

// 0x08AD8308: initialise the fields at +0x2C (0xC8), +0x34/+0x38 (1.0f), +0x40 (value), +0x44 (byte 0) and
// +0x30/+0x3C (0).
GT_FUNCTION(0x08AD8308u, initialize_fields, Word, (Game &game, Ptr<Object_08AD8308> self, u32 value)) {
    const u32 one = bits_of(1.0f);
    self->f2C = 0xC8u;
    self->f38 = one;
    self->f40 = value;
    self->f44 = 0u;
    self->f30 = 0u;
    self->f34 = one;
    self->f3C = 0u;
    return 0xC8u;
}

// allocate_aligned_block_2(size, clear) -> a 16-byte-aligned block from the allocator hook at 0x08CDFB34 (cleared when
// asked), counted in 0x08D405E0; 0 — with a diagnostic — when it fails or comes back misaligned (freed by
// call_hook_if_non_null).
GT_FUNCTION(0x08AD84B4u, allocate_aligned_block_2, Word, (Game &game, u32 size, u32 clear)) {
    GT_FRAME(0x10u);
    const Ptr<u8> block = call_pointer(game, methods_08CDFB34[0u], {size, clear}).v0;
    if (block == 0u) {
        if ((g_log_flags->flags & 1u) != 0u)
        (void)log_formatted_message(game, g_logger->log_handle, text_08C9085C, 168u, text_08C90880, size);
        return 0u;
    }
    if ((block & 15u) != 0u) {
        if ((g_log_flags->flags & 1u) != 0u)
        (void)log_formatted_message(game, g_logger->log_handle, text_08C9085C, 174u, text_08C90868, block);
        (void)call_hook_if_non_null(game, block);
        return 0u;
    }
    if (clear != 0u) (void)gt_libc_memset(game, block, 0u, size);
    g_aligned_block_cursor = g_aligned_block_cursor + size;
    return block;
}

// call_hook_if_non_null(p, ...) -> the hook at 0x08CDFB38 (p, ...) for a non-null p.
GT_FUNCTION(0x08AD85C8u, call_hook_if_non_null, Void, (Game &game, u32 object)) {
    constexpr u32 kHookFB38 = methods_08CDFB38;
    if (object == 0u) return;
    GT_FRAME(0x10u);
    call_address(game, word(game, kHookFB38), {object});
}

// 0x08AD85F0 (a0 = source, a1 = destination or 0 for a count only, a2 = stop set, a3 = skip set): skips the a3 characters at the start of the
// source, then copies up to the first a2 character or NUL (a negative lead byte copies its trail byte too). The trailing a3 characters are cut off
// the destination (never before a1), and v0 = the source moved past the run of a3 characters that follows the copy.
GT_FUNCTION(0x08AD85F0u, copy_next_token, Word, (Game &game, Ptr<s8> source, Ptr<u8> begin, Ptr<u8> stop_set, Ptr<u8> skip_set)) {
    GT_FRAME(0x20u);
    Ptr<s8> src = source;
    Ptr<u8> dst = begin;
    s32 c = static_cast<s32>(static_cast<u32>(*src));
    while (c != 0 && find_char_in_string(game, skip_set, static_cast<u32>(c)) != 0u) {
        ++src;
        c = static_cast<s32>(static_cast<u32>(*src));
    }
    while (c != 0 && find_char_in_string(game, stop_set, static_cast<u32>(c)) == 0u) {
        if (c < 0) {
            if (dst != 0u) {
                *dst = u8(*src);
                dst[1u] = u8(src[1u]);
                dst += 2u;
            }
            src += 2u;
        } else {
            if (dst != 0u) {
                *dst = u8(*src);
                ++dst;
            }
            ++src;
        }
        c = static_cast<s32>(static_cast<u32>(*src));
    }
    if (dst != 0u) {
        for (;;) {
            if (dst == begin) {
                *dst = 0u;
                break;
            }
            if (find_char_in_string(game, skip_set, static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (dst - 1u)))))) == 0u) {
                *dst = 0u;
                break;
            }
            --dst;
        }
    }
    c = static_cast<s32>(static_cast<u32>(*src));
    if (c != 0 && find_char_in_string(game, stop_set, static_cast<u32>(c)) != 0u) ++src;
    for (;;) {
        c = static_cast<s32>(static_cast<u32>(*src));
        if (c == 0 || find_char_in_string(game, skip_set, static_cast<u32>(c)) == 0u) break;
        ++src;
    }
    return src;
}

// A 0x410-byte buffer on the frame: call 0x08AD8754 (argument, buffer) repeatedly; count the answers while their first byte
// is nonzero, and stop when both the answer's byte and the buffer's first byte are zero. v0 = count.
GT_FUNCTION(0x08AD87B4u, count_tokens, Word, (Game &game, Ptr<u8> argument_value)) {
    GT_FRAME(0x410u);
    GT_LOCAL(u8, buffer, 0u);
    u32 count = 0u;
    for (;;) {
        const Ptr<u8> answer = read_next_nonempty_token(game, pointer_cast<s8>(argument_value), &buffer);
        argument_value = answer;
        if (*answer != 0u) {
            ++count;
            continue;
        }
        if (buffer == 0u) {
            return count;
        }
        ++count;
    }
}

// Runs one of two copy routines on the destination and returns it.
GT_FUNCTION(0x08AD88D4u, copy_found_or_default_string, Word, (Game &game, Ptr<s8> cursor, Ptr<u8> name, u32 destination, u32 source)) {
    GT_FRAME(0x10u);
    if (find_name_in_list(game, cursor, name, destination) == 0u) {
        libc_strcpy(game, destination, source);
    } else if ((g_log_flags->flags & 4u) != 0u) {
        print_formatted_message(game, text_08C908AC, name, destination);
    }
    return destination;
}

// get_string_or_default_3(a, name, char **out, fallback) -> *out: the copy (func_08B77BFC) of what find_name_in_list finds,
// logged (print_formatted_message with 0x08C908B4) when bit 2 of 0x08CDFB3C is set; fallback when nothing is found.
GT_FUNCTION(0x08AD8960u, get_string_or_default_3, Void, (Game &game, Ptr<s8> cursor, Ptr<u8> name, Ptr<Object_08AD8960_2> out, u32 fallback)) {
    GT_FRAME(0x20u);
    GT_LOCAL(s8, local_0, 0u);
    if (find_name_in_list(game, cursor, name, address_of(local_0)) == 0u) {
        out->count = fallback;
    } else {
        const u32 copy = func_08B77BFC(game, &local_0);
        out->count = copy;
        if (const u32 verbose = g_log_flags->flags & 4u; verbose != 0u)
            (void)print_formatted_message(game, text_08C908B4, name, copy, verbose);
    }
}

// Bounded string copy: at most count-1 characters of src into dst, stopping at the first zero byte, then a terminator.
GT_FUNCTION(0x08AD89ECu, copy_string_bounded, Word, (Game &game, Ptr<u8> dst, Ptr<u8> src, u32 capacity)) {
    const s32 limit = static_cast<s32>(capacity) - 1;
    u32 copied = 0u;
    u32 character = *src;
    u32 result = character;
    if (character != 0u && limit > 0) {
        for (;;) {
            dst[copied] = character;
            ++copied;
            character = src[copied];
            result = character;
            if (character == 0u || static_cast<s32>(copied) >= limit) break;
        }
    }
    dst[copied] = 0u;
    return result;
}

// 0x08AD8A30 (a0 = destination buffer, a1 = source string, a2 = buffer size): appends the source after the
// destination's current end, bounded by the size. v0 = the copy call's answer.
GT_FUNCTION(0x08AD8A30u, append_string_bounded, Word, (Game &game, u32 destination, Ptr<u8> source, u32 size)) {
    GT_FRAME(0x10u);
    const u32 used = gt_libc_strlen(game, destination);
    return copy_string_bounded(game, destination + used, source, size - used);
}

// Wildcard match of a string against a pattern with '*' and '?'; recursive.
GT_FUNCTION(0x08AD8AF0u, match_wildcard, Word, (Game &game, Ptr<s8> pattern, Ptr<s8> text)) {
    GT_FRAME(0x10u);
    const s32 symbol = *pattern;
    u32 matched = 0u;
    if (symbol == 0x2A) {
        if (match_wildcard(game, address_of(pattern[1u]), text) != 0u) {
            matched = 1u;
        } else if (*text != 0) {
            if (match_wildcard(game, pattern, address_of(text[1u])) != 0u) matched = 1u;
        }
    } else if (symbol == 0) {
        matched = static_cast<u32>(*text) < 1u ? 1u : 0u;
    } else if (symbol == 0x3F) {
        if (*text != 0)
            matched = match_wildcard(game, address_of(pattern[1u]), address_of(text[1u])) != 0u ? 1u : 0u;
    } else if (symbol == *text) {
        matched = match_wildcard(game, address_of(pattern[1u]), address_of(text[1u])) != 0u ? 1u : 0u;
    }
    return matched;
}

// append_nodes_to_list(list, nodes, n, stride): appends n nodes (stride bytes apart) to the circular list, each
// numbered (+0x8) with +0xC cleared.
GT_FUNCTION(0x08AD8C18u, append_nodes_to_list, Void, (Game &game, Ptr<Object_08AD8C18> list, u32 node, u32 value, u32 stride)) {
    const auto n = static_cast<s32>(value);
    for (s32 i = 0; i < n; ++i, node += stride) {
        put(game, node + 4u, node);
        const Ptr<Object_08AD8C18> tail = list->tail;
        put(game, node + 8u, static_cast<u32>(i));
        put(game, node + 4u, tail);
        list->tail = node;
        const Ptr<Object_08AD8C18_previous> previous = word(game, node + 4u);
        put(game, node, list);
        put(game, node + 12u, 0u);
        previous->f0 = node;
    }
}

// set_sound_parameter(block, index, value): a sound parameter block — signed 16-bit values from +4 by
// index (2..12), +0 and +2 bit masks of changed / set values. Stores `value` and marks it in both
// masks (between enter and leave) unless it is already set to that value.
GT_FUNCTION(0x08AD8CB0u, set_sound_parameter, Word, (Game &game, Ptr<u16> block, u32 index, u32 value)) {
      // v0: 0 out of range and when the value isn't set yet, the value's address when it is unchanged,
                      // else the leave call's result
    if (index - 2u >= 11u) return 0u;
    const auto set_mask = s16(block[1u]);
    if (((set_mask >> (index & 31)) & 1) != 0) {
        const auto current = s16(block[index]);
        if (static_cast<u32>(current) == value) return block + index * 2u;
    }
    GT_FRAME(0x20u);
    (void)call_enter_hook(game);
    block[index] = static_cast<u16>(value);
    const u32 bit = 1u << (index & 31);
    const u32 set = block[1u] | bit;
    const u32 changed = *block | bit;
    *block = static_cast<u16>(changed);
    block[1u] = static_cast<u16>(set);
    return call_leave_hook(game);
}

// 0x08AD8D54: for a1 in 2..12 calls 0x08AEB808(a0, a1), sets bit (a1 & 31) in the signed half at a0, stores it back and calls
// 0x08AEB82C(a0, a1); v0 is that call's result. Out of range: returns with v0 = 0 and no call.
GT_FUNCTION(0x08AD8D54u, mark_parameter_changed, Word, (Game &game, Ptr<s16> target, u32 bit)) {
    GT_FRAME(0x10u);
    const bool in_range = (bit - 2u) < 0xBu;
    const u32 result = in_range ? 1u : 0u;
    if (!in_range) return result;
    call_enter_hook(game);
    *target = static_cast<u32>(*target) | (1u << (bit & 31u));
    // a0 and a1 are not reloaded for the second call: it gets what the first one left
    return call_leave_hook(game);
}

// copy_common_masked_fields(dst, src): the halfword fields both of src's masks select (bit i of src[0] and src[1],
// 2..12) are copied, then the masks are ORed into dst's; nothing without src[0].
GT_FUNCTION(0x08AD8DB4u, copy_common_masked_fields, Void, (Game &game, Ptr<s16> dst, Ptr<s16> src)) {
    const auto first = s32(*src);
    if (first == 0) return;
    const auto second = s32(src[1u]);
    for (u32 i = 2u; i < 13u; ++i)
        if (((first >> i) & 1) != 0 && ((second >> i) & 1) != 0) dst[i] = u16(src[i]);
    const auto low = *dst | first;
    const auto high = dst[1u] | second;
    dst[1u] = static_cast<u16>(high);
    *dst = static_cast<u16>(low);
}

// merge_masked_fields(dst, src): merges the halfword fields src marks (bit i of src[1] for field i, 2..12),
// then ORs the masks src[1] and src[0] into dst's.
GT_FUNCTION(0x08AD8E24u, merge_masked_fields, Void, (Game &game, Ptr<u16> dst, Ptr<s16> src)) {
    const auto mask = static_cast<u32>(src[1u]);
    if (mask != 0u) {
        for (u32 i = 2u; i < 13u; ++i)
            if (((static_cast<s32>(mask) >> i) & 1) != 0)
                dst[i] = u16(src[i]);
        dst[1u] = static_cast<u16>(u32(dst[1u]) | mask);
    }
    const auto low = static_cast<u32>(*src);
    *dst = static_cast<u16>(u32(*dst) | low);
}

// combine_sound_parameters(dest, source): merges sound parameters — for each field (bits 2..12 of source's mask +0x2)
// a copy, or when dest has it too the product (4.12 fixed point), the wrapped pitch sum (bit 5) or the plain
// sum (bit 11); the masks +0x2 and flags +0x0 are or-ed in.
GT_FUNCTION(0x08AD8E84u, combine_sound_parameters, Void, (Game &game, Ptr<s16> dest, Ptr<u16> source)) {
    auto half_at = [&](Ptr<s16> at) { return s32(*at); };
    const s32 mask = half_at(source + 2u);
    if (mask != 0) {
        const s32 have = half_at(address_of(dest[1u]));
        for (u32 bit = 2u; bit < 13u; ++bit) {
            if (((mask >> bit) & 1) == 0) continue;
            const Ptr<s16> to = address_of(dest[(bit - 2u) + 2u]);
            const Ptr<u16> from = address_of(source[(bit - 2u) + 2u]);
            if (((have >> bit) & 1) == 0) {
                *to = static_cast<u16>(*from);
            } else if (bit == 5u) {
                const u32 sum = u32(u16(dest[5u])) + source[5u] - 4096u;
                dest[5u] = static_cast<u16>((sum & 8191u) + 4096u);
            } else if (bit == 11u) {
                dest[11u] = static_cast<u16>(u16(dest[11u]) + source[11u]);
            } else {
                const auto product = static_cast<u32>(half_at(to) * half_at(pointer_cast<s16>(from)));
                *to = static_cast<u16>(static_cast<u32>(static_cast<s32>(product) >> 12));
            }
        }
        dest[1u] = static_cast<u16>(half_at(address_of(dest[1u])) | mask);
    }
    const u32 answer = static_cast<u32>(half_at(dest) | half_at(pointer_cast<s16>(source)));
    *dest = static_cast<u16>(answer);
}

// Aligns the start a1 up to a2 and resets the used size.
GT_FUNCTION(0x08AD8F54u, reset_aligned_region, DoubleWord, (Game &game, Ptr<Object_08AD8F54> self, u32 start, u32 alignment)) {
    const u32 rounded = start + alignment - 1u;
    const u32 mask = 0u - alignment;
    const u64 result = pair(rounded, mask);
    if (static_cast<s32>(alignment) > 0) start = rounded & mask;
    self->f8 = alignment;
    self->start = start;
    self->f4 = 0u;
    return result;
}

// Sum of the words at +4 and +8.
GT_FUNCTION(0x08AD8F78u, func_08AD8F78, Word, (Game &game, Ptr<Object_08AD8F78> self)) {
    const u32 second = self->f8;
    return self->f4 + second;
}

// Allocates room for a string and copies it.
GT_FUNCTION(0x08AD8FF8u, duplicate_string, Word, (Game &game, Ptr<u32> self, Ptr<Object_08AD8F88_1> owner, u32 text)) {
    GT_FRAME(0x10u);
    const u32 length = gt_libc_strlen(game, text);
    allocate_zeroed_bytes(game, pointer_cast<Object_08AD8F88>(self), owner, length + 1u);
    if (*self != 0u && owner != 0u) {
        return libc_strcpy(game, owner->string_buffer, text);
    } else {
        return 0u;
    }
}

// Pads the arena at record up to the requested alignment.
GT_FUNCTION(0x08AD9074u, pad_to_alignment, Word, (Game &game, Ptr<Object_08AD9074> record, u32 alignment)) {
    GT_FRAME(0x10u);
    const u32 position = record->position;
    const u32 padding = ((position + alignment - 1u) & (0u - alignment)) - position;
    return allocate_zeroed_bytes(game, pointer_cast<Object_08AD8F88>(record), 0u, padding);
}

// apply_changes_between_queue_drains(): drain_queue(0), wait_semaphore_if_present / apply_pending_changes / signal_semaphore_if_present around the state's word +0x24, drain_queue(1).
GT_FUNCTION(0x08AD95A0u, apply_changes_between_queue_drains, Word, (Game &game)) {
    constexpr u32 kState = &g_sound_system_state;
    GT_FRAME(0x10u);
    (void)drain_queue(game, 0u);
    (void)wait_semaphore_if_present(game, word(game, kState + 36u));
    (void)apply_pending_changes(game);
    (void)signal_semaphore_if_present(game, word(game, kState + 36u));
    return drain_queue(game, 1u);
}

// update_submodules_2(): update_submodules(0). v0 = its v0.
GT_FUNCTION(0x08AD96A0u, update_submodules_2, Void, (Game &game, float step)) {
    GT_FRAME(0x10u);
    update_submodules(game, step);
}

// 0x08AD96BC: 0x08AD95EC(1) — the delay slot sets a0; the other argument registers are the caller's.
GT_FUNCTION(0x08AD96BCu, update_submodules_3, Void, (Game &game, float step)) {
    GT_FRAME(0x10u);
    update_submodules(game, step);
}

// 0x08AD96D8 (f12 = a value): apply_changes_between_queue_drains(f12) runs, then update_submodules(0, f12) with the same value (kept in f20, which
// comes back); v0 = the second call's result.
GT_FUNCTION(0x08AD96D8u, apply_changes_and_update_submodules, Void, (Game &game, float value)) {
    GT_FRAME(0x20u);
    const float saved_value = value;
    apply_changes_between_queue_drains(game);
    update_submodules(game, saved_value);
}

// 0x08AD9708 (f12 = value): func_2D55A0(value) runs, then func_2D55EC(1, value) answers in value.
GT_FUNCTION(0x08AD9708u, apply_changes_and_update_submodules_2, Void, (Game &game, u32, u32, u32, u32, u32, u32, u32, u32, float value)) {
    GT_FRAME(0x20u);
    const float saved_value = value;
    apply_changes_between_queue_drains(game);
    update_submodules(game, saved_value);
}

GT_FUNCTION(0x08AD9738u, func_08AD9738, Void, (Game &game, u32 value)) {
    methods_08CDFB34[0u] = value;
}

GT_FUNCTION(0x08AD9748u, func_08AD9748, Void, (Game &game, u32 value)) {
    methods_08CDFB38[0u] = value;
}

// func_08AD9738 with other constants:
GT_FUNCTION(0x08AD9758u, func_08AD9758, Word, (Game &game, u32 value)) {
    const u32 result = methods_08CDFB30[0u];
    methods_08CDFB30[0u] = value;
    return result;
}

GT_FUNCTION(0x08AD9768u, func_08AD9768, Void, (Game &game, u32 value)) {
    g_log_flags->flags = value;
}

GT_FUNCTION(0x08AD9778u, func_08AD9778, Word, (Game &game)) {
    return g_log_flags->flags;
}

// func_08AD9784(value) -> the previous value of the global at 0x08D405D8, which becomes `value`.
GT_FUNCTION(0x08AD9784u, func_08AD9784, Void, (Game &game, u32 new_value)) {
    constexpr u32 kSwapGlobal = &g_08D405D8;
    put(game, kSwapGlobal, new_value);
}

GT_FUNCTION(0x08AD9798u, func_08AD9798, Word, (Game &game)) {
    return g_08D405D8;
}

// Sets a two-valued setting and returns the old one, or -1 when out of range.
GT_FUNCTION(0x08AD97A4u, swap_binary_setting, Word, (Game &game, u32 value)) {
    const u32 old = g_binary_setting;
    u32 result = 0xFFFFFFFFu;
    if (value < 2u) {
        g_binary_setting = value;
        result = old;
    }
    return result;
}

GT_FUNCTION(0x08AD97CCu, func_08AD97CC, Word, (Game &game)) {
    return g_binary_setting;
}

GT_FUNCTION(0x08AD9860u, func_08AD9860, Word, (Game &game)) {
    return g_08D405E4;
}

// compute_fixed_point_sine(angle) -> a fixed-point sine-like value: the angle clamped to +-6144 split into a fine
// (128 steps, table 0x08CDFF9C) and a coarse part (table 0x08CDFE18), multiplied and scaled by 1/4096.
GT_FUNCTION(0x08AD986Cu, compute_fixed_point_sine, Word, (Game &game, u32 value)) {
    auto angle = static_cast<s32>(value);
    angle = angle < -6144 ? -6144 : (angle < 6144 ? angle : 6144);
    const s32 magnitude = angle > -angle ? angle : -angle;
    const s32 sign = angle < 0 ? -1 : 1;
    const s32 fine = (magnitude & 127) * sign;
    const s32 coarse = (magnitude >> 7) * sign;
    const auto f = static_cast<s32>(static_cast<s16>(u16_at(game, data_sine_fine_table + static_cast<u32>(fine << 1) + 256u)));
    const auto c = static_cast<s32>(word(game, data_sine_coarse_table + static_cast<u32>(coarse << 2) + 192u));
    return static_cast<u32>(static_cast<s32>(static_cast<u32>(f * c)) >> 12);
}

// 08AD9D5C: a byte-6 object with a non-negative a1 goes to 08AD9C18; the result is clamped against a cap chosen by the sub-kind.
GT_FUNCTION(0x08AD9D5Cu, get_clamped_pixel_count, Word, (Game &game, Ptr<Object_08AD9D5C> self, u32 mode)) {
    s32 result = -1;
    {
        GT_FRAME(0x10u);
        const s32 kind = self->f8;
        const bool negative = (mode & 0x80000000u) != 0u;
        if (kind == 6 && !negative) {
            const s32 sub = self->sub;
            const u32 r = get_pixel_count(game, static_cast<u32>(kind), static_cast<u32>(sub), self->f10, self->f14, 0u, self->f2C);
            const s32 cap = sub < 3 ? 0x100 : 0x27D;
            const s32 limit = cap + static_cast<s32>(mode);
            result = static_cast<s32>(r) < limit ? static_cast<s32>(r) - cap : static_cast<s32>(mode);
        }
    }
    return static_cast<u32>(result);
}

// func_08AEC01C with other constants:
GT_FUNCTION(0x08AD9DE8u, func_08AD9DE8, Word, (Game &game, u32 value)) {
    Ptr<Object_08AD9DE8_slot> slot = &g_08D405F0;
    const u32 result = slot->f0;
    slot->f0 = value;
    return result;
}

GT_FUNCTION(0x08AD9DFCu, func_08AD9DFC, Word, (Game &game)) {
    return g_08D405F0->f0;
}

GT_FUNCTION(0x08AD9E4Cu, func_08AD9E4C, Void, (Game &game, u32 value)) {
    g_08CDFB48->f0 = value;
}

GT_FUNCTION(0x08AD9E58u, func_08AD9E58, Word, (Game &game)) {
    return g_08CDFB48->f0;
}

GT_FUNCTION(0x08AD9E64u, func_08AD9E64, Word, (Game &game)) {
    const Ptr<Object_08AD9E64_kept_v1> inner = pointer_cast<Object_08AD9E64_kept_v1>(&g_sound_system_state);
    return inner->f4;
}

// 0x08ADA4B4: 0x08ADA094(caller's a0, 0, caller's a1, 0) — a2 receives a1 first, then a1 is cleared in the delay slot.
GT_FUNCTION(0x08ADA4B4u, create_block_without_buffer, Word, (Game &game, u32 self, u32 second, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    return create_block_entry(game, self, 0u, second, 0u);
}

// 0x08ADA4D8: looks index up as 0x08AD9E74(index, 0x08C90C3C); when it answers, 0x08AEB808 and 0x08AEB82C bracket an increment of
// the half at +0x10 and v0 is 1; otherwise v0 is 0.
GT_FUNCTION(0x08ADA4D8u, add_entry_reference, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADA4D8_object> object = get_active_entry(game, index, text_08C90C3C);
    if (object != 0u) {
        call_enter_hook(game);
        object->f10 += 1u;
        call_leave_hook(game);
        return 1u;
    }
    return 0u;
}

GT_FUNCTION(0x08ADA6E8u, get_buffer_base, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08ADA6E8_found> found = get_active_entry(game, index, text_08C90C58);
        u32 value = 0u;
        if (found != 0u) value = found->buffer_base;
        return value;
    }
}

GT_FUNCTION(0x08ADA718u, get_buffer_size, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08ADA718_found> found = get_active_entry(game, index, text_08C90C60);
        u32 value = 0u;
        if (found != 0u) value = found->buffer_size;
        return value;
    }
}

// Clamps the count in a1 against the object in a0: 08AD9E74 yields the object (0 returns 0). The count is compared with answers of
// 08ADAB0C; a positive count updates the object's +0x3C / +0x40 pair through 08AEB808 and 08AEB82C. 08ADB03C closes it.
// Returns the clamped count.
GT_FUNCTION(0x08ADA86Cu, commit_read_bytes, Void, (Game &game, u32 self, s32 count)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADB03C> target = get_active_entry(game, self, text_08C90C7C);
    if (target == 0u) {
        return;
    }
    auto limit = [&]() { return static_cast<s32>(get_filled_size(game, self)); };
    bool clampToLimit;
    if (count < limit()) {
        clampToLimit = count >= 0;
    } else {
        clampToLimit = limit() >= 0;
    }
    if (!clampToLimit) {
        count = 0;
    } else if (!(count < limit())) {
        count = limit();
    }
    if (count > 0) {
        call_enter_hook(game);
        u32 position = target->position;
        const u32 size = target->size;
        position += static_cast<u32>(count);
        while (static_cast<s32>(position) >= static_cast<s32>(size)) position -= size;
        const u32 remaining = target->limit - static_cast<u32>(count);
        target->position = position;
        target->limit = remaining;
        call_leave_hook(game);
    }
    run_callback_when_reached(game, target);
}

// 0x08ADA9D8: p = 0x08AD9E74(a0, 0x08C90C94). p == 0 gives 0. Else p[+0x28] + ((p[+0x38] + a1) % p[+0x2C]), signed.
// The asm traps (break 0,7) on a zero divisor; a draft cannot trap, so the remainder is taken as 0 there (and for -1).
GT_FUNCTION(0x08ADA9D8u, get_write_pointer_at_offset, Word, (Game &game, u32 self, u32 offset, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADA9D8_p> p = get_active_entry(game, self, text_08C90C94);
    if (p == 0u) {
        return 0u;
    }
    const s32 numerator = static_cast<s32>(p->numerator + offset);
    const s32 divisor = static_cast<s32>(p->divisor);
    const s32 remainder = (divisor == 0 || divisor == -1) ? 0 : numerator % divisor;
    return p->base + static_cast<u32>(remainder);
}

// Looks a record up through a call and returns the smaller of its two gaps (+0x2C minus +0x38, +0x2C minus +0x40),
// compared signed; 0 when the lookup finds nothing.
GT_FUNCTION(0x08ADAAC8u, get_contiguous_free_size, Word, (Game &game, u32 index)) {
    u32 record;
    {
        GT_FRAME(0x10u);
        record = get_active_entry(game, index, text_08C90CB4);
    }
    const Ptr<Object_08ADA778_1> result = record;
    if (record == 0u) return result;
    const u32 base = Ptr<Object_08ADA778_1>(record)->period;
    const u32 first = base - Ptr<Object_08ADA778_1>(record)->f38;
    const u32 second = base - Ptr<Object_08ADA778_1>(record)->total;
    return static_cast<s32>(second) < static_cast<s32>(first) ? second : first;
}

GT_FUNCTION(0x08ADAB0Cu, get_filled_size, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08ADAB0C_found> found = get_active_entry(game, index, text_08C90CC4);
        u32 value = 0u;
        if (found != 0u) value = found->filled_size;
        return value;
    }
}

// Walks `count` (a2) entries in steps: 0x08AD9E74 on the object and 0x08C90CE4 first (a zero result returns 0). Each step takes
// a length from 0x08ADAB3C (the rest of the count when that is shorter), calls 0x08ADA9A0 and 0x08B79A88 on the slice at
// a1 + done with the step, then 0x08ADA86C. Returns the number of entries done.
GT_FUNCTION(0x08ADACC8u, read_from_ring_buffer_2, Void, (Game &game, u32 object, u32 base, s32 total, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x20u);
    u32 done = 0u;
    if (get_active_entry(game, object, text_08C90CE4) != 0u && total > 0) {
        do {
            const u32 count = get_contiguous_filled_size(game, object);
            const u32 left = static_cast<u32>(total) - done;
            u32 step = left;
            if (static_cast<s32>(left) >= static_cast<s32>(count)) step = get_contiguous_filled_size(game, object);
            if (static_cast<s32>(step) <= 0) break;
            const Ptr<Object_0880D054_2> slice = base + done;
            done += step;
            const Ptr<u8> extra = get_read_pointer(game, object);
            gt_libc_memcpy(game, slice, extra, step);
            commit_read_bytes(game, object, step);
        } while (static_cast<s32>(done) < total);
    }
}

// Calls on with a zero inserted as the second argument.
GT_FUNCTION(0x08ADADA4u, copy_from_entry_start, Word, (Game &game, u32 self, u32 second, u32 third, u32, u32 fourth, u32 fifth, u32 sixth, u32 seventh)) {
    GT_FRAME(0x10u);
    return copy_from_entry_at_offset(game, self, 0u, second, third, fourth, fifth, sixth, seventh);
}

GT_FUNCTION(0x08ADAEBCu, set_entry_flag_2, Word, (Game &game, u32 index)) {
    Ptr<Object_08ADAEBC_result> result = 0u;
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08ADAEBC_result> found = get_active_entry(game, index, text_08C90CEC); result = found;
        if (found != 0u) {
            result = 1u;
            found->f14 = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08ADB0CCu, func_08ADB0CC, Word, (Game &game)) {
    return g_08D40624;
}

// forward_to_global_object with other constants:
GT_FUNCTION(0x08ADB114u, collect_list_values, Word, (Game &game, Ptr<u32> buffer)) {
    GT_FRAME(0x10u);
    return collect_node_values(game, &g_entry_list, buffer);
}

// get_live_record(i, complain) -> record i (424 bytes) of the table at 0x08D40628 when it is live (bit 0 of
// +0xC); otherwise 0, logging through log_formatted_message when asked and enabled (bit 1 of 0x08CDFB3C).
GT_FUNCTION(0x08ADB278u, get_live_record, Word, (Game &game, u32 value, u32 complain)) {
    const auto i = static_cast<s32>(value);
    if (i >= 0 && i <= static_cast<s32>(g_entry_count) - 1) {
        const Ptr<Object_08ADB278_result> record = g_live_record_array + static_cast<u32>(i) * 424u;
        if ((record->fC & 1u) != 0u) {
            return record;
        }
    }
    if (complain != 0u && (g_log_flags->flags & 2u) != 0u) {
        GT_FRAME(0x10u);
        (void)log_formatted_message(game, g_log_target, text_08C90D44, 166u, text_08C90D50);
    }
    return 0u;
}

// 0x08ADB33C: searches the table at a0 for key a1: entries start at +0x10, each an 8-byte header (word 0 = key, word 4 = size) followed by
// its data, and the walk ends at word(a0 + 8). A match stores the size word at *a2 (when a2 is set) and returns the address after the header;
// no match stores 0 at *a2 and returns 0.
GT_FUNCTION(0x08ADB33Cu, lookup_sized_entry_by_key, Word, (Game &game, Ptr<Object_08ADB33C> table, u32 key, Ptr<Object_08ADB33C_2> out)) {
    const u32 end = table->end;
    u32 offset = 0x10u;
    Ptr<Object_08ADB33C_entry> entry = table + offset;
    while (static_cast<s32>(offset) < static_cast<s32>(end)) {
        const u32 entry_key = entry->key;
        offset += 8u;
        if (entry_key == key) {
            if (out != 0u) out->offset = entry->f4;
            return table + offset;
        }
        offset += entry->f4;
        entry = table + offset;
    }
    if (out != 0u) out->offset = 0u;
    return 0u;
}

// 0x08ADB938: 0x08ADB278(value, 0x08C90DD0) answers an object: +0x8C becomes 1, +0x94 a1 and +0x90 0, then platform::dcache_writeback_invalidate_all runs;
// v0 is 1 (0 when nothing was found).
GT_FUNCTION(0x08ADB938u, mark_sgxd_record_active, Void, (Game &game, u32 value, Ptr<u8> argument_value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADB938_object> object = get_live_record(game, value, text_08C90DD0);
    if (object != 0u) {
        object->state = 1u;
        object->buffer_pointer = argument_value;
        object->length = 0u;
        platform::dcache_writeback_invalidate_all(game);
    }
}

GT_FUNCTION(0x08ADB988u, set_record_string_buffer, Word, (Game &game, u32 id, Ptr<u8> source, u32 value, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ADB938_object> record = get_live_record(game, id, text_08C90DDC);
    if (record == 0u) {
        return 0u;
    }
    const Ptr<u8> buffer = address_of(record->string_buffer);
    record->state = 2u;
    record->length = value;
    copy_string_bounded(game, buffer, source, 0x100u);
    record->buffer_pointer = buffer;
    return 1u;
}

// Looks the name up through get_live_record; the answer's word at +0x94 is the result. When the out pointer is set, it
// gets 1 if the object's word at +0x8C is 2, else 0.
GT_FUNCTION(0x08ADBB4Cu, get_record_value_and_string_flag, Word, (Game &game, u32 self, Ptr<u32> out, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADBB4C_found> found = get_live_record(game, self, text_08C90E00);
    u32 result = 0u;
    if (found != 0u) {
        if (out != 0u) *out = found->type == 2u ? 1u : 0u;
        result = found->f94;
    }
    return result;
}

// 0x08ADBBA0: v1 = 0x08ADB278(value, 0x08C90E08); v0 = the word at +0x18 of it, or the table 0x08C90E14 when null.
GT_FUNCTION(0x08ADBBA0u, get_record_table_or_default, Word, (Game &game, u32 value, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADBBA0_found> found = get_live_record(game, value, text_08C90E08);
    return found != 0u ? u32(found->record_table) : table_entry_default_text.address;
}

// The signed halfword at +0x19C + 2 * index, for an index below 4; else -1.
GT_FUNCTION(0x08ADBC64u, get_record_slot_value_2, Word, (Game &game, u32 self, u32 index, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADBC64_object> object = get_live_record(game, self, text_08C90E38);
    u32 result = 0xFFFFFFFFu;
    if (object != 0u) {
        if (index < 0x4u) {
            result = static_cast<u32>(static_cast<s16>(object->slot_values[index]));
        } else if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C90D44, 0x264u, text_08C90E20, index);
        }
    }
    return result;
}

// Stores a1 at +0x1A4 of the object found by name.
GT_FUNCTION(0x08ADBCF4u, set_record_word, Word, (Game &game, u32 container, u32 value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADBCF4_result> found = get_live_record(game, container, text_08C90E40);
    if (found != 0u) found->f1A4 = value;
    return found;
}

// get_record_slot_values(key) -> the entry get_live_record(key, the table at 0x08C90E58) finds, plus 0x19C; 0 when
// not found.
GT_FUNCTION(0x08ADBD58u, get_record_slot_values, Word, (Game &game, u32 value)) {
    constexpr u32 kTable0E58 = text_08C90E58;
    GT_FRAME(0x10u);
    const u32 found = get_live_record(game, value, kTable0E58);
    return found != 0u ? found + 0x19Cu : 0u;
}

// get_slot_descriptor(i, slot, int *base) -> slot `slot` of record i (get_live_record): the 56-byte entries at +0x24
// (count +0x30, plus 8), or for slots -1000..-936 the shared descriptor at 0x08CDFB4C (its +0x10 = slot +
// 1000); 0 when absent. *base = the record + 0x8C.
GT_FUNCTION(0x08ADBE98u, get_slot_descriptor, Word, (Game &game, u32 i, u32 slot, Ptr<Object_08ADBE98_2> base)) {
    u32 record;
    {
        GT_FRAME(0x10u);
        record = get_live_record(game, i, text_08C90E64);
    }
    u32 result = 0u;
    if (record != 0u) {
        if (base != 0u) base->slot_descriptor = record + 140u;
        if (slot + 1000u < 65u) {
            g_slot_descriptor_id = slot + 1000u;
            result = &g_slot_descriptor;
        } else if (const Ptr<Object_08ADBE98_table> table = Ptr<Object_08ADBE98_record>(record)->f24;
                   table != 0u && static_cast<s32>(slot) >= 0 &&
                   !(static_cast<s32>(Ptr<Object_08ADBE98_record>(record)->f30 - 1u) < static_cast<s32>(slot))) {
            result = table + slot * 56u + 8u;
        }
    }
    return result;
}

// get_slot_data(i, slot, int *size) -> the data pointer of slot `slot` (8-byte entries at +0x1C, count +0x20)
// of record get_live_record(i, ...), with its size; 0 when absent or empty.
GT_FUNCTION(0x08ADBF4Cu, get_slot_data, Word, (Game &game, u32 value, u32 requested_slot, Ptr<Object_08ADBF4C_2> size)) {
    const auto slot = static_cast<s32>(requested_slot);
    u32 record;
    {
        GT_FRAME(0x10u);
        record = get_live_record(game, value, text_08C90E70);
    }
    if (record == 0u) return 0u;
    const Ptr<Object_08ADBF4C_table> table = Ptr<Object_08ADBF4C_record>(record)->f1C;
    if (table == 0u || slot < 0 || static_cast<s32>(Ptr<Object_08ADBF4C_record>(record)->f20) - 1 < slot) return 0u;
    const u32 bytes = table->slots[slot].f0;
    size->size = bytes;
    if (static_cast<s32>(bytes) <= 0) return 0u;
    const u32 offset = table->slots[slot].f4;
    if (static_cast<s32>(offset) <= 0) return 0u;
    return Ptr<Object_08ADBF4C_record>(record)->f14 + offset;
}

} // namespace gt::game
