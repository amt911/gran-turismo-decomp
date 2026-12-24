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

// Reads the directory `name` (argument 1) into up to `capacity` (argument 3) 64-byte entries at argument 2 (null: only counts);
// argument 4 set also parses the value of each entry that is not type 3. Error at +0 and count at +0x10 of argument 0.
void func_08B18534(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 entries = argument(ctx, 2);
    const u32 capacity = argument(ctx, 3);
    const u32 parse_values = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x330u);
    const u32 result = frame.at(0u);      // copy of the parse result
    const u32 builder = frame.at(0x40u);  // {buffer, capacity, length}, the 0x100-byte buffer follows
    const u32 record = frame.at(0x150u);  // type at +0, value at +8, name at +0x58
    const u32 entry_name = frame.at(0x1A8u);
    const u32 parsed = frame.at(0x2B0u);

    put(rt, frame.at(0x2F0u), parse_values);
    call(rt, ctx, 0x08B0CE58u, {self});
    const u32 handle = call(rt, ctx, 0x08C7A850u, {name});
    if (signed_of(handle) < 0) {
        put(rt, self, call(rt, ctx, 0x08B1830Cu, {handle}));
        give(ctx, self);
        return;
    }
    const u32 count = entries != 0u ? capacity : 0xFFFFFFFFu;
    put(rt, self + 0x10u, count);
    put(rt, self + 0x14u, 0u);
    if (count != 0u) {
        u32 index = 0u;
        do {
            put(rt, frame.at(0x2A8u), 0u);
            const u32 status = call(rt, ctx, 0x08C7A858u, {handle, record});
            if (signed_of(status) < 0) {
                put(rt, self, call(rt, ctx, 0x08B1830Cu, {status}));
                break;
            }
            if (status == 0u) {
                put(rt, self + 0x10u, index);
                put(rt, self + 0x14u, 0u);
                break;
            }
            // Two names are skipped without counting.
            if (call(rt, ctx, guest::strcmp, {entry_name, 0x08CB4C0Cu}) == 0u) continue;
            if (call(rt, ctx, guest::strcmp, {entry_name, 0x08CB4C10u}) == 0u) continue;
            if (entries != 0u) {
                const u32 entry = entries + index * 64u;
                const u32 type = word(rt, record) & 0xF000u;
                put(rt, entry, 0u);
                if (type == 0x1000u) {
                    put(rt, entry, 3u);
                } else if (type == 0x2000u) {
                    put(rt, entry, 1u);
                }
                const u32 size = word(rt, frame.at(0x158u));
                put(rt, entry + 8u, size);
                put(rt, entry + 4u, size);
                call(rt, ctx, 0x08B7C830u, {entry + 0xCu, entry_name, 0x33u});
                if (parse_values != 0u && word(rt, entry) != 3u) {
                    put(rt, builder + 4u, 0x100u);
                    put(rt, builder, frame.at(0x4Cu));
                    put(rt, builder + 8u, 0u);
                    put8(rt, frame.at(0x4Cu), 0u);
                    call(rt, ctx, 0x08B1CBFCu, {builder, name});
                    call(rt, ctx, 0x08B1CD8Cu, {builder, 0x08CB4C14u});
                    call(rt, ctx, 0x08B1CD8Cu, {builder, entry + 0xCu});
                    call(rt, ctx, 0x08B1837Cu, {parsed, word(rt, builder)});
                    copy_words_r180(rt, parsed, result, 15u);
                    if (word(rt, result) != 0u) {
                        put(rt, entry + 8u, 0u);
                        put(rt, entry, 0u);
                        put(rt, entry + 4u, 0u);
                    } else {
                        const u32 attributes = word(rt, result + 8u);
                        const u32 parsed_size = word(rt, result + 0x10u);
                        put(rt, entry, 1u);
                        put(rt, entry + 8u, parsed_size);
                        if ((attributes & 1u) != 0u) {
                            const u32 parsed_value = word(rt, result + 0x18u);
                            put(rt, entry, 2u);
                            put(rt, entry + 4u, parsed_value);
                        }
                    }
                }
            }
            ++index;
        } while (index < count);
    }
    call(rt, ctx, 0x08C7A860u, {handle});
    give(ctx, self);
}

