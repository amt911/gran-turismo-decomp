// shape_batch_12: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_12 {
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

// float->int as trunc.w.s does it.
namespace {
[[maybe_unused]] s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}
// A guest call with float arguments; v0, v1 and f0 are left as the callee did.
[[maybe_unused]] float call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                              std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
} // namespace

// Formats a number taken from the source's float and builds the object from that text.
void func_08A87B50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(0x1u);
    call_f(rt, ctx, 0x08B70F28u, {self, source}, {float_at(rt, source + 0x14u)});
    const u32 low = ctx.gpr[2];
    const u32 high = ctx.gpr[3];
    call(rt, ctx, 0x08B3767Cu, {text, 0x20u, 0x08CB19BCu, ctx.gpr[7], low, high});
    call(rt, ctx, 0x08B85EB8u, {self, text, frame.at(0x0u)});
    ctx.gpr[2] = self;
}

} // namespace shape_batch_12
} // namespace gt::game

#define SHAPE12(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_12::name, gt::ReturnKind::kind)

SHAPE12(0x08A87B50u, func_08A87B50, Word);
