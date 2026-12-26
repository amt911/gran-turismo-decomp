// Main-session batch 1580: twenty-eight function-local statics behind the one-time guard pair func_08B6441C /
// func_08B64494, and the two "both objects agree" flag helpers func_08B21FDC / func_08B22054.
// Hand-written structured C from `tools.disasm`; row words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1580 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// func_08B6441C acquires the guard, func_08B64494 releases it.
constexpr u32 kGuardAcquire = 0x08B6441Cu;
constexpr u32 kGuardRelease = 0x08B64494u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// A function-local static built once: a non-zero guard byte at `guard` skips the work; otherwise func_08B6441C(guard)
// acquires it and, when it answers non-zero, the word at `slot` becomes `value` at +0 and func_08B64494(guard) releases
// it. Every path answers v0 = slot; s0 / s1 are scratch in the original and restored, so they are left alone here.
void guarded_static(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 slot, u32 value) {
    GuestFrame frame(ctx, 0x10u);
    if (signed_byte(rt, guard) == 0 && call(rt, ctx, kGuardAcquire, {guard}) != 0u) {
        put(rt, slot, value);
        call(rt, ctx, kGuardRelease, {guard});
    }
    ctx.gpr[2] = slot;
}

} // namespace
} // namespace new_batch_main_1580
} // namespace gt::game

#define NEW1580(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1580::name, gt::ReturnKind::kind)
