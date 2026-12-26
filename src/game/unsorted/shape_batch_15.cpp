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


} // namespace shape_batch_15
} // namespace gt::game

#define SHAPE15(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_15::name, gt::ReturnKind::kind)

