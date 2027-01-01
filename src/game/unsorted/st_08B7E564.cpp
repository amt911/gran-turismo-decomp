// Structured rewrites of functions from 08B7E564 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C97.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B8.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08B80948(self, a1, name, a3), with the default name at 0x08C97584 (a1 = 0, a3 = 1) when name is null.
// An answer of -1 stores 0 at out (t0) and the error code 0x8A at self; returns the answer.
GT_FUNCTION(0x08B80874u, store_wide_char_checked, Word, (Game &game, Ptr<u32> self, Ptr<u16> second, Ptr<u8> name, u32 fourth, Ptr<u32> out)) {
    GT_FRAME(0x10u);
    if (name == 0u) {
        name = table_wide_char_name;
        second = 0u;
        fourth = 1u;
    }
    const u32 answer = store_wide_char_2(game, self, second, name, fourth);
    if (answer == 0xFFFFFFFFu) {
        *out = 0u;
        *self = 0x8Au;
    }
    return answer;
}

// Turns the two daylight-saving rules at 0x08CE11FC into times of `year` (nothing below 1970, returns 0; else 1).
// A rule is type 'J' (Julian day without February 29), 'D' (day of the year) or month / week / weekday.
GT_FUNCTION(0x08B80990u, compute_daylight_saving_times, Word, (Game &game, s32 year)) {
    if (year < 1970) {
        return 0u;
    }
    constexpr Ptr<Object_08B80990_rule> rules = pointer_cast<Object_08B80990_rule>(&g_timezone_rules);
    constexpr Ptr<u32> rules_end = &g_timezone_north_flag;  // the flag "first rule is earlier" follows the two rules
    constexpr u32 month_lengths = data_month_lengths_table;  // 12 words for a common year, then 12 for a leap year

    // Days from 1970 to the start of the year.
    const u32 year_days = static_cast<u32>((year - 1969) / 4) + static_cast<u32>(year - 1970) * 365u -
                          static_cast<u32>((year - 1901) / 100) + static_cast<u32>((year - 1601) / 400);
    g_time_zone_rule_year = static_cast<u32>(year);
    const bool leap = (year & 3) == 0 && (year % 100 != 0 || year % 400 == 0);

    for (u32 rule = rules; rule != rules_end; rule += 0x1Cu) {
        const s32 type = s8_at(game, rule);
        u32 day;
        if (type == 'J') {
            const u32 julian = word(game, rule + 0xCu);
            day = year_days + julian;
            if (leap && signed_of(julian) >= 60) ++day;
        } else if (type == 'D') {
            day = year_days + word(game, rule + 0xCu);
        } else {
            const s32 month = s32_at(game, rule + 4u);
            const Ptr<u32> lengths = month_lengths + (leap ? 48u : 0u);
            u32 month_start = year_days;
            s32 months = 1;
            if (month >= 2) {
                Ptr<u32> cursor = lengths;
                do {
                    month_start += *cursor;
                    ++months;
                    ++cursor;
                } while (month != months);
            }
            const s32 first_weekday = signed_of(month_start + 4u) % 7;
            const u32 weekday = word(game, rule + 0xCu);
            const u32 week = word(game, rule + 8u);
            s32 offset = signed_of(weekday - static_cast<u32>(first_weekday));
            if (offset < 0) offset = signed_of(static_cast<u32>(offset) + 7u);
            const s32 length = signed_of(lengths[months]);
            offset = signed_of(static_cast<u32>(offset) + week * 7u - 7u);
            while (offset >= length) offset -= 7;
            day = static_cast<u32>(offset) + month_start;
        }
        const u32 time_of_day = word(game, rule + 0x10u);
        const u32 adjustment = word(game, rule + 0x18u);
        put(game, rule + 0x14u, time_of_day + day * 86400u + adjustment);
    }
    const s32 first_time = signed_of(rules->first_rule[0u].f14);
    const s32 second_time = rules->second_time;
    *rules_end = first_time < second_time ? 1u : 0u;
    return 1u;
}

