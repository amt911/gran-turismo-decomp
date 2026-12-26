// New batch main 1570 (drafted for the main-session batch 1570, unverified). Structured C from tools.disasm; v0 = the asm's on every exit.
// Lookups and vtable walks over the global lists (0x08D7734C, 0x08D7717C): the synthetic cases need the list and item shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1570 {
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
// A call that passes a0..a3 as they stand in the registers (the asm sets only some of them).
u32 call_regs(Runtime &rt, AllegrexContext &ctx, u32 target) {
    return call(rt, ctx, target, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// 0x08B0D0C8 family: walks the list at 0x08D7734C (node: next +0, item +4); each item's vtable slot `slot` answers. 0 for any
// answer 0 (v0 = 0); 1 when every answer is nonzero or the list is empty.
u32 all_items_answer(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    u32 node = word(rt, 0x08D7734Cu);
    if (node == 0u) return 1u;
    do {
        const u32 item = word(rt, node + 4u);
        const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, item) + slot), {item});
        if (answer == 0u) return 0u;
        node = word(rt, node);
    } while (node != 0u);
    return 1u;
}

// 0x08B0A400 (a0 = self): the global at 0x08D473BC is cleared when it equals self (it keeps its value otherwise, xored with self
// first); a nonzero object at +4 gets its vtable slot 0 called with the object and the word +0, then self's +0 and +4 are zeroed.
// v0 = 0x00070000 on the paths without the call.

// 0x08967324 (a0 = self, a1 = out1, a2 = out2): a nonzero out1 gets the byte from 0x0896716C(a0, a1, a2); a nonzero out2 gets the
// byte from 0x089671B4(a0). v0 is the last call's answer (the entry v0 when neither store happens).

// 0x0896A040 / 0x0896A300 (a0 = self): the vtable slot 0x19C answers; 0 returns 0. Else the chain at +0xF4: visit(node, 0) then
// step(node) gives the next node; a zero next ends with v0 = 0; an empty chain keeps v0 = the answer.
void chain_walk(Runtime &rt, AllegrexContext &ctx, u32 visit, u32 step) {
    const u32 self = ctx.gpr[4];
    const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x19Cu), {self});
    ctx.gpr[2] = answer;
    if (answer == 0u) return;
    u32 node = word(rt, self + 0xF4u);
    if (node == 0u) return;
    for (;;) {
        call(rt, ctx, visit, {node, 0u});
        const u32 next = call(rt, ctx, step, {node});
        if (next == 0u) return;
        node = next;
    }
}
// 0x0899360C / 0x08999970 (a0 = self): 0x08B344E0(key) first; the node at +off is kept when its word +4 is nonzero (else 0);
// 0x08B3457C(key) last, v0 = the node.
void keyed_node(Runtime &rt, AllegrexContext &ctx, u32 key, u32 offset) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = key;
    call_regs(rt, ctx, 0x08B344E0u);
    const u32 node = word(rt, self + offset);
    u32 result = 0u;
    if (node != 0u && word(rt, node + 4u) != 0u) result = node;
    ctx.gpr[4] = key;
    call_regs(rt, ctx, 0x08B3457Cu);
    ctx.gpr[2] = result;
}
void func_0899360C(Runtime &rt, AllegrexContext &ctx) { keyed_node(rt, ctx, 0x08CF442Cu, 0x144u); }
void func_08999970(Runtime &rt, AllegrexContext &ctx) { keyed_node(rt, ctx, 0x08CF45FCu, 0x138u); }

// 0x089B89B4 / 0x089B8A10 (a0 = list, a1 = key object): walks the chain from +0xC via +0x54; the first node whose 0x08A7BCC0(node)
// answer points at a word equal to word(a1) is returned; else 0.
void find_in_chain(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, ctx.gpr[4] + 0xCu);
    const u32 wanted = ctx.gpr[5];
    ctx.gpr[2] = 0u;
    while (node != 0u) {
        const u32 answer = call(rt, ctx, 0x08A7BCC0u, {node, wanted});
        if (word(rt, answer) == word(rt, wanted)) {
            ctx.gpr[2] = node;
            return;
        }
        node = word(rt, node + 0x54u);
    }
    ctx.gpr[2] = 0u;
}
// 0x08A9A6A8 (a0 = self, a1 = other): self == other returns self; else 0x08A781D4(self, other), the +0x14 blocks copied by
// 0x08C2F130 when they differ, then self +0x20 is cleared. v0 = self.

// 0x08AADA3C (a0 = base): 0x08AAD7A0(base) first. A null base gives v0 = 0x8000; else 0x800 pairs of calls walk down the block
// from base + 0x8000 - 0x10 in steps of 0x10: 0x08A5B9EC(p + 0xC), then 0x08A69D68(p + 8).

} // namespace
} // namespace new_batch_main_1570
} // namespace gt::game

#define NEW1570(address, name) GT_DECOMP(address, gt::game::new_batch_main_1570::name, gt::ReturnKind::Word)
NEW1570(0x0899360Cu, func_0899360C);
NEW1570(0x08999970u, func_08999970);
