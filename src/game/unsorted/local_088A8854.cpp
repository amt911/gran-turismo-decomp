// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Scales the three floats at `offset` in the object at self+4 by self+0xC and those in the object at self+8 by self+0x10,
// combines both (func_08B4AA34) and hands the result, with a slot holding `target`, to func_08BADADC.
u32 float_vector_chain(Game &game, u32 self, u32 target, u32 offset) {
    Frame frame(game, 0x60u);
    const u32 second = frame.at(0u);
    const u32 first = frame.at(0xCu);
    const u32 combined = frame.at(0x18u);
    const u32 slot = frame.at(0x30u);
    put(game, slot, target);
    const u32 object = word(game, self + 4u);
    const u32 other = word(game, self + 8u);
    put_float(game, first, float_at(game, object + offset));
    put_float(game, first + 4u, float_at(game, object + offset + 4u));
    put_float(game, first + 8u, float_at(game, object + offset + 8u));
    const float first_scale = float_at(game, self + 0xCu);
    const float second_scale = float_at(game, self + 0x10u);
    func_08B4A5E8(game, first, first_scale);
    put_float(game, second, float_at(game, other + offset));
    put_float(game, second + 4u, float_at(game, other + offset + 4u));
    put_float(game, second + 8u, float_at(game, other + offset + 8u));
    func_08B4A5E8(game, second, second_scale);
    for (u32 i = 0u; i < 12u; i += 4u) put(game, combined + i, word(game, first + i));
    func_08B4AA34(game, combined, combined, second);
    return func_08BADADC(game, slot, combined);
}

} // namespace

// float_vector_chain on the vectors at +0x10.
GT_FUNCTION(0x088A8854u, func_088A8854, Word, (Game &game, Ptr<Object_088A8568> self, u32 target)) {
    return float_vector_chain(game, self, target, 0x10u);
}

// float_vector_chain on the vectors at +0x1C.
GT_FUNCTION(0x088A8924u, func_088A8924, Word, (Game &game, Ptr<Object_088A8568> self, u32 target)) {
    return float_vector_chain(game, self, target, 0x1Cu);
}

// float_vector_chain on the vectors at +0x28.
GT_FUNCTION(0x088A89F4u, func_088A89F4, Word, (Game &game, Ptr<Object_088A8568> self, u32 target)) {
    return float_vector_chain(game, self, target, 0x28u);
}

} // namespace gt::game
