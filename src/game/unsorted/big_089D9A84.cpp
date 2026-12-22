// Big function 0x089D9A84: draft repaired against the asm by earlier agents, now with synthetic shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace big_089D9A84 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;


// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the
// next instruction sees, and a callee that writes no v0 hands the previous one on to the code after it.
GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// add.s with a NaN operand: the second NaN operand when both are, quieted (the order the original's addition evaluates in), else the sum.
float add_single(float a, float b) {
    if (std::isnan(b)) return std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u);
    if (std::isnan(a)) return std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u);
    return a + b;
}

// The same where the first operand's NaN wins (the original's second sum keeps the NaN of the partial sum).
float add_single_first(float a, float b) {
    if (std::isnan(a)) return std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u);
    if (std::isnan(b)) return std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u);
    return a + b;
}

// 0x089D9A84 (a0 = this): 0x089D83F4 answers the float stored at +0x98 (and the word +0x94 is cleared), the virtual
// +0x1C8 answers a count, the count is walked from the index at +0xA4: the virtual +0x1D4 answers an object whose
// three floats at +0xC..+0x14 are summed onto the float at +0x98 and stored there; the walk stops when the float
// at +0x90 is below the sum. v0 ends as the last virtual's object pointer, or count - 1 when the walk reached the
// count, or the count itself when it was not above zero.
void func_089D9A84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    put(rt, self + 0x94u, 0u);
    const GuestResult start = call(rt, ctx, 0x089D83F4u, {self});
    put_float(rt, self + 0x98u, start.f0);
    const u32 count = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x1C8u), {self, ctx.gpr[5]});
    put(rt, self + 0xA4u, 0u);
    u32 index = 0u;
    if (static_cast<s32>(count) > 0) {
        for (;;) {
            const float previous = float_at(rt, self + 0x98u);
            const u32 vtable = word(rt, self);
            const u32 flag = rt.memory().load8(self + 0x8Cu);
            put_float(rt, self + 0x94u, previous);
            const u32 object_slot = word(rt, vtable + 0x1D4u);
            u32 argument = index;
            if (flag != 0u) {
                const u32 answer = call_indirect(rt, ctx, word(rt, vtable + 0x1C8u), {self, index});
                argument = answer - index - 1u;
            }
            const u32 object = call_indirect(rt, ctx, object_slot, {self, argument});
            const float sum = add_single_first(add_single_first(float_at(rt, object + 0xCu), float_at(rt, object + 0x10u)),
                                               float_at(rt, object + 0x14u));
            const float value = add_single(previous, sum);
            put_float(rt, self + 0x98u, value);
            if (float_at(rt, self + 0x90u) < value) {
                index = word(rt, self + 0xA4u);
                ctx.gpr[2] = object;  // v0 stays the last virtual's answer
                break;
            }
            index = word(rt, self + 0xA4u) + 1u;
            put(rt, self + 0xA4u, index);
            if (static_cast<s32>(index) >= static_cast<s32>(count)) {
                ctx.gpr[2] = 0u;  // slt v0, s1, s3 left a zero
                break;
            }
        }
    } else {
        index = word(rt, self + 0xA4u);
        ctx.gpr[2] = count;
    }
    if (count == index) {
        ctx.gpr[2] = index - 1u;
        put(rt, self + 0xA4u, ctx.gpr[2]);
    }
}

} // namespace
} // namespace big_089D9A84
} // namespace gt::game

GT_DECOMP(0x089D9A84u, gt::game::big_089D9A84::func_089D9A84, gt::ReturnKind::Word);
