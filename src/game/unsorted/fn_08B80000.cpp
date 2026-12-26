// Functions from 08B80000 on, in address order.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B80260u, func_08B80260, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32)) {
    return func_08B7F220(game, a0, a1, a2, a3);
}

// func_08B7DF7C with other constants:
GT_FUNCTION(0x08B80268u, func_08B80268, Word, (Game &game, u32 a, u32 b, u32 c)) {
    u32 thread;
    { Frame frame(game, 0x10u); thread = func_08B796C4(game); }
    return func_08B7F220(game, thread, a, b, c);
}

// 0x08B802B4 (a0 = self, a1, a2): x = 0x08B796C4(self); if word(x+0x38) == 0: 0x08B78430(0x08B796C4(self)).
// Then x2 = 0x08B796C4(self) and tail call 0x08B7F220(x2, self, a1, a2).
GT_FUNCTION(0x08B802B4u, func_08B802B4, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    u32 x2 = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 x = func_08B796C4(game);
        if (word(game, x + 0x38u) == 0u) {
            const u32 z = func_08B796C4(game);
            func_08B78430(game, z);
        }
        x2 = func_08B796C4(game);
    }
    return func_08B7F220(game, x2, self, a1, a2);
}

GT_FUNCTION(0x08B80438u, func_08B80438, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    {
        const u32 out = a0;
        const u32 first = a1;
        const u32 second = a2;
        const u32 third = a3;
        put(game, 0x08D774A8u, 0u);
        const u32 result = func_08B778B0(game, first, second, third);
        if (result == 0xFFFFFFFFu) {
            const u32 error = word(game, 0x08D774A8u);
            if (error != 0u) put(game, out, error);
        }
        return result;
    }
}

// 0x08B80668 (a0 = the lock argument, a1 = the name, a2 = a pointer for the index; v0 = the address of the text after the '=', or 0): under the lock 0x08B823BC / 0x08B823C4 (a0) searches the
// pointer array word(word(0x08CE1240)) of "NAME=value" strings for the entry whose first n characters equal the name (0x08B7C6BC(entry, name, n), n = the length of the name up to its
// first '=' or end) and whose next character is '='; the index of the entry goes to *a2 and v0 is the text after the '='. No entry (or an empty table) gives 0.
GT_FUNCTION(0x08B80668u, func_08B80668, Word, (Game &game, u32 lock_argument, u32 name, u32 index_out)) {
    constexpr u32 kEnvironment = 0x08CE1240u;
    Frame frame(game, 0x30u);
    func_08B823BC(game);
    u32 slot = word(game, word(game, kEnvironment));
    if (slot != 0u) {
        u32 length = 0u;
        while (u8_at(game, name + length) != 0u && u8_at(game, name + length) != 0x3Du) ++length;
        while (word(game, slot) != 0u) {
            if (func_08B7C6BC(game, word(game, slot), name, length) == 0u) {
                const u32 text = word(game, slot) + length;
                if (u8_at(game, text) == 0x3Du) {
                    const u32 environment = word(game, kEnvironment);
                    put(game, index_out, static_cast<u32>(static_cast<s32>(slot - word(game, environment)) >> 2));
                    func_08B823C4(game);
                    return text + 1u;
                }
            }
            slot += 4u;
        }
    }
    func_08B823C4(game);
    return 0u;
}

GT_FUNCTION(0x08B807FCu, func_08B807FC, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    {
        const u32 out = a0;
        const u32 first = a1;
        const u32 second = a2;
        const u32 third = a3;
        put(game, 0x08D774A8u, 0u);
        const u32 result = func_08B77524(game, first, second, third);
        if (result == 0xFFFFFFFFu) {
            const u32 error = word(game, 0x08D774A8u);
            if (error != 0u) put(game, out, error);
        }
        return result;
    }
}

// Forwards four arguments to the singleton's method.
GT_FUNCTION(0x08B808ECu, func_08B808EC, Word, (Game &game, u32 first, u32 second, u32 third, u32 fourth)) {
    u32 instance = 0u;
    {
        Frame frame(game, 0x20u);
        instance = func_08B796C4(game);
    }
    return func_08B80874(game, instance, first, second, third, fourth);
}

