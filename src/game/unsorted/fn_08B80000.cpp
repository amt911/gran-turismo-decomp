// Functions from 08B80000 on, in address order.
#include "gt/globals/08C95.hpp"
#include "gt/globals/08C97.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/globals/08D73.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/08B8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"
#include "gt/platform/threads.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B80260u, func_08B80260, Word, (Game &game, u32 locale, u32 stream, u32 format, u32 arguments, u32, u32, u32, u32)) {
    return scan_formatted(game, locale, stream, format, arguments);
}

// parse_signed_current_thread with other constants:
GT_FUNCTION(0x08B80268u, scan_formatted_current_thread, Word, (Game &game, u32 a, u32 b, u32 c)) {
    u32 thread;
    { GT_FRAME(0x10u); thread = libc_reent(game); }
    return scan_formatted(game, thread, a, b, c);
}

// 0x08B802B4 (a0 = self, format, arguments): x = 0x08B796C4(self); if word(x+0x38) == 0: 0x08B78430(0x08B796C4(self)).
// Then x2 = 0x08B796C4(self) and tail call 0x08B7F220(x2, self, format, arguments).
GT_FUNCTION(0x08B802B4u, scan_formatted_input, Word, (Game &game, u32 self, u32 format, u32 arguments)) {
    u32 x2 = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B802B4_x> x = libc_reent(game);
        if (x->f38 == 0u) {
            const Ptr<Object_08B35E30> z = libc_reent(game);
            initialize_standard_streams(game, z);
        }
        x2 = libc_reent(game);
    }
    return scan_formatted(game, x2, self, format, arguments);
}

GT_FUNCTION(0x08B80438u, write_file_storing_errno, Word, (Game &game, Ptr<Object_08B80438> reent, u32 descriptor, u32 buffer, u32 size)) {
    GT_FRAME(0x10u);
    {
        g_stored_errno = 0u;
        const u32 result = write_file_2(game, descriptor, buffer, size);
        if (result == 0xFFFFFFFFu) {
            const u32 error = g_stored_errno;
            if (error != 0u) reent->f0 = error;
        }
        return result;
    }
}

// 0x08B80668 (a0 = the lock argument, a1 = the name, a2 = a pointer for the index; v0 = the address of the text after the '=', or 0): under the lock 0x08B823BC / 0x08B823C4 (a0) searches the
// pointer array word(word(0x08CE1240)) of "NAME=value" strings for the entry whose first n characters equal the name (0x08B7C6BC(entry, name, n), n = the length of the name up to its
// first '=' or end) and whose next character is '='; the index of the entry goes to *a2 and v0 is the text after the '='. No entry (or an empty table) gives 0.
GT_FUNCTION(0x08B80668u, find_environment_value, Word, (Game &game, u32 lock_argument, Ptr<u8> name, Ptr<u32> index_out)) {
    constexpr u32 kEnvironment = &g_environment_table;
    GT_FRAME(0x30u);
    func_08B823BC(game);
    Ptr<u32> slot = word(game, word(game, kEnvironment));
    if (slot != 0u) {
        u32 length = 0u;
        while (name[length] != 0u && name[length] != 0x3Du) ++length;
        while (*slot != 0u) {
            if (compare_string_prefix(game, *slot, name, length) == 0u) {
                const Ptr<Object_08B80668_text> text = *slot + length;
                if (text->character == 0x3Du) {
                    const Ptr<u32> environment = word(game, kEnvironment);
                    *index_out = static_cast<u32>(static_cast<s32>(slot - *environment) >> 2);
                    func_08B823C4(game);
                    return text + 1u;
                }
            }
            ++slot;
        }
    }
    func_08B823C4(game);
    return 0u;
}

GT_FUNCTION(0x08B807FCu, seek_file_storing_errno, Word, (Game &game, Ptr<Object_08B807FC> reent, u32 descriptor, u32 value, u32 mode)) {
    GT_FRAME(0x10u);
    {
        g_stored_errno = 0u;
        const u32 result = seek_file_translate_codes(game, descriptor, value, mode);
        if (result == 0xFFFFFFFFu) {
            const u32 error = g_stored_errno;
            if (error != 0u) reent->error_code = error;
        }
        return result;
    }
}

