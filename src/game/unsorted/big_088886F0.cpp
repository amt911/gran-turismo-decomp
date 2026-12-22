// Big function 0x088886F0 (a0 = a pair {owner, control block}): releases the pair.
//
// `owner` (word 0), when set, is told through its vtable slot 8 (a virtual `release`). Then the control block
// (word 1, +4 = use count, +8 = weak count, vtable slot 8 = dispose, slot 0xC = destroy) loses one use; the last user
// calls dispose, drops one weak count (the use holders share one) and, when that was the last one too, ends in a
// tail jump to slot 0xC (destroy). The counts are ll/sc decrements; the return value is the sc success flag, 1.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace big_088886F0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// The ll/sc decrement of a count word: the value before it; the original's v0 then holds 1 (the sc flag).
u32 decrement_count(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 before = word(rt, address);
    put(rt, address, before - 1u);
    ctx.gpr[2] = 1u;
    return before;
}

} // namespace

void func_088886F0(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    const u32 pair = ctx.gpr[4];
    const u32 owner = word(rt, pair);
    if (owner != 0u) call_indirect(rt, ctx, word(rt, word(rt, owner) + 8u), {owner});

    const u32 control = word(rt, pair + 4u);
    if (control == 0u) return;
    if (decrement_count(rt, ctx, control + 4u) != 1u) return;

    call_indirect(rt, ctx, word(rt, word(rt, control) + 8u), {control});
    if (decrement_count(rt, ctx, control + 8u) != 1u) return;

    const u32 vtable = word(rt, control);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = control + 8u;
    tail_call(ctx, word(rt, vtable + 0xCu), {control});
}

} // namespace big_088886F0
} // namespace gt::game

GT_DECOMP(0x088886F0u, gt::game::big_088886F0::func_088886F0, gt::ReturnKind::Word);
