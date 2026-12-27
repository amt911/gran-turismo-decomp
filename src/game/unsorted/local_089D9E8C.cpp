// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/089D.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_with_v0(Game &game, u32 v0, u32 target, std::initializer_list<u32> arguments) {
    low_word_before(game, v0); return call_address(game, target, arguments).v0;
}

u32 virtual_call(Game &game, u32 target, std::initializer_list<u32> arguments) {
    return call_with_v0(game, target, target, arguments);
}

u32 flag_then_slot(Game &game, u32 self, u32 index, u32 slot_offset) {
    const u32 vtable = word(game, self);
    u32 v0 = u8_at(game, self + 0x8Cu);
    const u32 slot = word(game, vtable + slot_offset);
    if (v0 != 0u) {
        const u32 done = virtual_call(game, word(game, vtable + 0x1C8u), {self});
        v0 = done - index;
        index = v0 - 1u;
    }
    return call_with_v0(game, v0, slot, {self, index});
}

} // namespace

GT_FUNCTION(0x089D9E8Cu, func_089D9E8C, Word, (Game &game, Ptr<Object_089D9E8C> a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_089D9E8C> self = a0;
        const u32 index = a1;
        const u32 extra = a2;
        const Ptr<Object_089D72D0> answer = flag_then_slot(game, self, index, 0x1D4u);
        frame.close();
        return func_089D72D0(game, answer, extra);
    }
}

GT_FUNCTION(0x089D9FF8u, func_089D9FF8, Word, (Game &game, Ptr<Object_089D9E8C> a0, u32 a1, Ptr<Object_089D7530_1> a2)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_089D9E8C> self = a0;
        const u32 index = a1;
        const Ptr<Object_089D7530_1> extra = a2;
        const Ptr<Object_089D7530> answer = flag_then_slot(game, self, index, 0x1D4u);
        frame.close();
        return func_089D7530(game, answer, extra);
    }
}

} // namespace gt::game
