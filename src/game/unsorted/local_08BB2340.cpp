// Functions that share the helpers of this file.
#include "gt/types/08BB.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The head of the pool of `block_size`-byte blocks in `pool`: the last one used (+0x34), else the one found by size. The size is
// left in `size_slot`, the key of the search.
u32 pool_head(Game &game, u32 pool, u32 block_size, u32 size_slot) {
    put(game, size_slot, block_size);
    u32 head = word(game, pool + 0x34u);
    if (head != 0u && word(game, head + 0x10u) == block_size) return head;
    const u32 found = find_upper_bound(game, word(game, pool + 0x24u), word(game, pool + 0x28u), size_slot, 0x08BB1B40u);
    head = word(game, found);
    put(game, pool + 0x34u, head);
    return head;
}

} // namespace

// Releases every object pointer in [first, last) (reference count at +0x10); a dead one gives its +0xC block back to the 4-byte
// pool, runs 0x08BB1FF0 and goes back to the 0x14-byte pool.
GT_FUNCTION(0x08BB2340u, release_object_range, Void, (Game &game, Ptr<u32> first, u32 last)) {
    GT_FRAME(0x30u);
    for (Ptr<u32> cursor = first; cursor != last; ++cursor) {
        const Ptr<Object_08BB2340_next_free> object = *cursor;
        if (object == 0u) continue;
        const u32 references = object->reference_count - 1u;
        object->reference_count = references;
        if (references != 0u) continue;
        const Ptr<Object_08BB2340_next_free_v2> payload = object->payload;
        const Ptr<Object_08BB3B64> payload_pool = get_size_class_pools(game);
        const Ptr<Object_08BB2340_payload_head> payload_head = pool_head(game, payload_pool, 4u, frame.at(0u));
        if (payload != 0u) {
            const u32 used = payload_head->used_count - 1u;
            const Ptr<Object_08BB2340_next_free_v2> next_free = payload_head->free_list_head;
            payload_head->used_count = used;
            payload->f0 = next_free;
            payload_head->free_list_head = payload;
        }
        object->payload = 0u;
        release_node_chain(game, pointer_cast<Object_08BB1FF0>(object));
        const Ptr<Object_08BB3B64> object_pool = get_size_class_pools(game);
        const Ptr<Object_08BB2340_object_head> object_head = pool_head(game, object_pool, 0x14u, frame.at(0u));
        const u32 used = object_head->used_count - 1u;
        const Ptr<Object_08BB2340_next_free> next_free = object_head->free_list_head;
        object_head->used_count = used;
        object->next_free = next_free;
        object_head->free_list_head = object;
    }
}

} // namespace gt::game
