// big functions batch 7: 0x08944AAC (2,868 bytes, 717 instructions; a0 = the object, a1/a2/a3/t0/t1 = five float output pointers),
// written by hand from `tools.disasm`. Delay slots are read as "before the branch / call": a value computed in a `jal` delay slot is
// computed from what the registers held *before* the call. Float arguments go in $f12..$f15. No names: none has evidence beyond the
// access shapes in the comments.
//
// The float physics of one suspension corner: it builds two per-side records (a lookup plus a scaled sample), counts the object's
// entries at +0x170 and, per entry, deepens a distance over three substeps (min with a threshold), keeps the largest, then runs a
// second three-step pass over the two sides' lateral values and writes five clamped outputs.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08944AAC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose v0 / v1 / f0 become the caller's registers, as after the `jal`: a callee that never writes v0
// hands the previous one on to the code after it.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments, {}).v0;
}
// The integer argument registers set like the original sets them before the `jal`, and the float ones from $f12.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 19u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments, float_arguments);
}
// `c.lt.s` chains the compiler emits for a clamp to [0, 1]: a NaN answer stays NaN, as the PSP's compares leave it.
// neg.s: flips the sign bit, NaN included. Kept out of line so the compiler cannot fold the negation into the
// multiplication before it (that keeps a NaN's sign, which the original's bit flip does not).
[[gnu::noinline]] float neg_s(float value) { return std::bit_cast<float>(std::bit_cast<u32>(value) ^ 0x80000000u); }

float clamp_unit(float value) {
    if (1.0f < value) return 1.0f;
    if (value < 0.0f) return 0.0f;
    return value;
}

} // namespace
} // namespace big_08944AAC
} // namespace gt::game

#define BIG08944AAC(address, name, kind) GT_DECOMP(address, gt::game::big_08944AAC::name, gt::ReturnKind::kind)
