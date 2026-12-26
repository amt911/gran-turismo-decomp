// 0x08815DBC (a0 = S, the engine-sound controller; a1 = P, the new sound parameters): brings S's state to P's.
//   * S+0x270 takes P+0xA8 (the mode): 0x0880F6B0 runs when the new mode is 1, 0x0880F7E0 when it is 2 or more;
//   * 0x08810010 is run for the three sound parameters at S+0xD0 / +0xD4 / +0xD8 with P+0x8C (the throttle);
//   * a throttle that moved (|S+0x26C - P+0x8C| > 0) re-arms the countdown S+0x278 (0 when the throttle is 0, otherwise
//     11 - (delta * P+0x90) / 10, at least 2); the three sound objects at S+0x180.. are told to restart (slots 0x1A8 and
//     0x08A0F0CC); a live mode (P+0xA8 > 0) reports through 0x08ABC4C4 with the debug names at 0x08C98778 / 0x08C98C48;
//     S+0x26C takes the throttle; while the countdown runs it only counts down;
//   * the step counter S+0x274 follows trunc(P+0xB0 * 10): up by 0x0880DC94(S, i) for every new step, down by
//     0x0880DBCC(S, i % 10) while the target is below 10;
//   * the three voice records S+0x6C / +0x68 / +0x64 and the two layers 0x08812198(S, S+0x60 / S+0x5C ...) follow the flags
//     P+0x94, P+0x9C, P+0x108 and P+0x110, with a dictionary lookup (S+0x88, 0x08A7BFD0) of the name at 0x08C98878 when
//     P+0x108 is set; S+0x0C / S+0x0D keep P+0x110 / P+0x108 as bytes.
// A guest `jal` is made through call_keep (the callees read their arguments from the registers set here only).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08815DBC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEnterMode1 = 0x0880F6B0u;
constexpr u32 kEnterModeHigh = 0x0880F7E0u;
constexpr u32 kApplyParameter = 0x08810010u;
constexpr u32 kTraceParameter = 0x08ABC4C4u;
constexpr u32 kStepUp = 0x0880DC94u;
constexpr u32 kStepDown = 0x0880DBCCu;
constexpr u32 kSetVoice = 0x08810FACu;
constexpr u32 kSetLayer = 0x08812198u;
constexpr u32 kSetLevel = 0x088103DCu;
constexpr u32 kRestartSound = 0x08A0F0CCu;
constexpr u32 kStringFromName = 0x08A69B3Cu;
constexpr u32 kStringDestroy = 0x08A69D68u;
constexpr u32 kNilRef = 0x08969160u;
constexpr u32 kLookup = 0x08A7BFD0u;
constexpr u32 kRefRelease = 0x08A5B9ECu;
constexpr u32 kLookupName = 0x08C98878u;
constexpr u32 kNameThrottleZero = 0x08C98778u;
constexpr u32 kNameThrottleSet = 0x08C98C48u;

// Allegrex `trunc.w.s`: NaN and values at or above 2^31 give 0x7FFFFFFF, at or below -2^31 give 0x80000000.
s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
              std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

} // namespace
} // namespace big_08815DBC
} // namespace gt::game

