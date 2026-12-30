// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls two bound member functions of `self` (pointer at +0x14 / +0x1C, this adjustment at +0x18 / +0x20; an odd adjustment
// means virtual), gives both results to `finish`, which fills a holder on the stack, and stores it in `target`.
u32 apply_bound_pair(Game &game, u32 self, u32 target, u32 base_slot, void (*finish)(Game &, u32, u32, u32, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 first_adjustment = word(game, self + 0x18u);
    const u32 base = word(game, base_slot);
    u32 first_method = word(game, self + 0x14u);
    const u32 first_pointer = first_method;
    const u32 first_object = base + static_cast<u32>(static_cast<s32>(first_adjustment) >> 1);
    if ((first_adjustment & 1u) != 0u) first_method = word(game, word(game, first_object) + first_pointer);
    high_word_before(game, first_adjustment & 1u);
    const u32 first_result = call_pointer(game, first_method, {first_object, first_pointer, base, first_adjustment}).v0;
    const u32 second_adjustment = word(game, self + 0x20u);
    const u32 half = static_cast<u32>(static_cast<s32>(second_adjustment) >> 1);
    const u32 second_object = first_result + half;
    u32 second_method;
    if ((second_adjustment & 1u) != 0u) {
        const u32 second_pointer = word(game, self + 0x1Cu);
        high_word_before(game, second_pointer);
        second_method = word(game, word(game, second_object) + second_pointer);
    } else {
        high_word_before(game, half);
        second_method = word(game, self + 0x1Cu);
    }
    const GuestResult second = call_pointer(game, second_method, {second_object, first_result});
    finish(game, address_of(slot), first_result, second.v0, second.v1);
    if (target != address_of(slot)) gt_core_holder_reset(game, target, slot);
    return gt_core_holder_destroy(game, &slot);
}

} // namespace

// The bound-pair chain of apply_bound_pair on object `self`, finished by forward_long_object_assignment; the holder goes to `target`.
GT_FUNCTION(0x08C3A340u, Class_08CD5D10_call_long_getter_chain, Word, (Game &game, u32 self, u32 target, u32 base_slot)) {
    return apply_bound_pair(game, self, target, base_slot, forward_long_object_assignment);
}

// The bound-pair chain of apply_bound_pair on object `self`, finished by make_long_value_2; the holder goes to `target`.
GT_FUNCTION(0x08C3A674u, Class_08CD5BF0_get_chained_long_value, Word, (Game &game, u32 self, u32 target, u32 base_slot)) {
    return apply_bound_pair(game, self, target, base_slot, make_long_value_2);
}

} // namespace gt::game
