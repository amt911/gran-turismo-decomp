// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Class_08CCEDF0_dispatch_member_pair only: the same dispatch with the frame its prologue makes (`addiu sp, -0x10`, s0/s1/ra saved), and
// the argument registers the original sets before each `jalr`: a0 = the object, a1 = first_function for the first
// call and the first result for the second (the second call keeps a1 from the first).
u32 dispatch_pair_framed(Game &game, u32 result_holder, u32 pairs, u32 base, u32 last_call) {
    GT_FRAME(0x10u);
    const u32 first_offset = word(game, pairs + 0x18u);
    const u32 first_object = base + static_cast<u32>(signed_of(first_offset) >> 1);
    const u32 first_function = word(game, pairs + 0x14u);
    const u32 first_target = (first_offset & 1u) != 0u ? word(game, word(game, first_object) + first_function) : first_function;
      // both paths leave the target in v0 before the jalr
      // the delay slot's `lw a1, 0x14(a1)` runs on both paths
    const u32 first_result = call_pointer(game, first_target, {first_object, first_function}).v0;
    const u32 second_offset = word(game, pairs + 0x20u);
    const u32 second_object = first_result + static_cast<u32>(signed_of(second_offset) >> 1);
    const u32 second_function = word(game, pairs + 0x1Cu);
    const u32 second_target = (second_offset & 1u) != 0u ? word(game, word(game, second_object) + second_function) : second_function;
      // `addu a1, v0, zero` before the second jalr
    const u32 second_result = call_pointer(game, second_target, {second_object, first_result}).v0;
    call_address(game, last_call, {result_holder, second_result});
    return result_holder;
}

} // namespace

GT_FUNCTION(0x08BFDE18u, Class_08CCEDF0_dispatch_member_pair, Word, (Game &game, u32 result_holder, Ptr<Object_08BFDE18_1> pairs, u32 base)) {
    return dispatch_pair_framed(game, result_holder, pairs, base, 0x08A76ABCu);
}

} // namespace gt::game
