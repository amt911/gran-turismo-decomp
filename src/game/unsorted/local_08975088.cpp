// Functions that share the helpers of this file.
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one reference to a counted string (the text is at `data`); the last one frees its cell.
void release_text(Game &game, u32 data) {
    const u32 cell = data - 0xCu;
    if (cell == 0x08D74FD0u) return;  // the shared empty string
    if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, cell);
}

} // namespace

// Walks the list of names (nodes: text at +0, next at +0xC) and inserts each into the tree `tree`.
GT_FUNCTION(0x08975088u, func_08975088, Void, (Game &game, u32 tree)) {
    Frame frame(game, 0x50u);
    func_089D7BE0(game, tree);
    for (u32 node = func_08BEC8E8(game, 0u); node != 0u; node = word(game, node + 0xCu)) {
        func_08B85EB8(game, frame.at(4u), word(game, node), frame.at(2u));
        func_08B88F44(game, frame.at(0x10u), frame.at(4u));
        put(game, frame.at(0x14u), node);
        const u64 inserted = func_08BE9D90(game, tree, frame.at(0x10u));
        const u32 found = static_cast<u32>(inserted);
        const u32 added = static_cast<u32>(inserted >> 32);
        put(game, frame.at(0x24u), added);
        put(game, frame.at(8u), found);
        put8(game, frame.at(0xCu), added);
        put(game, frame.at(0x20u), found);
        release_text(game, word(game, frame.at(0x10u)));
        release_text(game, word(game, frame.at(4u)));
    }
}

// Sets the vtable of `self` to 0x08CC6910 and drops a reference on the object at +0x10: its last one hands over and releases
// the pair at +0x34 / +0x38. Ends with the base vtable 0x08CBF488 in `self`, which is also the result.
GT_FUNCTION(0x08BE2D10u, func_08BE2D10, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CC6910u);
    const u32 object = word(game, self + 0x10u);
    func_08B34888(game, object);
    if (word(game, object + 0x2Cu) == 0u) {
        const u32 slot = object + 0x34u;
        func_08B34B24(game, object);
        const u32 owner = word(game, slot + 4u);
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, word(game, object + 0x34u)});
            put(game, slot + 4u, 0u);
            put(game, object + 0x34u, 0u);
        }
        func_08B28BE0(game);
        func_08B64654(game, object);
    } else {
        u32 pending = 0u;
        u32 pending_owner = 0u;
        put(game, object + 0x2Cu, word(game, object + 0x2Cu) - 1u);
        if (word(game, object + 0x2Cu) == 0u) {
            const u32 first = word(game, object + 0x34u);
            if (first != 0u) {
                pending_owner = word(game, object + 0x38u);
                pending = first;
                put(game, object + 0x34u, 0u);
                put(game, object + 0x38u, 0u);
            }
            if (u8_at(game, object + 0x30u) != 0u) func_08B34C1C(game, object);
        }
        func_08B34B24(game, object);
        if (pending != 0u) call_virtual(game, pending, 8u, {pending});
        if (pending_owner != 0u) call_virtual(game, pending_owner, 0u, {pending_owner, pending});
    }
    put(game, self, 0x08CBF488u);
    return 0x08CBF488u;
}

} // namespace gt::game
