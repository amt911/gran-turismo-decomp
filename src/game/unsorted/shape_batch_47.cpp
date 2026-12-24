// shape_batch_47: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/game/hot_v2.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_47 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// out = a1 * a2: three columns of the product of two 4x4 float matrices (rows 0x10 apart in a1), and a1's last column copied.
void func_08B4D730(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 left = ctx.gpr[5];
    const u32 right = ctx.gpr[6];
    for (u32 column = 0u; column < 3u; ++column) {
        for (u32 row = 0u; row < 4u; ++row) {
            const u32 weights = right + column * 0x10u;
            const float first = psp_mul(float_at(rt, left + row * 4u), float_at(rt, weights));
            const float second = psp_mul(float_at(rt, left + 0x10u + row * 4u), float_at(rt, weights + 4u));
            const float third = psp_mul(float_at(rt, left + 0x20u + row * 4u), float_at(rt, weights + 8u));
            put_float(rt, out + column * 0x10u + row * 4u, (first + second) + third);
        }
    }
    for (u32 offset = 0x30u; offset <= 0x3Cu; offset += 4u) put(rt, out + offset, word(rt, left + offset));
}

// Writes a 2x2 block (a1) into a matrix of 12-byte rows (a0) at column a2 % 3, row a3 / 3.
void func_08B4EF04(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const u32 block = ctx.gpr[5];
    const s32 index = static_cast<s32>(ctx.gpr[6]);
    const u32 column = static_cast<u32>(index % 3);
    const u32 row = static_cast<u32>(static_cast<s32>(ctx.gpr[7]) / 3);
    const u32 cell = matrix + column * 4u + row * 12u;
    put(rt, cell, word(rt, block));
    const u32 below = matrix + column * 4u + (row + 1u) * 12u;
    put(rt, below, word(rt, block + 8u));
    const u32 upper_right = word(rt, block + 4u);
    put(rt, matrix + (column + 1u) * 4u + row * 12u, upper_right);
    put(rt, matrix + (column + 1u) * 4u + (row + 1u) * 12u, word(rt, block + 0xCu));
}

// Formatted insertion of a value (a1) into an output stream (a0) through its number-formatting facet, between the
// stream sentry and its destructor. Returns the stream.
void func_08C71D00(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    for (u32 saved = 0u; saved < 6u; ++saved) put(rt, frame.at(0x30u + saved * 4u), ctx.gpr[16u + saved]);
    put(rt, frame.at(0x48u), ctx.gpr[31]);
    // s0-s5 as the original keeps them: a throw's unwinder reads them.
    const u32 kept[] = {ctx.gpr[16], ctx.gpr[17], ctx.gpr[18], ctx.gpr[19], ctx.gpr[20], ctx.gpr[21]};
    ctx.gpr[18] = stream;
    ctx.gpr[21] = value;
    const auto ios_of = [&rt](u32 object) { return object + word(rt, word(rt, object) - 0xCu); };
    const u32 sentry = frame.at(0x10u);

    call(rt, ctx, 0x08C70314u, {sentry, stream});
    if (rt.memory().load8(sentry) != 0u) {
        const u32 ios = ios_of(stream);
        const u32 facet = word(rt, ios + 0x80u);
        ctx.gpr[16] = ios;
        ctx.gpr[17] = facet;
        if (facet == 0u) {
            gt::throw_call(frame, ctx, 0x08B5A9FCu, 0x08C71E90u, {});
            return;
        }
        const u32 buffer = word(rt, ios + 0x78u);
        ctx.gpr[19] = buffer;
        ctx.gpr[20] = buffer == 0u ? 1u : 0u;
        if (rt.memory().load8(ios + 0x75u) == 0u) {
            const u32 fill = call(rt, ctx, 0x08C5477Cu, {ios, 0x20u});
            rt.memory().store8(ios + 0x74u, static_cast<std::uint8_t>(fill));
            rt.memory().store8(ios + 0x75u, 1u);
        }
        const u32 table = word(rt, facet);
        const u32 fill_byte = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(ios + 0x74u))));
        rt.memory().store8(frame.at(0xCu), buffer == 0u ? 1u : 0u);
        put(rt, frame.at(8u), buffer);
        call_indirect(rt, ctx, word(rt, table + 0x24u), {facet, frame.at(8u), ios, fill_byte, value});
        const u32 result = ctx.gpr[2];
        put(rt, frame.at(0x24u), ctx.gpr[3]);
        const std::uint8_t failed = rt.memory().load8(frame.at(0x24u));
        put(rt, frame.at(0u), result);
        put(rt, frame.at(0x20u), result);
        rt.memory().store8(frame.at(4u), failed);
        if (failed != 0u) {
            const u32 bad = ios_of(stream);
            call(rt, ctx, 0x08C54CFCu, {bad, word(rt, bad + 0x14u) | 1u});
        }
    }

    // The sentry's destructor: unit-buffered streams flush unless an exception is in flight.
    const u32 owner = word(rt, frame.at(0x14u));
    if ((word(rt, ios_of(owner) + 0xCu) & 0x2000u) != 0u && call(rt, ctx, 0x08B62318u) == 0u) {
        const u32 buffer = word(rt, ios_of(word(rt, frame.at(0x14u))) + 0x78u);
        if (buffer != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, buffer) + 0x18u), {buffer});
            if (ctx.gpr[2] == 0xFFFFFFFFu) {
                const u32 bad = ios_of(word(rt, frame.at(0x14u)));
                call(rt, ctx, 0x08C54CFCu, {bad, word(rt, bad + 0x14u) | 1u});
            }
        }
    }
    for (u32 index = 0u; index < 6u; ++index) ctx.gpr[16u + index] = kept[index];
    ctx.gpr[2] = stream;
}

