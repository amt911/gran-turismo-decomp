// 0x088E7894: from the equivalence fuzzer's draft, re-read against the asm and verified with synthetic cases (see the commit).
//
// a0 = self, a1..a3 = arguments, f12 = scale. The object at word(a0) hands +0x148 (a handle) and +0x14C (asked through
// 0x088F8D58), word(a0) itself through 0x088DAF88. The handle's virtual +0x30 gets eight arguments (a1..a3, 0, 0, the
// 0x088F8D58 answer, the 0x088DAF88 answer), then +0x44 gets a1 and the scale times 0x3E8E38E4, then the 0x088F8D58
// answer's +0x1C gets 1, and the function ends in a tail call of that answer's +0x10 with 0, made at the caller's sp
// (the frame's release sits in the `jr $t9` delay slot).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088E7894 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

void func_088E7894(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    const float scale = ctx.fpr[12];
    u32 inner = 0u;
    u32 table = 0u;
    u32 finish = 0u;
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 owner = word(rt, self);
        const u32 handle = word(rt, owner + 0x148u);  // the `jal` delay slot: read before 0x088F8D58 runs
        inner = call(rt, ctx, 0x088F8D58u, {word(rt, owner + 0x14Cu)});
        const u32 target = word(rt, word(rt, handle) + 0x30u);  // likewise before 0x088DAF88
        const u32 patch = call(rt, ctx, 0x088DAF88u, {word(rt, self)});
        // a2, a3 and t0-t3 stay as the first call left them for the later calls and the tail jump.
        ctx.gpr[6] = second;
        ctx.gpr[7] = third;
        ctx.gpr[8] = 0u;
        ctx.gpr[9] = 0u;
        ctx.gpr[10] = inner;
        ctx.gpr[11] = patch;
        call_indirect(rt, ctx, target, {handle, first, second, third, 0u, 0u, inner, patch});
        const u32 handle_table = word(rt, handle);
        ctx.gpr[2] = handle_table;
        call_indirect(rt, ctx, word(rt, handle_table + 0x44u), {handle, first},
                      {psp_mul(scale, std::bit_cast<float>(std::uint32_t{0x3E8E38E4u}))});
        const u32 setup_table = word(rt, inner);
        ctx.gpr[6] = setup_table;
        call_indirect(rt, ctx, word(rt, setup_table + 0x1Cu), {inner, 1u});
        table = word(rt, inner);
        finish = word(rt, table + 0x10u);
    }
    // The original jumps with the table in v1 and the target in t9, sp already back at the caller's.
    ctx.gpr[3] = table;
    ctx.gpr[25] = finish;
    tail_call(ctx, finish, {inner, 0u});
}

} // namespace
} // namespace big_088E7894
} // namespace gt::game

GT_DECOMP(0x088E7894u, gt::game::big_088E7894::func_088E7894, gt::ReturnKind::Word);
