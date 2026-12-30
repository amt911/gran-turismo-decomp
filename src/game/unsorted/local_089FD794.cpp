// Functions that share the helpers of this file.
#include "gt/globals/08CCF.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_virtual_at(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments = {}) {
    return call_virtual(game, object, slot, arguments).v0;
}

} // namespace

// 0x089FD794(self): destructor of a list holder at self + 4. Stores the vtable 0x08CCFD88 at +0; from the first node
// self->+0x10 it runs each node's virtual slot 4 (a node at +0x14 of the previous one) and steps with tree_increment
// until self + 8; then destroy_list_holder_tree_nodes(self + 4, word(self + 0xC)) and a tail jump to operator_delete(self).
GT_FUNCTION(0x089FD794u, Class_08CCFD88_destroy_and_free, Void, (Game &game, Ptr<Object_089FD794> self)) {
    {
        GT_FRAME(0x20u);
        self->method_table = methods_08CCFD88;
        const u32 end = self + 8u;
        Ptr<Object_089FD794_node> node = pointer_cast<Object_089FD794_node>(self->list.fC);
        if (node != end) {
            u32 extra = node->f14;
            for (;;) {
                if (extra != 0u) call_virtual_at(game, extra, 4u, {extra});
                node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
                if (node == end) break;
                extra = node->f14;
            }
        }
        destroy_list_holder_tree_nodes(game, address_of(self->list), self->list.f8);
    }
    operator_delete(game, self);
}

} // namespace gt::game
