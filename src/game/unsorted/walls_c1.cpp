// Functions behind blocking or side-effecting imports (walls-c1), hand-written from `tools.disasm`. Every guest call passes the
// argument registers the asm sets; the stale stack bytes the originals return are read from the same frame offsets.
//
// 0x08C67154 / 0x08C67BD8: libstdc++ num_put-style writers of a ready string / a 64-bit integer through a stream-buffer
//   iterator {sink, failed byte}, padded to the width of the ios object, from the locale's cached facet data.
// 0x08A2BDF0: fills a result object with one record per id of a kernel object list.
// 0x08A5159C: drains a ring of pending entries under a lock.
// 0x08B7E8D8: parses the TZ environment variable (the C library's time-zone setup).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>
#include <optional>

namespace gt::game {
namespace walls_c1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

constexpr u32 kLocaleIdWord = 0x08D77484u;
constexpr u32 kCacheVtable = 0x08CDBAD8u;

// The new cache object (0x68 bytes) both writers build when the locale has none yet.
u32 build_cache(Runtime &rt, AllegrexContext &ctx, u32 locale_slot, u32 index) {
    const u32 cache = call_full(rt, ctx, 0x08B62344u, {0x68u}).v0;
    put(rt, cache, kCacheVtable);
    put(rt, cache + 4u, 0u);
    put(rt, cache + 8u, 0u);
    put(rt, cache + 0xCu, 0u);
    put8(rt, cache + 0x10u, 0u);
    put(rt, cache + 0x14u, 0u);
    put(rt, cache + 0x18u, 0u);
    put(rt, cache + 0x1Cu, 0u);
    put(rt, cache + 0x20u, 0u);
    put8(rt, cache + 0x24u, 0u);
    put8(rt, cache + 0x25u, 0u);
    put8(rt, cache + 0x64u, 0u);
    (void)call_full(rt, ctx, 0x08C661C4u, {cache, locale_slot});
    (void)call_full(rt, ctx, 0x08B5C2F8u, {word(rt, locale_slot), cache, index});
    return cache;
}

// sink->xsputn(text, length): vtable slot 0x30.
u32 sink_write(Runtime &rt, AllegrexContext &ctx, u32 sink, u32 text, u32 length) {
    ctx.gpr[3] = word(rt, sink);
    return call_indirect(rt, ctx, word(rt, ctx.gpr[3] + 0x30u), {sink, text, length});
}

void func_08C67154(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 iterator = ctx.gpr[5];
    const u32 ios = ctx.gpr[6];
    const u32 fill = sext8(ctx.gpr[7]);
    const u32 flag = ctx.gpr[8] & 0xFFu;
    GuestFrame frame(ctx, 0x90u);
    const u32 fp = ctx.gpr[29];  // the alloca blocks below move sp
    std::optional<GuestFrame> padding;

    const u32 flags = word(rt, ios + 0xCu) & 1u;
    const u32 failed_in = byte_u(rt, iterator + 4u);
    const u32 sink_in = word(rt, iterator);
    put8(rt, fp + 0x20u, failed_in);
    put(rt, fp + 0x1Cu, sink_in);
    put(rt, fp + 0x48u, out);

    if (flags == 0u) {
        const GuestResult result = call_full(rt, ctx, 0x08C66DACu, {out, fp + 0x1Cu, ios, fill, flag});
        put(rt, fp + 0x34u, result.v1);
        const u32 failed = byte_u(rt, fp + 0x34u);
        put(rt, fp + 0x1Cu, result.v0);
        put8(rt, fp + 0x20u, failed);
        put8(rt, fp + 8u, byte_u(rt, fp + 0x20u));
        ctx.gpr[2] = word(rt, fp + 0x1Cu);
        ctx.gpr[3] = word(rt, fp + 8u);
        return;
    }

    const u32 index = call_full(rt, ctx, 0x08B5C2B0u, {kLocaleIdWord}).v0;
    const u32 locale = word(rt, ios + 0x6Cu);
    put(rt, fp + 0x44u, ios + 0x6Cu);
    const u32 slot = word(rt, locale + 0xCu) + (index << 2);
    u32 cache = word(rt, slot);
    if (cache == 0u) {
        put(rt, fp + 0x40u, 0u);
        const u32 made = build_cache(rt, ctx, word(rt, fp + 0x44u), index);
        put(rt, fp + 0x40u, made);
        cache = word(rt, slot);
    }

    u32 length;
    u32 text;
    u32 width;
    if (flag != 0u) {
        length = word(rt, cache + 0x18u);
        width = word(rt, ios + 8u);
        text = word(rt, cache + 0x14u);
    } else {
        length = word(rt, cache + 0x20u);
        width = word(rt, ios + 8u);
        text = word(rt, cache + 0x1Cu);
    }
    put(rt, fp + 0u, length);
    if (signed_of(length) < signed_of(width)) {
        padding.emplace(ctx, (width + 0x1Eu) >> 4 << 4);
        const u32 buffer = ctx.gpr[29];
        (void)call_full(rt, ctx, 0x08C5F858u,
                        {word(rt, fp + 0x48u), fill, width, ios, buffer, text, fp + 0u});
        text = buffer;
    }

    const u32 failed = byte_u(rt, fp + 0x20u);
    put(rt, ios + 8u, 0u);
    const u32 sink = word(rt, fp + 0x1Cu);
    const u32 count = word(rt, fp + 0u);
    u32 status = failed;
    if (failed == 0u) status = sink_write(rt, ctx, sink, text, count) != count ? 1u : 0u;
    put8(rt, fp + 0x20u, status);
    padding.reset();
    put(rt, fp + 0x1Cu, sink);
    put8(rt, fp + 8u, byte_u(rt, fp + 0x20u));
    put8(rt, fp + 0x10u, status);
    put(rt, fp + 0xCu, sink);
    ctx.gpr[2] = word(rt, fp + 0x1Cu);
    ctx.gpr[3] = word(rt, fp + 8u);
}

void func_08C67BD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 iterator = ctx.gpr[5];
    const u32 ios = ctx.gpr[6];
    const u32 fill = sext8(ctx.gpr[7]);
    const u32 value_low = ctx.gpr[8];
    const u32 value_high = ctx.gpr[9];
    GuestFrame frame(ctx, 0x70u);
    const u32 fp = ctx.gpr[29];  // the alloca blocks below move sp
    std::optional<GuestFrame> digits_frame;
    std::optional<GuestFrame> grouped_frame;
    std::optional<GuestFrame> padding;

