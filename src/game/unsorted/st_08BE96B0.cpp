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
GT_FUNCTION(0x08BEDE74u, move_matching_nodes, Void, (Game &game, Ptr<Object_089FD5AC> list, u32 key, Ptr<Object_089613A8> extra)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08BEDE24_1> next = list->head;
    if (next == list) {
        return;
    }
    Ptr<Object_08BEDE24_1> node = next;
    for (;;) {
        const Ptr<Object_08BEDE24_1> following = node->next;
        if (dispatch_to_class_handler(game, key, node->element_holder) != 0u) {
            const u32 created = allocate_memory(game, 0xCu, 4u);
            if (created + 8u != 0u) func_089FDAC8(game, created + 8u, address_of(node->element_holder));
            ListNode_hook(game, pointer_cast<Object_089613A8>(Ptr<Object_08BEDE74_created>(created)), extra);
            destroy_holder_node(game, list, node);
        }
        node = following;
        if (list == following) return;
    }
}

} // namespace gt::game
