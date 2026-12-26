// New batch (main session 1581): function-local static registration guards and one vtable probe, written as structured C
// from `tools.disasm`. Every body keeps the original's exits (`v0` on each path), the call order and the call's delay
// slot, and a callee-saved register the original keeps a value in is a plain local here.
// Input shapes for the synthetic generator: /home/andres/repos/gt-ops/shapes/shapes_main1581.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1581 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0`, `v1`, `f0` and `a1` hold what the callee left, as after the original's `jal`.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result;
}

// A function-local static's one-time guard (0x08BAD4C8 and its 28 twins): `lb a1, flag` gates construction. When the
// flag is zero, 0x08B6441C is called with the flag's address; if it answers non-null the destructor entry `ctor` is
// stored in `slot` and 0x08B64494 runs with the same a0. The answer is `slot` on every path (v0 = s1), and a1 is the
// flag byte on the untouched path, the last callee's otherwise.
u32 static_guard(Runtime &rt, AllegrexContext &ctx, u32 flag, u32 slot, u32 ctor) {
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = slot;
    const s32 guard = static_cast<std::int8_t>(rt.memory().load8(flag));
    ctx.gpr[5] = static_cast<u32>(guard);
    if (guard == 0) {
        if (call_result(rt, ctx, 0x08B6441Cu, {flag}).v0 != 0u) {
            put(rt, slot, ctor);
            call_result(rt, ctx, 0x08B64494u, {flag});
        }
    }
    ctx.gpr[2] = answer;
    return answer;
}

// 0x088E5750 (a0 = holder): the word at a0's +0 is an object whose vtable slot 0x38 is called. A zero answer, a zero
// byte at +0x523, a +0x548 word of -1, or a +0x548 / +0x54C mismatch each answer 1; otherwise +0x550 decides (0 when
// the signed word is below 2). v1 is the +0x548 word on the paths that read it, and a1 equals v0 on every exit.

} // namespace
} // namespace new_batch_main_1581
} // namespace gt::game

#define NEW1581(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1581::name, gt::ReturnKind::kind)
