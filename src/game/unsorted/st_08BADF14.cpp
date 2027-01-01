// Structured rewrites of functions from 08BADF14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BD.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BADF14 {

using namespace gt::game::structured;

} // namespace st_08BADF14
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BADF14;

// Tail-calls the virtual method at slot 0x80 of the object at *self with (self, 0).
GT_FUNCTION(0x08BADF14u, func_08BADF14, Word, (Game &game, Ptr<Object_08BADF14> self)) {
    const Ptr<Object_08BADF14_table> table = self->table;
    low_word_before(game, table);
    return call_address(game, table->function_address, {self, 0u}).v0;
}

// Assigns the pooled handle *other (count at +0x10 raised when non-null) to *self, releasing the old one through
// 0x08BB1F48's pool (0x08BB1D0C allocator, node at +0x1C, 0x08BB1FF0) when its count drops to zero. Returns self.
GT_FUNCTION(0x08BB2660u, assign_counted_handle, Void, (Game &game, Ptr<Object_08BB2660> self, Ptr<Object_08BB2660_1> other)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BB1D0C_2, local_0, 0u);
    const Ptr<Object_08BB2660_head> incoming = other->handle;
    if (incoming != 0u) incoming->use_count += 1u;
    const Ptr<Object_08BB2660_head> old = self->head;
    self->head = incoming;
    if (old != 0u) {
        const u32 uses = old->use_count - 1u;
        old->use_count = uses;
        if (uses == 0u) {
            const Ptr<Object_08BB2660_head> link = old->previous;
            const Ptr<Object_08BB3B64> pool = get_size_class_pools(game);
            local_0.key = 4u;
            Ptr<Object_08BB2660_entry> node = pool->entry;
            if (node == 0u || node->type != 4u) {
                node = Ptr<Object_08BB2660_given_v2>(find_upper_bound(game, pointer_cast<u32>(pool->map.begin), pool->map.end, &local_0, 0x08BB1B40u))->f0;
                pool->entry = node;
            }
            if (link != 0u) {
                const u32 count = node->count - 1u;
                const Ptr<Object_08BB2660_head> head = node->next;
                node->count = count;
                link->next = head;
                node->next = link;
            }
            old->previous = 0u;
            release_node_chain(game, pointer_cast<Object_08BB1FF0>(old));
            const Ptr<Object_08BB3B64> handles = get_size_class_pools(game);
            local_0.key = 0x14u;
            Ptr<Object_08BB2660_entry> entry = handles->entry;
            if (entry == 0u || entry->type != 0x14u) {
                entry = Ptr<Object_08BB2660_given>(find_upper_bound(game, pointer_cast<u32>(handles->map.begin), handles->map.end, &local_0, 0x08BB1B40u))->f0;
                handles->entry = entry;
            }
            const u32 count = entry->count - 1u;
            const Ptr<Object_08BB2660_head> head = entry->next;
            entry->count = count;
            old->next = head;
            entry->next = old;
        }
    }
}

// Tail-calls the virtual method at slot +8 of the object in a1 on itself, or returns immediately when it is null.
GT_FUNCTION(0x08BDAEBCu, Class_08CC5708_call_virtual_if_present, Void, (Game &game, u32, Ptr<Object_08BDAEBC_1> object)) {
    if (object == 0u) return;
    const Ptr<Object_08BDAEBC_table> table = object->method_table;
    call_address(game, table->method_address, {object, object});
}

} // namespace gt::game

