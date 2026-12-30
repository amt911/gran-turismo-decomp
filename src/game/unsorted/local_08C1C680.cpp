// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls a method through two bound member-function pairs held by `self`: the first (+0x14 function, +0x18 adjustment) on the object in
// *holder_slot gives a second object, on which the second pair (+0x1C function, +0x20 adjustment) is tail-called with the three arguments.
// An adjustment is twice the offset of `this`, plus 1 when the function is a slot of the virtual table.
u32 forward_member_call(Game &game, u32 self, u32 argument1, u32 holder_slot, u32 argument2, u32 argument3) {
    GT_FRAME(0x20u);
    const u32 adjustment = word(game, self + 0x18u);
    const u32 holder = word(game, holder_slot);
    const u32 function = word(game, self + 0x14u);
    const u32 object = holder + static_cast<u32>(signed_of(adjustment) >> 1);
    u32 first = function;
    if ((adjustment & 1u) != 0u) first = word(game, word(game, object) + function);
    high_word_before(game, adjustment & 1u);
    const u32 resolved = call_pointer(game, first, {object, function, holder, argument2, argument3, adjustment}).v0;
    const u32 second = word(game, self + 0x20u);
    const u32 half = static_cast<u32>(signed_of(second) >> 1);
    const u32 receiver = resolved + half;
    u32 target = 0u;
    if ((second & 1u) != 0u) {
        const u32 offset = word(game, self + 0x1Cu);
        const u32 entry = word(game, receiver) + offset;
        target = word(game, entry);
        high_word_before(game, offset);
        low_word_before(game, entry);
    } else {
        target = word(game, self + 0x1Cu);
        high_word_before(game, half);
        low_word_before(game, 0u);
    }
    frame.close();
    return call_address(game, target, {receiver, argument1, argument2, argument3}).v0;
}

} // namespace

// Tail call through the two bound member functions of `self` (see forward_member_call).
GT_FUNCTION(0x08C1C680u, Class_08CD1EB0_forward_member_call, Word, (Game &game, Ptr<Object_08C1C680> self, u32 argument1, u32 holder_slot, u32 argument2, u32 argument3)) {
    return forward_member_call(game, self, argument1, holder_slot, argument2, argument3);
}

// Tail call through the two bound member functions of `self` (see forward_member_call).
GT_FUNCTION(0x08C24C98u, Class_08CD39D0_forward_member_call, Word, (Game &game, Ptr<Object_08C1C680> self, u32 argument1, u32 holder_slot, u32 argument2, u32 argument3)) {
    return forward_member_call(game, self, argument1, holder_slot, argument2, argument3);
}

// Tail call through the two bound member functions of `self` (see forward_member_call).
GT_FUNCTION(0x08C2A814u, Class_08CD4390_forward_member_call, Word, (Game &game, Ptr<Object_08C1C680> self, u32 argument1, u32 holder_slot, u32 argument2, u32 argument3)) {
    return forward_member_call(game, self, argument1, holder_slot, argument2, argument3);
}

// Tail call through the two bound member functions of `self` (see forward_member_call).
GT_FUNCTION(0x08C2DD8Cu, Class_08CD4800_forward_member_call, Word, (Game &game, Ptr<Object_08C1C680> self, u32 argument1, u32 holder_slot, u32 argument2, u32 argument3)) {
    return forward_member_call(game, self, argument1, holder_slot, argument2, argument3);
}

// Tail call through the two bound member functions of `self` (see forward_member_call).
GT_FUNCTION(0x08C375F4u, Class_08CD56D8_forward_member_call, Word, (Game &game, Ptr<Object_08C1C680> self, u32 argument1, u32 holder_slot, u32 argument2, u32 argument3)) {
    return forward_member_call(game, self, argument1, holder_slot, argument2, argument3);
}

// Tail call through the two bound member functions of `self` (see forward_member_call).
GT_FUNCTION(0x08C37824u, Class_08CD5720_forward_member_call, Word, (Game &game, Ptr<Object_08C1C680> self, u32 argument1, u32 holder_slot, u32 argument2, u32 argument3)) {
    return forward_member_call(game, self, argument1, holder_slot, argument2, argument3);
}

} // namespace gt::game