// Splits a time in seconds (*a0) into the broken-down time at a1 (seconds, minutes, hours, day of month, month, year
// - 1900, weekday, day of year, daylight flag). With a2 = 0 the zone offset (and daylight saving) is applied too.
// Returns a1.
GT_FUNCTION(0x08B80C58u, func_08B80C58, Word, (Game &game, u32 time, u32 out, u32 universal)) {
    Frame frame(game, 0x20u);

    const s32 stamp = static_cast<s32>(word(game, time));
    s32 days = stamp / 86400;
    s32 rest = stamp % 86400;
    if (rest < 0) {
        do {
            rest += 86400;
            --days;
        } while (rest < 0);
    }
    while (rest > 86399) {
        rest -= 86400;
        ++days;
    }
    const s32 hours = rest / 3600;
    const s32 below_hour = rest - hours * 3600;
    const s32 minutes = below_hour / 60;
    put(game, out + 8u, static_cast<u32>(hours));
    s32 weekday = static_cast<s32>(static_cast<u32>(days) + 4u) % 7;
    put(game, out, static_cast<u32>(below_hour - minutes * 60));
    put(game, out + 4u, static_cast<u32>(minutes));
    put(game, out + 0x18u, static_cast<u32>(weekday));
    if (weekday < 0) put(game, out + 0x18u, static_cast<u32>(weekday + 7));

    const auto is_leap = [](s32 year) { return ((year & 3) == 0 && year % 100 != 0) || year % 400 == 0; };
    s32 year = 1970;
    u32 leap = 0u;
    if (days >= 0) {
        for (;;) {
            leap = is_leap(year) ? 1u : 0u;
            const s32 length = static_cast<s32>(word(game, 0x08C975E8u + leap * 4u));
            if (days < length) break;
            days -= length;
            ++year;
        }
    } else {
        do {
            --year;
            leap = is_leap(year) ? 1u : 0u;
            days = static_cast<s32>(static_cast<u32>(days) + word(game, 0x08C975E8u + leap * 4u));
        } while (days < 0);
    }

    const u32 month_lengths = 0x08C97588u + leap * 48u;
    put(game, out + 0x14u, static_cast<u32>(year - 1900));
    put(game, out + 0x1Cu, static_cast<u32>(days));
    put(game, out + 0x10u, 0u);
    s32 length = static_cast<s32>(word(game, month_lengths));
    if (days >= length) {
        u32 entry = month_lengths;
        u32 month = 0u;
        do {
            ++month;
            put(game, out + 0x10u, month);
            days -= length;
            length = static_cast<s32>(word(game, entry + 4u));
            entry += 4u;
        } while (days >= length);
    }
    put(game, out + 0xCu, static_cast<u32>(days) + 1u);
    if (universal != 0u) {
        put(game, out + 0x20u, 0u);
        return out;
    }

    func_08B7E8C8(game);
    if (word(game, 0x08D72E28u) == 0u) {
        put(game, out + 0x20u, 0u);
    } else if (static_cast<u32>(year) != word(game, 0x08D72E20u) &&
               func_08B80990(game, static_cast<u32>(year)) == 0u) {
        put(game, out + 0x20u, 0xFFFFFFFFu);
    } else {
        const u32 north = word(game, 0x08CE1234u);
        const s32 now = static_cast<s32>(word(game, time));
        const bool after_start = now >= static_cast<s32>(word(game, 0x08CE11FCu + 0x14u));
        u32 daylight = 0u;
        if (north != 0u) {
            if (after_start && now < static_cast<s32>(word(game, 0x08CE11FCu + 0x30u))) daylight = 1u;
        } else {
            if (after_start || now < static_cast<s32>(word(game, 0x08CE11FCu + 0x30u))) daylight = 1u;
        }
        put(game, out + 0x20u, daylight);
    }

    // The zone's offset, standard or daylight, is taken off and every field brought back into range.
    const u32 flag = word(game, out + 0x20u);
    const s32 offset = static_cast<s32>(word(game, 0x08CE11FCu + (flag == 1u ? 0x34u : 0x18u)));
    const s32 offset_hours = offset / 3600;
    const s32 offset_rest = offset - offset_hours * 3600;
    const s32 offset_minutes = offset_rest / 60;
    s32 second = static_cast<s32>(word(game, out));
    s32 minute = static_cast<s32>(word(game, out + 4u));
    s32 hour = static_cast<s32>(word(game, out + 8u) - static_cast<u32>(offset_hours));
    put(game, out + 8u, static_cast<u32>(hour));
    second = static_cast<s32>(static_cast<u32>(second) - static_cast<u32>(offset_rest - offset_minutes * 60));
    minute = static_cast<s32>(static_cast<u32>(minute) - static_cast<u32>(offset_minutes));
    put(game, out, static_cast<u32>(second));
    put(game, out + 4u, static_cast<u32>(minute));
    if (second >= 60) {
        ++minute;
        put(game, out, static_cast<u32>(second - 60));
        put(game, out + 4u, static_cast<u32>(minute));
    } else if (second < 0) {
        --minute;
        put(game, out, static_cast<u32>(second + 60));
        put(game, out + 4u, static_cast<u32>(minute));
    }
    if (minute >= 60) {
        ++hour;
        put(game, out + 4u, static_cast<u32>(minute - 60));
        put(game, out + 8u, static_cast<u32>(hour));
    } else if (minute < 0) {
        --hour;
        put(game, out + 4u, static_cast<u32>(minute + 60));
        put(game, out + 8u, static_cast<u32>(hour));
    }

    if (hour >= 24) {
        s32 week = static_cast<s32>(word(game, out + 0x18u) + 1u);
        put(game, out + 0x1Cu, word(game, out + 0x1Cu) + 1u);
        put(game, out + 0x18u, static_cast<u32>(week));
        if (week >= 7) put(game, out + 0x18u, 0u);
        const u32 mday = word(game, out + 0xCu) + 1u;
        const u32 month = word(game, out + 0x10u);
        put(game, out + 8u, static_cast<u32>(hour - 24));
        put(game, out + 0xCu, mday);
        const u32 month_length = word(game, month_lengths + month * 4u);
        if (static_cast<s32>(mday) >= static_cast<s32>(month_length)) {
            put(game, out + 0xCu, mday - month_length + 1u);
            put(game, out + 0x10u, month + 1u);
            if (month + 1u == 12u) {
                const u32 next_year = word(game, out + 0x14u);
                put(game, out + 0x10u, 0u);
                put(game, out + 0x14u, next_year + 1u);
                put(game, out + 0x1Cu, 0u);
            }
        }
    } else if (hour < 0) {
        const u32 yday = word(game, out + 0x1Cu) - 1u;
        const s32 week = static_cast<s32>(word(game, out + 0x18u) - 1u);
        put(game, out + 0x1Cu, yday);
        put(game, out + 0x18u, static_cast<u32>(week));
        if (week < 0) put(game, out + 0x18u, 6u);
        const u32 mday = word(game, out + 0xCu) - 1u;
        put(game, out + 8u, static_cast<u32>(hour + 24));
        put(game, out + 0xCu, mday);
        if (mday == 0u) {
            const s32 month = static_cast<s32>(word(game, out + 0x10u) - 1u);
            put(game, out + 0x10u, static_cast<u32>(month));
            if (month >= 0) {
                put(game, out + 0xCu, word(game, month_lengths + static_cast<u32>(month) * 4u));
            } else {
                const s32 previous = static_cast<s32>(word(game, out + 0x14u) - 1u);
                put(game, out + 0x10u, 11u);
                put(game, out + 0x14u, static_cast<u32>(previous));
                put(game, out + 0x1Cu, is_leap(previous) ? 366u : 365u);
                put(game, out + 0xCu, word(game, month_lengths + word(game, out + 0x10u) * 4u));
            }
        }
    }
    func_08B7E8D0(game);
    return out;
}