    const u32 sink_in = word(rt, iterator);
    const u32 failed_in = byte_u(rt, iterator + 4u);
    put(rt, fp + 0x18u, out);
    put(rt, fp + 0x1Cu, fill);
    put(rt, fp + 0x14u, sink_in);
    put(rt, fp + 0x10u, failed_in);
    const u32 index = call_full(rt, ctx, 0x08B5C2B0u, {kLocaleIdWord}).v0;
    const u32 locale = word(rt, ios + 0x6Cu);
    put(rt, fp + 0x20u, 0u);
    const u32 slot = word(rt, locale + 0xCu) + (index << 2);
    u32 cache = word(rt, slot);
    put(rt, fp + 0x24u, 0u);
    if (cache == 0u) {
        const u32 locale_slot = ios + 0x6Cu;
        (void)build_cache(rt, ctx, locale_slot, index);
        cache = word(rt, slot);
    }

    const u32 flags = word(rt, ios + 0xCu);
    digits_frame.emplace(ctx, 0x40u);
    const u32 alphabet = cache + 0x26u;
    u32 length = call_full(rt, ctx, 0x08C5B850u,
                           {ctx.gpr[29] + 0x28u, ctx.gpr[5], value_low, value_high, alphabet, flags, 0u})
                     .v0;
    const u32 grouping = byte_u(rt, cache + 0x10u);
    u32 digits = ctx.gpr[29] - length + 0x28u;
    put(rt, fp + 0u, length);

