// Big function 0x0899796C: draft repaired against the asm by earlier agents, now with synthetic shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace big_0899796C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;


// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x224 (0x0899796C, a0 = object): stores the two vtables (0x08CCBE20 at +0, 0x08CCC078 at +0x38), destroys the two
// members at +0x184 and +0x180 (0x08A5B9EC), releases the two 0xC-byte vectors at this+0x164 and this+0x158 in that
// order (0x08BF0F4C / 0x08A5BC54), the member at +0x154 when it is not null, and goes on in 0x08994D78(object).
void func_0899796C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CCBE20u);
    put(rt, self + 0x38u, 0x08CCC078u);
    call(rt, ctx, 0x08A5B9ECu, {self + 0x184u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x180u});
    if (self + 0x158u != self + 0x170u) {
        // Two 0xC-byte vectors, the one at +0x164 first and then the one at +0x158 (the original walks s0 down by 0xC).
        for (u32 record = self + 0x164u; record >= self + 0x158u; record -= 0xCu) {
            call(rt, ctx, 0x08BF0F4Cu, {word(rt, record), word(rt, record + 4u), frame.at(0u)});
            const u32 begin = word(rt, record);
            // a1 / a2 are set before the null test (its delay slot), so they stay set whether or not the release follows.
            const u32 bytes = static_cast<u32>(static_cast<s32>(word(rt, record + 8u) - begin) >> 2) << 2;
            ctx.gpr[5] = bytes;
            ctx.gpr[6] = 4u;
            if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
        }
    }
    const u32 member = word(rt, self + 0x154u);
    if (member != 0u) call(rt, ctx, 0x08A5B930u, {member});
    call(rt, ctx, 0x08994D78u, {self});
}

} // namespace
} // namespace big_0899796C
} // namespace gt::game

GT_DECOMP(0x0899796Cu, gt::game::big_0899796C::func_0899796C, gt::ReturnKind::Word);
