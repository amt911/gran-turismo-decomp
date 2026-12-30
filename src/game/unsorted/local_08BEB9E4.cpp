// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The same dispatch with the argument registers the original sets before each `jalr`: the first target gets
// a0 = first_object and a1 = first_function (the `lw $a1` in the branch's delay slot, kept on both paths); the
// second gets a0 = second_object and a1 = first_result (a1 is never written between the two calls). Used only by
// Class_08CCDB70_dispatch_member_pair.
u32 dispatch_pair_exact(Game &game, u32 result_holder, u32 pairs, u32 base, u32 last_call) {
    // The original's 0x10 frame; s0 = pairs and s1 = result_holder are live across all three calls.
    GT_FRAME(0x10u);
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

GT_FUNCTION(0x08BEB9E4u, Class_08CCDB70_dispatch_member_pair, Word, (Game &game, u32 result_holder, Ptr<Object_08BEB9E4_1> pairs, u32 base)) {
    return dispatch_pair_exact(game, result_holder, pairs, base, 0x08B88F44u);
}

// Class_08CCDB70_dispatch_member_pair with other constants:
GT_FUNCTION(0x08BF6AECu, Class_08CCE7F0_dispatch_member_pair, Word, (Game &game, u32 result_holder, Ptr<Object_08BEB9E4_1> pairs, u32 base)) {
    return dispatch_pair_exact(game, result_holder, pairs, base, 0x08B88F44u);
}

GT_FUNCTION(0x08BFF578u, Class_08CCEF20_dispatch_member_pair, Word, (Game &game, u32 result_holder, Ptr<Object_08BEB9E4_1> pairs, u32 base)) {
    return dispatch_pair_exact(game, result_holder, pairs, base, 0x08B88F44u);
}

GT_FUNCTION(0x08C0F87Cu, Class_08CCFE20_dispatch_member_pair, Word, (Game &game, u32 result_holder, Ptr<Object_08BEB9E4_1> pairs, u32 base)) {
    return dispatch_pair_exact(game, result_holder, pairs, base, 0x08B88F44u);
}

} // namespace gt::game
