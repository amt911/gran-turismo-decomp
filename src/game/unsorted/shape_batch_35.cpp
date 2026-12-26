// shape_batch_35: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_35 {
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

// Empty loop counting to the halfword at a0+0x2A.
void func_08AF86BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = rt.memory().load16(ctx.gpr[4] + 0x2Au);
    ctx.gpr[3] = count;
    // The bne's delay slot adds one more on the way out.
    ctx.gpr[2] = count == 0u ? 0u : count + 1u;
}
} // namespace shape_batch_35
} // namespace gt::game

#define SHAPE35(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_35::name, gt::ReturnKind::kind)

SHAPE35(0x08AF86BCu, func_08AF86BC, DoubleWord);
