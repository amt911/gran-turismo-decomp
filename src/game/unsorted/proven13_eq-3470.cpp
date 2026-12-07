// New batch main-3470 (draft, for the formal proof). Structured C from tools.disasm. Only 2 of 12 drafted: the rest (0x08978D3C,
// 0x08AA03E8, 0x08A8C924, 0x08A8CCF0, 0x0889DEE4, 0x08C27E30 and the four unread ones) were skipped as not certain enough.
// Open point in 0x08ACEBC4: the last call (0x08C7AD70) gets a0 = this + 0x2C, the value the asm leaves there only if the callee
// 0x08B2EEB8 keeps a0; the proof decides.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3470_p13 {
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

// 0x0898D5A0 helper: the list node behind `link` (link - 0xC is the node; sentinel = end). The release call gets the link - 4 and -1;
// when its answer is not positive the node is freed with the scratch slot as its second argument.
void release_list_node(Runtime &rt, AllegrexContext &ctx, u32 link, u32 sentinel, u32 scratch) {
    const u32 node = link - 0xCu;
    if (node == sentinel) return;
    const s32 refs = static_cast<s32>(call(rt, ctx, 0x08B60804u, {link - 0x4u, 0xFFFFFFFFu}));
    if (refs <= 0) call(rt, ctx, 0x08B8542Cu, {node, scratch});
}

// 0x0898D5A0 helper: the vector at `vec` (begin, end at +8) is released when its begin is not null, its size rounded down to words.
void release_vector(Runtime &rt, AllegrexContext &ctx, u32 vec) {
    const u32 begin = word(rt, vec);
    const u32 end = word(rt, vec + 8u);
    if (begin == 0u) return;
    const u32 bytes = static_cast<u32>((static_cast<s32>(end - begin) >> 2) << 2);
    call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
}

// 0x08ACEBC4 (a0 = this): stores the vtable, runs the member initialisers, clears the flags and the counters, tail-calls nothing.
void func_08ACEBC4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 member_a = self + 0x4u;
    const u32 member_b = self + 0x18u;
    const u32 member_c = self + 0x2Cu;
    put(rt, self, 0x08CD6B28u);
    call(rt, ctx, 0x08B2EE10u, {member_a, 2u, 0x300u});
    call(rt, ctx, 0x08B2EE10u, {member_b, 2u, 0x303u});
    call(rt, ctx, 0x08B2EDD4u, {member_c, 0x08CB49D4u});
    call(rt, ctx, 0x08B0CC04u, {self + 0x40u});
    rt.memory().store8(self + 0x160u, 0u);
    rt.memory().store8(self + 0x162u, 0u);
    call(rt, ctx, 0x08B28DCCu, {self + 0x164u});
    put(rt, self + 0x244u, self + 0x240u);
    put(rt, self + 0x300u, 0u);
    put(rt, self + 0x30Cu, 0u);
    put(rt, self + 0x314u, 0u);
    put(rt, self + 0x31Cu, 0u);
    put(rt, self + 0x328u, 0u);
    put(rt, self + 0x32Cu, 0u);
    put(rt, self + 0x330u, 0u);
    call(rt, ctx, 0x08B28D34u, {self + 0x334u});
    call(rt, ctx, 0x08B28D34u, {self + 0x360u});
    call(rt, ctx, 0x08B28D34u, {self + 0x38Cu});
    call(rt, ctx, 0x08B28DCCu, {self + 0x3B8u});
    call(rt, ctx, 0x08B28DCCu, {self + 0x420u});
    call(rt, ctx, 0x08B28D34u, {self + 0x448u});
    call(rt, ctx, 0x08B28D34u, {self + 0x474u});
    call(rt, ctx, 0x08B28DCCu, {self + 0x4A0u});
    put(rt, self + 0x510u, 4u);
    put(rt, self + 0x514u, 0xFFFFFFFFu);
    put(rt, self + 0x518u, 0u);
    call(rt, ctx, 0x08B2EEB8u, {member_a});
    call(rt, ctx, 0x08B2EEB8u, {member_b});
    call(rt, ctx, 0x08B2EEB8u, {member_c});
    call(rt, ctx, 0x08C7AD70u, {member_c});
    put(rt, self + 0x240u, 0u);
}

// 0x0898D5A0 (a0 = this): the vtable pair, two list nodes and two vectors released, then the tail work on this + 0xF0 and this.
void func_0898D5A0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 sentinel = 0x08D74FD0u;
    const u32 scratch = ctx.gpr[29] + 0x3u;
    const u32 link = word(rt, self + 0x1F4u);
    put(rt, self, 0x08CBC030u);
    put(rt, self + 0x38u, 0x08CBC26Cu);
    release_list_node(rt, ctx, link, sentinel, scratch);
    call(rt, ctx, 0x08A5B9ECu, {self + 0x1E0u});
    put(rt, self + 0xF0u, 0x08CCE158u);
    const u32 vec_a = self + 0x1D4u;
    call(rt, ctx, 0x08BEEA84u, {word(rt, vec_a), word(rt, vec_a + 4u), ctx.gpr[29] + 0x2u});
    release_vector(rt, ctx, vec_a);
    const u32 vec_b = self + 0x1BCu;
    call(rt, ctx, 0x08BEEA84u, {word(rt, vec_b), word(rt, vec_b + 4u), ctx.gpr[29] + 0x1u});
    release_vector(rt, ctx, vec_b);
    release_list_node(rt, ctx, word(rt, self + 0x120u), sentinel, ctx.gpr[29]);
    call(rt, ctx, 0x0897D548u, {self + 0xF0u});
    call(rt, ctx, 0x0896BC0Cu, {self});
}

} // namespace
} // namespace new_batch_main_3470_p13
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3470_p13::name, gt::ReturnKind::kind)
NEWM(0x08ACEBC4u, func_08ACEBC4, Word);
NEWM(0x0898D5A0u, func_0898D5A0, Word);
