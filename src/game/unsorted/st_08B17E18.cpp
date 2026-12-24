// Structured rewrites of functions from 08B17E18 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Zeroes three 8-byte records at a0 (byte and halfword stores); v0 = self+4, v1 = self+0xC, a1 = self+0x14, a2 = self+8, a3 = self+0x10.
void func_08B17E18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    for (u32 record = self; record < self + 0x18u; record += 8u) {
        put16(rt, record, 0u);
        put8(rt, record + 2u, 0u);
        put8(rt, record + 3u, 0u);
        put8(rt, record + 4u, 0u);
        put8(rt, record + 5u, 0u);
        put8(rt, record + 6u, 0u);
        put8(rt, record + 7u, 0u);
    }
    give(ctx, self + 4u);
}

// Zeroes three 8-byte records at a0 (byte and halfword stores); v0 = self+4, v1 = self+0xC, a1 = self+0x14, a2 = self+8, a3 = self+0x10.
void func_08B17E84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    for (u32 record = self; record < self + 0x18u; record += 8u) {
        put16(rt, record, 0u);
        put8(rt, record + 2u, 0u);
        put8(rt, record + 3u, 0u);
        put8(rt, record + 4u, 0u);
        put8(rt, record + 5u, 0u);
        put8(rt, record + 6u, 0u);
        put8(rt, record + 7u, 0u);
    }
    give(ctx, self + 4u);
}

// Splits a day count (argument 0) into a calendar date in the Gregorian 400 / 100 / 4 year cycles.
// Returns the year in the low half, then the month and the day of the month as the two high bytes.
void func_08B1B420(Runtime &rt, AllegrexContext &ctx) {
    const s32 day = signed_of(argument(ctx, 0) + 0xFFE5BBAEu);
    GuestFrame frame(ctx, 0x30u);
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
    const u32 year_starts = 0x08C932A0u;
    const u32 year_in_group = call(rt, ctx, 0x08B1B268u, {day_of_group, year_starts, 5u});
    bool leap = year_in_group == 3u;
    if (leap_group == 24) leap = leap && century == 3;
    const u32 day_of_year = day_of_group - u16_at(rt, year_starts + year_in_group * 2u);
    // 13 month starts for a common year, then 13 for a leap year.
    const u32 month_starts = 0x08C9326Cu + (leap ? 13u * 2u : 0u);
    const u32 centuries = static_cast<u32>(century) + static_cast<u32>(cycle) * 4u;
    const u32 year = (centuries * 25u + static_cast<u32>(leap_group)) * 4u + year_in_group + 1u;
    const u32 month = call(rt, ctx, 0x08B1B268u, {day_of_year, month_starts, 13u});
    const u32 day_of_month = day_of_year - u16_at(rt, month_starts + month * 2u) + 1u;
    put8(rt, frame.at(2u), month + 1u);
    put8(rt, frame.at(3u), day_of_month);
    const u32 packed = u16_at(rt, frame.at(2u));
    give(ctx, (year & 0xFFFFu) | ((packed & 0xFFFFu) << 16));
}

} // namespace st_08B17E18
} // namespace gt::game

GT_DECOMP(0x08B17E18u, gt::game::st_08B17E18::func_08B17E18, gt::ReturnKind::Void);
GT_DECOMP(0x08B17E84u, gt::game::st_08B17E18::func_08B17E84, gt::ReturnKind::Void);
GT_DECOMP(0x08B1B420u, gt::game::st_08B17E18::func_08B1B420, gt::ReturnKind::Word);
