// Big function 0x08B40F28 (a0 = an object whose word +0xB0 is a keyed source and whose list head is at +0x8DC,
// a1 = the value handed on when the key is found): looks the source's key up in the list.
//
// The source (word +0xB0) answers two words through its vtable slot 0x3C (v0, v1). 0x08B3F360 turns the list at
// a0 + 0x8DC into its first node (0 when empty); each node's word 0 is an entry, its word +8 the next node. The first
// entry whose word +0x38 equals v0 is the candidate: when its +0x3C also equals v1, 0x08B3E7FC(a1) runs and the result is
// 1; when it does not, the walk goes on from the next node (all of them are compared against the first word again).
// A list that ends without a match answers 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B40F28 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest `jal` with a0 (and a1, the entry the walk holds) set; v0 afterwards is the callee's.
u32 call_a0(Runtime &rt, AllegrexContext &ctx, u32 address, u32 a0, u32 a1 = 0u) {
    ctx.gpr[4] = a0;
    ctx.gpr[5] = a1;
    const GuestResult result = call_guest(rt, ctx, address, {a0, a1}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

} // namespace

void func_08B40F28(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 handler = ctx.gpr[5];

    const u32 source = word(rt, self + 0xB0u);
    const u32 vtable = word(rt, source);
    ctx.gpr[3] = vtable;  // a virtual that sets no v1 leaves the vtable there: the key's high word
    const u32 key_low = call_indirect(rt, ctx, word(rt, vtable + 0x3Cu), {source});
    const u32 key_high = ctx.gpr[3];

    u32 node = call_a0(rt, ctx, 0x08B3F360u, self + 0x8DCu);
    while (node != 0u) {
        const u32 entry = word(rt, node);
        if (word(rt, entry + 0x38u) == key_low && word(rt, entry + 0x3Cu) == key_high) {
            (void)call_a0(rt, ctx, 0x08B3E7FCu, handler, entry);
            ctx.gpr[2] = 1u;
            return;
        }
        node = word(rt, node + 8u);
    }
    ctx.gpr[2] = 0u;
}

} // namespace big_08B40F28
} // namespace gt::game

GT_DECOMP(0x08B40F28u, gt::game::big_08B40F28::func_08B40F28, gt::ReturnKind::Word);
