// shape_batch_37: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_37 {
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

// The PSP FPU answers 0x7FC00000 for invalid operations, the host 0xFFC00000.
[[maybe_unused]] float psp_nan() { return std::bit_cast<float>(0x7FC00000u); }
[[maybe_unused]] float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return psp_nan();
    return a + b;
}
[[maybe_unused]] float psp_sub(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return psp_nan();
    return a - b;
}
[[maybe_unused]] float psp_div(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return psp_nan();
    return a / b;
}
[[maybe_unused]] float psp_sqrt(float a) { return a < 0.0f ? psp_nan() : std::sqrt(a); }
} // namespace

} // namespace shape_batch_37
} // namespace gt::game

#define SHAPE37(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_37::name, gt::ReturnKind::kind)