// Refills the vector of {word, shared holder} elements at object + 8 of the slot the container picks (object = a0): it
// is resized to the source's count, then every element is assigned from the source's element.
void func_08887F14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 request = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08887F0Cu, {self, request});
    const u32 key = word(rt, request + 0x10u);
    if (key == 0u) return;

    const u32 container = self + 0x4Cu;
    call(rt, ctx, 0x08B1BEECu, {container, key});
    const u32 slot_index = word(rt, container + 4u);
    const u32 slot = self + slot_index * 12u + 0x20u;
    call(rt, ctx, 0x08B1C324u, {container, slot_index});
    const u32 count = call(rt, ctx, 0x088870A4u, {self});
    const u32 elements = slot + 8u;
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    const u32 end = word(rt, elements + 4u);
    const u32 begin = word(rt, slot + 8u);
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    if (count < size) {
        call(rt, ctx, 0x08BA7D2Cu, {elements, begin + count * 8u, word(rt, slot + 0xCu)});
    } else {
        call(rt, ctx, 0x08BA86F4u, {elements, word(rt, slot + 0xCu), count - size, frame.at(0u)});
    }
    const u32 value_holder = word(rt, frame.at(4u));
    if (value_holder != 0u) gt::game::hot_v2::release_holder(rt, ctx, value_holder, false);

    const auto add_use = [&rt, &ctx](u32 holder) {
        const u32 uses = word(rt, holder + 4u);
        put(rt, holder + 4u, uses + 1u);
        ctx.gpr[2] = 1u;
    };
    if (static_cast<s32>(count) <= 0) return;
    u32 index = 0u;
    do {
        const u32 source = call(rt, ctx, 0x08887094u, {self, index});
        const u32 holder = word(rt, source + 4u);
        const u32 payload = word(rt, source);
        if (holder != 0u) add_use(holder);
        const u32 element = word(rt, elements) + index * 8u;
        const u32 current = word(rt, element + 4u);
        put(rt, element, payload);
        if (holder != current) {
            if (holder != 0u) add_use(holder);
            const u32 previous = word(rt, element + 4u);
            if (previous != 0u) gt::game::hot_v2::release_holder(rt, ctx, previous, false);
            put(rt, element + 4u, holder);
        }
        if (holder != 0u) gt::game::hot_v2::release_holder(rt, ctx, holder, false);
        ++index;
    } while (count != index);
}

