// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies the three-word vector at `offset` of the two sub-objects of `self` (+8 and +0xC) to the stack, passes each to func_08B4A5E8
// with the factor at +0x10 or +0x14 of `self`, combines them with func_08B4AA34 and hands the result to func_08BADADC with a slot holding `out`.
u32 vector_pair_op(Game &game, u32 self, u32 out, u32 offset) {
    Frame frame(game, 0x60u);
    const u32 first_copy = frame.at(0x0Cu);
    const u32 second_copy = frame.at(0u);
    const u32 combined = frame.at(0x18u);
    put(game, frame.at(0x30u), out);
    const u32 first = word(game, self + 8u) + offset;
    const u32 second = word(game, self + 0xCu) + offset;
    const float first_factor = float_at(game, self + 0x10u);
    const float second_factor = float_at(game, self + 0x14u);
    for (u32 k = 0u; k < 12u; k += 4u) put(game, first_copy + k, word(game, first + k));
    func_08B4A5E8(game, first_copy, first_factor);
    for (u32 k = 0u; k < 12u; k += 4u) put(game, second_copy + k, word(game, second + k));
    func_08B4A5E8(game, second_copy, second_factor);
    for (u32 k = 0u; k < 12u; k += 4u) put(game, combined + k, word(game, first_copy + k));
    func_08B4AA34(game, combined, combined, second_copy);
    return func_08BADADC(game, frame.at(0x30u), combined);
}

} // namespace

// Vector pair op at offset 0x1C of the two sub-objects of self (see vector_pair_op).
GT_FUNCTION(0x088A083Cu, func_088A083C, Word, (Game &game, Ptr<Object_0889FC80> self, u32 out)) {
    return vector_pair_op(game, self, out, 0x1Cu);
}

// Vector pair op at offset 0x28 of the two sub-objects of self (see vector_pair_op).
GT_FUNCTION(0x088A090Cu, func_088A090C, Word, (Game &game, Ptr<Object_0889FC80> self, u32 out)) {
    return vector_pair_op(game, self, out, 0x28u);
}

} // namespace gt::game
