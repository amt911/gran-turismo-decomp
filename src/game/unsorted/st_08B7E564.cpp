// Structured rewrites of functions from 08B7E564 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7E564 {

using namespace gt::game::structured;

// strtoull(errno_out, text, end_out, base): v1:v0 is the number, negated after a '-'; on overflow it is all ones and *errno_out = 0x22.
// end_out (if not null) gets the position after the last digit, or text when there was none.
void func_08B7E564(Runtime &rt, AllegrexContext &ctx) {
    const u32 errno_out = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 end_out = argument(ctx, 2);
    u32 base = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    constexpr u32 character_classes = 0x08C96BD9u;  // bit 0 upper case, bit 1 lower case, bit 2 digit, bit 3 space

    u32 cursor = text;
    s32 character = s8_at(rt, cursor);
    while ((u8_at(rt, character_classes + static_cast<u32>(character)) & 8u) != 0u) {
        ++cursor;
        character = s8_at(rt, cursor);
    }
    u32 next = cursor + 1u;
    bool negative = false;
    if (character == '-' || character == '+') {
        negative = character == '-';
        character = s8_at(rt, next);
        next = cursor + 2u;
    }

    if ((base == 0u || base == 16u) && character == '0' && (s8_at(rt, next) == 'x' || s8_at(rt, next) == 'X')) {
        character = s8_at(rt, next + 1u);
        base = 16u;
        next += 2u;
    } else if (base == 0u) {
        base = character == '0' ? 8u : 10u;
    }
    const u32 base_high = static_cast<u32>(signed_of(base) >> 31);

    // The largest number that can still take another digit, and the largest digit it can take.
    const u64 cutoff = call_wide(rt, ctx, 0x08B702B4u, {0xFFFFFFFFu, 0xFFFFFFFFu, base, base_high});
    const u32 cutoff_low = static_cast<u32>(cutoff), cutoff_high = static_cast<u32>(cutoff >> 32);
    const u32 last_digit = call(rt, ctx, 0x08B708C4u, {0xFFFFFFFFu, 0xFFFFFFFFu, base, base_high});

    u64 number = 0u;
    s32 status = 0;  // 0: no digit, 1: a number, -1: overflow
    for (;;) {
        const u32 classes = u8_at(rt, character_classes + static_cast<u32>(character));
        s32 digit = character - '0';
        if ((classes & 4u) == 0u) {
            if ((classes & 3u) == 0u) break;
            digit = character - ((classes & 1u) != 0u ? 'A' - 10 : 'a' - 10);
        }
        if (digit >= signed_of(base)) break;
        const u32 low = static_cast<u32>(number), high = static_cast<u32>(number >> 32);
        const bool overflow = status < 0 || cutoff_high < high || (cutoff_high == high && cutoff_low < low) ||
                              (low == cutoff_low && high == cutoff_high && signed_of(last_digit) < digit);
        character = s8_at(rt, next);
        ++next;
        if (overflow) {
            status = -1;
            continue;
        }
        status = 1;
        const u64 wide_base = static_cast<u64>(base_high) << 32 | base;
        number = number * wide_base + static_cast<u64>(static_cast<s64>(digit));
    }

    if (status < 0) {
        put(rt, errno_out, 0x22u);
        number = ~static_cast<u64>(0u);
    } else if (negative) {
        number = 0u - number;
    }
    if (end_out != 0u) put(rt, end_out, status != 0 ? next - 1u : text);
    give_pair(ctx, static_cast<u32>(number), static_cast<u32>(number >> 32));
}

// Calls 0x08B80948(self, a1, name, a3), with the default name at 0x08C97584 (a1 = 0, a3 = 1) when name is null.
// An answer of -1 stores 0 at out (t0) and the error code 0x8A at self; returns the answer.
void func_08B80874(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 second = argument(ctx, 1);
    u32 name = argument(ctx, 2);
    u32 fourth = argument(ctx, 3);
    const u32 out = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    if (name == 0u) {
        name = 0x08C97584u;
        second = 0u;
        fourth = 1u;
    }
    const u32 answer = call(rt, ctx, 0x08B80948u, {self, second, name, fourth});
    if (answer == 0xFFFFFFFFu) {
        put(rt, out, 0u);
        put(rt, self, 0x8Au);
    }
    give(ctx, answer);
}

