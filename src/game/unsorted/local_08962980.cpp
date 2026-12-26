// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Destructor body: drops the member at self+0x40, the list at self+8, then the shared block at self+4 (the last destroy
// is a tail call).
GT_FUNCTION(0x08962980u, func_08962980, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B28BE0(game);
    const u32 left = func_08BE4084(game, self + 8u);
    const u32 block = word(game, self + 4u);
    if (block == 0u) return left;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    const u32 table = word(game, block);
    const u32 destroy = word(game, table + 0xCu);
    low_word_before(game, table);
    frame.close();
    low_word_before(game, table);
    return call_address(game, destroy, {block}).v0;
}

// When the word at object+0x34 is set, calls func_08B05B1C on the object `count` times (count = word at object+0x40),
// then ends in func_08B058A0(object, other, scale).
GT_FUNCTION(0x08B05D24u, func_08B05D24, Void, (Game &game, u32 object, u32 other, float scale)) {
    Frame frame(game, 0x20u);
    if (word(game, object + 0x34u) == 0u) return;
    if (s32_at(game, object + 0x40u) > 0) {
        s32 done = 0;
        do {
            func_08B05B1C(game, object);
            done += 1;
        } while (done < s32_at(game, object + 0x40u));
    }
    frame.close();
    func_08B058A0(game, object, other, scale);
}

// Finds the node of the tree whose signed key (word at node+0x10) equals the word at key_address; returns the end node
// (tree+4) when there is none.
GT_FUNCTION(0x08C1ECC0u, func_08C1ECC0, Word, (Game &game, u32 tree, u32 key_address)) {
    const u32 end = tree + 4u;
    u32 node = word(game, tree + 8u);
    if (node == 0u) return end;
    const s32 key = s32_at(game, key_address);
    u32 candidate = end;
    while (node != 0u) {
        if (s32_at(game, node + 16u) < key) {
            node = word(game, node + 12u);
        } else {
            candidate = node;
            node = word(game, node + 8u);
        }
    }
    if (candidate == end) return end;
    return s32_at(game, key_address) < s32_at(game, candidate + 16u) ? end : candidate;
}

} // namespace gt::game
