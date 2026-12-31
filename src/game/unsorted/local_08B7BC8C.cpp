// Functions that share the helpers of this file.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies the name picked by `field` of the time whole, at its length from the table; false when the buffer fills first.
bool copy_name(Game &game, u32 buffer, u32 size, u32 time, u32 field, u32 lengths, u32 names, u32 &length) {
    if (signed_of(word(game, lengths + (word(game, time + field) << 2))) <= 0) return true;
    const u32 last = size - 1u;
    if (!(length < last)) return false;
    const u32 room = last - length;
    u32 count = 0u;
    for (;;) {
        const u32 name = word(game, names + (word(game, time + field) << 2));
        put8(game, buffer + length + count, u8_at(game, name + count));
        ++count;
        if (!(signed_of(count) < signed_of(word(game, lengths + (word(game, time + field) << 2))))) break;
        if (count == room) return false;
    }
    length += count;
    return true;
}

// Three letters of the name picked by `field`, written at `index`, which moves past them. No room check.
void copy_short_name(Game &game, u32 buffer, u32 time, u32 field, u32 names, u32 &index) {
    for (u32 letter = 0u; letter < 3u; ++letter) {
        const u32 name = word(game, names + (word(game, time + field) << 2));
        put8(game, buffer + index, u8_at(game, name + letter));
        ++index;
    }
}

// Three letters of a name, the room checked before each; false when there is none.
bool copy_short_name_checked(Game &game, u32 buffer, u32 size, u32 time, u32 field, u32 names, u32 &length) {
    for (u32 letter = 0u; letter < 3u; ++letter) {
        if (!(length < size - 1u)) return false;
        const u32 name = word(game, names + (word(game, time + field) << 2));
        put8(game, buffer + length, u8_at(game, name + letter));
        ++length;
    }
    return true;
}

// "Www Mmm " without the last space: weekday, space, month. Returns the index after the month.
u32 write_date_prefix(Game &game, u32 buffer, u32 time, u32 length) {
    copy_short_name(game, buffer, time, 0x18u, data_08C96F1C, length);
    u32 index = length + 1u;
    put8(game, buffer + length, 0x20u);
    copy_short_name(game, buffer, time, 0x10u, data_08C96ED0, index);
    return index;
}

// %Z: the zone name of the time; false when the buffer fills.
bool copy_zone_name(Game &game, u32 buffer, u32 size, u32 time, u32 &length) {
    if (signed_of(word(game, time + 0x20u)) < 0) return true;
    func_08B7E8C8(game);
    const u32 zone_names = &g_timezone_names;
    const u32 name_length = gt_libc_strlen(game, word(game, zone_names + (word(game, time + 0x20u) << 2)));
    if (signed_of(name_length) <= 0) {
        func_08B7E8D0(game);
        return true;
    }
    const u32 last = size - 1u;
    if (length < last) {
        u32 count = 0u;
        for (;;) {
            const u32 name = word(game, zone_names + (word(game, time + 0x20u) << 2));
            const u32 letter = u8_at(game, name + count);
            const u32 at = buffer + length + count;
            ++count;
            put8(game, at, letter);
            if (name_length == count) {
                length += count;
                func_08B7E8D0(game);
                return true;
            }
            if (count == last - length) break;
        }
    }
    func_08B7E8D0(game);
    return false;
}

