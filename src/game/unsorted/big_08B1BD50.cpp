// Big function 0x08B1BD50 (a0 = the object): a per-update step of a gauge. After the base update (0x08B344E0) the new value
// is read from the member at +0x98 (0x08B1B0F4) and the member at +0x28 is stepped (0x08B1BBEC). The change since the last
// value (+0x84) plus the pending amount (+0x90) goes to +0x8C; when the pending amount reached 1.0 or the value rose, the
// value is quantised to 1/64 (truncated, then scaled back), clamped to 0..1 and stored at +0x88, otherwise +0x8C is
// cleared. The value becomes the last one (+0x84), the pending amount is cleared, the member at +0x78 is stepped
// (0x08B1BC8C) and the function ends as a tail call to 0x08B3457C(object). f20 is the callee-saved register the original
// keeps the value in; the C keeps it in a local, so the caller's f20 is untouched.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B1BD50 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kBaseUpdate = 0x08B344E0u;
constexpr u32 kReadValue = 0x08B1B0F4u;  // (member +0x98): the new value in f0
constexpr u32 kStepMember = 0x08B1BBECu;
constexpr u32 kStepOutput = 0x08B1BC8Cu;
constexpr u32 kFinish = 0x08B3457Cu;     // tail-called with the object

// Allegrex `trunc.w.s`: NaN and anything at or above 2^31 give 0x7FFFFFFF, anything at or below -2^31 gives 0x80000000.
s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

void call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

void func_08B1BD50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, kBaseUpdate, {self});
        call(rt, ctx, kReadValue, {self + 0x98u});
        const float value = ctx.fpr[0];
        call(rt, ctx, kStepMember, {self + 0x28u});
        const float pending = float_at(rt, self + 0x90u);
        const float previous = float_at(rt, self + 0x84u);
        const float scaled = psp_mul(value, 64.0f);
        const float quantised = psp_mul(static_cast<float>(trunc_w_s(scaled)), 0.015625f);
        put_float(rt, self + 0x8Cu, (value + pending) - previous);
        if (1.0f <= pending || previous < value) {
            float clamped = quantised;
            if (clamped < 0.0f) clamped = 0.0f;
            else if (!(clamped < 1.0f)) clamped = 1.0f;
            put_float(rt, self + 0x88u, clamped);
        } else {
            put(rt, self + 0x8Cu, 0u);
        }
        put_float(rt, self + 0x84u, value);
        put(rt, self + 0x90u, 0u);
        call(rt, ctx, kStepOutput, {self + 0x78u});
    }
    tail_call(ctx, kFinish, {self});
}

} // namespace
} // namespace big_08B1BD50
} // namespace gt::game

GT_DECOMP(0x08B1BD50u, gt::game::big_08B1BD50::func_08B1BD50, gt::ReturnKind::Word);