    if (grouping != 0u) {
        grouped_frame.emplace(ctx, ((length << 1) + 0x20u) >> 4 << 4);
        const u32 grouped = ctx.gpr[29] + 2u;
        const u32 last = sext8(byte_u(rt, cache + 0x25u));
        const u32 group_text = word(rt, cache + 8u);
        const u32 group_size = word(rt, cache + 0xCu);
        (void)call_full(rt, ctx, 0x08C59E34u,
                        {word(rt, fp + 0x18u), group_text, group_size, last, ios, grouped, digits, fp + 0u});
        digits = grouped;
    }

    const u32 base = flags & 0x4Au;
    if (base == 0x40u) {
        if ((flags & 0x200u) != 0u && (value_low | value_high) != 0u) {
            length = word(rt, fp + 0u);
            const u32 zero = byte_u(rt, alphabet + 4u);
            digits -= 1u;
            length += 1u;
            put8(rt, digits, zero);
            put(rt, fp + 0u, length);
        }
    } else if (base == 8u) {
        if ((flags & 0x200u) != 0u && (value_low | value_high) != 0u) {
            const u32 letter = byte_u(rt, alphabet + ((flags >> 14) & 1u) + 2u);
            length = word(rt, fp + 0u);
            put8(rt, digits - 1u, letter);
            length += 2u;
            digits -= 2u;
            const u32 zero = byte_u(rt, alphabet + 4u);
            put(rt, fp + 0u, length);
            put8(rt, digits, zero);
        }
    }

    length = word(rt, fp + 0u);
    const u32 width = word(rt, ios + 8u);
    if (signed_of(length) < signed_of(width)) {
        padding.emplace(ctx, (width + 0x1Eu) >> 4 << 4);
        const u32 buffer = ctx.gpr[29];
        (void)call_full(rt, ctx, 0x08C5F858u,
                        {word(rt, fp + 0x18u), word(rt, fp + 0x1Cu), width, ios, buffer, digits, fp + 0u});
        length = word(rt, fp + 0u);
        digits = buffer;
    }

    const u32 failed = word(rt, fp + 0x10u);
    put(rt, ios + 8u, 0u);
    u32 status = failed;
    if (failed == 0u) {
        const u32 sink = word(rt, fp + 0x14u);
        ctx.gpr[7] = failed;
        status = sink_write(rt, ctx, sink, digits, length) != length ? 1u : word(rt, fp + 0x10u);
    }
    put8(rt, fp + 8u, status);
    padding.reset();
    grouped_frame.reset();
    digits_frame.reset();
    const u32 result_sink = word(rt, fp + 0x14u);
    const u32 result_tail = word(rt, fp + 8u);
    put(rt, fp + 0x20u, result_sink);
    put(rt, fp + 0x24u, result_tail);
    ctx.gpr[2] = word(rt, fp + 0x20u);
    ctx.gpr[3] = word(rt, fp + 0x24u);
}

constexpr u32 kWaitList = 0x08C7A8F0u;    // import stub
constexpr u32 kReferEntry = 0x08C7A8F8u;  // import stub

