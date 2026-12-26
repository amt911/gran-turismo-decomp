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

} // namespace
} // namespace new_batch_main_3470_p13
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3470_p13::name, gt::ReturnKind::kind)
