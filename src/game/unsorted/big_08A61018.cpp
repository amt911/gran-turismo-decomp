// 0x08A61018 (a0 = result Ref slot, a1 = list object): drains the work list whose circular sentinel sits at a1+0x18
// (node: +0 next, +4 prev, +8 a Ref). The slot Ref at a1+0x14 receives each node's Ref (unless it is the node's own),
// the node is unlinked (0x08B5C094), its Ref released and the node freed (0x08A5BC54(node, 0xC, 4)); then the
// object at a1+0x14 is asked for its state, 0x08A63F1C(object, 0): 1 hands the top of a stack (0x08A6158C) to the
// result, 0 hands the Ref at object+0x4C (0x08A615C4) to it, 2 appends a new node holding a copy of the slot Ref
// (0x08A5BC20, 0x08A61BD0, 0x08B5C078) and assigns a fresh empty Ref to object+0x4C (0x08A61E3C); any other state does
// nothing. v0 = a0. 0x08A5BB7C is the null-object error stub (`jr ra`). Branch-likely delay slots (lw of the next
// node, lw of the Ref) execute only when the branch is taken, as below.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A61018 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that also hands on v0/v1/f0 as the callee left them.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The object at list+0x14, or the null-object error (its stub returns) when there is none.
u32 current_object(Runtime &rt, AllegrexContext &ctx, u32 list) {
    const u32 object = word(rt, list + 0x14u);
    if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CB01E8u});
    return object;
}

void func_08A61018(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 result = ctx.gpr[4];
    const u32 list = ctx.gpr[5];
    const u32 sentinel = list + 0x18u;
    const u32 slot = list + 0x14u;
    call_keep(rt, ctx, 0x08A76AA0u, {result});
    u32 node = word(rt, sentinel);
    while (node != sentinel) {
        if (slot != node + 8u) {
            call_keep(rt, ctx, 0x08A5BAD8u, {slot, word(rt, node + 8u)});
            node = word(rt, sentinel);
        }
        call_keep(rt, ctx, 0x08B5C094u, {node});
        call_keep(rt, ctx, 0x08A5B9ECu, {node + 8u});
        call_keep(rt, ctx, 0x08A5BC54u, {node, 0xCu, 4u});
        const u32 state = call_keep(rt, ctx, 0x08A63F1Cu, {current_object(rt, ctx, list), 0u}).v0;
        if (state == 1u) {
            const u32 text = call_keep(rt, ctx, 0x08A6158Cu, {current_object(rt, ctx, list)}).v0;
            if (result != text) call_keep(rt, ctx, 0x08A5BAD8u, {result, word(rt, text)});
        } else if (state == 0u) {
            const u32 text = call_keep(rt, ctx, 0x08A615C4u, {current_object(rt, ctx, list)}).v0;
            if (result != text) call_keep(rt, ctx, 0x08A5BAD8u, {result, word(rt, text)});
        } else if (state == 2u) {
            const u32 fresh = call_keep(rt, ctx, 0x08A5BC20u, {0xCu, 4u}).v0;
            if (fresh + 8u != 0u) call_keep(rt, ctx, 0x08A61BD0u, {fresh + 8u, slot});
            call_keep(rt, ctx, 0x08B5C078u, {fresh, sentinel});
            const u32 object = current_object(rt, ctx, list);
            call_keep(rt, ctx, 0x08A76AA0u, {frame.at(0)});
            call_keep(rt, ctx, 0x08A61E3Cu, {object, frame.at(0)});
            call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
        }
        node = word(rt, sentinel);
    }
    ctx.gpr[2] = result;
}

} // namespace
} // namespace big_08A61018
} // namespace gt::game

GT_DECOMP(0x08A61018u, gt::game::big_08A61018::func_08A61018, gt::ReturnKind::Word);
