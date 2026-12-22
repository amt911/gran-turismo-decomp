// Big function 0x08A26F3C (a0 = a timed object guarded by an LwMutex at its start; a1 = the "keep the stored value" flag): takes
// the object's mutex (0x08B344E0), then settles the value it answers.
//   * With the running byte at +0x2C set, the result is the negated answer of 0x08B0D4B8 (a poll of the registered
//     listeners at 0x08D7734C: 0 when none says yes); an answer of 0 gives 0 when the byte at +0x2D is set and -2 when not.
//   * With it clear and a1 == 0, the stored value at +0x34 is refreshed first: 0x08B0D678's float, times 100 and 10000,
//     truncated and capped at 999999 (0xF423F).
// The mutex is released (0x08B3457C); a word at +0x28 (the attached object) is then dropped through 0x08A26ED8 when the
// object was running or a1 is clear, after the registered listeners have been told (0x08B0D828) when a1 is set. A result of
// 0 becomes the stored value at +0x34.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A26F3C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kLockMutex = 0x08B344E0u;       // sceKernelLockLwMutex (a0 = the work area)
constexpr u32 kUnlockMutex = 0x08B3457Cu;     // sceKernelUnlockLwMutex
constexpr u32 kPollListeners = 0x08B0D4B8u;   // 0 when no registered listener answers
constexpr u32 kReadValue = 0x08B0D678u;       // the current value as a float in $f0
constexpr u32 kNotifyListeners = 0x08B0D828u;
constexpr u32 kDetach = 0x08A26ED8u;          // drops the object at +0x28

void func_08A26F3C(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const bool keep = (ctx.gpr[5] & 0xFFu) != 0u;

    (void)call_guest(rt, ctx, kLockMutex, {self});
    const bool running = rt.memory().load8(self + 0x2Cu) != 0u;
    s32 result = 0;
    if (running) {
        result = -static_cast<s32>(call_guest(rt, ctx, kPollListeners, {}));
        if (result == 0) result = rt.memory().load8(self + 0x2Du) != 0u ? 0 : -2;
    } else if (!keep) {
        const float value = call_guest(rt, ctx, kReadValue, {}, {}).f0;
        const float scaled = value * 100.0f * 10000.0f;
        const s32 stored = static_cast<s32>(ctx.fpu_float_to_word(scaled, 1u));
        put(rt, self + 0x34u, static_cast<u32>(stored < 0xF423F ? stored : 0xF423F));
    }
    (void)call_guest(rt, ctx, kUnlockMutex, {self});

    if (word(rt, self + 0x28u) != 0u) {
        if (keep) {
            (void)call_guest(rt, ctx, kNotifyListeners, {});
            (void)call_guest(rt, ctx, kDetach, {self});
        } else if (running) {
            (void)call_guest(rt, ctx, kDetach, {self});
        }
    }
    ctx.gpr[2] = result != 0 ? static_cast<u32>(result) : word(rt, self + 0x34u);
}

} // namespace
} // namespace big_08A26F3C
} // namespace gt::game

GT_DECOMP(0x08A26F3Cu, gt::game::big_08A26F3C::func_08A26F3C, gt::ReturnKind::Word);
