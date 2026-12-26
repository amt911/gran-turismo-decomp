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

} // namespace
} // namespace big_089D9A84
} // namespace gt::game

