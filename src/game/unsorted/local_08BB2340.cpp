// Functions that share the helpers of this file.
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
    const u32 found = func_08BB1D0C(game, word(game, pool + 0x24u), word(game, pool + 0x28u), size_slot, 0x08BB1B40u);
    head = word(game, found);
    put(game, pool + 0x34u, head);
    return head;
}

} // namespace

// Releases every object pointer in [first, last) (reference count at +0x10); a dead one gives its +0xC block back to the 4-byte
// pool, runs 0x08BB1FF0 and goes back to the 0x14-byte pool.
GT_FUNCTION(0x08BB2340u, func_08BB2340, Void, (Game &game, u32 first, u32 last)) {
    Frame frame(game, 0x30u);
    for (u32 cursor = first; cursor != last; cursor += 4u) {
        const u32 object = word(game, cursor);
        if (object == 0u) continue;
        const u32 references = word(game, object + 0x10u) - 1u;
        put(game, object + 0x10u, references);
        if (references != 0u) continue;
        const u32 payload = word(game, object + 0xCu);
        const u32 payload_pool = func_08BB1F48(game);
        const u32 payload_head = pool_head(game, payload_pool, 4u, frame.at(0u));
        if (payload != 0u) {
            const u32 used = word(game, payload_head + 0x1Cu) - 1u;
            const u32 next_free = word(game, payload_head + 0xCu);
            put(game, payload_head + 0x1Cu, used);
            put(game, payload, next_free);
            put(game, payload_head + 0xCu, payload);
        }
        put(game, object + 0xCu, 0u);
        func_08BB1FF0(game, object);
        const u32 object_pool = func_08BB1F48(game);
        const u32 object_head = pool_head(game, object_pool, 0x14u, frame.at(0u));
        const u32 used = word(game, object_head + 0x1Cu) - 1u;
        const u32 next_free = word(game, object_head + 0xCu);
        put(game, object_head + 0x1Cu, used);
        put(game, object, next_free);
        put(game, object_head + 0xCu, object);
    }
}

} // namespace gt::game