// Big number shift left (context, source, bits): returns a new number (words from +0x14, count at +0x10) and releases source
// through 0x08B82318.
GT_FUNCTION(0x08B819B4u, shift_big_integer_left, Word, (Game &game, Ptr<Object_08B35E30> context, Ptr<Object_08B81630_1> source, u32 bits)) {
    GT_FRAME(0x20u);

    const s32 zero_words = signed_of(bits) >> 5;
    const u32 source_count = source->count;
    u32 capacity = source->capacity;
    u32 needed = static_cast<u32>(zero_words) + source_count + 1u;
    u32 size_class = source->size_class;
    while (signed_of(capacity) < signed_of(needed)) {
        capacity <<= 1;
        ++size_class;
    }
    const Ptr<Object_08B81630_1> result = allocate_block_of_class(game, context, size_class);

    u32 to = result + 0x14u;
    for (s32 index = 0; index < zero_words; ++index) {
        put(game, to, 0u);
        to += 4u;
    }
    u32 from = source + 0x14u;
    const u32 end = from + source->count * 4u;
    const u32 shift = bits & 0x1Fu;
    // Both loops test at the bottom: one word is copied even from an empty source.
    if (shift == 0u) {
        do {
            put(game, to, word(game, from));
            from += 4u;
            to += 4u;
        } while (from < end);
    } else {
        u32 carry = 0u;
        do {
            put(game, to, carry | (word(game, from) << shift));
            to += 4u;
            carry = word(game, from) >> (32u - shift);  // read again after the store
            from += 4u;
        } while (from < end);
        put(game, to, carry);
        if (carry != 0u) ++needed;
    }
    result->count = needed - 1u;
    free_block_2(game, context, pointer_cast<Object_08B82318_1>(source));
    return result;
}

// Big number difference (context, left, right): returns a new number |left - right| with the sign (1 = negative) at +0xC.
// Words are subtracted in 16-bit halves; 0x08B81B0C compares the two.
GT_FUNCTION(0x08B81B70u, subtract_big_integers, Word, (Game &game, Ptr<Object_08B35E30> context, Ptr<Object_08B81630_1> larger, Ptr<Object_08B81630_1> smaller)) {
    GT_FRAME(0x20u);

    const s32 order = signed_of(compare_big_integers(game, larger, smaller));
    if (order == 0) {
        const Ptr<Object_08B81B70_zero> zero = allocate_block_of_class(game, context, 0u);
        zero->f10 = 1u;
        zero->f14 = 0u;
        return zero;
    }
    u32 negative = 0u;
    if (order < 0) {
        const Ptr<Object_08B81630_1> swapped = smaller;
        smaller = larger;
        larger = swapped;
        negative = 1u;
    }
    const Ptr<Object_08B81B70_result_v2> result = allocate_block_of_class(game, context, larger->size_class);

    u32 count = larger->count;
    const u32 smaller_count = smaller->count;
    u32 from = larger + 0x14u;
    u32 subtrahend = smaller + 0x14u;
    result->fC = negative;
    const u32 from_end = from + count * 4u;
    const u32 subtrahend_end = subtrahend + smaller_count * 4u;
    Ptr<Object_08B81B70_to> to = address_of(result->f14);
    s32 borrow = 0;
    do {
        const u32 value = word(game, from);
        const u32 taken = word(game, subtrahend);
        subtrahend += 4u;
        const u32 low = (value & 0xFFFFu) - (taken & 0xFFFFu) + static_cast<u32>(borrow);
        const u32 high = (value >> 16) - (taken >> 16) + static_cast<u32>(signed_of(low) >> 16);
        to->high = high;
        from += 4u;
        borrow = signed_of(high) >> 16;
        to->low = low;
        ++to;
    } while (subtrahend < subtrahend_end);
    while (from < from_end) {
        const u32 value = word(game, from);
        from += 4u;
        const u32 low = (value & 0xFFFFu) + static_cast<u32>(borrow);
        const u32 high = (value >> 16) + static_cast<u32>(signed_of(low) >> 16);
        to->high = high;
        borrow = signed_of(high) >> 16;
        to->low = low;
        ++to;
    }
    // Drop the leading zero words.
    u32 top = to - 4u;
    while (*Ptr<u32>{top} == 0u) {
        top -= 4u;
        --count;
    }
    result->f10 = count;
    return result;
}

} // namespace gt::game