GT_FUNCTION(0x08B815DCu, func_08B815DC, Word, (Game &, u32 a0)) {
    // `clz`: 32 for 0
    return static_cast<u32>(std::countl_zero(a0));
}

GT_FUNCTION(0x08B815E4u, func_08B815E4, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    answer = static_cast<u32>(std::countr_zero(kept_v1)); result = answer;
    kept_v1 = kept_v1 >> ((answer & 31u));
    put(game, a0, kept_v1);
    return result;
}

// 0x08B81630 (a0 = the allocator/owner, a1 and a2 = two bignums: word +0x10 = the number of 32-bit words, each holding
// two base-2^16 digits (low half first), the digits at +0x14): the larger of the two is kept as `big`, `total` is the sum
// of the word counts, and 0x08B82260(owner, word(big + 4) + (word(big + 8) < total)) gives the result block, whose
// +0x14 is zeroed for `total` words. Each word of `small` then folds its low and its high digit over `big` with the
// two 16-bit halves of the accumulate (the `mtlo`/`madd`/`mflo` pairs: LO = value + digit * half, mod 2^32, which is
// plain u32 arithmetic), carrying between digits, and each pass stores its final carry in the following word. The tail
// trims the trailing zero words into the size at +0x10 and answers the block.
GT_FUNCTION(0x08B81630u, func_08B81630, Word, (Game &game, u32 owner, u32 left, u32 right)) {
    Frame frame(game, 0x20u);
    u32 big = left;
    u32 small = right;
    u32 big_size = word(game, left + 0x10u);
    u32 small_size = word(game, right + 0x10u);
    if (static_cast<s32>(big_size) < static_cast<s32>(small_size)) {
        big = right;
        small = left;
        const u32 swap = big_size;
        big_size = small_size;
        small_size = swap;
    }
    const u32 total = big_size + small_size;
    const u32 grow = static_cast<s32>(word(game, big + 8u)) < static_cast<s32>(total) ? 1u : 0u;
    const u32 block = func_08B82260(game, owner, word(game, big + 4u) + grow);
    const u32 out_base = block + 0x14u;
    const u32 out_end = out_base + total * 4u;
    for (u32 at = out_base; at < out_end; at += 4u) put(game, at, 0u);
    const u32 big_limbs = big + 0x14u;
    const u32 big_end = big_limbs + big_size * 4u;
    const u32 small_limbs = small + 0x14u;
    const u32 small_end = small_limbs + small_size * 4u;
    u32 out = out_base;
    for (u32 limb_at = small_limbs; limb_at < small_end; limb_at += 4u, out += 4u) {
        const u32 value = word(game, limb_at);
        const u32 low = value & 0xFFFFu;
        // The low digit of the small word, at the low half of `out` and up: two 16-bit digits per out word.
        if (low != 0u) {
            u32 carry = 0u;
            u32 p = out;
            u32 q = big_limbs;
            do {
                const u32 out_word = word(game, p);
                const u32 big_word = word(game, q);
                const u32 low_sum = carry + (out_word & 0xFFFFu) + low * (big_word & 0xFFFFu);
                put16(game, p, low_sum & 0xFFFFu);
                const u32 high_sum = (low_sum >> 16) + (out_word >> 16) + low * (big_word >> 16);
                put16(game, p + 2u, high_sum & 0xFFFFu);
                carry = high_sum >> 16;
                p += 4u;
                q += 4u;
            } while (q < big_end);
            put(game, p, carry);
        }
        // The high digit of the small word, at the high half of `out` and up: the next word's low half comes from this
        // pass, so the two halves travel in separate locals (`composed` and the raw word).
        const u32 high = value >> 16;
        if (high != 0u) {
            u32 carry = 0u;
            u32 p = out;
            u32 q = big_limbs;
            u32 raw = word(game, p);
            u32 composed = raw;
            do {
                const u32 big_word = word(game, q);
                const u32 high_sum = carry + (raw >> 16) + high * (big_word & 0xFFFFu);
                put16(game, p, composed & 0xFFFFu);
                put16(game, p + 2u, high_sum & 0xFFFFu);
                p += 4u;
                q += 4u;
                raw = word(game, p);
                composed = (high_sum >> 16) + (raw & 0xFFFFu) + high * (big_word >> 16);
                carry = composed >> 16;
            } while (q < big_end);
            put(game, p, composed);
        }
    }
    // The size: the whole `total`, minus the trailing zero words, found by the word at the end inwards.
    u32 size = total;
    if (static_cast<s32>(total) > 0 && word(game, out_end - 4u) == 0u) {
        size = total - 1u;
        for (u32 count = 0u;; ++count) {
            const u32 candidate = total - count - 1u;
            if (count == total - 1u) {
                size = candidate;
                break;
            }
            if (word(game, out_end - 4u * (count + 2u)) != 0u) {
                size = candidate;
                break;
            }
        }
    }
    put(game, block + 0x10u, size);
    return block;
}

