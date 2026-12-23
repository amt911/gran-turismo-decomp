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

constexpr u32 kWaitList = 0x08C7A8F0u;    // import stub
constexpr u32 kReferEntry = 0x08C7A8F8u;  // import stub

constexpr u32 kRingLock = 0x08CF6D34u;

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

GT_DECOMP(0x08B7E8D8u, gt::game::walls_c1::func_08B7E8D8, gt::ReturnKind::Word);