// One conversion of the format, chosen by the jump table's target; `length` moves on. False when the buffer fills.
bool convert_specifier(Game &game, u32 buffer, u32 size, u32 time, u32 specifier, u32 handler, u32 &length) {
    const u32 two_digits = text_08CB5FC0;
    switch (handler) {
    case 0x08B7BD74u:  // %%
        if (!(length < size - 1u)) return false;
        put8(game, buffer + length, 0x25u);
        ++length;
        return true;
    case 0x08B7BD94u:  // %A
        return copy_name(game, buffer, size, time, 0x18u, data_08C96F00, data_08C96F1C, length);
    case 0x08B7BE24u:  // %B
        return copy_name(game, buffer, size, time, 0x10u, data_08C96EA0, data_08C96ED0, length);
    case 0x08B7BEB4u:  // %M
        if (!(length < size - 2u)) return false;
        gt_libc_sprintf(game, buffer + length, two_digits, word(game, time + 4u));
        length += 2u;
        return true;
    case 0x08B7BEE0u:  // %S
        if (!(length < size - 2u)) return false;
        gt_libc_sprintf(game, buffer + length, two_digits, word(game, time));
        length += 2u;
        return true;
    case 0x08B7BEF8u: {  // %U
        if (!(length < size - 2u)) return false;
        const u32 weekday = word(game, time + 0x18u);
        const u32 days = word(game, time + 0x1Cu) - weekday + 7u;
        gt_libc_sprintf(game, buffer + length, two_digits, static_cast<u32>(signed_of(days) / 7));
        length += 2u;
        return true;
    }
    case 0x08B7BF4Cu: {  // %W
        if (!(length < size - 2u)) return false;
        const u32 weekday = word(game, time + 0x18u);
        const u32 year_day = word(game, time + 0x1Cu);
        const u32 days = year_day - (weekday != 0u ? weekday - 1u : 6u) + 7u;
        gt_libc_sprintf(game, buffer + length, two_digits, static_cast<u32>(signed_of(days) / 7));
        length += 2u;
        return true;
    }
    case 0x08B7BFACu: {  // %X
        if (!(length < size - 8u)) return false;
        const u32 hour = word(game, time + 8u);
        const u32 minute = word(game, time + 4u);
        const u32 second = word(game, time);
        call_address(game, 0x08B37640u, {buffer + length, text_08CB5FE4, hour, minute, second});
        length += 8u;
        return true;
    }
    case 0x08B7BFDCu:  // %Y
        if (!(length < size - 4u)) return false;
        gt_libc_sprintf(game, buffer + length, text_08CB5FF8, word(game, time + 0x14u) + 0x76Cu);
        length += 4u;
        return true;
    case 0x08B7C008u:  // %Z
        return copy_zone_name(game, buffer, size, time, length);
    case 0x08B7C09Cu:  // %a
        return copy_short_name_checked(game, buffer, size, time, 0x18u, data_08C96F1C, length);
    case 0x08B7C0F4u: {  // %c
        if (!(length < size - 0x18u)) return false;
        const u32 end = write_date_prefix(game, buffer, time, length);
        const u32 year = word(game, time + 0x14u);
        const u32 day = word(game, time + 0xCu);
        const u32 hour = word(game, time + 8u);
        const u32 minute = word(game, time + 4u);
        const u32 second = word(game, time);
        call_address(game, 0x08B37640u, {buffer + end, text_08CB5F94, day, hour, minute, second, year + 0x76Cu});
        length = end + 0x11u;
        return true;
    }
    case 0x08B7C1C0u:  // %d
        if (!(length < size - 2u)) return false;
        gt_libc_sprintf(game, buffer + length, text_08CB5FB4, word(game, time + 0xCu));
        length += 2u;
        return true;
    case 0x08B7C1E8u:  // %e
        if (!(length < size - 2u)) return false;
        gt_libc_sprintf(game, buffer + length, text_08CB5FBC, word(game, time + 0xCu));
        length += 2u;
        return true;
    case 0x08B7C210u:  // %b, %h
        return copy_short_name_checked(game, buffer, size, time, 0x10u, data_08C96ED0, length);
    case 0x08B7C268u:  // %j
        if (!(length < size - 3u)) return false;
        gt_libc_sprintf(game, buffer + length, text_08CB5FC8, word(game, time + 0x1Cu) + 1u);
        length += 3u;
        return true;
    case 0x08B7C294u:  // %H, %k
        if (!(length < size - 2u)) return false;
        gt_libc_sprintf(game, buffer + length, specifier == 0x6Bu ? text_08CB5FBC.address : two_digits, word(game, time + 8u));
        length += 2u;
        return true;
    case 0x08B7C2C4u: {  // %I, %l
        if (!(length < size - 2u)) return false;
        const u32 hour = word(game, time + 8u);
        if (hour == 0u || hour == 12u) {
            put8(game, buffer + length + 1u, 0x32u);
            put8(game, buffer + length, 0x31u);
        } else {
            const u32 format = specifier == 0x49u ? text_08CB5FB4.address : text_08CB5FBC.address;
            gt_libc_sprintf(game, buffer + length, format, static_cast<u32>(signed_of(hour) % 12));
        }
        length += 2u;
        return true;
    }
    case 0x08B7C338u:  // %m
        if (!(length < size - 2u)) return false;
        gt_libc_sprintf(game, buffer + length, text_08CB5FB4, word(game, time + 0x10u) + 1u);
        length += 2u;
        return true;
    case 0x08B7C364u: {  // %p
        if (!(length < size - 2u)) return false;
        const u32 half = signed_of(word(game, time + 8u)) < 12 ? 0x41u : 0x50u;
        put8(game, buffer + length, half);
        put8(game, buffer + length + 1u, 0x4Du);
        length += 2u;
        return true;
    }
    case 0x08B7C3A4u:  // %w
        if (!(length < size - 1u)) return false;
        gt_libc_sprintf(game, buffer + length, text_08CB5FD0, word(game, time + 0x18u));
        length += 1u;
        return true;
    case 0x08B7C3CCu: {  // %x
        if (!(length < size - 0xFu)) return false;
        const u32 end = write_date_prefix(game, buffer, time, length);
        const u32 year = word(game, time + 0x14u);
        const u32 day = word(game, time + 0xCu);
        call_address(game, 0x08B37640u, {buffer + end, text_08CB5FD8, day, year + 0x76Cu});
        length = end + 8u;
        return true;
    }
    case 0x08B7C48Cu: {  // %y
        if (!(length < size - 2u)) return false;
        const s32 year = signed_of(word(game, time + 0x14u));
        gt_libc_sprintf(game, buffer + length, two_digits, static_cast<u32>((year % 100 + 100) % 100));
        length += 2u;
        return true;
    }
    default:
        return true;
    }
}

} // namespace

// A strftime: writes `format` for the broken-down `time` into `buffer` of `size` bytes. Returns the length written (the terminator
// is stored at that index), or 0 when the buffer fills (nothing terminated). Unknown specifiers are skipped.
GT_FUNCTION(0x08B7BC8Cu, format_time_2, Word, (Game &game, Ptr<u8> buffer, u32 size, Ptr<s8> format, Ptr<Object_08B61010_4> time)) {
    GT_FRAME(0x20u);
    u32 length = 0u;
    Ptr<s8> cursor = format;
    for (;;) {
        const s32 character = *cursor;
        if (character == 0) break;
        if (character != 0x25) {
            if (!(length < size - 1u)) return 0u;
            buffer[length] = static_cast<u32>(character);
            ++cursor;
            ++length;
            continue;
        }
        const u32 specifier = static_cast<u32>(cursor[1u]);
        if (specifier - 0x25u < 0x55u) {
            const u32 handler = word(game, methods_08C96F38 + ((specifier - 0x25u) << 2));
            if (!convert_specifier(game, buffer, size, time, specifier, handler, length)) return 0u;
        }
        if (cursor[1u] == 0) break;
        cursor += 2u;
    }
    buffer[length] = 0u;
    return length;
}

} // namespace gt::game
