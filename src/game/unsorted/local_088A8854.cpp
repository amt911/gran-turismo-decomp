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
// combines both (add_vector3) and hands the result, with a slot holding `target`, to store_three_words.
u32 float_vector_chain(Game &game, u32 self, u32 target, u32 offset) {
    GT_FRAME(0x60u);
    GT_LOCAL(float[3], second, 0u);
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
    scale_vector3(game, first, first_scale);
    second[0] = float_at(game, other + offset);
    second[1] = float_at(game, other + offset + 4u);
    second[2] = float_at(game, other + offset + 8u);
    scale_vector3(game, &second[0], second_scale);
    for (u32 i = 0u; i < 12u; i += 4u) put(game, combined + i, word(game, first + i));
    add_vector3(game, combined, combined, &second[0]);
    return store_three_words(game, slot, combined);
}

} // namespace

// float_vector_chain on the vectors at +0x10.
GT_FUNCTION(0x088A8854u, Class_08CC2C68_get_first_blended_vector, Word, (Game &game, Ptr<Object_088A8568> self, u32 target)) {
    return float_vector_chain(game, self, target, 0x10u);
}

// float_vector_chain on the vectors at +0x1C.
GT_FUNCTION(0x088A8924u, Class_08CC2C68_get_second_blended_vector, Word, (Game &game, Ptr<Object_088A8568> self, u32 target)) {
    return float_vector_chain(game, self, target, 0x1Cu);
}

// float_vector_chain on the vectors at +0x28.
GT_FUNCTION(0x088A89F4u, Class_08CC2C68_get_third_blended_vector, Word, (Game &game, Ptr<Object_088A8568> self, u32 target)) {
    return float_vector_chain(game, self, target, 0x28u);
}

} // namespace gt::game
