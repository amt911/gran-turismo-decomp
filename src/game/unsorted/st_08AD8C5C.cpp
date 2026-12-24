// Structured rewrites of functions from 08AD8C5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD8C5C {

using namespace gt::game::structured;

// Walks the list from a0 (node: +4 next, +8 a signed value; a negative value ends the walk). When a1 is set, stores each
// node's value at a1 + 4 * i. Returns v0 = the number of nodes.
void func_08AD8C5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 1);
    u32 node = word(rt, argument(ctx, 0) + 4u);
    if (s32_at(rt, node + 8u) < 0) node = 0u;
    u32 count = 0u;
    u32 cursor = buffer;
    while (node != 0u) {
        if (buffer != 0u) put(rt, cursor, word(rt, node + 8u));
        ++count;
        cursor += 4u;
        node = word(rt, node + 4u);
        if (s32_at(rt, node + 8u) < 0) node = 0u;
    }
    give(ctx, count);
}

} // namespace st_08AD8C5C
} // namespace gt::game

GT_DECOMP(0x08AD8C5Cu, gt::game::st_08AD8C5C::func_08AD8C5C, gt::ReturnKind::Word);
