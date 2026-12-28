// Structured rewrites of functions from 08BE96B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Walks the circular list at `list`; for each node whose payload at +8 matches `key` (0x089FD6E0), allocates a 0xC-byte
// node, copies the payload into it (+8), links it with 0x08B5C078(node, extra) and removes the old node. v0 = next node.
GT_FUNCTION(0x08BEDE74u, func_08BEDE74, Void, (Game &game, Ptr<Object_089FD5AC> a0, u32 a1, Ptr<Object_089613A8> a2)) {
    const Ptr<Object_089FD5AC> list = a0;
    const u32 key = a1;
    const Ptr<Object_089613A8> extra = a2;
    Frame frame(game, 0x20u);
    const Ptr<Object_08BEDE24_1> next = list->f0;
    if (next == list) {
        return;
    }
    Ptr<Object_08BEDE24_1> node = next;
    for (;;) {
        const Ptr<Object_08BEDE24_1> following = node->f0;
        if (func_089FD6E0(game, key, node->f8.f0[0u]) != 0u) {
            const u32 created = func_08A5BC20(game, 0xCu, 4u);
            if (created + 8u != 0u) func_089FDAC8(game, created + 8u, address_of(node->f8));
            func_08B5C078(game, pointer_cast<Object_089613A8>(Ptr<Object_08BEDE74_created>(created)), extra);
            func_08BEDE24(game, list, node);
        }
        node = following;
        if (list == following) return;
    }
}

} // namespace gt::game
