// Functions from 08B7C000 on, in address order.
#include "gt/globals/08C96.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// compare_prefix_ignoring_case(first, second, count): a bounded case-insensitive compare of two byte strings through the table at 0x08C96BD9 (bit 0 = upper case;
// the first pass indexes it with the SIGN-extended byte, the last with the zero-extended one): at most count bytes; stops at the first pair whose
// lowered
// (signed) values differ, at the byte count - 1, or when the byte of first is zero or the byte of second is zero; returns lowered(last byte of first)
// - lowered(last byte of second) (zero-extended). count == 0 returns 0.
// Branches the routes do not take (checked against the asm by hand): count == 0, the exit at the last of count bytes, the exits on a zero byte of
// either string, and the upper-case adjustment (+0x20): every compared case ended at the first pair whose lowered bytes differ and with no upper-case
// letter in the (sign-extended) first pass.
GT_FUNCTION(0x08B7C598u, compare_prefix_ignoring_case, Word, (Game &game, u32 first, u32 second, u32 count)) {
    const u32 case_table = table_character_classes;
    if (count == 0u) {
        return 0u;
    }
    auto lower = [&](u32 byte) { return (u8_at(game, case_table + byte) & 1u) != 0u ? byte + 0x20u : byte; };
    u32 first_byte = 0u;
    u32 second_byte = 0u;
    for (u32 index = 0u;; ++index) {
        first_byte = u8_at(game, first++);
        second_byte = u8_at(game, second++);
        const u32 first_signed = static_cast<u32>(static_cast<s32>(static_cast<s8>(first_byte)));
        const u32 second_signed = static_cast<u32>(static_cast<s32>(static_cast<s8>(second_byte)));
        if (lower(first_signed) != lower(second_signed)) break;
        if (index == count - 1u) break;
        if (first_signed == 0u) break;
        if (second_signed == 0u) break;
    }
    return lower(first_byte) - lower(second_byte);
}

// compare_string_prefix(a = a0, b = a1, count = a2): strncmp. The first position where the bytes differ gives the difference of the unsigned bytes (a - b); two equal zero bytes, or `count` equal bytes, give 0. (The original compares a word at a time when both pointers are aligned and falls back to this byte loop at the first word that differs;
// a word that holds a zero byte and is equal in both returns 0 as well.) Reads stay inside `count`.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (x == 0u) break;`.
GT_FUNCTION(0x08B7C6BCu, compare_string_prefix, Word, (Game &game, Ptr<u8> a, Ptr<u8> b, u32 count)) {
    u32 result = 0u;
    for (u32 i = 0u; i != count; ++i) {
        const u32 x = a[i];
        const u32 y = b[i];
        if (x != y) {
            result = x - y;
            break;
        }
        if (x == 0u) break;
    }
    return result;
}

// find_substring(hay, needle) -> the first place of hay where the string needle occurs (strstr): hay itself for an empty needle, 0 for none.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): an empty needle, and a needle of two or more characters (the comparison loop after the first character; its mismatch resumes the scan).
GT_FUNCTION(0x08B7CA4Cu, find_substring, Word, (Game &game, Ptr<s8> hay, Ptr<s8> needle)) {
    const s8 first = *needle;
    if (first == 0) {
        return hay;
    }
    for (u32 p = hay; u32(u8(*Ptr<s8>{p})) != 0u; ++p) {
        if (*Ptr<s8>{p} != first) continue;
        for (u32 k = 1u;; ++k) {
            const s8 wanted = needle[k];
            if (wanted == 0) {
                return p;
            }
            if (Ptr<s8>{p}[k] != wanted) break;
        }
    }
    return 0u;
}

GT_FUNCTION(0x08B7DC1Cu, parse_double_current_thread, DoubleWord, (Game &game, Ptr<u8> a, u32 b)) {
    u32 thread;
    { GT_FRAME(0x10u); thread = libc_reent(game); }
    return parse_double(game, thread, a, b);
}