// Finds the object's entry in the list at 0x08D688FC (next at +4, text at +8): the result of 0x08B18FA8(self) when it is not
// zero, otherwise the entry whose text matches self (equal, or a prefix followed by ':') by 0x08B35F60 / 0x08B35FD8, or 0.
void func_08B19030(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 found = call(rt, ctx, 0x08B18FA8u, {self});
    if (found != 0u) {
        give(ctx, found);
        return;
    }
    const u32 key = call(rt, ctx, guest::strlen, {self});
    u32 node = word(rt, 0x08D688FCu);
    if (node == 0u) {
        give(ctx, 0u);
        return;
    }
    for (;;) {
        const u32 text = word(rt, node + 8u);
        const u32 length = call(rt, ctx, guest::strlen, {text});
        if (length >= key) {
            if (length == key) {
                if (call(rt, ctx, guest::strcmp, {text, self}) == 0u) break;
            } else if (s8_at(rt, text + (length - key) - 1u) == 0x3A) {
                if (call(rt, ctx, guest::strcmp, {text + (length - key), self}) == 0u) break;
            }
        }
        node = word(rt, node + 4u);
        if (node == 0u) {
            give(ctx, 0u);
            return;
        }
    }
    give(ctx, node);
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

// Compares the two lists `first` (a0) and `second` (a1): 0x08B1F4E8/0x08B1F6D8 prepare the second, then the loop walks
// both through 0x08B1F67C and 0x08B1F4F4, and 0x08B1F5DC reports; returns the last 0x08B1F5DC result.
void func_08B1F1C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 size = call(rt, ctx, 0x08B1F4E8u, {second});
    call(rt, ctx, 0x08B1F6D8u, {second, 0u, size});
    for (;;) {
        const u32 p = call(rt, ctx, 0x08B1F67Cu, {first, frame.at(0u)});
        const u32 q = call(rt, ctx, 0x08B1F67Cu, {p, frame.at(4u)});
        const u32 slot = word(rt, frame.at(0u));
        if ((call(rt, ctx, 0x08B1F4F4u, {first, p, slot}) & 0xFFu) == 0u) continue;
        if (q != 0u) {
            call(rt, ctx, 0x08B1F5DCu, {first, p, q, slot, slot + 1u});
            continue;
        }
        const u32 slot4 = word(rt, frame.at(4u));
        const u32 done = call(rt, ctx, 0x08B1F5DCu, {p, 0u, second, slot4, slot4 + 1u});
        if ((done & 0xFFu) == 0u) continue;
        const u32 last_slot = word(rt, frame.at(0u));
        call(rt, ctx, 0x08B1F5DCu, {first, p, second, last_slot, last_slot + 1u});
        break;
    }
}

} // namespace st_08B17E18
} // namespace gt::game

GT_DECOMP(0x08B17E18u, gt::game::st_08B17E18::func_08B17E18, gt::ReturnKind::Void);
GT_DECOMP(0x08B17E84u, gt::game::st_08B17E18::func_08B17E84, gt::ReturnKind::Void);
GT_DECOMP(0x08B18534u, gt::game::st_08B17E18::func_08B18534, gt::ReturnKind::Word);
GT_DECOMP(0x08B19030u, gt::game::st_08B17E18::func_08B19030, gt::ReturnKind::Word);
GT_DECOMP(0x08B1B420u, gt::game::st_08B17E18::func_08B1B420, gt::ReturnKind::Word);
GT_DECOMP(0x08B1F1C4u, gt::game::st_08B17E18::func_08B1F1C4, gt::ReturnKind::Word);
