// New batch main-3474 (draft for the formal proof, tools.equiv). Structured C from tools.disasm.
// Skipped: 08BA9710 (ll/sc refcounts in a loop), 08B57420 (jump table), 088845A0 (ll/sc release), 08B75B04 and 08B754C4 (FPU saves, 0xA50 frame).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3474_s3 {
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

// 0x08A8DE58 (a0 = out, a1 = object): releases the members at +0x68, +0x60, +0x58 and the list at +0x28..+0x50; v0 = out.

// A guest call that keeps $a1 as the callee left it (the next call reads it) alongside v0 / v1.
u32 callr(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult r = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = r.v0;
    ctx.gpr[3] = r.v1;
    ctx.gpr[5] = r.a1;
    return r.v0;
}

// release_block with $a1 tracked through its calls.
void release_block_r(Runtime &rt, AllegrexContext &ctx, u32 block, u32 scratch) {
    const u32 header = block - 0xCu;
    if (header == 0x08D74FD0u) return;
    const s32 count = static_cast<s32>(callr(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu}));
    if (count <= 0) callr(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// 0x08A9FE54 (a0 = out, a1 = arg): returns 1 when the third temporary was released, else 0.
void func_08A9FE54(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 out = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 sp = ctx.gpr[29];
    const u32 t1 = sp + 0xCu;
    const u32 t2 = sp + 0x10u;
    const u32 t3 = sp + 0x14u;
    const u32 t4 = sp + 8u;
    const u32 t5 = sp + 4u;
    callr(rt, ctx, 0x08B85EB8u, {t1, arg, sp + 1u});
    const u32 s1 = callr(rt, ctx, 0x08A69530u, {t1});
    release_block_r(rt, ctx, word(rt, t1), sp);
    if (s1 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    callr(rt, ctx, 0x08A9DD14u, {t2});
    callr(rt, ctx, 0x08A76AA0u, {t3});
    const u32 w2 = word(rt, t2);
    if (w2 == 0u) callr(rt, ctx, 0x08A5BB7Cu, {0x08CB277Cu});
    const u32 q = callr(rt, ctx, 0x08A9BD30u, {w2});
    const u32 item = word(rt, q);
    if (item == 0u) callr(rt, ctx, 0x08A5BB7Cu, {0x08CB2784u});
    callr(rt, ctx, 0x08A69B3Cu, {t4, arg});
    callr(rt, ctx, 0x08A7BFD0u, {item, t3, t4});
    callr(rt, ctx, 0x08A69D68u, {t4});
    const u32 t3_val = word(rt, t3);
    u32 result = 0u;
    if (t3_val != 0u) {
        const u32 v = callr(rt, ctx, 0x08A98330u);
        const u32 r = callr(rt, ctx, 0x08A76F20u, {t3_val, v});
        if (r != 0u) {
            callr(rt, ctx, 0x08A98674u, {t5, t3});
            const u32 w5 = word(rt, t5);
            ctx.gpr[5] = w5;
            if (out != t5) callr(rt, ctx, 0x08A5BAD8u, {out, w5});
            callr(rt, ctx, 0x08A5B9ECu, {t5});
            result = 1u;
        }
    }
    callr(rt, ctx, 0x08A5B9ECu, {t3});
    callr(rt, ctx, 0x08A5B9ECu, {t2});
    ctx.gpr[2] = result;
}

// 0x089C649C (a0 = object): builds a list in the frame (head at sp+0xC), walks it with the item's virtuals, then the object's virtual at +0x130.

// 0x089C688C (a0 = object): the object's virtual at +0x12C first, then the same list walk as 0x089C649C with the virtual at +0x158.

}  // namespace
}  // namespace new_batch_main_3474_s3
}  // namespace gt::game

#define NEW_MAIN(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3474_s3::name, gt::ReturnKind::kind)
NEW_MAIN(0x08A9FE54u, func_08A9FE54, Word);
