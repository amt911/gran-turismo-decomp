// Structured rewrites of functions from 08AACE40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor (self = this, value = a1): writes vtable 0x08CD5FB8, links the node at self+4 in front of the list head at
// 0x08D77180, calls 0x08C3C138(self+0xC, self, 0x08D70000) and stores value at +0x18; returns what 0x08C3C138 returns.
GT_FUNCTION(0x08AB9F60u, construct_with_value, Void, (Game &game, Ptr<Object_08AB9E30> self, u32 value)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD5FB8;
    const Ptr<Object_08AB9F60_node> node = address_of(self->node);
    const u32 previous = g_pending_items_list_head;
    node->f4 = self;
    node->next = previous;
      // v0 holds the node address when the call starts; the callee may hand it back
    g_pending_items_list_head = node;
    func_08C3C138(game, address_of(self->fC), self);
    self->fC.key[0u] = value;
}

} // namespace gt::game
