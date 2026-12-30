// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// A tagged pair whose second half is the tail call (three instances: 0x08C25A3C and 0x08C2CDC4 with 0x08AA2920,
// 0x08C37E8C with 0x08AA2AFC; a0 = the pair object, base_holder = a pointer to the argument object, t0 = the first free
// argument). `prepare(t0, a1)` runs first, then the two tagged calls described at tagged_pair_call — the pairs at
// +0x14/+0x18 and +0x1C/+0x20, the argument object's word as the base; the first call gets the pair's tag in a1 —
// and the second target is the tail call with (its argument, the prepared value).
u32 tagged_pair_tail(Game &game, u32 self, u32 a1, u32 base_holder, u32 a3, u32 a4, u32 prepare) {
    GT_FRAME(0x10u);
    const u32 prepared = call_address(game, prepare, {a4, a1, base_holder, a3}).v0;
    const u32 base = word(game, base_holder);  // the original reads the argument object only after the prepare call
    const u32 first_tag = word(game, self + 0x18u);
    const u32 first_base = word(game, self + 0x14u);
    const u32 first_argument = base + static_cast<u32>(static_cast<s32>(first_tag) >> 1);
    u32 first_target = first_base;
    if ((first_tag & 1u) != 0u) first_target = word(game, word(game, first_argument) + first_base);
    const u32 first = call_pointer(game, first_target, {first_argument, first_tag}).v0;
    const u32 second_tag = word(game, self + 0x20u);
    const u32 second_base = word(game, self + 0x1Cu);
    const u32 second_argument = first + static_cast<u32>(static_cast<s32>(second_tag) >> 1);
    u32 second_target = second_base;
    if ((second_tag & 1u) != 0u) second_target = word(game, word(game, second_argument) + second_base);
    frame.close();
    return call_address(game, second_target, {second_argument, prepared}).v0;
}

} // namespace

// Class_08CD3D68_set_uint_through_getter with other constants:
GT_FUNCTION(0x08C2CDC4u, func_08C2CDC4, Word, (Game &game, Ptr<Object_08C2CDC4> self, u32 second, u32 base_holder, u32 fourth, u32 first)) {
    return tagged_pair_tail(game, self, second, base_holder, fourth, first, 0x08AA2920u);
}

GT_FUNCTION(0x08C37E8Cu, func_08C37E8C, Word, (Game &game, Ptr<Object_08C2CDC4> self, u32 second, u32 base_holder, u32 fourth, u32 first)) {
    return tagged_pair_tail(game, self, second, base_holder, fourth, first, 0x08AA2AFCu);
}

GT_FUNCTION(0x08C38348u, func_08C38348, Word, (Game &game, Ptr<Object_08C2CDC4> self, u32 second, u32 base_holder, u32 fourth, u32 first)) {
    return tagged_pair_tail(game, self, second, base_holder, fourth, first, 0x08AA2964u);
}

GT_FUNCTION(0x08C38580u, func_08C38580, Word, (Game &game, Ptr<Object_08C2CDC4> self, u32 second, u32 base_holder, u32 fourth, u32 first)) {
    return tagged_pair_tail(game, self, second, base_holder, fourth, first, 0x08AA2A30u);
}

GT_FUNCTION(0x08C38638u, func_08C38638, Word, (Game &game, Ptr<Object_08C2CDC4> self, u32 second, u32 base_holder, u32 fourth, u32 first)) {
    return tagged_pair_tail(game, self, second, base_holder, fourth, first, 0x08AA2A74u);
}

GT_FUNCTION(0x08C386F0u, func_08C386F0, Word, (Game &game, Ptr<Object_08C2CDC4> self, u32 second, u32 base_holder, u32 fourth, u32 first)) {
    return tagged_pair_tail(game, self, second, base_holder, fourth, first, 0x08AA2AB8u);
}

} // namespace gt::game