// 0x08B7DC58 (a0, a1): 0x08B796C4(a0, a1), then 0x08B7CABC(value, a0, a1), whose v0 and v1 are handed to 0x08B71EC8.
GT_FUNCTION(0x08B7DC58u, parse_float, Float, (Game &game, Ptr<u8> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B35E30> answer = libc_reent(game);
        const u64 both = parse_double(game, answer, self, argument_value);
        return double_to_float(game, static_cast<u32>(both), static_cast<u32>(both >> 32));
    }
}

// parse_signed_current_thread(a, b, c) / parse_double_current_thread(a, b) / parse_unsigned_current_thread(a, b, c): libc_reent() (it looks like the current thread record) is put in front and
// parse_signed_integer / parse_double / parse_unsigned_integer is called with it (tail call).
GT_FUNCTION(0x08B7DF7Cu, parse_signed_current_thread, Word, (Game &game, Ptr<s8> a, Ptr<u32> b, u32 c)) {
    u32 thread;
    { GT_FRAME(0x10u); thread = libc_reent(game); }
    return parse_signed_integer(game, thread, a, b, c);
}

// 0x08B7DFC8 (a0, a1, a2): the same shape as 0x08B78E7C, with 0x08B796C4(a0, a1, a2) feeding the tail call to
// 0x08B7E014(value, a0, a1, a2).
GT_FUNCTION(0x08B7DFC8u, parse_int64, DoubleWord, (Game &game, Ptr<s8> self, u32 second, u32 third)) {
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        value = libc_reent(game);
    }
    return parse_signed_int64(game, value, self, second, third);
}

GT_FUNCTION(0x08B7E4CCu, parse_unsigned_current_thread, Word, (Game &game, Ptr<s8> a, Ptr<u32> b, u32 c)) {
    u32 thread;
    { GT_FRAME(0x10u); thread = libc_reent(game); }
    return parse_unsigned_integer(game, thread, a, b, c);
}

// parse_uint64(text, end_out, base): a tail call of parse_unsigned_int64(libc_reent(), text, end_out, base).
// Branches the routes do not take: none (a straight line).
GT_FUNCTION(0x08B7E518u, parse_uint64, DoubleWord, (Game &game, Ptr<s8> text, Ptr<u32> end_out, u32 base)) {
    u32 errno_out;
    {
        GT_FRAME(0x10u);
        errno_out = libc_reent(game);
    }
    return parse_unsigned_int64(game, errno_out, text, end_out, base);
}

// strtoull(errno_out, text, end_out, base): the number, negated after a '-'; on overflow it is all ones and
// *errno_out = 0x22. end_out (if not null) gets the position after the last digit, or text when there was none.
GT_FUNCTION(0x08B7E564u, parse_unsigned_int64, DoubleWord, (Game &game, u32 errno_out, Ptr<s8> text, Ptr<u32> end_out, u32 base)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    // The errno pointer and the sign stay in the frame and are read back after the calls.
    local_4 = errno_out;
    constexpr Ptr<u8> character_classes = table_character_classes;  // bit 0 upper case, bit 1 lower case, bit 2 digit, bit 3 space

    u32 cursor = text;
    s32 character = *Ptr<s8>{cursor};
    while ((character_classes[character] & 8u) != 0u) {
        ++cursor;
        character = *Ptr<s8>{cursor};
    }
    Ptr<s8> next = address_of(Ptr<s8>{cursor}[1u]);
    u32 negative = 0u;
    if (character == '-') negative = 1u;
    const bool signed_number = character == '-' || character == '+';
    local_0 = negative;
    if (signed_number) {
        character = *next;
        next = address_of(Ptr<s8>{cursor}[2u]);
    }

    if ((base == 0u || base == 16u) && character == '0' && (*next == 'x' || *next == 'X')) {
        character = next[1u];
        base = 16u;
        next += 2u;
    } else if (base == 0u) {
        base = character == '0' ? 8u : 10u;
    }
    const u32 base_high = static_cast<u32>(signed_of(base) >> 31);

    // The largest number that can still take another digit, and the largest digit it can take.
    const u64 cutoff = divide_unsigned_int64(game, 0xFFFFFFFFu, 0xFFFFFFFFu, base, base_high);
    const u32 cutoff_low = static_cast<u32>(cutoff);
    const u32 cutoff_high = static_cast<u32>(cutoff >> 32);
    const u32 last_digit = static_cast<u32>(modulo_unsigned_int64(game, 0xFFFFFFFFu, 0xFFFFFFFFu, base, base_high));

    u64 number = 0u;
    s32 status = 0;  // 0: no digit, 1: a number, -1: overflow
    for (;;) {
        const u32 classes = character_classes[character];
        s32 digit = character - '0';
        if ((classes & 4u) == 0u) {
            if ((classes & 3u) == 0u) break;
            digit = character - ((classes & 1u) != 0u ? 'A' - 10 : 'a' - 10);
        }
        if (digit >= signed_of(base)) break;
        const u32 low = static_cast<u32>(number);
        const u32 high = static_cast<u32>(number >> 32);
        const bool overflow = status < 0 || cutoff_high < high || (cutoff_high == high && cutoff_low < low) ||
                              (low == cutoff_low && high == cutoff_high && signed_of(last_digit) < digit);
        character = *next;
        ++next;
        if (overflow) {
            status = -1;
            continue;
        }
        status = 1;
        const u64 wide_base = pair(base, base_high);  // sign-extended, as the original multiplies
        number = number * wide_base + static_cast<u64>(static_cast<s64>(digit));
    }

    if (status < 0) {
        put(game, local_4, 0x22u);
        number = ~static_cast<u64>(0u);
    } else if (local_0 != 0u) {
        number = 0u - number;
    }
    if (end_out != 0u) *end_out = status != 0 ? next - 1u : text.address;
    return number;
}