// Turns the two daylight-saving rules at 0x08CE11FC into times of `year` (nothing below 1970, returns 0; else 1).
// A rule is type 'J' (Julian day without February 29), 'D' (day of the year) or month / week / weekday.
void func_08B80990(Runtime &rt, AllegrexContext &ctx) {
    const s32 year = signed_of(argument(ctx, 0));
    if (year < 1970) {
        give(ctx, 0u);
        return;
    }
    constexpr u32 rules = 0x08CE11FCu;
    constexpr u32 rules_end = 0x08CE1234u;  // the flag "first rule is earlier" follows the two rules
    constexpr u32 month_lengths = 0x08C97588u;  // 12 words for a common year, then 12 for a leap year

    // Days from 1970 to the start of the year.
    const u32 year_days = static_cast<u32>((year - 1969) / 4) + static_cast<u32>(year - 1970) * 365u -
                          static_cast<u32>((year - 1901) / 100) + static_cast<u32>((year - 1601) / 400);
    put(rt, 0x08D72E20u, static_cast<u32>(year));
    const bool leap = (year & 3) == 0 && (year % 100 != 0 || year % 400 == 0);

    for (u32 rule = rules; rule != rules_end; rule += 0x1Cu) {
        const s32 type = s8_at(rt, rule);
        u32 day;
        if (type == 'J') {
            const u32 julian = word(rt, rule + 0xCu);
            day = year_days + julian;
            if (leap && signed_of(julian) >= 60) ++day;
        } else if (type == 'D') {
            day = year_days + word(rt, rule + 0xCu);
        } else {
            const s32 month = s32_at(rt, rule + 4u);
            const u32 lengths = month_lengths + (leap ? 48u : 0u);
            u32 month_start = year_days;
            s32 months = 1;
            if (month >= 2) {
                u32 cursor = lengths;
                do {
                    month_start += word(rt, cursor);
                    ++months;
                    cursor += 4u;
                } while (month != months);
            }
            const s32 first_weekday = signed_of(month_start + 4u) % 7;
            const u32 weekday = word(rt, rule + 0xCu);
            const u32 week = word(rt, rule + 8u);
            s32 offset = signed_of(weekday - static_cast<u32>(first_weekday));
            if (offset < 0) offset = signed_of(static_cast<u32>(offset) + 7u);
            const s32 length = s32_at(rt, lengths + static_cast<u32>(months) * 4u);
            offset = signed_of(static_cast<u32>(offset) + week * 7u - 7u);
            while (offset >= length) offset -= 7;
            day = static_cast<u32>(offset) + month_start;
        }
        const u32 time_of_day = word(rt, rule + 0x10u);
        const u32 adjustment = word(rt, rule + 0x18u);
        put(rt, rule + 0x14u, time_of_day + day * 86400u + adjustment);
    }
    const s32 first_time = s32_at(rt, rules + 0x14u);
    const s32 second_time = s32_at(rt, rules + 0x30u);
    put(rt, rules_end, first_time < second_time ? 1u : 0u);
    give(ctx, 1u);
}

// Big number from a decimal string (context, digits, integer_length, total_length, first_value): starts at first_value and does
// number = number * 10 + digit through 0x08B81378 for the digits from index 9 on, skipping one character (the point) after the integer part.
void func_08B81488(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0);
    const u32 digits = argument(ctx, 1);
    const s32 integer_length = signed_of(argument(ctx, 2));
    const s32 total_length = signed_of(argument(ctx, 3));
    const u32 first_value = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);

    const s32 words = signed_of(static_cast<u32>(total_length) + 8u) / 9;
    u32 size_class = 0u;
    if (words >= 2) {
        u32 capacity = 1u;
        do {
            capacity <<= 1;
            ++size_class;
        } while (signed_of(capacity) < words);
    }
    u32 number = call(rt, ctx, 0x08B82260u, {context, size_class});
    put(rt, number + 0x14u, first_value);
    put(rt, number + 0x10u, 1u);

    s32 consumed = 9;
    u32 cursor = digits + 10u;
    if (integer_length >= 10) {
        u32 position = digits + 9u;
        do {
            const u32 digit = static_cast<u32>(s8_at(rt, position)) - '0';
            number = call(rt, ctx, 0x08B81378u, {context, number, 10u, digit});
            ++consumed;
            ++position;
        } while (consumed != integer_length);
        cursor = position + 1u;
    }
    if (consumed < total_length) {
        const u32 end = cursor + static_cast<u32>(total_length - consumed);
        for (u32 position = cursor; position != end; ++position) {
            const u32 digit = static_cast<u32>(s8_at(rt, position)) - '0';
            number = call(rt, ctx, 0x08B81378u, {context, number, 10u, digit});
        }
    }
    give(ctx, number);
}

