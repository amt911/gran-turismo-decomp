// New batch main-1576: draft-only, unverified. Functions with the shared shape read from the asm of tools.disasm:
//   s0 = *a1; if s0 == 0 return 0;
//   x = inner(a0, a1)                       (a0 and a1 are still the entry values)
//   if func_08A76F20(s0, x) == 0 return 0
//   func_08A5BAD8(a0, *a1)                  (result dropped; *a1 loaded in its delay slot)
//   return 1
// Only the inner target differs per function. The 29 addresses in this batch share the prologue (lw s0 at +0x18,
// calls at +0x24, +0x30 and +0x40) and the same epilogue. 08A2DE64 does not have this shape and is skipped.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1576 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// Returns v0 and leaves it in ctx.gpr[2] as the asm does on every exit path.
u32 test_then_act(Runtime &rt, AllegrexContext &ctx, u32 inner) {
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 s0 = word(rt, a1);
    if (s0 == 0u) {
        ctx.gpr[2] = 0u;
        return 0u;
    }
    const u32 x = call(rt, ctx, inner, {a0, a1});
    if (call(rt, ctx, 0x08A76F20u, {s0, x}) == 0u) {
        ctx.gpr[2] = 0u;
        return 0u;
    }
    call(rt, ctx, 0x08A5BAD8u, {a0, word(rt, a1)});
    ctx.gpr[2] = 1u;
    return 1u;
}

} // namespace
} // namespace new_batch_main_1576
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1576::name, gt::ReturnKind::kind)