GT_FUNCTION(0x08B7E884u, func_08B7E884, Word, (Game &game, u32 handle, u32 object)) {
    return func_08B779D8(game, handle, object);
}

GT_FUNCTION(0x08B7E88Cu, func_08B7E88C, Word, (Game &game, u32 code, u32 value, u32 mode)) {
    return seek_file_translate_codes(game, code, value, mode);
}

GT_FUNCTION(0x08B7E894u, func_08B7E894, Word, (Game &game, u32 handle, u32 buffer, u32 size)) {
    return read_file_2(game, handle, buffer, size);
}

GT_FUNCTION(0x08B7E89Cu, func_08B7E89C, Word, (Game &game, u32 handle, u32 buffer, u32 size)) {
    return write_file_2(game, handle, buffer, size);
}

// to_lower_case(i) -> i + 32 when bit 0 of the byte at 0x08C96BD9 + i is set, else i.
GT_FUNCTION(0x08B7E8A4u, to_lower_case, Word, (Game &game, u32 index)) {
    return (table_character_classes[index] & 1u) != 0u ? index + 32u : index;
}

GT_FUNCTION(0x08B7E8C8u, func_08B7E8C8, Void, (Game &)) {
}

GT_FUNCTION(0x08B7E8D0u, func_08B7E8D0, Void, (Game &)) {
}

// grow_pushback_buffer (a0 = self): sizes the buffer of self's list. When self[0x30] is not the inline buffer (self + 0x40) the list moves to a new buffer
// of 2 x count bytes (count = self[0x34]): libc_reent gives the base, func_08B35EB8 allocates, gt_libc_memcpy copies count bytes to buffer + count,
// and self gets the new buffer, its start and its size. Otherwise a 0x400-byte buffer comes from gt_libc_malloc_r and the three bytes at self + 0x40..0x42
// are copied to its 0x3FD..0x3FF, last first. Answers 0, or -1 when the allocation fails.
GT_FUNCTION(0x08B7EE5Cu, grow_pushback_buffer, Word, (Game &game, Ptr<Object_08B6197C_1> self)) {
    GT_FRAME(0x20u);
    if (self->ungetc_pointer != self + 0x40u) {
        const u32 count = self->pushback_capacity;
        const u32 first = libc_reent(game);
        const Ptr<Object_08B789A4_base_release_ungetc> buffer = func_08B35EB8(game, first, address_of(self->ungetc_pointer->pushback_buffer[0u]), count * 2u);
        if (buffer == 0u) {
            return 0xFFFFFFFFu;
        }
        gt_libc_memcpy(game, buffer + count, address_of(buffer->pushback_buffer[0u]), count);
        self->pushback_capacity = count * 2u;
        self->cursor = buffer + count;
        self->ungetc_pointer = buffer;
        return 0u;
    }
    const u32 first = libc_reent(game);
    const Ptr<Object_08B789A4_base_release_ungetc> buffer = gt_libc_malloc_r(game, first, 0x400u);
    if (buffer == 0u) {
        return 0xFFFFFFFFu;
    }
    self->pushback_capacity = 0x400u;
    self->ungetc_pointer = buffer;
    for (s32 k = 2; k != -1; --k) buffer->f3FD.f0[k] = self->ungetc_buffer.pushback_buffer[k];
    self->cursor = address_of(buffer->f3FD);
    return 0u;
}

