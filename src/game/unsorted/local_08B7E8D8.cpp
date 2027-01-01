// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Reads "hh[:mm[:ss]]" into the three halfwords at the start of the frame; the result is that of sscanf.
s32 scan_time(Game &game, u32 text, u32 sp) {
    return signed_of(scan_string(game, text, text_08CB6020, sp, sp + 0xCu, sp + 2u, sp + 0xCu, sp + 4u, sp + 0xCu));
}
u32 seconds_of(Game &game, u32 sp) {
    return u16_at(game, sp + 4u) + u16_at(game, sp) * 3600u + u16_at(game, sp + 2u) * 60u;
}

} // namespace

// Sets the time zone names, offsets and daylight rules from the TZ environment variable (newlib's tzset).
// `reent` is the C library's reentrancy structure.
GT_FUNCTION(0x08B7E8D8u, set_time_zone_from_environment, Void, (Game &game, u32 reent)) {
    constexpr u32 kTzNames = &g_timezone_names;
    constexpr u32 kDaylight = &g_timezone_daylight;
    constexpr u32 kHasDaylight = &g_has_daylight_saving;
    constexpr u32 kPrevious = &g_timezone_previous;
    constexpr u32 kRules = &g_timezone_rules;
    constexpr u32 kRuleYear = &g_time_zone_rule_year;
    constexpr u32 kZoneName = data_time_zone_name;
    constexpr u32 kStandardName = data_time_zone_standard_name;
    constexpr u32 kNameFormat = text_08CB6010;

    GT_SHARED_FRAME(0x50u);
    const u32 sp = frame.at(0u);
    Ptr<u8> text = get_environment_value(game, reent, text_08CB6008);
    if (text == 0u) {
        func_08B7E8C8(game);
        put(game, kTzNames + 4u, text_08CB600C);
        put(game, kDaylight, 0u);
        put(game, kHasDaylight, 0u);
        put(game, kTzNames, text_08CB600C);
        func_08B7E8D0(game);
        return;
    }

    func_08B7E8C8(game);
    const Ptr<u8> previous = word(game, kPrevious);
    if (previous != 0u && static_cast<u32>(gt_libc_strcmp(game, text, previous)) == 0u) {
        func_08B7E8D0(game);
        return;
    }
    gt_libc_free(game, word(game, kPrevious));
    const u32 size = gt_libc_strlen(game, text) + 1u;
    const u32 copy = gt_libc_malloc_r(game, reent, size);
    put(game, kPrevious, copy);
    if (copy != 0u) libc_strcpy(game, copy, text);

    if (u32(*text) == ':') ++text;
    s32 matched = signed_of(scan_string(game, text, kNameFormat, kZoneName, sp + 0xCu));
    const u32 consumed = word(game, sp + 0xCu);
    if (matched <= 0) {
        func_08B7E8D0(game);
        return;
    }
    text += consumed;

    s32 sign = 1;
    const u32 mark = *text;
    if (mark == '-') {
        sign = -1;
        ++text;
    } else if (mark == '+') {
        ++text;
    }
    put16(game, sp + 2u, 0u);
    put16(game, sp + 4u, 0u);
    if (scan_time(game, text, sp) <= 0) {
        func_08B7E8D0(game);
        return;
    }
    const u32 offset = static_cast<u32>(sign) * seconds_of(game, sp);
    const u32 after = text + word(game, sp + 0xCu);
    put(game, kRules + 0x18u, offset);
    put(game, kTzNames, kZoneName);
    matched = signed_of(scan_string(game, after, kNameFormat, kStandardName, sp + 0xCu));
    if (matched <= 0) {
        put(game, kTzNames + 4u, word(game, kTzNames));
        func_08B7E8D0(game);
        return;
    }
    put(game, kTzNames + 4u, kStandardName);
    text = after + word(game, sp + 0xCu);

    sign = 1;
    const u32 dst_mark = *text;
    if (dst_mark == '-') {
        sign = -1;
        ++text;
    } else if (dst_mark == '+') {
        ++text;
    }
    put16(game, sp, 0u);
    put16(game, sp + 2u, 0u);
    put16(game, sp + 4u, 0u);
    if (scan_time(game, text, sp) <= 0) {
        put(game, kRules + 0x34u, word(game, kRules + 0x18u) - 0xE10u);
    } else {
        put(game, kRules + 0x34u, seconds_of(game, sp) * static_cast<u32>(sign));
    }
    text += word(game, sp + 0xCu);
    if (u32(*text) == ',') ++text;

    Ptr<Object_08B7E8D8_rule> rule = kRules;
    for (u32 index = 0u; index != 2u; ++index) {
        const u32 kind = *text;
        if (kind == 'M') {
            const u32 fields = scan_string(game, text, text_08CB6034, sp + 6u, sp + 0xCu, sp + 8u, sp + 0xCu, sp + 0xAu, sp + 0xCu);
            const bool parsed = fields == 3u;
            const u32 month = parsed ? u16_at(game, sp + 6u) : 0u;
            const bool month_ok = month != 0u && month < 0xDu;
            const u32 week = month_ok ? u16_at(game, sp + 8u) : 0u;
            const bool week_ok = week != 0u && week < 6u;
            const u32 day = week_ok ? u16_at(game, sp + 0xAu) : 7u;
            if (!(day < 7u)) {
                func_08B7E8D0(game);
                return;
            }
            rule->kind = kind;
            const u32 length = word(game, sp + 0xCu);
            put16(game, sp + 2u, 0u);
            text += length;
            put16(game, sp, 2u);
            rule->month = month;
            rule->week = week;
            rule->fC = day;
            put16(game, sp + 4u, 0u);
        } else {
            const u32 letter = kind == 'J' ? u32{'J'} : u32{'D'};
            const Ptr<u8> number = kind == 'J' ? address_of(text[1u]) : text;
            const u32 value = parse_unsigned_current_thread(game, pointer_cast<s8>(number), sp + 0x10u, 0xAu) & 0xFFFFu;
            const Ptr<u8> end = word(game, sp + 0x10u);
            put16(game, sp + 0xAu, value);
            if (number == end) {
                // Not a number: the default rule of the standard (the US one).
                if (index == 0u) {
                    put8(game, kRules, 'M');
                    put(game, kRules + 4u, 4u);
                    put(game, kRules + 8u, 1u);
                    put(game, kRules + 0xCu, 0u);
                } else {
                    put8(game, kRules + 0x1Cu, 'M');
                    put(game, kRules + 0x20u, 10u);
                    put(game, kRules + 0x24u, 5u);
                    put(game, kRules + 0x28u, 0u);
                }
                text = number;
            } else {
                rule->kind = letter;
                text = end;
                rule->fC = value;
            }
            put16(game, sp, 2u);
            put16(game, sp + 2u, 0u);
            put16(game, sp + 4u, 0u);
        }
        if (u32(*text) == '/') scan_time(game, text, sp);
        rule->seconds = seconds_of(game, sp);
        ++rule;
    }
    compute_daylight_saving_times(game, s32_at(game, kRuleYear));
    const u32 standard = word(game, kRules + 0x18u);
    const u32 differs = (standard ^ word(game, kRules + 0x34u)) != 0u ? 1u : 0u;
    put(game, kHasDaylight, differs);
    put(game, kDaylight, standard);
    func_08B7E8D0(game);
}

} // namespace gt::game
