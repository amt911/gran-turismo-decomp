// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 08A7E4F0 own body (the asm of 08A7E5E8 is shared_copy_body's; this one differs): the call to 08C27F70 reads
// a1 (the source's +8 word) and a2 (self+0x24) as live arguments, and its v1 on the non-null path is self+0x30.
u32 copy_node_08A7E4F0(Game &game, u32 self, u32 src) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    func_08A782D8(game, self, src);
    put(game, self, methods_08CB6DA8);
    const u32 counter = &g_08CFF05C;
    const u32 old = word(game, counter);
    put(game, counter, old + 1u);
    put(game, self + 0x14u, old);
    result = func_08A6972C(game, self + 0x18u, src + 0x18u);
    const u32 a0v = word(game, src + 0x1Cu);
    put(game, self + 0x1Cu, a0v);
    if (a0v != 0u) result = gt_core_object_retain_weak(game, a0v);
    const u32 destination_tree = self + 0x20u;
    const u32 source_tree = src + 0x20u;
    put(game, destination_tree + 8u, 0u);
    const u32 a2v = self + 0x24u;
    const u32 a1v = word(game, source_tree + 8u);
    put(game, destination_tree + 0x14u, 0u);
    put(game, destination_tree + 4u, 0u);
    put(game, destination_tree + 0xCu, a2v);
    put(game, destination_tree + 0x10u, a2v);
    if (a1v != 0u) {
        const u32 r = func_08C27F70(game, destination_tree, a1v, a2v);
        put(game, self + 0x28u, r);
        u32 node = r;
        for (;;) {
            const u32 nxt = word(game, node + 8u);
            if (nxt == 0u) break;
            node = nxt;
        }
        put(game, self + 0x2Cu, node);
        u32 n = word(game, self + 0x28u);
        for (;;) {
            const u32 nxt = word(game, n + 0xCu);
            if (nxt == 0u) break;
            n = nxt;
        }
        put(game, destination_tree + 0x10u, n);
        const u32 tail = word(game, source_tree + 0x14u);
        put(game, destination_tree + 0x14u, tail);
        result = tail;
        ;  // v1 left by the asm: `addiu v1, destination_tree, 0x10`
    }
    return result;
}

} // namespace

GT_FUNCTION(0x08A7E4F0u, func_08A7E4F0, Word, (Game &game, Ptr<Object_08A7D4E4> self, Ptr<Object_08A5D7F0_1> src)) {
    return copy_node_08A7E4F0(game, self, src);
}

} // namespace gt::game
