// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Builds a 0x18-byte node holding a copy of the name and of the word array of a temporary, links it into the list at
// self+list_offset and notifies it. The two functions below differ only in that offset.
u32 append_node(Game &game, u32 self, u32 extra, u32 list_offset) {
    GT_FRAME(0x40u);
    const u32 name = frame.at(4u);
    const u32 begin = frame.at(8u);
    const u32 end = frame.at(0x0Cu);
    const u32 capacity = frame.at(0x10u);
    const u32 list = self + list_offset;

    get_global_reference(game, name);
    put(game, begin, 0u);
    put(game, end, 0u);
    put(game, capacity, 0u);
    const u32 node = allocate_memory(game, 0x18u, 4u);
    const u32 vector = node + 0x0Cu;
    if (node + 8u != 0u) {
        Symbol_copy(game, node + 8u, name);
        const u32 limit = word(game, end);
        const u32 first = word(game, begin);
        put(game, vector + 4u, 0u);
        const u32 bytes = (limit - first) & ~3u;
        put(game, node + 0x0Cu, 0u);
        put(game, vector + 8u, 0u);
        const u32 storage = allocate_memory(game, bytes, 4u);
        put(game, node + 0x0Cu, storage);
        put(game, vector + 4u, storage);
        const u32 from = word(game, begin);
        const u32 to = word(game, end);
        put(game, vector + 8u, storage + bytes);
        const u32 copied = copy_words_skipping_null_2(game, from, to, storage);
        put(game, vector + 4u, copied);
    }
    ListNode_hook(game, node, list);
    const u32 to = word(game, end);
    const u32 from = word(game, begin);
    func_08C2AA40(game, from, to);
    const u32 data = word(game, begin);
    if (data != 0u) free_memory(game, data);
    Symbol_release(game, name);
    return assign_reference_2(game, word(game, list + 4u) + 8u, extra);
}

} // namespace

GT_FUNCTION(0x08A8C924u, func_08A8C924, Word, (Game &game, u32 self, u32 extra)) {
    return append_node(game, self, extra, 0x34u);
}

GT_FUNCTION(0x08A8CCF0u, func_08A8CCF0, Word, (Game &game, u32 self, u32 extra)) {
    return append_node(game, self, extra, 0x3Cu);
}

} // namespace gt::game
