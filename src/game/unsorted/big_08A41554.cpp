// Big function 0x08A41554: draft repaired against the asm by earlier agents, now with synthetic shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace big_08A41554 {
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

// 0x08A41554 (a0 = object returned and read at +0, a1 = list): walks the list from *(a1+0x38) to the sentinel
// a1+0x30; for each node builds a temporary from its +0x10 and pushes it into the vector at (*(a0))+0x14.
void func_08A41554(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 container = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 sp = ctx.gpr[29];
    call(rt, ctx, 0x08A98A70u, {self, container});
    u32 node = word(rt, container + 0x38u);
    const u32 sentinel = container + 0x30u;
    while (node != sentinel) {
        const u32 object = word(rt, self);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CADBF4u});
        const u32 member = object + 0x14u;
        call(rt, ctx, 0x08A6D2D4u, {sp, node + 0x10u});
        bool empty_slot = false;  // begin == 0: a1 / a2 = sp stay set from the branch delay slots until 0x08A5B9EC
        const u32 begin = word(rt, member + 4u);
        const u32 end = word(rt, member + 8u);
        if (begin != end) {
            if (begin != 0u) {
                call(rt, ctx, 0x08A76ABCu, {begin, sp, sp});  // a2 = sp is set in the beq's delay slot
                put(rt, member + 4u, word(rt, member + 4u) + 4u);
            } else {
                put(rt, member + 4u, 4u);
                empty_slot = true;
            }
        } else {
            call(rt, ctx, 0x08B8A03Cu, {member, begin, sp});  // a1 = the vector begin, a2 = sp (delay slot)
        }
        if (empty_slot) call(rt, ctx, 0x08A5B9ECu, {sp, sp, sp});
        else call(rt, ctx, 0x08A5B9ECu, {sp});
        node = call(rt, ctx, 0x08B5F16Cu, {node});
    }
    ctx.gpr[2] = self;
}

} // namespace
} // namespace big_08A41554
} // namespace gt::game

GT_DECOMP(0x08A41554u, gt::game::big_08A41554::func_08A41554, gt::ReturnKind::Word);