// Compares two records: the counts at +0x10 first (v0 = their difference when they differ). Equal counts compare the
// entries from +0x14 on, from the last back to the first (4 bytes each): v0 = 0 when all are equal, else 1 or -1 at the
// first difference (-1 when a's entry is the smaller).
GT_FUNCTION(0x08B81B0Cu, func_08B81B0C, Word, (Game &game, u32 left, u32 right)) {
    const u32 left_count = word(game, left + 0x10u);
    const u32 right_count = word(game, right + 0x10u);
    u32 result = left_count - right_count;
    if (result == 0u) {
        const u32 left_base = left + 0x14u;
        u32 left_cursor = left_base + (right_count << 2) - 4u;
        u32 right_cursor = right + 0x14u + (right_count << 2);
        bool more = true;
        do {
            right_cursor -= 4u;
            const u32 left_value = word(game, left_cursor);
            const u32 right_value = word(game, right_cursor);
            if (left_value != right_value) {
                result = left_value < right_value ? 0xFFFFFFFFu : 1u;
                break;
            }
            more = left_base < left_cursor;
            left_cursor -= 4u;
        } while (more);
    }
    return result;
}

// 0x08B81D9C (a0 = a big integer: word count +0x10, words from +0x14; a1 = where the bit length of its top word goes): the top 53 bits as a
// double in [1, 2) (v0 = low word, v1 = high word with exponent 0x3FF), like dtoa's b2d; 0x08B815DC counts the top word's leading zeros.
GT_FUNCTION(0x08B81D9Cu, func_08B81D9C, DoubleWord, (Game &game, u32 big, u32 bits_out)) {
    Frame frame(game, 0x20u);
    const u32 first = big + 0x14u, end = first + (word(game, big + 0x10u) << 2);
    u32 at = end - 0x4u;
    const u32 top = word(game, at);
    const u32 zeros = func_08B815DC(game, top);
    put(game, bits_out, 0x20u - zeros);
    u32 high, low;
    if (static_cast<s32>(zeros) < 11) {
        const u32 shift = 11u - zeros;
        high = (top >> (shift & 31u)) | 0x3FF00000u;
        const u32 next = first < at ? word(game, end - 0x8u) >> (shift & 31u) : 0u;
        low = next | (top << ((zeros + 0x15u) & 31u));
    } else {
        u32 next = 0u;
        if (first < at) {
            at = end - 0x8u;
            next = word(game, at);
        }
        const u32 k = zeros - 11u;
        if (k == 0u) {
            high = top | 0x3FF00000u;
            low = next;
        } else {
            const u32 back = 0x20u - k;
            high = ((top << (k & 31u)) | (next >> (back & 31u))) | 0x3FF00000u;
            const u32 after = first < at ? word(game, at - 0x4u) >> (back & 31u) : 0u;
            low = after | (next << (k & 31u));
        }
    }
    return pair(low, high);
}

// Pops the head of bucket a1 from the table at self+0x4C. A missing table is allocated by 0x08B35E30 (a1 = 4, a2 = 0x10)
// and stored there. An empty bucket takes a new node from 0x08B35E30 (a1 = 1, a2 = (1 << a1) * 4 + 0x14), which gets a1 at
// +4 and the bit at +8. The node's +0xC and +0x10 are cleared. Returns the node, or 0 when an allocation fails.
GT_FUNCTION(0x08B82260u, func_08B82260, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x10u);
    u32 node = 0u;
    bool ok = true;
    u32 table = word(game, self + 0x4Cu);
    if (table == 0u) {
        table = func_08B35E30(game, self, 4u, 0x10u);
        put(game, self + 0x4Cu, table);
        ok = table != 0u;
    }
    if (ok) {
        const u32 bit = 1u << (index & 31u);
        const u32 slot = table + (index << 2);
        const u32 head = word(game, slot);
        if (head != 0u) {
            put(game, slot, word(game, head));
            node = head;
        } else {
            node = func_08B35E30(game, self, 1u, (bit << 2) + 0x14u);
            ok = node != 0u;
            if (ok) {
                put(game, node + 4u, index);
                put(game, node + 8u, bit);
            }
        }
        if (ok) {
            put(game, node + 0x10u, 0u);
            put(game, node + 0xCu, 0u);
        }
    }
    return ok ? node : 0u;
}

GT_FUNCTION(0x08B82344u, func_08B82344, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    {
        const u32 out = a0;
        const u32 first = a1;
        const u32 second = a2;
        const u32 third = a3;
        put(game, 0x08D774A8u, 0u);
        const u32 result = func_08B7780C(game, first, second, third);
        if (result == 0xFFFFFFFFu) {
            const u32 error = word(game, 0x08D774A8u);
            if (error != 0u) put(game, out, error);
        }
        return result;
    }
}

GT_FUNCTION(0x08B823BCu, func_08B823BC, Void, (Game &)) {
}

GT_FUNCTION(0x08B823C4u, func_08B823C4, Void, (Game &)) {
}

// Runs the constructor table backwards until its -1 terminator.
GT_FUNCTION(0x08B823CCu, func_08B823CC, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    u32 slot = 0x08C7C268u - 4u;
    u32 function = word(game, slot);
    low_word_before(game, 0x08C7C268u); result = 0x08C7C268u;
    while (function != 0xFFFFFFFFu) {
        slot -= 4u;
        result = call_address(game, function, {function}).v0;
        function = word(game, slot);
    }
    return result;
}

