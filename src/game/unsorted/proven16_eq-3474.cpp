// New batch main-3474 (draft for the formal proof, tools.equiv). Structured C from tools.disasm.
// Skipped: 08BA9710 (ll/sc refcounts in a loop), 08B57420 (jump table), 088845A0 (ll/sc release), 08B75B04 and 08B754C4 (FPU saves, 0xA50 frame).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3474_p16 {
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

// The release of a block at `block` (its header is 0xC bytes below it). The empty sentinel 0x08D74FD0 is never released.
// The count returned by 0x08B60804 (a0 = block - 4, a1 = -1) decides whether 0x08B8542C frees the header (a1 = scratch).
void release_block(Runtime &rt, AllegrexContext &ctx, u32 block, u32 scratch) {
    const u32 header = block - 0xCu;
    if (header == 0x08D74FD0u) return;
    const s32 count = static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu}));
    if (count <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// 0x08A755B4 (a0 = out, a1 = source, a2 = arg, a3 = last): three temporaries at sp+4, sp+8 and sp+0xC, released in that order.
void func_08A755B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 arg = ctx.gpr[6];
    const u32 last = ctx.gpr[7];
    const u32 sp = ctx.gpr[29];
    const u32 t1 = sp + 4u;
    const u32 t2 = sp + 8u;
    const u32 t3 = sp + 0xCu;
    call(rt, ctx, 0x08A98220u);
    put(rt, out, 0x08CD3AE8u);
    call(rt, ctx, 0x08A7F8E8u, {t1, arg, 0u, 0x08CB0D94u});
    call(rt, ctx, 0x08B88F44u, {t2, t1});
    call(rt, ctx, 0x08BEED1Cu, {t2, 0x08CB0D94u, 2u});
    const u32 inner = word(rt, source);
    const u32 s2 = word(rt, inner + 4u);
    call(rt, ctx, 0x08B88F44u, {t3, t2});
    const u32 r = call(rt, ctx, 0x08B35F60u, {s2});
    call(rt, ctx, 0x08BEED1Cu, {t3, s2, r});
    call(rt, ctx, 0x08A69654u, {out + 0x14u, t3});
    release_block(rt, ctx, word(rt, t3), sp + 2u);
    release_block(rt, ctx, word(rt, t2), sp + 1u);
    release_block(rt, ctx, word(rt, t1), sp);
    call(rt, ctx, 0x08A76ABCu, {out + 0x18u, last});
}

// 0x08A8DE58 (a0 = out, a1 = object): releases the members at +0x68, +0x60, +0x58 and the list at +0x28..+0x50; v0 = out.

// 0x08A9FE54 (a0 = out, a1 = arg): returns 1 when the third temporary was released, else 0.

// 0x089C649C (a0 = object): builds a list in the frame (head at sp+0xC), walks it with the item's virtuals, then the object's virtual at +0x130.

// 0x089C688C (a0 = object): the object's virtual at +0x12C first, then the same list walk as 0x089C649C with the virtual at +0x158.

}  // namespace
}  // namespace new_batch_main_3474_p16
}  // namespace gt::game

#define NEW_MAIN(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3474_p16::name, gt::ReturnKind::kind)
NEW_MAIN(0x08A755B4u, func_08A755B4, Word);
