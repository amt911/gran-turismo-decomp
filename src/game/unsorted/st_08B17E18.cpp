// Structured rewrites of functions from 08B17E18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C93.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B17E18 {

using namespace gt::game::structured;

namespace {

static void copy_words_r180(Runtime &rt, u32 from, u32 to, u32 count) {
    for (u32 i = 0u; i < count; ++i) put(rt, to + i * 4u, word(rt, from + i * 4u));
}

} // namespace

} // namespace st_08B17E18
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B17E18;

// Zeroes three 8-byte records at a0 (byte and halfword stores); v0 = self+4, v1 = self+0xC, a1 = self+0x14, a2 = self+8, a3 = self+0x10.
GT_FUNCTION(0x08B17E18u, clear_three_records, Void, (Game &game, Ptr<Object_08B17E18> self)) {
    for (Ptr<Object_08B17E18> record = self; record < self + 0x18u; ++record) {
        record->f0 = 0u;
        record->f2 = 0u;
        record->f3 = 0u;
        record->f4 = 0u;
        record->f5 = 0u;
        record->f6 = 0u;
        record->f7 = 0u;
    }
}

// Zeroes three 8-byte records at a0 (byte and halfword stores); v0 = self+4, v1 = self+0xC, a1 = self+0x14, a2 = self+8, a3 = self+0x10.
GT_FUNCTION(0x08B17E84u, clear_three_records_and_return, Word, (Game &game, Ptr<Object_08B17E84> self)) {
    for (Ptr<Object_08B17E84> record = self; record < self + 0x18u; ++record) {
        record->f0 = 0u;
        record->f2 = 0u;
        record->f3 = 0u;
        record->f4 = 0u;
        record->f5 = 0u;
        record->f6 = 0u;
        record->f7 = 0u;
    }
    return self + 4u;
}

// Splits a day count (argument 0) into a calendar date in the Gregorian 400 / 100 / 4 year cycles.
// Returns the year in the low half, then the month and the day of the month as the two high bytes.
GT_FUNCTION(0x08B1B420u, convert_days_to_date, Word, (Game &game, u32 day_count)) {
    const s32 day = signed_of(day_count + 0xFFE5BBAEu);
    GT_FRAME(0x30u);
    const s32 cycle = day / 146097;
    const s32 day_of_cycle = day % 146097;
    s32 century = day_of_cycle / 36524;
    s32 leap_group = 24;
    u32 day_of_group = 1460u;
    if (century == 4) {
        century = 3;
    } else {
        const s32 day_of_century = day_of_cycle % 36524;
        leap_group = day_of_century / 1461;
        day_of_group = static_cast<u32>(day_of_century % 1461);
    }
    const Ptr<u16> year_starts = table_year_starts;
    const Ptr<Object_08B1B420_year_in_group> year_in_group = search_sorted_halfword_table(game, day_of_group, year_starts, 5u);
    bool leap = year_in_group == 3u;
    if (leap_group == 24) leap = leap && century == 3;
    const u32 day_of_year = day_of_group - year_starts[year_in_group];
    // 13 month starts for a common year, then 13 for a leap year.
    const Ptr<u16> month_starts = data_month_start_days + (leap ? 13u * 2u : 0u);
    const u32 centuries = static_cast<u32>(century) + static_cast<u32>(cycle) * 4u;
    const u32 year = (centuries * 25u + static_cast<u32>(leap_group)) * 4u + year_in_group + 1u;
    const u32 month = search_sorted_halfword_table(game, day_of_year, month_starts, 13u);
    const u32 day_of_month = day_of_year - month_starts[month] + 1u;
    put8(game, frame.at(2u), month + 1u);
    put8(game, frame.at(3u), day_of_month);
    const u32 packed = u16_at(game, frame.at(2u));
    return (year & 0xFFFFu) | ((packed & 0xFFFFu) << 16);
}

} // namespace gt::game
