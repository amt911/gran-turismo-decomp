// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Appends a copy of an element at the end of a list: allocates a node, copies the element with `member`, links it into the list.
u32 append_with_member(Game &game, u32 self, u32 condition, u32 other, u32 source, u32 member) {
    GT_FRAME(0x20u);
    const u32 owner = self + 4u;
    u32 flag = 1u;
    if (condition == 0u && other != owner) {
        flag = word(game, source) < word(game, other + 0x10u) ? 1u : 0u;
    }
    const u32 result = allocate_memory(game, 0x18u, 4u);
    const u32 node = result + 0x10u;
    if (node != 0u) {
        Symbol_copy(game, node, source);
        call_address(game, member, {result + 0x14u, source + 4u});
    }
    tree_insert_and_rebalance(game, flag, result, other, owner);
    const u32 count = word(game, self + 0x14u) + 1u;
    put(game, self + 0x14u, count);
    return result;
}

} // namespace

// Appends an element to the list using func_089FCC10 to copy the member; self, condition, other and source as in append_with_member.
GT_FUNCTION(0x08BFE92Cu, append_element_copy, Word, (Game &game, Ptr<Object_08BFE92C> self, u32 condition, Ptr<Object_08BFE92C_2> other, u32 source)) {
    return append_with_member(game, self, condition, other, source, 0x089FCC10u);
}

// Appends an element to the list using func_08A590CC to copy the member; self, condition, other and source as in append_with_member.
GT_FUNCTION(0x08C1D2DCu, append_element_with_member, Word, (Game &game, Ptr<Object_08BFE92C> self, u32 condition, Ptr<Object_08BFE92C_2> other, u32 source)) {
    return append_with_member(game, self, condition, other, source, 0x08A590CCu);
}

// Appends an element to the list using func_08AAE214 to copy the member; self, condition, other and source as in append_with_member.
GT_FUNCTION(0x08C35280u, append_element, Word, (Game &game, Ptr<Object_08BFE92C> self, u32 condition, Ptr<Object_08BFE92C_2> other, u32 source)) {
    return append_with_member(game, self, condition, other, source, 0x08AAE214u);
}

} // namespace gt::game