// Builds a description string from a script table: 0x08B32FDC fills the 0x110-byte block at frame + 0x110 from the
// table at 0x08D691B4, whose first 0x110 bytes are copied word by word (four half words at a time) to frame + 0x22
// plus its two trailing words and a byte. The second half word is then read back and the object at 0x08D691B4's
// method at vtable + 0x10 answers another method, which fills the text through 0x08B85EB8 (or 0x08C8CC2C when
// empty). Answers the object.
// Activates one of the object's 0x20 16-bit slots: with the sign-extended index below 0x20 and the slot's +0x948
// half word equal to what the object's virtual +0x90 method answers, it asks the +0xA0 method whether room is
// available -- yes: 0x08B40B48 (object, index, 0, 0xC, 1) then 0x08B43370 with the slot value, answering 1; no: a
// four-word request at frame + 0 (the index at +8) goes to 0x08B429D0 (object, 0xA, frame). Otherwise answers 0.
// Allocates and links one entry into a list: bails out with -1 when the object's +0x8C flag is clear or the
// resource helper on the +0x70 block returns a negative handle; otherwise it takes a node from the object's
// virtual allocator at vtable + 0xA0, stores the handle at its head, initialises the node's +4 block with the
// handle and the 16-bit value, sets the node's +0x30/+0x32 flags, registers it and answers its +0 link.
GT_FUNCTION(0x08B7F148u, build_scanset_table, Word, (Game &game, Ptr<u8> table, Ptr<Object_08B7F148_1> pattern)) {
    u32 current = static_cast<u32>(pattern->f0);
    Ptr<Object_08B7F148_result> cursor = pattern + 1u;
    u32 inverted = 0u;
    u32 fill = 0u;
    if (current == 0x5Eu) {  // '^'
        current = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (pattern + 1u)))));
        cursor = pattern + 2u;
        inverted = 1u;
        fill = 1u;
    }
    for (u32 i = 0u; i != 0x100u; ++i) table[i] = fill;
    if (current == 0u) {
        return cursor - 1u;
    }
    fill = 1u - inverted;
    bool store_member = true;
    for (;;) {
        if (store_member) {
            table[current] = fill;
            store_member = false;
        }
        // the byte after the member and the position after it
        const u32 next = static_cast<u32>(s8(cursor->next_char));
        const Ptr<Object_08B7F148_result> advanced = cursor + 1u;
        if (next == 0x2Du) {  // '-'
            const u32 last = static_cast<u32>(static_cast<s32>(static_cast<s8>(cursor->last_char)));
            if (last == 0x5Du || static_cast<s32>(last) < static_cast<s32>(current)) {
                current = 0x2Du;  // a malformed range: '-' itself, then the scan continues
                cursor = advanced;
                store_member = true;
                continue;
            }
            ++cursor;
            do {
                current += 1u;
                table[current] = fill;
            } while (static_cast<s32>(current) < static_cast<s32>(last));
            continue;  // the byte at the new position decides, without a member store
        }
        if (next == 0x5Du) {  // ']'
            return advanced;
        }
        if (next == 0u) {
            return cursor;
        }
        current = next;
        cursor = advanced;
        store_member = true;
    }
}

} // namespace gt::game