// 0x08B82420 (no arguments): a one-shot initializer of the memory-pool globals. A non-zero word at 0x08D72E4C means it
// already ran and the function answers 0x80440001. Otherwise it stores the pool descriptors 0x08D72E54 and 0x08D72EC4 at
// 0x08D740E4 / 0x08D740E0, clears 0x1FF bytes at 0x08D73CD4 and 0x1FF at 0x08D73ED4 (the loop stops one short of 0x200),
// creates the 0x1C0-byte block at 0x08D740D8 with func_08C7ABB0(-1, 0x1C0, 0) and three 0x100-byte blocks at
// 0x08D740EC + 4*i. A negative answer unwinds: the blocks 0..i-1 and then the first one are released with func_08C7ABB8,
// and the answer is 0x80440001 as well. Success stores 1 at 0x08D72E4C and answers 0.
GT_FUNCTION(0x08B82420u, func_08B82420, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    constexpr u32 kSentinels = 0x08D72E4Cu;
    constexpr u32 kFailure = 0x80440000u | 1u;
    if (word(game, kSentinels) != 0u) {
        return kFailure;
    }
    put(game, 0x08D740E4u, 0x08D72E54u);
    put(game, 0x08D740E0u, 0x08D72EC4u);
    for (u32 index = 0u; index < 0x200u; ++index) put8(game, 0x08D73CD4u + index, 0u);
    for (u32 index = 0u; index < 0x200u; ++index) put8(game, 0x08D73ED4u + index, 0u);
    const u32 first = call_address(game, 0x08C7ABB0u, {0xFFFFFFFFu, 0x1C0u, 0u}).v0;
    put(game, 0x08D740D4u + 4u, first);
    if (static_cast<s32>(first) < 0) {
        return kFailure;
    }
    for (u32 index = 0u;; ++index) {
        const u32 block = call_address(game, 0x08C7ABB0u, {0xFFFFFFFFu, 0x100u, 0u}).v0;
        put(game, 0x08D740ECu + 4u * index, block);
        if (static_cast<s32>(block) < 0) {
            for (s32 release = static_cast<s32>(index) - 1; release >= 0; --release)
                call_address(game, 0x08C7ABB8u, {static_cast<u32>(release)});
            call_address(game, 0x08C7ABB8u, {word(game, 0x08D740D4u + 4u)});
            return kFailure;
        }
        if (index + 1u >= 3u) break;
    }
    put(game, kSentinels, 1u);
    return 0u;
}

// Creates a mutex-guarded thread and starts it; returns 0 on success, else an error code.
GT_FUNCTION(0x08B82568u, func_08B82568, Word, (Game &game, u32 argument_value)) {
    Frame frame(game, 0x20u);
    u32 result = 0x80440003u;
    if (word(game, 0x08D72E4Cu) == 1u) {
        const u32 semaphore = call_address(game, 0x08C7AA30u, {0x08C95D18u, 0x200u, 0u, 0u, 1u}).v0;
        put(game, 0x08D740E8u, semaphore);
        if (static_cast<s32>(semaphore) < 0) {
            result = semaphore;
        } else {
            put(game, 0x08D72E50u, 0u);
            const u32 thread = call_address(game, 0x08C7AA18u, {0x08C95D28u, 0x08B83234u, argument_value, 0x200u, 0u, 0u}).v0;
            u32 error = thread != 0x80020193u ? 0x80440003u : 0x80440012u;
            put(game, 0x08D740D4u, thread);
            bool started = false;
            if (static_cast<s32>(thread) >= 0) {
                put(game, 0x08D740DCu, argument_value);
                started = call_address(game, 0x08C7A9D0u, {thread, 0xCu, 0x08D740D4u}).v0 == 0u;
                error = 0x80440003u;
            }
            if (started) {
                call_address(game, 0x08C7A988u, {0x2710u});
                put(game, 0x08D72E4Cu, 3u);
                result = 0u;
            } else {
                call_address(game, 0x08C7A9C8u, {word(game, 0x08D740E8u)});
                put(game, 0x08D740E8u, 0xFFFFFFFFu);
                result = error;
            }
        }
    }
    return result;
}

// Sets the stick position of one of eight channels, scaled from 0..127; returns an error code or 0.
GT_FUNCTION(0x08B828ACu, func_08B828AC, Word, (Game &game, u32 channel, u32 first, u32 second)) {
    u32 result = 0u;
    if (channel >= 8u) {
        result = 0x80440005u;
    } else if (first >= 0x80u || second >= 0x80u) {
        result = 0x8044000Au;
    } else {
        const u32 entry = 0x08D73CD4u + (channel << 6);
        put(game, entry + 0xCu, static_cast<u32>(static_cast<s32>(second << 12) / 127));
        put(game, entry + 0x8u, static_cast<u32>(static_cast<s32>(first << 12) / 127));
    }
    return result;
}

// Writes the two sizes of entry a0 in 32-unit blocks to *a1 and *a2; returns 0 or an error code.
GT_FUNCTION(0x08B82940u, func_08B82940, Word, (Game &game, u32 index, u32 first, u32 second)) {
    if (index >= 8u) {
        return 0x80440005u;
    }
    if (first == 0 || second == 0) {
        return 0x8044000Au;
    }
    const u32 entry = 0x08D73CD4u + (index << 6);
    const s32 head = static_cast<s32>(word(game, entry + 0x8u));
    s32 head_blocks = 0;
    if (head > 0) head_blocks = head < 0x80 ? head / 32 : (head - 1) / 32;
    put(game, first, static_cast<u32>(head_blocks));
    const s32 tail = static_cast<s32>(word(game, entry + 0xCu));
    s32 tail_blocks = 0;
    if (tail > 0) tail_blocks = tail < 0x80 ? tail / 32 : (tail - 1) / 32;
    put(game, second, static_cast<u32>(tail_blocks));
    return 0u;
}

// Stores capacity a1 and a2 into slot a0 when both are at most 0x1000.
GT_FUNCTION(0x08B82A1Cu, func_08B82A1C, Word, (Game &game, u32 slot, u32 first, u32 second)) {
    u32 result = 0x80440005u;
    if (slot < 8u) {
        result = 0x8044000Au;
        if (first < 0x1001u && second < 0x1001u) {
            const u32 entry = 0x08D73CD4u + (slot << 6);
            put(game, entry + 0xCu, second);
            result = 0u;
            put(game, entry + 8u, first);
        }
    }
    return result;
}

