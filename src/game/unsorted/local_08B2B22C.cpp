// Functions that share the helpers of this file.
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// func_08B2B22C's own copy: the asm restores sp before its `jr` (the delay slot `addiu $sp` runs first), so the
// tail call runs at the caller's sp. The frame is therefore released before the vtable call.
u32 forward_to_object_tail(Game &game, u32 self, u32 arg1, u32 slot_offset) {
    u32 returned = 0u;
    u32 object = 0u;
    {
        GT_FRAME(0x10u);
        object = (returned = find_accepting_listed_object(game, self));
    }
    if (object == 0u) {
        return returned;
    }
    const u32 vtable = word(game, object);
    low_word_before(game, vtable);
    const u32 result = call_address(game, word(game, vtable + slot_offset), {object, self, arg1}).v0;
    return result;
}

} // namespace

GT_FUNCTION(0x08B2B22Cu, func_08B2B22C, Word, (Game &game, u32 self, u32 arg1)) {
    return forward_to_object_tail(game, self, arg1, 0x20u);
}

} // namespace gt::game