void func_08A2BDF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    GuestFrame frame(ctx, 0x120u);
    const u32 fp = ctx.gpr[29];  // the alloca blocks below move sp
    std::optional<GuestFrame> names_frame;
    put(rt, fp + 0xD4u, ctx.gpr[29]);
    (void)call_full(rt, ctx, 0x08A98A70u, {fp + 0x2Cu});
    const u32 initial = word(rt, fp + 0x2Cu);
    if (result != fp + 0x2Cu) (void)call_full(rt, ctx, 0x08A5BAD8u, {result, initial});

    const u32 ids = fp + 0x30u;
    const s32 listed = signed_of(call_full(rt, ctx, kWaitList, {ids, 0x40u, fp + 0x28u}).v0);
    u32 count = word(rt, fp + 0x28u);
    if (listed >= 0) {
        put(rt, fp + 0xD8u, (count - 1u) << 2);
        names_frame.emplace(ctx, (((count - 1u) << 2) + 0x22u) >> 4 << 4);
        const u32 names = ctx.gpr[29];
        if (count - 1u != 0xFFFFFFFFu) {
            u32 name = names;
            u32 built = 0u;
            do {
                (void)call_full(rt, ctx, 0x08A6BA44u, {name});
                ++built;
                name += 4u;
            } while (count != built);
            count = word(rt, fp + 0x28u);
        }

        bool failed = false;
        if (signed_of(count) > 0) {
            u32 id = ids;
            u32 name = names;
            put(rt, fp + 0xD0u, 0u);
            do {
                put(rt, fp + 0x70u, 0x60u);
                if (signed_of(call_full(rt, ctx, kReferEntry, {word(rt, id), fp + 0x70u}).v0) < 0) {
                    failed = true;
                    break;
                }
                const auto store = [&](u32 key, u32 temporary, auto value_of) {
                    const u32 field = call_full(rt, ctx, 0x08A6BBE8u, {name, key}).v0;
                    (void)call_full(rt, ctx, 0x08A85B1Cu, {fp + temporary, value_of()});
                    if (field != fp + temporary)
                        (void)call_full(rt, ctx, 0x08A5BAD8u, {field, word(rt, fp + temporary)});
                    (void)call_full(rt, ctx, 0x08A5B9ECu, {fp + temporary});
                };
                (void)call_full(rt, ctx, 0x08A6BBE8u, {name, 0x08CAC04Cu});
                const u32 field_id = ctx.gpr[2];
                (void)call_full(rt, ctx, 0x08A85B1Cu, {fp + 0x24u, word(rt, id)});
                if (field_id != fp + 0x24u)
                    (void)call_full(rt, ctx, 0x08A5BAD8u, {field_id, word(rt, fp + 0x24u)});
                (void)call_full(rt, ctx, 0x08A5B9ECu, {fp + 0x24u});
                store(0x08CAC050u, 0x20u, [&] { return sext8(byte_u(rt, fp + 0x74u)); });
                store(0x08CAC058u, 0x1Cu, [&] { return word(rt, fp + 0x78u); });
                store(0x08CAC060u, 0x18u, [&] { return word(rt, fp + 0x7Cu); });
                store(0x08CAC068u, 0x14u, [&] { return word(rt, fp + 0x88u); });
                store(0x08CAC070u, 0x10u, [&] { return word(rt, fp + 0x8Cu); });
                store(0x08CAC078u, 0xCu, [&] { return word(rt, fp + 0xA4u); });
                store(0x08CAC080u, 8u, [&] { return word(rt, fp + 0xA8u); });
                store(0x08CAC088u, 4u, [&] { return word(rt, fp + 0xACu); });

                u32 list = word(rt, fp + 0x2Cu);
                if (list == 0u) (void)call_full(rt, ctx, 0x08A5BB7Cu, {0x08CAC044u});
                list += 0x14u;
                (void)call_full(rt, ctx, 0x08A76ABCu, {fp + 0u, name});
                const u32 end = word(rt, list + 4u);
                if (end == word(rt, list + 8u)) {
                    (void)call_full(rt, ctx, 0x08B8A03Cu, {list, end, fp + 0u});
                } else {
                    u32 cursor = end;
                    if (cursor != 0u) {
                        (void)call_full(rt, ctx, 0x08A76ABCu, {cursor, fp + 0u});
                        cursor = word(rt, list + 4u);
                    }
                    put(rt, list + 4u, cursor + 4u);
                }
                (void)call_full(rt, ctx, 0x08A5B9ECu, {fp + 0u});
                const u32 index = word(rt, fp + 0xD0u) + 1u;
                name += 4u;
                put(rt, fp + 0xD0u, index);
                id += 4u;
                if (!(signed_of(index) < signed_of(word(rt, fp + 0x28u)))) break;
            } while (true);
        }

        if (!failed && result != fp + 0x2Cu)
            (void)call_full(rt, ctx, 0x08A5BAD8u, {result, word(rt, fp + 0x2Cu)});
        const u32 last = names + word(rt, fp + 0xD8u) + 4u;
        for (u32 name = last; name != names;) {
            name -= 4u;
            (void)call_full(rt, ctx, 0x08A5B9ECu, {name});
        }
    }
    names_frame.reset();
    (void)call_full(rt, ctx, 0x08A5B9ECu, {fp + 0x2Cu});
}

constexpr u32 kRingLock = 0x08CF6D34u;