// Big number shift left (context, source, bits): returns a new number (words from +0x14, count at +0x10) and releases source
// through 0x08B82318.
void func_08B819B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 bits = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);

    const s32 zero_words = signed_of(bits) >> 5;
    const u32 source_count = word(rt, source + 0x10u);
    u32 capacity = word(rt, source + 8u);
    u32 needed = static_cast<u32>(zero_words) + source_count + 1u;
    u32 size_class = word(rt, source + 4u);
    while (signed_of(capacity) < signed_of(needed)) {
        capacity <<= 1;
        ++size_class;
    }
    const u32 result = call(rt, ctx, 0x08B82260u, {context, size_class});

    u32 to = result + 0x14u;
    for (s32 index = 0; index < zero_words; ++index) {
        put(rt, to, 0u);
        to += 4u;
    }
    u32 from = source + 0x14u;
    const u32 end = from + word(rt, source + 0x10u) * 4u;
    const u32 shift = bits & 0x1Fu;
    // Both loops test at the bottom: one word is copied even from an empty source.
    if (shift == 0u) {
        do {
            put(rt, to, word(rt, from));
            from += 4u;
            to += 4u;
        } while (from < end);
    } else {
        u32 carry = 0u;
        do {
            put(rt, to, carry | (word(rt, from) << shift));
            to += 4u;
            carry = word(rt, from) >> (32u - shift);  // read again after the store
            from += 4u;
        } while (from < end);
        put(rt, to, carry);
        if (carry != 0u) ++needed;
    }
    put(rt, result + 0x10u, needed - 1u);
    call(rt, ctx, 0x08B82318u, {context, source});
    give(ctx, result);
}

// Big number difference (context, left, right): returns a new number |left - right| with the sign (1 = negative) at +0xC.
// Words are subtracted in 16-bit halves; 0x08B81B0C compares the two.
void func_08B81B70(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0);
    u32 larger = argument(ctx, 1);
    u32 smaller = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);

    const s32 order = signed_of(call(rt, ctx, 0x08B81B0Cu, {larger, smaller}));
    if (order == 0) {
        const u32 zero = call(rt, ctx, 0x08B82260u, {context, 0u});
        put(rt, zero + 0x10u, 1u);
        put(rt, zero + 0x14u, 0u);
        give(ctx, zero);
        return;
    }
    u32 negative = 0u;
    if (order < 0) {
        const u32 swapped = smaller;
        smaller = larger;
        larger = swapped;
        negative = 1u;
    }
    const u32 result = call(rt, ctx, 0x08B82260u, {context, word(rt, larger + 4u)});

    u32 count = word(rt, larger + 0x10u);
    const u32 smaller_count = word(rt, smaller + 0x10u);
    u32 from = larger + 0x14u;
    u32 subtrahend = smaller + 0x14u;
    put(rt, result + 0xCu, negative);
    const u32 from_end = from + count * 4u;
    const u32 subtrahend_end = subtrahend + smaller_count * 4u;
    u32 to = result + 0x14u;
    s32 borrow = 0;
    do {
        const u32 value = word(rt, from);
        const u32 taken = word(rt, subtrahend);
        subtrahend += 4u;
        const u32 low = (value & 0xFFFFu) - (taken & 0xFFFFu) + static_cast<u32>(borrow);
        const u32 high = (value >> 16) - (taken >> 16) + static_cast<u32>(signed_of(low) >> 16);
        put16(rt, to + 2u, high);
        from += 4u;
        borrow = signed_of(high) >> 16;
        put16(rt, to, low);
        to += 4u;
    } while (subtrahend < subtrahend_end);
    while (from < from_end) {
        const u32 value = word(rt, from);
        from += 4u;
        const u32 low = (value & 0xFFFFu) + static_cast<u32>(borrow);
        const u32 high = (value >> 16) + static_cast<u32>(signed_of(low) >> 16);
        put16(rt, to + 2u, high);
        borrow = signed_of(high) >> 16;
        put16(rt, to, low);
        to += 4u;
    }
    // Drop the leading zero words.
    u32 top = to - 4u;
    while (word(rt, top) == 0u) {
        top -= 4u;
        --count;
    }
    put(rt, result + 0x10u, count);
    give(ctx, result);
}

} // namespace st_08B7E564
} // namespace gt::game

GT_DECOMP(0x08B7E564u, gt::game::st_08B7E564::func_08B7E564, gt::ReturnKind::Word);
GT_DECOMP(0x08B80874u, gt::game::st_08B7E564::func_08B80874, gt::ReturnKind::Word);
GT_DECOMP(0x08B80990u, gt::game::st_08B7E564::func_08B80990, gt::ReturnKind::Word);
GT_DECOMP(0x08B81488u, gt::game::st_08B7E564::func_08B81488, gt::ReturnKind::Word);
GT_DECOMP(0x08B819B4u, gt::game::st_08B7E564::func_08B819B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B81B70u, gt::game::st_08B7E564::func_08B81B70, gt::ReturnKind::Word);
