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

}  // namespace
}  // namespace walls_c1
}  // namespace gt::game

