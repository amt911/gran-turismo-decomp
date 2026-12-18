// Big function 0x08BAB554: draft repaired against the asm by earlier agents, now with synthetic shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace big_08BAB554 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;


// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same, keeping the callee's `f1` too (a caller reads the float result of a `jal`).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// 0x08BAB554 (a0 = object): the destructor. Vtable 0x08CC1A10 at +0; the three 0x50-byte records from +0x10
// (ignored when the object is at 0xFFFFFFF0) run func_08BAA4E0(word(+0x40), word(+0x44), sp) and release their
// +0x40 through func_08B35254; the member at +0xC gets its virtual 0 (a1 = the word at +8) and both slots are
// cleared; the vtable 0x08CBF368 goes to +0 and the tail call func_08B64654(a0) ends it.
void func_08BAB554(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC1A10u);
    const u32 first = self + 0x10u;
    const u32 slot = self + 8u;
    if (first != 0u && first != self + 0x100u) {
        u32 record = self + 0x100u;
        u32 counter = 3u;
        for (;;) {
            record -= 0x50u;
            call(rt, ctx, 0x08BAA4E0u, {word(rt, record + 0x40u), word(rt, record + 0x44u), frame.at(0u)});
            const u32 member = word(rt, record + 0x40u);
            if (member != 0u) call(rt, ctx, 0x08B35254u, {member});
            if (--counter == 0u) break;
        }
    }
    const u32 member = word(rt, slot + 4u);
    if (member != 0u) {
        call_indirect(rt, ctx, word(rt, word(rt, member)), {member, word(rt, self + 8u)});
        put(rt, slot + 4u, 0u);
        put(rt, self + 8u, 0u);
    }
    put(rt, self, 0x08CBF368u);
    // A plain jal, not a tail jump: the epilogue follows it, so the callee runs with the frame still allocated.
    (void)call_result(rt, ctx, 0x08B64654u, {self});
}

} // namespace
} // namespace big_08BAB554
} // namespace gt::game

GT_DECOMP(0x08BAB554u, gt::game::big_08BAB554::func_08BAB554, gt::ReturnKind::Word);
