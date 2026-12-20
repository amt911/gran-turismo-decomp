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

void func_089E6EEC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 ref = frame.at(0);
    call_keep(rt, ctx, 0x08969188u, {ref, 0x08CF6ED8u});
    call_keep(rt, ctx, 0x089E6218u, {self, argument, ref});
    call_keep(rt, ctx, 0x08A5B9ECu, {ref});
    const s32 pending = static_cast<s32>(word(rt, self + 0x1A4u));
    if (pending >= 0 && word(rt, self + 0x19Cu) != static_cast<u32>(pending)) {
        const u32 marked = call_keep(rt, ctx, 0x089E6E60u, {self, static_cast<u32>(pending)}).v0;
        if (marked != 0u) call_keep(rt, ctx, 0x089E6D0Cu, {self, word(rt, self + 0x1A4u), 0u});
        const s32 current = static_cast<s32>(word(rt, self + 0x19Cu));
        if (current >= 0)
            call_keep(rt, ctx, 0x089E6D0Cu, {self, static_cast<u32>(current), word(rt, self + 0x150u) & 1u});
        put(rt, self + 0x1D8u, 1u);
    }
    put(rt, self + 0x1A4u, 0xFFFFFFFFu);
    ctx.gpr[2] = 0xFFFFFFFFu;
}

} // namespace
} // namespace big_089E6EEC
} // namespace gt::game

GT_DECOMP(0x089E6EECu, gt::game::big_089E6EEC::func_089E6EEC, gt::ReturnKind::Word);
