// shape_batch_10: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_10 {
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

// Chooses the three floats by whether +0x1EC is set and goes on to 0x089823F8.
void func_08982BA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = word(rt, self + 0x1ECu);
    ctx.gpr[2] = flag;
    float f12 = 0.0f;
    float f14 = std::bit_cast<float>(0x43000000u);
    if (flag == 0u) {
        f12 = std::bit_cast<float>(0x3E4CCCCDu);
    } else {
        f14 = std::bit_cast<float>(0x461C4000u);
    }
    ctx.fpr[12] = f12;
    ctx.fpr[13] = std::bit_cast<float>(0x3F800000u);
    ctx.fpr[14] = f14;
    gt::tail_call(ctx, 0x089823F8u, {self});
}

// Builds a temporary from the 64-bit value of *a1, makes the a0 result from it and releases it.
void func_088085B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const GuestResult value = call_guest(rt, ctx, 0x08931014u, {word(rt, source), source}, {});
    call(rt, ctx, 0x08A5DEE8u, {frame.at(0x0u), value.a1, value.v0, value.v1});
    call(rt, ctx, 0x08A76ABCu, {self, frame.at(0x0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
    ctx.gpr[2] = self;
}
// func_088085B8 with other constants:
void func_08808640(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const GuestResult value = call_guest(rt, ctx, 0x08930170u, {word(rt, source), source}, {});
    call(rt, ctx, 0x08A5DEE8u, {frame.at(0x0u), value.a1, value.v0, value.v1});
    call(rt, ctx, 0x08A76ABCu, {self, frame.at(0x0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
    ctx.gpr[2] = self;
}

} // namespace shape_batch_10
} // namespace gt::game

#define SHAPE10(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_10::name, gt::ReturnKind::kind)

SHAPE10(0x08982BA4u, func_08982BA4, Word);
SHAPE10(0x088085B8u, func_088085B8, Word);
SHAPE10(0x08808640u, func_08808640, Word);
