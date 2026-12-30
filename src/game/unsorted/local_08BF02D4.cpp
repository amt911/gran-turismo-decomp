// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Invokes a member-pointer style pair on an object: the first method (invoker+0x14, adjustment/virtual tag at +0x18) is applied to
// *index_slot, the second (+0x24, tag +0x28) to its result, with the float that func_08B8C5D4 makes from `value` in f12.
u32 tagged_float(Game &game, u32 invoker, u32 index_slot, u32 value) {
    GT_FRAME(0x10u);
    const u32 tag = word(game, invoker + 0x18u);
    const u32 index = word(game, index_slot);
    const u32 base = word(game, invoker + 0x14u);
    const u32 at = index + static_cast<u32>(signed_of(tag) >> 1);
    u32 function = base;
    if ((tag & 1u) != 0u) function = word(game, word(game, at) + base);
    high_word_before(game, tag & 1u);
    const u32 object = call_pointer(game, function, {at, index, base, tag}).v0;

    const u32 next_tag = word(game, invoker + 0x28u);
    const u32 half = static_cast<u32>(signed_of(next_tag) >> 1);
    const u32 target_object = object + half;
    u32 method;
    if ((next_tag & 1u) == 0u) {
        method = word(game, invoker + 0x24u);
        low_word_before(game, 0u);
        high_word_before(game, half);
    } else {
        const u32 table_offset = word(game, invoker + 0x24u);
        const u32 slot = word(game, target_object) + table_offset;
        method = word(game, slot);
        low_word_before(game, slot);
        high_word_before(game, table_offset);
    }
    const float converted = func_08B8C5D4(game, value);
    frame.close();
    return call_address(game, method, {target_object}, {converted}).v0;
}

} // namespace

// Runs the tagged invoker's two methods on *index_slot, passing `value` converted to float.
GT_FUNCTION(0x08BF02D4u, Class_08CCE258_call_member_with_float, Word, (Game &game, Ptr<Object_08BF02D4> invoker, u32 index_slot, u32 value)) {
    return tagged_float(game, invoker, index_slot, value);
}

// Runs the tagged invoker's two methods on *index_slot, passing `value` converted to float.
GT_FUNCTION(0x08BFC5C4u, Class_08CCEBB8_invoke_with_float, Word, (Game &game, Ptr<Object_08BF02D4> invoker, u32 index_slot, u32 value)) {
    return tagged_float(game, invoker, index_slot, value);
}

} // namespace gt::game