void func_08A5159C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x80u);
    put8(rt, self + 0x5Cu, 0u);
    u32 done = 0u;
    do {
        (void)call_full(rt, ctx, 0x08B344E0u, {kRingLock});
        const u32 start = word(rt, self + 0x24u);
        const u32 count = half_u(rt, self + 0x1Cu);
        u32 stop = start + 1u;
        if (stop >= count) stop -= count;
        u32 current = start;
        for (;;) {
            const u32 flags = byte_u(rt, word(rt, self + 0x28u) + current);
            if (((flags ^ 1u) & 1u) != 0u) {
                const u32 entry = half_u(rt, word(rt, self + 0x10u) + (current << 1));
                if (entry != 0u) {
                    u32 object = word(rt, self);
                    if (((flags >> 1) & 3u) == 3u) {
                        const u32 other = word(rt, self + 4u);
                        if (other != 0u) object = other;
                    }
                    if (object != 0u) {
                        (void)call_full(rt, ctx, 0x08C7ACB0u, {object, entry, frame.at(0x18u)});
                        const u32 product = word(rt, self + 0xCu) + current * half_u(rt, self + 0x1Eu);
                        const u32 middle = byte_u(rt, self + 9u);
                        const u32 first = byte_u(rt, self + 8u);
                        const u32 last = byte_u(rt, self + 0xBu);
                        const u32 shifted = word(rt, frame.at(0x20u)) << 6;
                        const u32 adjustment = (middle - word(rt, frame.at(0x24u)) - last) << 6;
                        const u32 slot = word(rt, self + 0x10u) + (current << 1);
                        put16(rt, frame.at(0x10u), first >> 1);
                        put(rt, frame.at(0x14u), product);
                        put16(rt, frame.at(0xCu), first & 0xFFu);
                        put16(rt, frame.at(0xEu), middle & 0xFFu);
                        put(rt, frame.at(4u), shifted);
                        put(rt, frame.at(8u), adjustment);
                        put(rt, frame.at(0u), 0u);
                        put16(rt, frame.at(0x12u), 0u);
                        ctx.gpr[9] = first;
                        ctx.gpr[10] = middle;
                        ctx.gpr[11] = shifted;
                        ctx.gpr[12] = slot;
                        (void)call_full(rt, ctx, 0x08C7ACA8u, {object, half_u(rt, slot), frame.at(0u), 0u, 0u});
                    }
                    const u32 mark = word(rt, self + 0x28u) + current;
                    put8(rt, mark, byte_u(rt, mark) | 1u);
                    if (word(rt, self + 0x24u) != 0u) put(rt, self + 0x24u, current - 1u);
                    else put(rt, self + 0x24u, half_u(rt, self + 0x1Cu) - 1u);
                }
            }
            if (stop == current) break;
            current = current != 0u ? current - 1u : half_u(rt, self + 0x1Cu) - 1u;
        }
        (void)call_full(rt, ctx, 0x08B3457Cu, {kRingLock});
        (void)call_full(rt, ctx, 0x08B28C44u, {self + 0x30u});
        done = byte_u(rt, self + 0x5Cu);
    } while (done == 0u);
    ctx.gpr[2] = done;
}

constexpr u32 kPrevious = 0x08D72E2Cu;   // the last TZ text
constexpr u32 kRuleTimes = 0x08D72E20u;  // the year the rules were computed for
constexpr u32 kDaylight = 0x08D72E24u;   // the zone offset
constexpr u32 kHasDaylight = 0x08D72E28u;
constexpr u32 kStandardName = 0x08D72E30u;
constexpr u32 kZoneName = 0x08D72E3Cu;
constexpr u32 kRules = 0x08CE11FCu;    // the two 0x1C-byte rules, offsets at +0x18 / +0x34
constexpr u32 kTzNames = 0x08CE1238u;  // tzname[2]
constexpr u32 kSetenvLock = 0x08B7E8C8u;
constexpr u32 kSetenvUnlock = 0x08B7E8D0u;
constexpr u32 kSscanf = 0x08B7B5D8u;
constexpr u32 kStrtoul = 0x08B7E4CCu;
constexpr u32 kNameFormat = 0x08CB6010u;
constexpr u32 kTimeFormat = 0x08CB6020u;
constexpr u32 kMonthFormat = 0x08CB6034u;

