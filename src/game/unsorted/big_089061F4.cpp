// Big function 0x089061F4 (a0 = a holder of five members at +4..+0x14, f12 = a value): the value is scaled by 1000
// (mul.s, then trunc.w.s), added to the word accumulator at 0x08CE9F2C and stored at 0x08CE9F28; each member goes to
// 0x08905984 and then to 0x089061D8; the function ends with a tail call of 0x08905EB4(a0, -1) with f12 = the incoming
// value (the original keeps it in $f20).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089061F4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// Allegrex `trunc.w.s` (toward zero): NaN and anything at or above 2^31 give 0x7FFFFFFF, anything at or below -2^31
// gives 0x80000000.
s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

// A guest call whose v0/v1 stay in the context as the callee left them (a callee that returns early leaves the caller's).
void call_guest_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
}

} // namespace

void func_089061F4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const float value = ctx.fpr[12];
    const u32 scaled = static_cast<u32>(trunc_w_s(psp_mul(value, 1000.0f)));
    put_float(rt, 0x08CE9F28u, value);
    const u32 total = word(rt, 0x08CE9F2Cu) + scaled;
    put(rt, 0x08CE9F2Cu, total);
    ctx.gpr[2] = scaled;  // mfc1 v0 / addu v1: a member callee that returns early leaves them
    ctx.gpr[3] = total;
    for (u32 offset = 4u; offset <= 0x14u; offset += 4u) {
        call_guest_keep(rt, ctx, 0x08905984u, {word(rt, self + offset)});
    }
    for (u32 offset = 4u; offset <= 0x14u; offset += 4u) {
        call_guest_keep(rt, ctx, 0x089061D8u, {word(rt, self + offset)});
    }
    ctx.fpr[12] = value;
    tail_call(ctx, 0x08905EB4u, {self, 0xFFFFFFFFu});
}

} // namespace big_089061F4
} // namespace gt::game

GT_DECOMP(0x089061F4u, gt::game::big_089061F4::func_089061F4, gt::ReturnKind::Word);
