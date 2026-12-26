// shape_batch_7: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_7 {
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
// The FPU's multiply with fs first: of two NaNs the first operand's stays, whichever way the compiler orders `a * b`.
[[maybe_unused]] float mul_keeping_nan(float a, float b) {
    return std::isnan(a) ? std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u) : psp_mul(a, b);
}
} // namespace

// Picks one of two vectors (and its factor) by the flag at +0xC8 and applies it.
void func_089C1AB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = rt.memory().load8(self + 0xC8u);
    float factor = 1.0f;
    u32 vector = self + 0x80u;
    ctx.gpr[2] = flag;
    if (flag == 0u) {
        factor = float_at(rt, self + 0xA0u);
        vector = self + 0x90u;
    }
    ctx.fpr[12] = factor;
    gt::tail_call(ctx, 0x089C1A1Cu, {self, vector});
}

// Picks one of two vectors (and its factor) by the flag at +0xC8 and applies it.
void func_089C1A88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = rt.memory().load8(self + 0xC8u);
    float factor = 1.0f;
    u32 vector = self + 0x80u;
    ctx.gpr[2] = flag;
    if (flag != 0u) {
        factor = float_at(rt, self + 0xA0u);
        vector = self + 0x90u;
    }
    ctx.fpr[12] = factor;
    gt::tail_call(ctx, 0x089C1A1Cu, {self, vector});
}

} // namespace shape_batch_7
} // namespace gt::game

#define SHAPE7(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_7::name, gt::ReturnKind::kind)

SHAPE7(0x089C1AB0u, func_089C1AB0, Word);
SHAPE7(0x089C1A88u, func_089C1A88, Word);