// Forwards four arguments to the singleton's method.
GT_FUNCTION(0x08B808ECu, store_wide_char_3, Word, (Game &game, Ptr<u16> first, Ptr<u8> second, u32 third, Ptr<u32> fourth)) {
    Ptr<u32> instance = 0u;
    {
        GT_FRAME(0x20u);
        instance = libc_reent(game);
    }
    return store_wide_char_checked(game, instance, first, second, third, fourth);
}

// Splits a time in seconds (*a0) into the broken-down time at a1 (seconds, minutes, hours, day of month, month, year
// - 1900, weekday, day of year, daylight flag). With a2 = 0 the zone offset (and daylight saving) is applied too.
// Returns a1.
GT_FUNCTION(0x08B80C58u, convert_to_calendar_time, Word, (Game &game, Ptr<u32> time, Ptr<Object_08B80C58_1> out, u32 universal)) {
    GT_FRAME(0x20u);

    const s32 stamp = static_cast<s32>(*time);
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
    out->hours = static_cast<u32>(hours);
    s32 weekday = static_cast<s32>(static_cast<u32>(days) + 4u) % 7;
    out->seconds = static_cast<u32>(below_hour - minutes * 60);
    out->minutes = static_cast<u32>(minutes);
    out->weekday = static_cast<u32>(weekday);
    if (weekday < 0) out->weekday = static_cast<u32>(weekday + 7);

    const auto is_leap = [](s32 year) { return ((year & 3) == 0 && year % 100 != 0) || year % 400 == 0; };
    s32 year = 1970;
    u32 leap = 0u;
    if (days >= 0) {
        for (;;) {
            leap = is_leap(year) ? 1u : 0u;
            const s32 length = static_cast<s32>(table_leap_year_lengths[leap]);
            if (days < length) break;
            days -= length;
            ++year;
        }
    } else {
        do {
            --year;
            leap = is_leap(year) ? 1u : 0u;
            days = static_cast<s32>(static_cast<u32>(days) + table_leap_year_lengths[leap]);
        } while (days < 0);
    }

    const Ptr<u32> month_lengths = data_month_lengths_table + leap * 48u;
    out->year = static_cast<u32>(year - 1900);
    out->day_of_year = static_cast<u32>(days);
    out->f10 = 0u;
    s32 length = static_cast<s32>(*month_lengths);
    if (days >= length) {
        Ptr<u32> entry = month_lengths;
        u32 month = 0u;
        do {
            ++month;
            out->f10 = month;
            days -= length;
            length = static_cast<s32>(entry[1u]);
            ++entry;
        } while (days >= length);
    }
    out->day_of_month = static_cast<u32>(days) + 1u;
    if (universal != 0u) {
        out->f20 = 0u;
        return out;
    }

    func_08B7E8C8(game);
    if (g_has_daylight_saving == 0u) {
        out->f20 = 0u;
    } else if (static_cast<u32>(year) != g_time_zone_rule_year &&
               compute_daylight_saving_times(game, static_cast<u32>(year)) == 0u) {
        out->f20 = 0xFFFFFFFFu;
    } else {
        const u32 north = g_timezone_north_flag;
        const s32 now = static_cast<s32>(*time);
        const bool after_start = now >= static_cast<s32>(g_daylight_start_time);
        u32 daylight = 0u;
        if (north != 0u) {
            if (after_start && now < static_cast<s32>(g_daylight_end_time)) daylight = 1u;
        } else {
            if (after_start || now < static_cast<s32>(g_daylight_end_time)) daylight = 1u;
        }
        out->f20 = daylight;
    }

    // The zone's offset, standard or daylight, is taken off and every field brought back into range.
    const u32 flag = out->f20;
    const s32 offset = static_cast<s32>(word(game, &g_timezone_rules + (flag == 1u ? 0x34u : 0x18u)));
    const s32 offset_hours = offset / 3600;
    const s32 offset_rest = offset - offset_hours * 3600;
    const s32 offset_minutes = offset_rest / 60;
    s32 second = static_cast<s32>(out->seconds);
    s32 minute = static_cast<s32>(out->minutes);
    s32 hour = static_cast<s32>(out->hours - static_cast<u32>(offset_hours));
    out->hours = static_cast<u32>(hour);
    second = static_cast<s32>(static_cast<u32>(second) - static_cast<u32>(offset_rest - offset_minutes * 60));
    minute = static_cast<s32>(static_cast<u32>(minute) - static_cast<u32>(offset_minutes));
    out->seconds = static_cast<u32>(second);
    out->minutes = static_cast<u32>(minute);
    if (second >= 60) {
        ++minute;
        out->seconds = static_cast<u32>(second - 60);
        out->minutes = static_cast<u32>(minute);
    } else if (second < 0) {
        --minute;
        out->seconds = static_cast<u32>(second + 60);
        out->minutes = static_cast<u32>(minute);
    }
    if (minute >= 60) {
        ++hour;
        out->minutes = static_cast<u32>(minute - 60);
        out->hours = static_cast<u32>(hour);
    } else if (minute < 0) {
        --hour;
        out->minutes = static_cast<u32>(minute + 60);
        out->hours = static_cast<u32>(hour);
    }

    if (hour >= 24) {
        s32 week = static_cast<s32>(out->weekday + 1u);
        out->day_of_year += 1u;
        out->weekday = static_cast<u32>(week);
        if (week >= 7) out->weekday = 0u;
        const u32 mday = out->day_of_month + 1u;
        const u32 month = out->f10;
        out->hours = static_cast<u32>(hour - 24);
        out->day_of_month = mday;
        const u32 month_length = month_lengths[month];
        if (static_cast<s32>(mday) >= static_cast<s32>(month_length)) {
            out->day_of_month = mday - month_length + 1u;
            out->f10 = month + 1u;
            if (month + 1u == 12u) {
                const u32 next_year = out->year;
                out->f10 = 0u;
                out->year = next_year + 1u;
                out->day_of_year = 0u;
            }
        }
    } else if (hour < 0) {
        const u32 yday = out->day_of_year - 1u;
        const s32 week = static_cast<s32>(out->weekday - 1u);
        out->day_of_year = yday;
        out->weekday = static_cast<u32>(week);
        if (week < 0) out->weekday = 6u;
        const u32 mday = out->day_of_month - 1u;
        out->hours = static_cast<u32>(hour + 24);
        out->day_of_month = mday;
        if (mday == 0u) {
            const s32 month = static_cast<s32>(out->f10 - 1u);
            out->f10 = static_cast<u32>(month);
            if (month >= 0) {
                out->day_of_month = month_lengths[month];
            } else {
                const s32 previous = static_cast<s32>(out->year - 1u);
                out->f10 = 11u;
                out->year = static_cast<u32>(previous);
                out->day_of_year = is_leap(previous) ? 366u : 365u;
                out->day_of_month = month_lengths[out->f10];
            }
        }
    }
    func_08B7E8D0(game);
    return out;
}

