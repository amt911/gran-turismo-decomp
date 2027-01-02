// Functions that share the helpers of this file.
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 element_of(Game &game, u32 holder, u32 index) {
    const u32 table = word(game, word(game, holder));
    return table + index * 56u * 7u;
}

} // namespace

// --- 44-byte functions
// 0x08805774: a call, then a tail call with (0x08D6950C, the word at 0x08D69524); v0 = 0x00090000 (a lui leftover).
// 0x0885C138: v0 / v1 = the two words at +0x38 / +0x3C of element index (392 bytes each) of the table at **table.
GT_FUNCTION(0x0885C138u, RaceOperator_get_account_personal_id, DoubleWord, (Game &game, u32 table, u32 index)) {
    const Ptr<Object_0885C138_element> element = element_of(game, table, index);
    return pair(element->personal_id_first, element->personal_id_second);
}

// 0x0885C1FC returns the byte at +0x40 of the element.
// 0x0885D29C: stores the two values at +0x38 / +0x3C of the element.
GT_FUNCTION(0x0885D29Cu, RaceOperator_set_account_personal_id, Void, (Game &game, u32 holder, u32 index, u32 first, u32 second)) {
    const Ptr<Object_0885D29C_element> element = element_of(game, holder, index);
    element->personal_id_first = first;
    element->personal_id_second = second;
}

} // namespace gt::game
