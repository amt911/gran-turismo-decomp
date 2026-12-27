// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The same dispatch with the argument registers the original sets before each jalr: a1 = the target's second
// argument (the pair's function word for the first call, the first result for the second), which dispatch_pair
// leaves as the caller's value. Used by func_08C07D78 only, so the shared helper keeps its shape for the others.
u32 dispatch_pair_with_a1(Game &game, u32 result_holder, u32 pairs, u32 base, u32 last_call) {
    Frame frame(game, 0x10u);
    const u32 first_offset = word(game, pairs + 0x18u);
    const u32 first_object = base + static_cast<u32>(signed_of(first_offset) >> 1);
    const u32 first_function = word(game, pairs + 0x14u);
    const u32 first_target = (first_offset & 1u) != 0u ? word(game, word(game, first_object) + first_function) : first_function;
    const u32 first_result = call_pointer(game, first_target, {first_object, first_function}).v0;
    const u32 second_offset = word(game, pairs + 0x20u);
    const u32 second_object = first_result + static_cast<u32>(signed_of(second_offset) >> 1);
    const u32 second_function = word(game, pairs + 0x1Cu);
    const u32 second_target = (second_offset & 1u) != 0u ? word(game, word(game, second_object) + second_function) : second_function;
    const u32 second_result = call_pointer(game, second_target, {second_object, first_result}).v0;
    call_address(game, last_call, {result_holder, second_result});
    return result_holder;
}

} // namespace

GT_FUNCTION(0x08C07D78u, func_08C07D78, Word, (Game &game, u32 result_holder, Ptr<Object_08C07D78_1> pairs, u32 base)) {
    return dispatch_pair_with_a1(game, result_holder, pairs, base, 0x08B88F44u);
}

} // namespace gt::game
