// Structured rewrites of functions from 08BE96B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE96B0 {

using namespace gt::game::structured;

// Walks the circular list at `list`; for each node whose payload at +8 matches `key` (0x089FD6E0), allocates a 0xC-byte
// node, copies the payload into it (+8), links it with 0x08B5C078(node, extra) and removes the old node. v0 = next node.
void func_08BEDE74(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0), key = argument(ctx, 1), extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 next = word(rt, list);
    if (next == list) {
        give(ctx, next);
        return;
    }
    u32 node = next;
    for (;;) {
        const u32 following = word(rt, node);
        if (call(rt, ctx, 0x089FD6E0u, {key, word(rt, node + 8u)}) != 0u) {
            const u32 created = call(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
            if (created + 8u != 0u) call(rt, ctx, 0x089FDAC8u, {created + 8u, node + 8u});
            call(rt, ctx, 0x08B5C078u, {created, extra});
            call(rt, ctx, 0x08BEDE24u, {list, node});
        }
        node = following;
        give(ctx, following);
        if (list == following) return;
    }
}

} // namespace st_08BE96B0
} // namespace gt::game

GT_DECOMP(0x08BEDE74u, gt::game::st_08BE96B0::func_08BEDE74, gt::ReturnKind::Word);