// Reads back the two values of slot a0 into *a1 and *a2.
GT_FUNCTION(0x08B82A70u, func_08B82A70, Word, (Game &game, u32 slot, u32 first, u32 second)) {
    u32 result = 0x80440005u;
    if (slot < 8u) {
        result = 0x8044000Au;
        if (first != 0u && second != 0u) {
            const u32 entry = 0x08D73CD4u + (slot << 6);
            result = 0u;
            put(game, first, word(game, entry + 8u));
            put(game, second, word(game, entry + 0xCu));
        }
    }
    return result;
}

// Bytes a slot has consumed.
GT_FUNCTION(0x08B82AC4u, func_08B82AC4, Word, (Game &game, u32 index, u32 out)) {
    u32 status = 0x80440005u;
    if (index < 0x8u) {
        const u32 entry = (index << 6) + 0x08D73CD4u;
        status = 0x8044000Cu;
        if (out != 0u) {
            if (word(game, entry + 0x1Cu) == 0u || (word(game, entry + 0x18u) & 0x400u) != 0u) {
                put(game, out, 0u);
            } else {
                const u32 start = word(game, entry + 0x20u);
                const u32 end = word(game, entry + 0x4u);
                put(game, out, end - start);
            }
            status = 0u;
        }
    }
    return status;
}

// Claims a 64-byte request slot for a transfer and wakes its worker; returns zero or an error code.
GT_FUNCTION(0x08B82CCCu, func_08B82CCC, Word, (Game &game, u32 channel, u32 buffer, u32 size)) {
    Frame frame(game, 0x10u);
    if (!(channel < 0x8u)) {
        return 0x80440005u;
    }
    if (!(buffer < 0x1001u) || !(size < 0x1001u)) {
        return 0x8044000Au;
    }
    const u32 entry = 0x08D73CD4u + (channel << 6);
    if (word(game, entry) == 0u && (word(game, entry + 0x18u) & 0x400u) == 0u) {
        return 0x80440006u;
    }
    const u32 waiting = word(game, entry + 0x1Cu);
    const u32 request = 0x08D73ED4u + (channel << 6);
    if (waiting != 0u) {
        const u32 flags = word(game, entry + 0x18u);
        put(game, request + 0x8u, buffer);
        put(game, request + 0x1Cu, 1u);
        put(game, request + 0xCu, size);
        put(game, entry + 0x18u, flags | 0x00110000u);
        put(game, request + 0x2Cu, 0u);
        put(game, request + 0x20u, 0u);
        put16(game, request + 0x30u, 0u);
        put16(game, request + 0x32u, 0u);
        put(game, request + 0x28u, 0u);
    } else {
        const u32 semaphore = word(game, 0x08D740E8u);
        put16(game, entry + 0x30u, 0u);
        put(game, entry + 0x1Cu, 1u);
        put(game, entry + 0x8u, buffer);
        put(game, entry + 0xCu, size);
        put(game, entry + 0x2Cu, 0u);
        put(game, entry + 0x20u, 0u);
        put16(game, entry + 0x32u, 0u);
        put(game, entry + 0x28u, 0u);
        call_address(game, 0x08C7A9A0u, {semaphore, 1u});
    }
    return 0u;
}

GT_FUNCTION(0x08B82DD4u, func_08B82DD4, Void, (Game &game, u32 index)) {
    // Stops one of the eight channels; returns an error code for a bad index.
    const u32 channel = (index << 6) + 0x08D73CD4u;
    if (!(index < 8)) {
        return;
    }
    const u32 busy = word(game, channel + 0x1C);
    const u32 shadow = (index << 6) + 0x08D73ED4u;
    if (busy != 0) {
        const u32 flags = word(game, channel + 0x18);
        put(game, shadow + 0x2C, 0);
        put(game, shadow + 0x1C, 0);
        put(game, channel + 0x18, flags | 0x120000u);
        put(game, shadow + 0x20, 0);
        put16(game, shadow + 0x30, 0);
        put16(game, shadow + 0x32, 0);
        put(game, shadow + 0x28, 0);
    } else {
        put(game, channel + 0x2C, 0);
        put(game, channel + 0x20, 0);
        put16(game, channel + 0x30, 0);
        put16(game, channel + 0x32, 0);
        put(game, channel + 0x28, 0);
    }
}

// 0x08B82E54 (a0 = an index, a1 = a selector; v0 = a state word): with the index above 3 the answer is 0x80440010; otherwise 0x80440011 unless
// the selector minus 0x40 is above 0xFF80 or its low six bits are set, in which case the table at 0x08D740EC indexed by a0 goes to 0x08C7ABD8
// and its result is the answer.
GT_FUNCTION(0x08B82E54u, func_08B82E54, Void, (Game &game, u32 index, u32 selector)) {
    Frame frame(game, 0x10u);
    if (index < 4u) {
        if (selector - 0x40u <= 0xFF80u && (selector & 0x3Fu) == 0u)
            call_address(game, 0x08C7ABD8u, {word(game, 0x08D740ECu + 4u * index)});
    }
}

// 0x08B82EC4 (a0 = an index, a1 / a2 = two unsigned bounds; v0 = a state word): with the index above 3, or either bound above 0x8000, the answer is
// the constant 0x80440010 (index out of range) or 0x8044000A; otherwise the entry of the table at 0x08D740EC indexed by a0 is passed to
// 0x08C7ABD0 and its result is the answer.
GT_FUNCTION(0x08B82EC4u, func_08B82EC4, Void, (Game &game, u32 index, u32 first_bound, u32 second_bound)) {
    Frame frame(game, 0x10u);
    u32 result = 0x80440010u;
    if (index < 4u) {
        result = 0x8044000Au;
        if (first_bound <= 0x8000u && second_bound <= 0x8000u) result = call_address(game, 0x08C7ABD0u, {word(game, 0x08D740ECu + 4u * index)}).v0;
    }
}