GT_FUNCTION(0x08B815DCu, func_08B815DC, Word, (Game &, u32 value)) {
    // `clz`: 32 for 0
    return static_cast<u32>(std::countl_zero(value));
}

GT_FUNCTION(0x08B815E4u, func_08B815E4, Word, (Game &game, Ptr<Object_08B815E4> self)) {
    u32 value = self->f0;
    const u32 result = static_cast<u32>(std::countr_zero(value));
    value = value >> ((result & 31u));
    self->f0 = value;
    return result;
}

// 0x08B81630 (a0 = the allocator/owner, a1 and a2 = two bignums: word +0x10 = the number of 32-bit words, each holding
// two base-2^16 digits (low half first), the digits at +0x14): the larger of the two is kept as `big`, `total` is the sum
// of the word counts, and 0x08B82260(owner, word(big + 4) + (word(big + 8) < total)) gives the result block, whose
// +0x14 is zeroed for `total` words. Each word of `small` then folds its low and its high digit over `big` with the
// two 16-bit halves of the accumulate (the `mtlo`/`madd`/`mflo` pairs: LO = value + digit * half, mod 2^32, which is
// plain u32 arithmetic), carrying between digits, and each pass stores its final carry in the following word. The tail
// trims the trailing zero words into the size at +0x10 and answers the block.
GT_FUNCTION(0x08B81630u, multiply_big_integers, Word, (Game &game, Ptr<Object_08B35E30> owner, Ptr<Object_08B81630_1> left, Ptr<Object_08B81630_1> right)) {
    GT_FRAME(0x20u);
    Ptr<Object_08B81630_1> big = left;
    Ptr<Object_08B81630_1> small = right;
    u32 big_size = left->count;
    u32 small_size = right->count;
    if (static_cast<s32>(big_size) < static_cast<s32>(small_size)) {
        big = right;
        small = left;
        const u32 swap = big_size;
        big_size = small_size;
        small_size = swap;
    }
    const u32 total = big_size + small_size;
    const u32 grow = static_cast<s32>(big->capacity) < static_cast<s32>(total) ? 1u : 0u;
    const Ptr<Object_08B81630_1> block = allocate_block_of_class(game, owner, big->size_class + grow);
    const Ptr<Object_08B81630_at_> out_base = block + 0x14u;
    const Ptr<Object_08B81630_out_end> out_end = address_of(out_base->entries[total]);
    for (u32 at = out_base; at < out_end; at += 4u) put(game, at, 0u);
    const Ptr<Object_08B81630_at_> big_limbs = big + 0x14u;
    const u32 big_end = big_limbs + big_size * 4u;
    const Ptr<Object_08B81630_at_> small_limbs = small + 0x14u;
    const u32 small_end = small_limbs + small_size * 4u;
    u32 out = out_base;
    for (u32 limb_at = small_limbs; limb_at < small_end; limb_at += 4u, out += 4u) {
        const u32 value = word(game, limb_at);
        const u32 low = value & 0xFFFFu;
        // The low digit of the small word, at the low half of `out` and up: two 16-bit digits per out word.
        if (low != 0u) {
            u32 carry = 0u;
            Ptr<Object_08B81630_out_end> p = out;
            u32 q = big_limbs;
            do {
                const u32 out_word = p->out_word;
                const u32 big_word = word(game, q);
                const u32 low_sum = carry + (out_word & 0xFFFFu) + low * (big_word & 0xFFFFu);
                put16(game, p, low_sum & 0xFFFFu);
                const u32 high_sum = (low_sum >> 16) + (out_word >> 16) + low * (big_word >> 16);
                put16(game, p + 2u, high_sum & 0xFFFFu);
                carry = high_sum >> 16;
                ++p;
                q += 4u;
            } while (q < big_end);
            p->out_word = carry;
        }
        // The high digit of the small word, at the high half of `out` and up: the next word's low half comes from this
        // pass, so the two halves travel in separate locals (`composed` and the raw word).
        const u32 high = value >> 16;
        if (high != 0u) {
            u32 carry = 0u;
            Ptr<Object_08B81630_out_end> p = out;
            u32 q = big_limbs;
            u32 raw = p->out_word;
            u32 composed = raw;
            do {
                const u32 big_word = word(game, q);
                const u32 high_sum = carry + (raw >> 16) + high * (big_word & 0xFFFFu);
                put16(game, p, composed & 0xFFFFu);
                put16(game, p + 2u, high_sum & 0xFFFFu);
                ++p;
                q += 4u;
                raw = p->out_word;
                composed = (high_sum >> 16) + (raw & 0xFFFFu) + high * (big_word >> 16);
                carry = composed >> 16;
            } while (q < big_end);
            p->out_word = composed;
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
    block->count = size;
    return block;
}

// Compares two records: the counts at +0x10 first (v0 = their difference when they differ). Equal counts compare the
// entries from +0x14 on, from the last back to the first (4 bytes each): v0 = 0 when all are equal, else 1 or -1 at the
// first difference (-1 when a's entry is the smaller).
GT_FUNCTION(0x08B81B0Cu, compare_big_integers, Word, (Game &game, Ptr<Object_08B81630_1> left, Ptr<Object_08B81630_1> right)) {
    const u32 left_count = left->count;
    const u32 right_count = right->count;
    u32 result = left_count - right_count;
    if (result == 0u) {
        const Ptr<Object_08B81630_at_> left_base = left + 0x14u;
        u32 left_cursor = left_base + (right_count << 2) - 4u;
        u32 right_cursor = right + 0x14u + (right_count << 2);
        bool more = true;
        do {
            right_cursor -= 4u;
            const u32 left_value = *Ptr<u32>{left_cursor};
            const u32 right_value = *Ptr<u32>{right_cursor};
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
GT_FUNCTION(0x08B81D9Cu, convert_big_integer_to_double, DoubleWord, (Game &game, Ptr<Object_08B81630_1> big, Ptr<u32> bits_out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B81630_at_> first = big + 0x14u;
    const u32 end = first + (big->count << 2);
    Ptr<Object_08B81D9C_at_> at = end - 0x4u;
    const u32 top = at->top;
    const u32 zeros = func_08B815DC(game, top);
    *bits_out = 0x20u - zeros;
    u32 high;
    u32 low;
    if (static_cast<s32>(zeros) < 11) {
        const u32 shift = 11u - zeros;
        high = (top >> (shift & 31u)) | 0x3FF00000u;
        const u32 next = first < at ? word(game, end - 0x8u) >> (shift & 31u) : 0u;
        low = next | (top << ((zeros + 0x15u) & 31u));
    } else {
        u32 next = 0u;
        if (first < at) {
            at = end - 0x8u;
            next = at->top;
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
GT_FUNCTION(0x08B82260u, allocate_block_of_class, Word, (Game &game, Ptr<Object_08B35E30> self, u32 index)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B82318_1> node = 0u;
    bool ok = true;
    Ptr<Object_08B7AE14_table> table = self->block_table;
    if (table == 0u) {
        table = func_08B35E30(game, self, 4u, 0x10u);
        self->block_table = table;
        ok = table != 0u;
    }
    if (ok) {
        const u32 bit = 1u << (index & 31u);
        const Ptr<Object_08B7AE14_table> slot = table + (index << 2);
        const Ptr<Object_08B82318_1> head = slot->head;
        if (head != 0u) {
            slot->head = head->next;
            node = head;
        } else {
            node = func_08B35E30(game, self, 1u, (bit << 2) + 0x14u);
            ok = node != 0u;
            if (ok) {
                node->size_class = index;
                node->bit = bit;
            }
        }
        if (ok) {
            node->f10 = 0u;
            node->fC = 0u;
        }
    }
    return ok ? node.address : 0u;
}

GT_FUNCTION(0x08B82344u, read_file_storing_errno, Word, (Game &game, Ptr<Object_08B82344> reent, u32 descriptor, u32 buffer, u32 size)) {
    GT_FRAME(0x10u);
    {
        g_stored_errno = 0u;
        const u32 result = read_file_2(game, descriptor, buffer, size);
        if (result == 0xFFFFFFFFu) {
            const u32 error = g_stored_errno;
            if (error != 0u) reent->f0 = error;
        }
        return result;
    }
}

GT_FUNCTION(0x08B823BCu, func_08B823BC, Void, (Game &)) {
}

GT_FUNCTION(0x08B823C4u, func_08B823C4, Void, (Game &)) {
}

// Runs the constructor table backwards until its -1 terminator.
GT_FUNCTION(0x08B823CCu, run_global_constructors, Word, (Game &game)) {
    GT_FRAME(0x10u);
    u32 slot = 0x08C7C268u - 4u;
    u32 function = *Ptr<u32>{slot};
    low_word_before(game, 0x08C7C268u);
    u32 result = 0x08C7C268u;
    while (function != 0xFFFFFFFFu) {
        slot -= 4u;
        result = call_address(game, function, {function}).v0;
        function = *Ptr<u32>{slot};
    }
    return result;
}

} // namespace gt::game
