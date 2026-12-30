// Functions that share the helpers of this file.
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 all_items_answer(Game &game, u32 slot) {
    u32 node = g_item_list_head;
    if (node == 0u) return 1u;
    do {
        const u32 item = word(game, node + 4u);
        const u32 answer = call_pointer(game, word(game, word(game, item) + slot), {item}).v0;
        if (answer == 0u) return 0u;
        node = word(game, node);
    } while (node != 0u);
    return 1u;
}

u32 chain_walk(Game &game, u32 self, u32 visit, u32 step) {
    const u32 answer = call_pointer(game, word(game, word(game, self) + 0x19Cu), {self}).v0;
    if (answer == 0u) return answer;
    u32 node = word(game, self + 0xF4u);
    if (node == 0u) return answer;
    for (;;) {
        call_address(game, visit, {node, 0u});
        const u32 next = call_address(game, step, {node}).v0;
        if (next == 0u) return next;
        node = next;
    }
}

} // namespace

GT_FUNCTION(0x0896A040u, set_chain_absolute_mode, Word, (Game &game, Ptr<Object_0896A040> self)) {
    GT_FRAME(0x10u);
    return chain_walk(game, self, 0x08969F64u, 0x08968A38u);
}

GT_FUNCTION(0x0896A300u, refresh_node_chain_recursively, Word, (Game &game, Ptr<Object_0896A040> self)) {
    GT_FRAME(0x10u);
    return chain_walk(game, self, 0x0896A254u, 0x08968A38u);
}

// The eight list-of-items answers (0x08B0D0C8 slot 0x50, 0x08B0D120 0x3C, 0x08B0D25C 0x14, 0x08B0D2B4 0x18, 0x08B0D30C 0x2C,
// 0x08B0D364 0x28, 0x08B0D3BC 0x24, 0x08B0D414 0x1C): all_items_answer over the global list.
GT_FUNCTION(0x08B0D0C8u, check_all_items_slot_50, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return all_items_answer(game, 0x50u);
}

GT_FUNCTION(0x08B0D25Cu, check_all_items_slot_14, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return all_items_answer(game, 0x14u);
}

GT_FUNCTION(0x08B0D2B4u, check_all_items_slot_18, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return all_items_answer(game, 0x18u);
}

GT_FUNCTION(0x08B0D30Cu, func_08B0D30C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return all_items_answer(game, 0x2Cu);
}

GT_FUNCTION(0x08B0D364u, func_08B0D364, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return all_items_answer(game, 0x28u);
}

GT_FUNCTION(0x08B0D3BCu, func_08B0D3BC, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return all_items_answer(game, 0x24u);
}

} // namespace gt::game
