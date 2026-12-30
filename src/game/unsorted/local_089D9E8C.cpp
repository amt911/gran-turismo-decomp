// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/089D.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_with_v0(Game &game, u32 value, u32 target, std::initializer_list<u32> arguments) {
    low_word_before(game, value); return call_address(game, target, arguments).v0;
}

u32 virtual_call(Game &game, u32 target, std::initializer_list<u32> arguments) {
    return call_with_v0(game, target, target, arguments);
}

u32 flag_then_slot(Game &game, u32 self, u32 index, u32 slot_offset) {
    const u32 vtable = word(game, self);
    u32 flag_or_remaining = u8_at(game, self + 0x8Cu);
    const u32 slot = word(game, vtable + slot_offset);
    if (flag_or_remaining != 0u) {
        const u32 done = virtual_call(game, word(game, vtable + 0x1C8u), {self});
        flag_or_remaining = done - index;
        index = flag_or_remaining - 1u;
    }
    return call_with_v0(game, flag_or_remaining, slot, {self, index});
}

} // namespace

GT_FUNCTION(0x089D9E8Cu, set_part_easing_type, Word, (Game &game, Ptr<Object_089D9E8C> self, u32 index, u32 extra)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089D72D0> found = flag_then_slot(game, self, index, 0x1D4u);
    frame.close();
    return set_easing_type(game, found, extra);
}

GT_FUNCTION(0x089D9FF8u, set_value_at_index, Word, (Game &game, Ptr<Object_089D9E8C> self, u32 index, Ptr<Object_089D7530_1> extra)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089D7530> found = flag_then_slot(game, self, index, 0x1D4u);
    frame.close();
    return set_value_from_name_2(game, found, extra);
}

} // namespace gt::game
