// shape_batch_8: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_8 {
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

// Feeds the 64-bit answer of 08B77BF4 to 08B71EC8.
void func_08A697F0(Runtime &rt, AllegrexContext &ctx) {
    gt::GuestFrame frame(ctx, 0x10u);
    const u32 holder = word(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[2] = holder;
    call(rt, ctx, 0x08B77BF4u, {word(rt, holder + 0x4u)});
    call(rt, ctx, 0x08B71EC8u, {ctx.gpr[2], ctx.gpr[3]});
}

} // namespace shape_batch_8
} // namespace gt::game

#define SHAPE8(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_8::name, gt::ReturnKind::kind)

SHAPE8(0x08A697F0u, func_08A697F0, Word);
