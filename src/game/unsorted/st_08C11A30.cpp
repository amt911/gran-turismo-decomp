// Structured rewrites of functions from 08C11A30 on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (header == 0x08D74FD0u) return;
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
GT_FUNCTION(0x08C11A30u, func_08C11A30, Word, (Game &game, u32 vector, u32 position, u32 value)) {
    Frame frame(game, 0x20u);
    u32 begin = word(game, vector);
    u32 end = word(game, vector + 4u);
    const u32 capacity = word(game, vector + 8u);
    // The compiler's exact division by 0x60: shift by 5, then multiply by the inverse of 3 (kept modulo 2^32).
    const u32 index = static_cast<u32>(signed_of(position - begin) >> 5) * 0xAAAAAAABu;
    if (end == capacity || end != position) {
        func_08C11600(game, vector, position, value);
        begin = word(game, vector);
    } else {
        if (end != 0u) {
            const u32 field_4 = word(game, value + 4u);
            const float x = float_at(game, value + 0xCu);
            const float y = float_at(game, value + 0x10u);
            const float z = float_at(game, value + 0x14u);
            const float w = float_at(game, value + 0x18u);
            const float extra = float_at(game, value + 0x1Cu);
            const u32 field_8 = word(game, value + 8u);
            put(game, end, 0x08CCFF88u);
            put(game, end + 4u, field_4);
            put(game, end + 8u, field_8);
            put_float(game, end + 0xCu, x);
            put_float(game, end + 0x10u, y);
            put_float(game, end + 0x14u, z);
            put_float(game, end + 0x18u, w);
            put_float(game, end + 0x1Cu, extra);
            func_0896418C(game, end + 0x20u, value + 0x20u);
            put(game, end + 0x30u, word(game, value + 0x30u));
            func_0896418C(game, end + 0x40u, value + 0x40u);
            put(game, end + 0x50u, word(game, value + 0x50u));
            end = word(game, vector + 4u);
            begin = word(game, vector);
        }
        put(game, vector + 4u, end + 0x60u);
    }
    return begin + index * 0x60u;
}

// Erases the nodes [first, last) of a tree (tree, first, last): the whole tree at once when the range covers it,
// otherwise node by node (unlink, release the string at +0x1C and the member at +0x10, free 0x24 bytes, count down).
GT_FUNCTION(0x08C2BD64u, func_08C2BD64, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 tree = a0, first = a1, last = a2;
    Frame frame(game, 0x40u);
    const u32 header = tree + 4u;
    const u32 leftmost = word(game, tree + 0xCu);
    if (leftmost == first && last == header) {
          // the clear below may leave v0 untouched
        func_08C2BA70(game, tree, word(game, tree + 8u));
        put(game, tree + 0x10u, header);
        put(game, tree + 0x14u, 0u);
        put(game, tree + 0xCu, header);
        put(game, tree + 8u, 0u);
        return;
    }
      // the upper half of the empty string's address, loaded before the loop test
    for (u32 current = first; current != last;) {
        const u32 next = func_08B5F100(game, current);
        const u32 node = func_08B5F444(game, current, header);
        current = next;
        release_text_r14(game.rt, game.ctx, word(game, node + 0x1Cu), frame.at(0u));
        func_08A69D68(game, node + 0x10u);
        func_08A5BC54(game, node);
        const u32 count = word(game, tree + 0x14u) - 1u;
        put(game, tree + 0x14u, count);
    }
}

} // namespace gt::game
