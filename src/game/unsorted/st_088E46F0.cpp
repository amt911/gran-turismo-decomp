// Structured rewrites of functions from 088E46F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E46F0 {

using namespace gt::game::structured;

// Resets the fields of self and, for each item below the count from 0x088D9F80(owner) that
// 0x088DCD28(owner, index) returns, configures its virtuals (+0x50, +0x74, +0x5C or +0x60, and 0x088E7A04 for index >= 2). v0 ends as the
// comparison `index < count` that leaves the loop.
void func_088E7ABC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 fill = 0x481907FFu;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x20u, fill);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, fill);
    put(rt, self + 0x2Cu, fill);
    for (u32 k = 0u; k < 20u; ++k) put(rt, self + 0x30u + 4u * k, fill);
    u32 index = 0u;
    for (;;) {
        const u32 count = call(rt, ctx, 0x088D9F80u, {word(rt, self)});
        if (!(static_cast<s32>(index) < static_cast<s32>(count))) {
            give(ctx, 0u);
            return;
        }
        const u32 node = call(rt, ctx, 0x088DCD28u, {word(rt, self), index});
        if (node != 0u) {
            if (static_cast<s32>(index) < 2) {
                call_virtual(rt, ctx, node, 0x50u, {node, 0u});
                call_virtual(rt, ctx, node, 0x74u, {node, 1u});
                call_virtual(rt, ctx, node, 0x5Cu, {node});
            } else {
                call_virtual(rt, ctx, node, 0x50u, {node, 1u});
                call_virtual(rt, ctx, node, 0x74u, {node, 0u});
                call_virtual(rt, ctx, node, 0x60u, {node});
                call(rt, ctx, 0x088E7A04u, {self, index});
            }
        }
        ++index;
    }
}

} // namespace st_088E46F0
} // namespace gt::game

GT_DECOMP(0x088E7ABCu, gt::game::st_088E46F0::func_088E7ABC, gt::ReturnKind::Word);