// 0x08B82F2C (a0 = index, a1, a2): index >= 4 gives 0x80440010; index < 4 gives 0x8044000A, and when a1 and a2 are both
// <= 0x8000 (unsigned) v0 = 0x08C7ABE0(word(0x08D740EC + 4 * index)).
GT_FUNCTION(0x08B82F2Cu, func_08B82F2C, Word, (Game &game, u32 index, u32 x, u32 y, u32 a3)) {
    Frame frame(game, 0x10u);
    u32 result = 0x80440010u;
    if (index < 4u) {
        result = 0x8044000Au;
        if (x <= 0x8000u && y <= 0x8000u) {
            const u32 entry = word(game, 0x08D740ECu + index * 4u);
            result = call_address(game, 0x08C7ABE0u, {entry, x, y, a3}).v0;
        }
    }
    return result;
}

// 0x08B82F94 (a0 = an index, a1 / a2 = two unsigned bounds; v0 = a state word): with the index above 3, or either bound above 0x8000, the answer is
// the constant 0x80440010 (index out of range) or 0x8044000A; otherwise the entry of the table at 0x08D740EC indexed by a0 is passed to
// 0x08C7ABA8 and its result is the answer.
GT_FUNCTION(0x08B82F94u, func_08B82F94, Void, (Game &game, u32 index, u32 first_bound, u32 second_bound, u32 a3)) {
    Frame frame(game, 0x10u);
    u32 result = 0x80440010u;
    if (index < 4u) {
        result = 0x8044000Au;
        if (first_bound <= 0x8000u && second_bound <= 0x8000u) result = call_address(game, 0x08C7ABA8u, {word(game, 0x08D740ECu + 4u * index), first_bound, second_bound, a3}).v0;
    }
}

// Sets the low byte of slot a0's field +0x18 to a1 (1 or 2); returns 0 or an error code.
GT_FUNCTION(0x08B83080u, func_08B83080, Word, (Game &game, u32 slot, u32 value)) {
    u32 result = 0x80440005u;
    if (slot < 8u) {
        const u32 entry = 0x08D73CD4u + (slot << 6);
        result = 0x80440008u;
        if (value - 1u < 2u) {
            const u32 flags = word(game, entry + 0x18u);
            result = 0u;
            put(game, entry + 0x18u, (flags & ~0xFFu) | value);
        }
    }
    return result;
}

// 0x08B830D0 (a0 = a slot number): slots 0-7 of a table of 64-byte records. A record whose word +0x1C is nonzero gets 0x00140000 ORed
// into its word +0x18 and the companion word +0x1C (0x08D73ED4 + slot * 64) cleared. Returns 0 for a valid slot (the result register is
// zeroed in a delay slot whatever the record holds) and 0x80440005 for a slot number of 8 or more.
GT_FUNCTION(0x08B830D0u, func_08B830D0, Word, (Game &game, u32 slot)) {
    constexpr u32 kRecords = 0x08D73CD4u;
    constexpr u32 kCompanions = 0x08D73ED4u;
    const u32 offset = slot << 6;
    u32 result = 0x80440005u;
    if (slot < 8u) {
        result = 0u;
        const u32 record = kRecords + offset;
        if (word(game, record + 0x1Cu) != 0u) {
            const u32 flags = word(game, record + 0x18u);
            put(game, kCompanions + offset + 0x1Cu, 0u);
            put(game, record + 0x18u, flags | 0x00140000u);
        }
    }
    return result;
}

// Releases one of the eight slots once, signalling the shared semaphore.
GT_FUNCTION(0x08B83124u, func_08B83124, Word, (Game &game, u32 index)) {
    const u32 entry = (index << 6) + 0x08D73CD4u;
    Frame frame(game, 0x10u);
    if (!(index < 0x8u)) {
        return 0x80440005u;
    }
    if (word(game, entry + 0x1Cu) == 0u) {
        const u32 semaphore = word(game, 0x08D740E8u);
        put(game, entry + 0x1Cu, 1u);
        call_address(game, 0x08C7A9A0u, {semaphore, 1u});
    }
    return 0u;
}

// Runs the per-slot routine for slots 0 to 7.
GT_FUNCTION(0x08B83184u, func_08B83184, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    for (s32 slot = 0; slot < 0x8; ++slot) func_08B82DD4(game, static_cast<u32>(slot));
    return 0u;
}

// Calls the system routine on one of four handles; an error code for a bad index.
GT_FUNCTION(0x08B831F8u, func_08B831F8, Word, (Game &game, u32 index)) {
    const u32 slot = 0x08D740ECu + index * 4u;
    Frame frame(game, 0x10u);
    if (index < 0x4u) return call_address(game, 0x08C7ABC8u, {word(game, slot), 0x1u, 0x80440000u, 0x08D740ECu}).v0;
    return 0x80440010u;
}

