// 0x089BB55C (a0 = this, a1 = other): copies a node's link onto its twin and recurses over the two child trees.
// 0x089BA708 stores `other` as this's +0x3C reference; then the lists at +0x44 (each record: first child +0xC, next
// record +0x18; children are chained by +0x54) are walked in step and the function is called on every pair.
// Then other's vtable slot 0x10C fills a Ref (sp+0xC) from the key at 0x08CF6F30; when it holds an object, that
// object's vtable slot 0x1C is called with the Ref at sp+8 and a bound-this Ref made at sp+4 by 0x089BAC3C; and when
// the Ref at sp+8 ends up holding an object its vtable slot 0xCC is called with an empty Ref at sp+0x10.
// 0x08A5BB7C is the null-object error stub (`jr ra`). Every walk step keeps the original's delay-slot loads.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089BB55C {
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

void func_089BB55C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    call_keep(rt, ctx, 0x089BA708u, {self, other});
    u32 list = word(rt, self + 0x44u);
    u32 other_list = word(rt, other + 0x44u);  // the branch's delay slot: loaded even when `list` is null
    if (list != 0u) {
        do {
            u32 child = word(rt, list + 0xCu);
            u32 other_child = word(rt, other_list + 0xCu);  // delay slot of the null test on child
            if (child != 0u) {
                do {
                    call_keep(rt, ctx, 0x089BB55Cu, {child, other_child});
                    child = word(rt, child + 0x54u);
                    other_child = word(rt, other_child + 0x54u);  // delay slot
                } while (child != 0u);
            }
            list = word(rt, list + 0x18u);
            other_list = word(rt, other_list + 0x18u);  // delay slot
        } while (list != 0u);
    }
    const u32 ref_a = frame.at(8);
    const u32 ref_b = frame.at(0xC);
    const u32 bound = frame.at(4);
    call_keep(rt, ctx, 0x08A76AA0u, {ref_a});
    call_keep(rt, ctx, 0x08A5D438u, {ref_b});
    {
        const u32 table = word(rt, other);
        const u32 method = word(rt, table + 0x10Cu);
        ctx.gpr[3] = method;
        call_keep(rt, ctx, method, {other, ref_b, 0x08CF6F30u});
    }
    const u32 found = word(rt, ref_b);
    if (found != 0u) {
        const u32 method = word(rt, word(rt, found) + 0x1Cu);
        put(rt, frame.at(0), self);
        call_keep(rt, ctx, 0x089BAC3Cu, {bound, frame.at(0)});
        call_keep(rt, ctx, method, {found, ref_a, bound});
        call_keep(rt, ctx, 0x08A5B9ECu, {bound});
    }
    if (word(rt, ref_a) != 0u) {
        const u32 ref_c = frame.at(0x10);
        call_keep(rt, ctx, 0x08A76AA0u, {ref_c});
        const u32 target = word(rt, ref_a);
        if (target == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CA5CA8u});
        const u32 method = word(rt, word(rt, target) + 0xCCu);
        call_keep(rt, ctx, method, {target, ref_c, 0u, 0u});
        call_keep(rt, ctx, 0x08A5B9ECu, {ref_c});
    }
    call_keep(rt, ctx, 0x08A5B9ECu, {ref_b});
    call_keep(rt, ctx, 0x08A5B9ECu, {ref_a});
}

} // namespace
} // namespace big_089BB55C
} // namespace gt::game

GT_DECOMP(0x089BB55Cu, gt::game::big_089BB55C::func_089BB55C, gt::ReturnKind::Word);
