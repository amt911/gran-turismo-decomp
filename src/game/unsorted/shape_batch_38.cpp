// shape_batch_38: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_38 {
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

// This-adjusting thunk (-8).
void func_08BD2ACC(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BD2ADCu, {ctx.gpr[4] - 0x8u, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// This-adjusting thunk (-8).
void func_08BD2B80(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BD2B90u, {ctx.gpr[4] - 0x8u, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

} // namespace shape_batch_38
} // namespace gt::game

#define SHAPE38(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_38::name, gt::ReturnKind::kind)

SHAPE38(0x08BD2ACCu, func_08BD2ACC, Word);
SHAPE38(0x08BD2B80u, func_08BD2B80, Word);