// 0x08B83B50: decodes one 16-byte block of 4-bit predictive samples (28 outputs) and keeps the two previous samples in
// `history`; returns the block's flag byte.
GT_FUNCTION(0x08B83B50u, func_08B83B50, Word, (Game &game, u32 output, u32 block, u32 history)) {
    const u32 header = u8_at(game, block);
    const u32 flags = u8_at(game, block + 1u);
    constexpr u32 kFilters = 0x08CB6A90u;
    const u32 filter = header >> 4;
    const u32 shift = header & 0xFu;
    const s32 coefficient_old = static_cast<s8>(u8_at(game, kFilters + filter));
    const s32 coefficient_new = static_cast<s8>(u8_at(game, kFilters + filter + 5u));
    s32 previous = s16_at(game, history);
    s32 before_previous = s16_at(game, history + 2u);
    u32 result = 7u;
    if (flags != 7u) {
        auto clamp16 = [](s32 value) { return std::min<s32>(std::max<s32>(value, -0x8000), 0x7FFF); };
        s32 low_sample = 0, high_sample = 0;
        for (u32 index = 0u; index < 14u; ++index) {
            const s32 packed = static_cast<s8>(u8_at(game, block + 2u + index));
            const s32 low_part = static_cast<s32>(static_cast<u32>(packed) << 28) >> ((shift + 10u) & 31u);
            const s32 high_part = static_cast<s32>((static_cast<u32>(packed) & ~0xFu) << ((14u - shift) & 31u));
            const u32 mix_low = static_cast<u32>(before_previous) * static_cast<u32>(coefficient_new) +
                                static_cast<u32>(previous) * static_cast<u32>(coefficient_old);
            low_sample = clamp16((low_part + static_cast<s32>(mix_low)) >> 6);
            put16(game, output, static_cast<u32>(low_sample));
            output += 2u;
            const u32 mix_high = static_cast<u32>(previous) * static_cast<u32>(coefficient_new) +
                                 static_cast<u32>(low_sample) * static_cast<u32>(coefficient_old);
            high_sample = clamp16((high_part + static_cast<s32>(mix_high)) >> 6);
            put16(game, output, static_cast<u32>(high_sample));
            output += 2u;
            before_previous = low_sample;
            previous = high_sample;
        }
        put16(game, history + 2u, static_cast<u32>(low_sample));
        put16(game, history, static_cast<u32>(high_sample));
        result = flags;
    }
    return result;
}

// func_08B83C2C(a): as func_08B83C84 with one argument: func_08C7B0A0(block, a).
GT_FUNCTION(0x08B83C2Cu, func_08B83C2C, Word, (Game &game, u32 a)) {
    constexpr u32 kFileStateReady = 0x08D740F8u;
    constexpr u32 kFileState = 0x08D74100u;
    if (word(game, kFileStateReady) == 0u) {
        return 0x80420100u;
    }
    if (a == 0u || (a & 63u) != 0u) return 0x80420005u;
    Frame frame(game, 0x10u);
    return call_address(game, 0x08C7B0A0u, {kFileState, a}).v0;
}

// func_08B83DE8 / func_08B83E24(a0): the flag word at 0x08D740F8 set: worker(0x08D74100, a0, flag) (0x08C7B078 / 0x08C7B098); v0 = its result, else 0x80420100.
GT_FUNCTION(0x08B83DE8u, func_08B83DE8, Word, (Game &game, u32 a0)) {
    constexpr u32 kFlag = 0x08D740F8u;
    constexpr u32 kBlock = 0x08D74100u;
    const u32 flag = word(game, kFlag);
    if (flag == 0u) return 0x80420100u;
    Frame frame(game, 0x10u);
    return call_address(game, 0x08C7B078u, {kBlock, a0, flag}).v0;
}

GT_FUNCTION(0x08B83E24u, func_08B83E24, Void, (Game &game, u32 a0)) {
    constexpr u32 kFlag = 0x08D740F8u;
    constexpr u32 kBlock = 0x08D74100u;
    const u32 flag = word(game, kFlag);
    if (flag == 0u) return;
    Frame frame(game, 0x10u);
    call_address(game, 0x08C7B098u, {kBlock, a0, flag});
}

GT_FUNCTION(0x08B83EB8u, func_08B83EB8, Word, (Game &game, u32 first, u32 second)) {
    constexpr u32 kLastArgument = 0x80420100u;
    constexpr u32 kGateWord = 0x08D740F8u;
    constexpr u32 kTable = 0x08D74100u;
    Frame frame(game, 0x10u);
    u32 result = kLastArgument;
    if (word(game, kGateWord) != 0u) result = call_address(game, 0x08C7B080u, {kTable, first, second, result}).v0;
    return result;
}

// Calls the system routine when the global handle is set.
GT_FUNCTION(0x08B83F04u, func_08B83F04, Word, (Game &game)) {
    const u32 handle = word(game, 0x08D740F8u);
    Frame frame(game, 0x10u);
    if (handle != 0u) return call_address(game, 0x08C7B038u, {0x08D74100u, handle}).v0;
    return 0u;
}

// func_08B83FA4(a, b) -> 0x80420100 when the word at 0x08D740F8 is 0; 0x80420012 when b is 0; else func_08C7B0A8(0x08D74100, a, b).
GT_FUNCTION(0x08B83FA4u, func_08B83FA4, Void, (Game &game, u32 a, u32 b)) {
    constexpr u32 kStreamFlag = 0x08D740F8u;
    constexpr u32 kStreamObject = 0x08D74100u;
    if (word(game, kStreamFlag) == 0u) return;
    if (b == 0u) return;
    Frame frame(game, 0x10u);
    call_address(game, 0x08C7B0A8u, {kStreamObject, a, b});
}

// func_08B83FF4(a0, a1, a2, a3): with the flag word set: worker 0x08C7B088(0x08D74100, a0, a1, a2, t0 = a3, t1 = 0x08D70000, t2 = 0x80420000, t3 = 0x80420100); v0 = its result, else 0x80420100.
GT_FUNCTION(0x08B83FF4u, func_08B83FF4, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    constexpr u32 kFlag = 0x08D740F8u;
    constexpr u32 kBlock = 0x08D74100u;
    const u32 flag = word(game, kFlag);
    if (flag == 0u) return;
    Frame frame(game, 0x10u);
    call_address(game, 0x08C7B088u, {kBlock, a0, a1, a2, a3, 0x08D70000u, 0x80420000u, 0x80420100u});
}

} // namespace gt::game
