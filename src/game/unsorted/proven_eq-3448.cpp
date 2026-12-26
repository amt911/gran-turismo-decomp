// New batch main-session 3448 (for the equivalence proof). Twenty 16-instruction shapes, structured C from tools.disasm.
// Each one: a frame of 0x10, one call to a guest helper with (a0, 0x08CF6ED8) whose result is dropped, then a tail call of
// the next function with (a0, a1). s0/s1 hold a1/a0 across the call and are restored, so they are not touched here.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3448 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The shared shape: the first call gets (self, 0x08CF6ED8) and its v0 is kept for the exit; then `tail` runs with (self, other).
void call_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first_call, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, first_call, {self, 0x08CF6ED8u});
    }
    tail_call(ctx, tail, {self, other});
}

} // namespace
} // namespace new_batch_main_3448
} // namespace gt::game

#define NEW(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3448::name, gt::ReturnKind::kind)
