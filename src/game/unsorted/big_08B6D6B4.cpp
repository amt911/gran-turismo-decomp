// Big function 0x08B6D6B4 (2,116 B): the single-float __kernel_rem_pio2f-style argument reduction (weights = the input floats, out = the three
// results, bit = the exponent, count = the input length, table index = the precision, values = the 2/pi digit table). Written from the asm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B6D6B4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call with a float argument in $f12 that answers in $f0: the PSP's `x * 2^n` (0x08B6ECC4) and its floor
// (0x08B663B4), both decompiled already. The integer argument rides in a0.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, s32 argument, float value) {
    const GuestResult result = call_guest(rt, ctx, target, {static_cast<u32>(argument)}, {value});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
} // namespace
} // namespace big_08B6D6B4
} // namespace gt::game

#define BIG08B6D6B4(address, name, kind) GT_DECOMP(address, gt::game::big_08B6D6B4::name, gt::ReturnKind::kind)