// sscanf of hh[:mm[:ss]] into sp+0 / +2 / +4.
s32 scan_time(Runtime &rt, AllegrexContext &ctx, u32 text, u32 sp) {
    return signed_of(
        call_full(rt, ctx, kSscanf, {text, kTimeFormat, sp, sp + 0xCu, sp + 2u, sp + 0xCu, sp + 4u, sp + 0xCu}).v0);
}
u32 seconds_of(Runtime &rt, u32 sp) {
    return half_u(rt, sp + 4u) + half_u(rt, sp) * 3600u + half_u(rt, sp + 2u) * 60u;
}

void func_08B7E8D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 reent = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    const u32 sp = ctx.gpr[29];
    u32 text = call_full(rt, ctx, 0x08B807B8u, {reent, 0x08CB6008u}).v0;
    if (text == 0u) {
        (void)call_full(rt, ctx, kSetenvLock, {});
        put(rt, kTzNames + 4u, 0x08CB600Cu);
        put(rt, kDaylight, 0u);
        put(rt, kHasDaylight, 0u);
        put(rt, kTzNames, 0x08CB600Cu);
        ctx.gpr[2] = 0x08D70000u;  // the high half that addressed the two flags: the unlock is empty and leaves it
        (void)call_full(rt, ctx, kSetenvUnlock, {});
        return;
    }
    const auto unlock = [&](u32 v0) {
        ctx.gpr[2] = v0;
        (void)call_full(rt, ctx, kSetenvUnlock, {});
    };

    (void)call_full(rt, ctx, kSetenvLock, {});
    const u32 previous = word(rt, kPrevious);
    if (previous != 0u) {
        if (call_full(rt, ctx, 0x08B35FD8u, {text, previous}).v0 == 0u) return unlock(0u);
    }
    (void)call_full(rt, ctx, 0x08B35254u, {word(rt, kPrevious)});
    const u32 size = call_full(rt, ctx, 0x08B35F60u, {text}).v0 + 1u;
    const u32 copy = call_full(rt, ctx, 0x08B35DACu, {reent, size}).v0;
    put(rt, kPrevious, copy);
    if (copy != 0u) (void)call_full(rt, ctx, 0x08B7BB6Cu, {copy, text});

    if (byte_u(rt, text) == ':') text += 1u;
    s32 matched = signed_of(call_full(rt, ctx, kSscanf, {text, kNameFormat, kZoneName, sp + 0xCu}).v0);
    u32 consumed = word(rt, sp + 0xCu);
    if (matched <= 0) return unlock(consumed);
    text += consumed;

    s32 sign = 1;
    const u32 mark = byte_u(rt, text);
    if (mark == '-') {
        sign = -1;
        text += 1u;
    } else if (mark == '+') {
        text += 1u;
    }
    put16(rt, sp + 2u, 0u);
    put16(rt, sp + 4u, 0u);
    if (scan_time(rt, ctx, text, sp) <= 0) return unlock(half_u(rt, sp));
    u32 offset = static_cast<u32>(sign) * seconds_of(rt, sp);
    const u32 after = text + word(rt, sp + 0xCu);
    put(rt, kRules + 0x18u, offset);
    put(rt, kTzNames, kZoneName);
    matched = signed_of(call_full(rt, ctx, kSscanf, {after, kNameFormat, kStandardName, sp + 0xCu}).v0);
    if (matched <= 0) {
        put(rt, kTzNames + 4u, word(rt, kTzNames));
        return unlock(kTzNames);
    }
    put(rt, kTzNames + 4u, kStandardName);
    text = after + word(rt, sp + 0xCu);

    sign = 1;
    const u32 dst_mark = byte_u(rt, text);
    if (dst_mark == '-') {
        sign = -1;
        text += 1u;
    } else if (dst_mark == '+') {
        text += 1u;
    }
    put16(rt, sp, 0u);
    put16(rt, sp + 2u, 0u);
    put16(rt, sp + 4u, 0u);
    if (scan_time(rt, ctx, text, sp) <= 0) {
        put(rt, kRules + 0x34u, word(rt, kRules + 0x18u) - 0xE10u);
    } else {
        put(rt, kRules + 0x34u, seconds_of(rt, sp) * static_cast<u32>(sign));
    }
    text += word(rt, sp + 0xCu);
    if (byte_u(rt, text) == ',') text += 1u;

    u32 rule = kRules;
    for (u32 index = 0u;;) {
        const u32 kind = byte_u(rt, text);
        if (kind == 'M') {
            const u32 fields = call_full(rt, ctx, kSscanf,
                                         {text, kMonthFormat, sp + 6u, sp + 0xCu, sp + 8u, sp + 0xCu, sp + 0xAu,
                                          sp + 0xCu})
                                   .v0;
            if (fields != 3u) return unlock(fields);
            const u32 month = half_u(rt, sp + 6u);
            if (month == 0u) return unlock(1u);
            if (!(month < 0xDu)) return unlock(0u);
            const u32 week = half_u(rt, sp + 8u);
            if (week == 0u) return unlock(1u);
            if (!(week < 6u)) return unlock(0u);
            const u32 day = half_u(rt, sp + 0xAu);
            if (!(day < 7u)) return unlock(0u);
            put8(rt, rule, sext8(kind));
            const u32 length = word(rt, sp + 0xCu);
            put16(rt, sp + 2u, 0u);
            text += length;
            put16(rt, sp, 2u);
            put(rt, rule + 4u, month);
            put(rt, rule + 8u, week);
            put(rt, rule + 0xCu, day);
            put16(rt, sp + 4u, 0u);
        } else {
            const u32 letter = kind == 'J' ? u32{'J'} : u32{'D'};
            const u32 number = kind == 'J' ? text + 1u : text;
            const u32 value = call_full(rt, ctx, kStrtoul, {number, sp + 0x10u, 0xAu}).v0 & 0xFFFFu;
            const u32 end = word(rt, sp + 0x10u);
            put16(rt, sp + 0xAu, value);
            if (number == end) {
                // Not a number: the default rule of the standard (the US one).
                if (index == 0u) {
                    put8(rt, kRules, 'M');
                    put(rt, kRules + 4u, 4u);
                    put(rt, kRules + 8u, 1u);
                    put(rt, kRules + 0xCu, 0u);
                } else {
                    put8(rt, kRules + 0x1Cu, 'M');
                    put(rt, kRules + 0x20u, 10u);
                    put(rt, kRules + 0x24u, 5u);
                    put(rt, kRules + 0x28u, 0u);
                }
                text = number;
            } else {
                put8(rt, rule, letter);
                text = end;
                put(rt, rule + 0xCu, value);
            }
            put16(rt, sp, 2u);
            put16(rt, sp + 2u, 0u);
            put16(rt, sp + 4u, 0u);
        }
        if (byte_u(rt, text) == '/') (void)scan_time(rt, ctx, text, sp);
        put(rt, rule + 0x10u, seconds_of(rt, sp));
        ++index;
        rule += 0x1Cu;
        if (index == 2u) break;
    }
    (void)call_full(rt, ctx, 0x08B80990u, {word(rt, kRuleTimes)});
    const u32 standard = word(rt, kRules + 0x18u);
    const u32 differs = (standard ^ word(rt, kRules + 0x34u)) != 0u ? 1u : 0u;
    put(rt, kHasDaylight, differs);
    put(rt, kDaylight, standard);
    unlock(differs);
}

}  // namespace
}  // namespace walls_c1
}  // namespace gt::game

GT_DECOMP(0x08C67154u, gt::game::walls_c1::func_08C67154, gt::ReturnKind::Word);
GT_DECOMP(0x08C67BD8u, gt::game::walls_c1::func_08C67BD8, gt::ReturnKind::Word);
GT_DECOMP(0x08A2BDF0u, gt::game::walls_c1::func_08A2BDF0, gt::ReturnKind::Void);
GT_DECOMP(0x08A5159Cu, gt::game::walls_c1::func_08A5159C, gt::ReturnKind::Word);
GT_DECOMP(0x08B7E8D8u, gt::game::walls_c1::func_08B7E8D8, gt::ReturnKind::Word);
