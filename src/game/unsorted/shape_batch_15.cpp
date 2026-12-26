// shape_batch_15: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_15 {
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
// trunc.w.s as the PSP does it: NaN and overflow saturate.
[[maybe_unused]] s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}
// The FPU's multiply with fs first: of two NaNs the first operand's stays, whichever way the compiler orders `a * b`.
[[maybe_unused]] float mul_keeping_nan(float a, float b) {
    return std::isnan(a) ? std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u) : psp_mul(a, b);
}
// The FPU's add with fs first: of two NaNs the first operand's stays, whichever way the compiler orders `a + b`.
[[maybe_unused]] float add_keeping_nan(float a, float b) {
    return std::isnan(a) ? std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u) : a + b;
}
} // namespace


void func_08B330E0(Runtime &rt, AllegrexContext &ctx) {
    // Static constructor (a0 == 1) and destructor (a0 == 0) of this unit, both with a1 == 0xFFFF.
    const u32 what = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (what == 1u) {
            if (priority != 0xFFFFu) return;
            call(rt, ctx, 0x08B32EC4u, {0x08D691B4u});
            call(rt, ctx, 0x08B218D4u, {0x08D691D0u, word(rt, 0x08CE0D9Cu), 0x08D691B4u});
            const u32 head = word(rt, 0x08D773F0u);
            put(rt, 0x08D773F0u, 0x08D691C8u);
            put(rt, 0x08D691C8u, head);
            put(rt, 0x08D691C8u + 4u, 0x08D691D0u);
            return;
        }
        if (what != 0u || priority != 0xFFFFu) return;
        call(rt, ctx, 0x08B218E8u, {0x08D691D0u});
    }
    tail_call(ctx, 0x08B32F64u, {0x08D691B4u});
}

} // namespace shape_batch_15
} // namespace gt::game

#define SHAPE15(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_15::name, gt::ReturnKind::kind)

SHAPE15(0x08B330E0u, func_08B330E0, Void);
