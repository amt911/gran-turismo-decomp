// Functions that share the helpers of this file.
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 element_of(Runtime &rt, u32 holder, u32 index) {
    const u32 table = word(rt, word(rt, holder));
    return table + index * 56u * 7u;
}

} // namespace

// --- 44-byte functions
// 0x08805774: a call, then a tail call with (0x08D6950C, the word at 0x08D69524); v0 = 0x00090000 (a lui leftover).
// 0x0885C138: v0 / v1 = the two words at +0x38 / +0x3C of element a1 (392 bytes each) of the table at **a0.
GT_FUNCTION(0x0885C138u, RaceOperator_get_account_personal_id, DoubleWord, (Game &game, u32 a0, u32 a1)) {
    const Ptr<Object_0885C138_element> element = element_of(game, a0, a1);
    return pair(element->f38, element->f3C);
}

// 0x0885C1FC: v0 = the byte at +0x40 of the element (a2 + element address).
// 0x0885D29C: stores a2 / a3 at +0x38 / +0x3C of the element; v0 = the element.
GT_FUNCTION(0x0885D29Cu, RaceOperator_set_account_personal_id, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const Ptr<Object_0885D29C_element> element = element_of(game, a0, a1);
    element->f38 = a2;
    element->f3C = a3;
}

} // namespace gt::game
