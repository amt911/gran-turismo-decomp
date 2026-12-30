// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Node insertion (shared by 08B947FC and 08C4EA54): allocate, order the two keys, link through 0x08B5F2B8, bump the count.
// The ordering: sltu v1 = (second < first); movz v0 = sp when v1 == 0, so the chosen slot is sp+4 when second < first.
u32 node_insert(Game &game, u32 self, u32 side, u32 other, u32 holder, u32 allocate, u32 compare, u32 construct) {
    GT_FRAME(0x30u);
    u32 flag = 0u;
    if (side != 0u || other == self + 4u) {
        flag = 1u;
    } else {
        const u32 left = word(game, holder);
        const u32 right = word(game, other + 0x10u);
        const u32 first = word(game, left - 0xCu);
        const u32 second = word(game, right - 0xCu);
        put(game, frame.at(0u), first);
        put(game, frame.at(0u) + 4u, second);
        const u32 chosen = second < first ? frame.at(0u) + 4u : frame.at(0u);
        const u32 distance = first - second;
        const u32 answer = call_address(game, compare, {left, right, word(game, chosen)}).v0;
        const u32 measured = answer != 0u ? answer : distance;
        flag = static_cast<s32>(measured) < 0 ? 1u : 0u;
    }
    const u32 node = call_address(game, allocate, {0x18u}).v0;
    const u32 payload = node + 0x10u;
    if (payload != 0u) {
        call_address(game, construct, {payload, holder});
        call_address(game, construct, {node + 0x14u, holder + 4u});
    }
    tree_insert_and_rebalance(game, flag, node, other, self + 4u);
    put(game, self + 0x14u, word(game, self + 0x14u) + 1u);
    return node;
}

} // namespace

GT_FUNCTION(0x08B947FCu, insert_string_tree_node_2, Word, (Game &game, Ptr<Object_08B947FC> self, u32 side, Ptr<Object_08B5F174> other, u32 holder)) {
    return node_insert(game, self, side, other, holder, 0x08B35DA0u, 0x08B36170u, 0x08B9432Cu);
}

GT_FUNCTION(0x08C4EA54u, insert_node_2, Word, (Game &game, Ptr<Object_08B947FC> self, u32 side, Ptr<Object_08B5F174> other, Ptr<Object_08C4EA54_3> holder)) {
    return node_insert(game, self, side, other, holder, 0x08B62344u, 0x08B36170u, 0x08C7464Cu);
}

} // namespace gt::game
