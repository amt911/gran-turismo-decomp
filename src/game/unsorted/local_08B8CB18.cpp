// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls a member function of the invoker on the object picked by `index_slot`, then a second bound member on that result
// with the converted `value_argument` (get_bool_value), and returns what the second one returns.
u32 tagged_int(Game &game, u32 invoker, u32 index_slot, u32 value_argument) {
    GT_FRAME(0x10u);
    const u32 tag = word(game, invoker + 0x18u);
    const u32 index = word(game, index_slot);
    const u32 base = word(game, invoker + 0x14u);
    const u32 at = index + static_cast<u32>(static_cast<s32>(tag) >> 1);
    u32 function = base;
    if ((tag & 1u) != 0u) function = word(game, word(game, at) + base);
    high_word_before(game, tag & 1u);
    const u32 object = call_pointer(game, function, {at, index, base, tag}).v0;

    const u32 second_tag = word(game, invoker + 0x28u);
    const u32 half = static_cast<u32>(static_cast<s32>(second_tag) >> 1);
    const u32 pointer = object + half;
    u32 target;
    if ((second_tag & 1u) != 0u) {
        const u32 second_base = word(game, invoker + 0x24u);
        const u32 entry = word(game, pointer) + second_base;
        target = word(game, entry);
        low_word_before(game, entry);
        high_word_before(game, second_base);
    } else {
        target = word(game, invoker + 0x24u);
        low_word_before(game, 0u);
        high_word_before(game, half);
    }
    const u32 value = get_bool_value(game, value_argument);
    frame.close();
    return call_address(game, target, {pointer, value}).v0;
}

} // namespace

// Two-step bound member call: a0 is the invoker, a1 points at the object's address, a2 is the value to convert.
GT_FUNCTION(0x08B8CB18u, Class_08CBE9C8_call_member_with_int, Word, (Game &game, Ptr<Object_08B8CB18> invoker, u32 index_slot, u32 value_argument)) {
    return tagged_int(game, invoker, index_slot, value_argument);
}

// Two-step bound member call: a0 is the invoker, a1 points at the object's address, a2 is the value to convert.
GT_FUNCTION(0x08BEE09Cu, Class_08CCE0B0_call_member_with_int, Word, (Game &game, Ptr<Object_08B8CB18> invoker, u32 index_slot, u32 value_argument)) {
    return tagged_int(game, invoker, index_slot, value_argument);
}

} // namespace gt::game
