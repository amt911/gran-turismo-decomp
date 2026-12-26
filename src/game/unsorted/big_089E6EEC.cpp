// 0x089E6EEC (a0 = this, a1 = an argument of 0x089E6218): runs 0x089E6218(this, a1, ref) on a fresh null Ref, releases
// it, then settles the pending slot at this+0x1A4: when it is >= 0 and differs from the current one at this+0x19C,
//   * 0x089E6E60(this, pending) (the slot's record has bit 0x80000 set in its +0x20 flags) clears that bit of the pending
//     slot's record through 0x089E6D0C(this, pending, 0);
//   * the current slot (when >= 0) gets the bit set from the low bit of this+0x150 through 0x089E6D0C;
//   * this+0x1D8 = 1.
// The pending slot is then reset to -1. The 0x08969188 initialiser copies the null holder at 0x08CF6ED8 into the Ref.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089E6EEC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

} // namespace
} // namespace big_089E6EEC
} // namespace gt::game

