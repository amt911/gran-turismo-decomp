// Big function 0x089E67FC: draft repaired against the asm by earlier agents, now with synthetic shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace big_089E67FC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;


u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 089E67FC: destructor-shaped: resets the vtable, releases the tail chain and the members, then the base.
void func_089E67FC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 sp = ctx.gpr[29];
    put(rt, self, 0x08CC93B0u);
    put(rt, self + 0x38u, 0x08CC9608u);
    const u32 chain = word(rt, self + 0x1E0u);
    const u32 s0 = chain - 0xCu;
    if (s0 != 0x08D74FD0u) {
        const u32 r = call(rt, ctx, 0x08B60804u, {chain - 4u, 0xFFFFFFFFu});
        ctx.gpr[5] = 0xFFFFFFFFu;  // addiu a1, zero, -1 (jal delay slot): a1 stays -1 for the calls below
        if (static_cast<s32>(r) <= 0) {
            ctx.gpr[5] = sp + 1u;  // addiu a1, sp, 1 (delay slot)
            call(rt, ctx, 0x08B8542Cu, {s0, sp + 1u});
        }
    }
    call(rt, ctx, 0x08A5B9ECu, {self + 0x190u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x18Cu});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x188u});
    const u32 s2 = self + 0x168u;
    call(rt, ctx, 0x08A5B9ECu, {self + 0x184u});
    if (s2 != 0u) {
        u32 p = self + 0x180u;
        while (p != s2) {
            p -= 0xCu;
            call(rt, ctx, 0x08C02614u, {word(rt, p), word(rt, p + 4u), sp});
            const u32 v0r = word(rt, p);
            const u32 end = word(rt, p + 8u);
            const u32 cnt = static_cast<u32>(static_cast<s32>(end - v0r) >> 2);
            ctx.gpr[2] = v0r;
            ctx.gpr[6] = 4u;  // addiu a2, zero, 4
            ctx.gpr[5] = cnt << 2;  // sll a1, a1, 2 sits in the beqz's delay slot: it runs on both paths
            if (v0r != 0u) call(rt, ctx, 0x08A5BC54u, {v0r, cnt << 2, 4u});
        }
    }
    call(rt, ctx, 0x08A5B9ECu, {self + 0x15Cu});
    call(rt, ctx, 0x0899AFCCu, {self});
}

} // namespace
} // namespace big_089E67FC
} // namespace gt::game

GT_DECOMP(0x089E67FCu, gt::game::big_089E67FC::func_089E67FC, gt::ReturnKind::Word);
