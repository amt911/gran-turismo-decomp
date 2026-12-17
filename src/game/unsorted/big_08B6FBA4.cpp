// 0x08B6FBA4 (a0:a1 = n, a2:a3 = d, both signed 64-bit; v0:v1 = n % d): libgcc's __moddi3.
//
// The original takes the magnitudes of both operands (the negation is a `negu` of the low word with a borrow into
// the high one), reduces the dividend with the core of __udivmoddi4 (the 32-bit `divu` steps of longlong.h's
// udiv_qrnnd, a normalising shift found with the leading-zero table at 0x08C966C8) and gives the result the sign of
// the dividend: s4 is -1 only when the dividend was negative, and the divisor's sign is dropped.
//
// A zero divisor reaches `divu $zero, 1, d0` guarded by `bnez d0`, and the fall-through is `break 0, 7` at
// 0x08B6FFDC, the CPU's divide-by-zero trap: the thread dies there and nothing is returned. The recompiler lowers
// it to rt.unsupported (the runtime stops) and so does this function. The other `break`s of the body (0x08B6FC6C,
// 0x08B6FC98, 0x08B6FCCC ...) guard a `divu` by the normalised divisor's high half, which is never zero once the
// divisor is not, so they are dead and have no code here.
//
// The draft that preceded this one claimed a zero divisor answers 0xFFFFFFFF and reduces modulo that; the asm shows
// the trap instead.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"

#include <cstdint>

namespace gt::game {
namespace big_08B6FBA4 {
namespace {

using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using s32 = std::int32_t;

constexpr u32 kDivideByZeroBreak = 0x08B6FFDCu;
constexpr u32 kBreakInstruction = 0x000001CDu;  // break 0, 7

void func_08B6FBA4(Runtime &rt, AllegrexContext &ctx) {
    const u64 dividend = (u64{ctx.gpr[5]} << 32) | ctx.gpr[4];
    const u64 divisor = (u64{ctx.gpr[7]} << 32) | ctx.gpr[6];
    const bool negative = static_cast<s32>(ctx.gpr[5]) < 0;
    const u64 n = negative ? 0u - dividend : dividend;
    const u64 d = static_cast<s32>(ctx.gpr[7]) < 0 ? 0u - divisor : divisor;
    if (d == 0u) {
        rt.unsupported(kDivideByZeroBreak, kBreakInstruction, "break 0, 7: 64-bit remainder by zero");
        return;
    }
    u64 r = n % d;
    if (negative) r = 0u - r;
    ctx.gpr[2] = static_cast<u32>(r);
    ctx.gpr[3] = static_cast<u32>(r >> 32);
}

} // namespace
} // namespace big_08B6FBA4
} // namespace gt::game

GT_DECOMP(0x08B6FBA4u, gt::game::big_08B6FBA4::func_08B6FBA4, gt::ReturnKind::DoubleWord);
