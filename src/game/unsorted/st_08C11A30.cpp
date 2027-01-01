// Structured rewrites of functions from 08C11A30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C11A30 {

using namespace gt::game::structured;

namespace {

// Drops one use of the reference counted string whose characters are at `text` (the shared empty string is left alone).
static void release_text_r14(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08C11A30
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C11A30;

// Inserts the 0x60-byte value a2 at position a1 of the vector a0 (appending in place when there is room, else through
// 0x08C11600); gives back where it ended up.
GT_FUNCTION(0x08C11A30u, insert_96_byte_element, Word, (Game &game, Ptr<Object_08BE6244> vector, Ptr<Object_08BE7730> position, Ptr<Object_08BE7730> value)) {
    GT_FRAME(0x20u);
    Ptr<Object_08C10EE8_2> begin = pointer_cast<Object_08C10EE8_2>(vector->begin);
    Ptr<Object_089D76A8> end = pointer_cast<Object_089D76A8>(vector->end);
    const Ptr<Object_08C10EE8_2> capacity = vector->capacity;
    // The compiler's exact division by 0x60: shift by 5, then multiply by the inverse of 3 (kept modulo 2^32).
    const u32 index = static_cast<u32>(signed_of(position - begin) >> 5) * 0xAAAAAAABu;
    if (end == capacity || end != position) {
        insert_96_byte_element_copy(game, vector, position, value);
        begin = pointer_cast<Object_08C10EE8_2>(vector->begin);
    } else {
        if (end != 0u) {
            const u32 field_4 = value->f4[0u];
            const float x = value->x;
            const float y = value->y;
            const float z = value->z;
            const float w = value->w;
            const float extra = value->extra;
            const u32 field_8 = value->f4[1u];
            end->element[0u].f0 = methods_08CCFF88;
            end->element[0u].f4[0u] = field_4;
            end->element[0u].f4[1u] = field_8;
            end->element[0u].fC = x;
            end->element[0u].f10 = y;
            end->element[0u].f14 = z;
            end->element[0u].f18 = w;
            end->element[0u].f1C = extra;
            copy_vec4_over_default_2(game, end + 0x20u, value + 0x20u);
            end->element[0u].f30 = value->f30;
            copy_vec4_over_default_2(game, end + 0x40u, value + 0x40u);
            end->element[0u].f50 = value->last;
            end = pointer_cast<Object_089D76A8>(vector->end);
            begin = pointer_cast<Object_08C10EE8_2>(vector->begin);
        }
        vector->end = end + 0x60u;
    }
    return begin + index * 0x60u;
}

// Erases the nodes [first, last) of a tree (tree, first, last): the whole tree at once when the range covers it,
// otherwise node by node (unlink, release the string at +0x1C and the member at +0x10, free 0x24 bytes, count down).
GT_FUNCTION(0x08C2BD64u, erase_tree_range_2, Void, (Game &game, Ptr<Object_08C2B064> value, Ptr<Object_08B5F174> range_begin, Ptr<Object_08B5F174> range_end)) {
    const Ptr<Object_08C2B064> tree = value;
    const Ptr<Object_08B5F174> first = range_begin;
    const Ptr<Object_08B5F174> last = range_end;
    GT_FRAME(0x40u);
    const Ptr<Object_08B5F174> header = address_of(tree->tree_header);
    const Ptr<Object_08B5F174> leftmost = tree->tree_header.leftmost.leftmost;
    if (leftmost == first && last == header) {
          // the clear below may leave v0 untouched
        destroy_string_symbol_subtree(game, tree, pointer_cast<Object_08B5F174>(tree->tree_header.parent.root));
        tree->tree_header.rightmost.f0 = header;
        tree->tree_header.entry.f0 = 0u;
        tree->tree_header.leftmost.leftmost = header;
        tree->tree_header.parent.root = 0u;
        return;
    }
      // the upper half of the empty string's address, loaded before the loop test
    for (Ptr<Object_08B5F174> current = first; current != last;) {
        const Ptr<Object_08B5F174> next = tree_increment(game, pointer_cast<Object_08B5F100>(current));
        const Ptr<Object_08C2BD64_node> node = unlink_tree_node_and_rebalance(game, current, header);
        current = next;
        release_text_r14(game.rt, game.ctx, word(game, node + 0x1Cu), frame.at(0u));
        Symbol_release(game, address_of(node->symbol));
        free_memory(game, node);
        const u32 count = tree->tree_header.entry.f0 - 1u;
        tree->tree_header.entry.f0 = count;
    }
}

} // namespace gt::game
