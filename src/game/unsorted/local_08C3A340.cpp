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
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0u);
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
    finish(game, slot, first_result, second.v0, second.v1);
    if (target != slot) gt_core_holder_reset(game, target, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

} // namespace

// The bound-pair chain of apply_bound_pair on object `self`, finished by func_08C3144C; the holder goes to `target`.
GT_FUNCTION(0x08C3A340u, func_08C3A340, Word, (Game &game, u32 self, u32 target, u32 base_slot)) {
    return apply_bound_pair(game, self, target, base_slot, func_08C3144C);
}

// The bound-pair chain of apply_bound_pair on object `self`, finished by func_08C3150C; the holder goes to `target`.
GT_FUNCTION(0x08C3A674u, func_08C3A674, Word, (Game &game, u32 self, u32 target, u32 base_slot)) {
    return apply_bound_pair(game, self, target, base_slot, func_08C3150C);
}

} // namespace gt::game
