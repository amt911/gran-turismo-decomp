// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 pool_row(Game &game, Frame &frame, u32 size) {
    const u32 registry = get_size_class_pools(game);
    put(game, frame.at(0u), size);
    u32 pool = word(game, registry + 0x34u);
    if (pool == 0u || word(game, pool + 0x10u) != size) {
        const u32 found = find_upper_bound(game, word(game, registry + 0x24u), word(game, registry + 0x28u), frame.at(0u), 0x08BB1B40u);
        pool = word(game, found);
        put(game, registry + 0x34u, pool);
    }
    return pool;
}

u32 release_pooled(Game &game, Frame &frame, u32 holder) {
    u32 result = 0u;
    const u32 count = word(game, holder + 0x10u) - 1u;
    result = count;
    put(game, holder + 0x10u, count);  // the delay slot of the bnez
    if (count != 0u) return result;
    const u32 block = word(game, holder + 0xCu);
    const u32 pool = pool_row(game, frame, 4u);
    if (block != 0u) {
                         const u32 count = word(game, pool + 0x1Cu);
                           // the delay slot of the bnel
                         const u32 head = word(game, pool + 0xCu);
                         put(game, pool + 0x1Cu, count - 1u);
                         put(game, block, head);
                         put(game, pool + 0xCu, block);
                     }
    put(game, holder + 0xCu, 0u);  // the delay slot of the jal
    release_node_chain(game, holder);
    const u32 second = pool_row(game, frame, 0x14u);
    {
        const u32 count = word(game, second + 0x1Cu);
          // the delay slot of the bnel
        const u32 head = word(game, second + 0xCu);
        result = count - 1u;
        put(game, second + 0x1Cu, count - 1u);
        put(game, holder, head);
        put(game, second + 0xCu, holder);
    }
    return result;
}

void release_range_void(Game &game, u32 begin, u32 end) {
    Frame frame(game, 0x30u);
    if (begin == end) return;
    u32 cursor = begin;
    for (;;) {
        const u32 pooled_object = word(game, cursor);
        if (pooled_object != 0u) release_pooled(game, frame, pooled_object);
        cursor += 4u;
        if (cursor == end) break;
    }
}

} // namespace

GT_FUNCTION(0x08BB24B0u, release_range_2, Void, (Game &game, Ptr<u32> begin, Ptr<Object_08BB24B0_1> end)) {
    release_range_void(game, begin, end);
}

} // namespace gt::game