// Splits a time in seconds (*a0) into the broken-down time at a1 (seconds, minutes, hours, day of month, month, year
// - 1900, weekday, day of year, daylight flag). With a2 = 0 the zone offset (and daylight saving) is applied too.
// Returns a1.
void func_08B80C58(Runtime &rt, AllegrexContext &ctx) {
    const u32 time = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 universal = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);

    const s32 stamp = static_cast<s32>(word(rt, time));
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
    put(rt, out + 8u, static_cast<u32>(hours));
    s32 weekday = static_cast<s32>(static_cast<u32>(days) + 4u) % 7;
    put(rt, out, static_cast<u32>(below_hour - minutes * 60));
    put(rt, out + 4u, static_cast<u32>(minutes));
    put(rt, out + 0x18u, static_cast<u32>(weekday));
    if (weekday < 0) put(rt, out + 0x18u, static_cast<u32>(weekday + 7));

    const auto is_leap = [](s32 year) { return ((year & 3) == 0 && year % 100 != 0) || year % 400 == 0; };
    s32 year = 1970;
    u32 leap = 0u;
    if (days >= 0) {
        for (;;) {
            leap = is_leap(year) ? 1u : 0u;
            const s32 length = static_cast<s32>(word(rt, 0x08C975E8u + leap * 4u));
            if (days < length) break;
            days -= length;
            ++year;
        }
    } else {
        do {
            --year;
            leap = is_leap(year) ? 1u : 0u;
            days = static_cast<s32>(static_cast<u32>(days) + word(rt, 0x08C975E8u + leap * 4u));
        } while (days < 0);
    }

    const u32 month_lengths = 0x08C97588u + leap * 48u;
    put(rt, out + 0x14u, static_cast<u32>(year - 1900));
    put(rt, out + 0x1Cu, static_cast<u32>(days));
    put(rt, out + 0x10u, 0u);
    s32 length = static_cast<s32>(word(rt, month_lengths));
    if (days >= length) {
        u32 entry = month_lengths;
        u32 month = 0u;
        do {
            ++month;
            put(rt, out + 0x10u, month);
            days -= length;
            length = static_cast<s32>(word(rt, entry + 4u));
            entry += 4u;
        } while (days >= length);
    }
    put(rt, out + 0xCu, static_cast<u32>(days) + 1u);
    if (universal != 0u) {
        put(rt, out + 0x20u, 0u);
        ctx.gpr[2] = out;
        return;
    }

    call(rt, ctx, 0x08B7E8C8u);
    if (word(rt, 0x08D72E28u) == 0u) {
        put(rt, out + 0x20u, 0u);
    } else if (static_cast<u32>(year) != word(rt, 0x08D72E20u) &&
               call(rt, ctx, 0x08B80990u, {static_cast<u32>(year)}) == 0u) {
        put(rt, out + 0x20u, 0xFFFFFFFFu);
    } else {
        const u32 north = word(rt, 0x08CE1234u);
        const s32 now = static_cast<s32>(word(rt, time));
        const bool after_start = now >= static_cast<s32>(word(rt, 0x08CE11FCu + 0x14u));
        u32 daylight = 0u;
        if (north != 0u) {
            if (after_start && now < static_cast<s32>(word(rt, 0x08CE11FCu + 0x30u))) daylight = 1u;
        } else {
            if (after_start || now < static_cast<s32>(word(rt, 0x08CE11FCu + 0x30u))) daylight = 1u;
        }
        put(rt, out + 0x20u, daylight);
    }

    // The zone's offset, standard or daylight, is taken off and every field brought back into range.
    const u32 flag = word(rt, out + 0x20u);
    const s32 offset = static_cast<s32>(word(rt, 0x08CE11FCu + (flag == 1u ? 0x34u : 0x18u)));
    const s32 offset_hours = offset / 3600;
    const s32 offset_rest = offset - offset_hours * 3600;
    const s32 offset_minutes = offset_rest / 60;
    s32 second = static_cast<s32>(word(rt, out));
    s32 minute = static_cast<s32>(word(rt, out + 4u));
    s32 hour = static_cast<s32>(word(rt, out + 8u) - static_cast<u32>(offset_hours));
    put(rt, out + 8u, static_cast<u32>(hour));
    second = static_cast<s32>(static_cast<u32>(second) - static_cast<u32>(offset_rest - offset_minutes * 60));
    minute = static_cast<s32>(static_cast<u32>(minute) - static_cast<u32>(offset_minutes));
    put(rt, out, static_cast<u32>(second));
    put(rt, out + 4u, static_cast<u32>(minute));
    if (second >= 60) {
        ++minute;
        put(rt, out, static_cast<u32>(second - 60));
        put(rt, out + 4u, static_cast<u32>(minute));
    } else if (second < 0) {
        --minute;
        put(rt, out, static_cast<u32>(second + 60));
        put(rt, out + 4u, static_cast<u32>(minute));
    }
    if (minute >= 60) {
        ++hour;
        put(rt, out + 4u, static_cast<u32>(minute - 60));
        put(rt, out + 8u, static_cast<u32>(hour));
    } else if (minute < 0) {
        --hour;
        put(rt, out + 4u, static_cast<u32>(minute + 60));
        put(rt, out + 8u, static_cast<u32>(hour));
    }

    if (hour >= 24) {
        s32 week = static_cast<s32>(word(rt, out + 0x18u) + 1u);
        put(rt, out + 0x1Cu, word(rt, out + 0x1Cu) + 1u);
        put(rt, out + 0x18u, static_cast<u32>(week));
        if (week >= 7) put(rt, out + 0x18u, 0u);
        const u32 mday = word(rt, out + 0xCu) + 1u;
        const u32 month = word(rt, out + 0x10u);
        put(rt, out + 8u, static_cast<u32>(hour - 24));
        put(rt, out + 0xCu, mday);
        const u32 month_length = word(rt, month_lengths + month * 4u);
        if (static_cast<s32>(mday) >= static_cast<s32>(month_length)) {
            put(rt, out + 0xCu, mday - month_length + 1u);
            put(rt, out + 0x10u, month + 1u);
            if (month + 1u == 12u) {
                const u32 next_year = word(rt, out + 0x14u);
                put(rt, out + 0x10u, 0u);
                put(rt, out + 0x14u, next_year + 1u);
                put(rt, out + 0x1Cu, 0u);
            }
        }
    } else if (hour < 0) {
        const u32 yday = word(rt, out + 0x1Cu) - 1u;
        const s32 week = static_cast<s32>(word(rt, out + 0x18u) - 1u);
        put(rt, out + 0x1Cu, yday);
        put(rt, out + 0x18u, static_cast<u32>(week));
        if (week < 0) put(rt, out + 0x18u, 6u);
        const u32 mday = word(rt, out + 0xCu) - 1u;
        put(rt, out + 8u, static_cast<u32>(hour + 24));
        put(rt, out + 0xCu, mday);
        if (mday == 0u) {
            const s32 month = static_cast<s32>(word(rt, out + 0x10u) - 1u);
            put(rt, out + 0x10u, static_cast<u32>(month));
            if (month >= 0) {
                put(rt, out + 0xCu, word(rt, month_lengths + static_cast<u32>(month) * 4u));
            } else {
                const s32 previous = static_cast<s32>(word(rt, out + 0x14u) - 1u);
                put(rt, out + 0x10u, 11u);
                put(rt, out + 0x14u, static_cast<u32>(previous));
                put(rt, out + 0x1Cu, is_leap(previous) ? 366u : 365u);
                put(rt, out + 0xCu, word(rt, month_lengths + word(rt, out + 0x10u) * 4u));
            }
        }
    }
    call(rt, ctx, 0x08B7E8D0u);
    ctx.gpr[2] = out;
}

} // namespace shape_batch_47
} // namespace gt::game

#define SHAPE47(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_47::name, gt::ReturnKind::kind)

SHAPE47(0x08B4D730u, func_08B4D730, Void);
SHAPE47(0x08B4EF04u, func_08B4EF04, Void);
SHAPE47(0x08C71D00u, func_08C71D00, Word);
SHAPE47(0x08887F14u, func_08887F14, Void);
SHAPE47(0x08B80C58u, func_08B80C58, Word);
