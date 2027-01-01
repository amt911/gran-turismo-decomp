// Functions that share the helpers of this file.
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_vector(Game &game, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, destination + offset, word(game, source + offset));
}

} // namespace

GT_FUNCTION(0x08B4AEC4u, lerp_vector3, Void, (Game &game, u32 out, u32 first, u32 second, float t)) {
    GT_FRAME(0x50u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_18, 0x18u);
    copy_vector(game, address_of(local_C), first);
    scale_vector3(game, &local_C, 1.0f - t);
    copy_vector(game, address_of(local_0), second);
    scale_vector3(game, &local_0, t);
    copy_vector(game, address_of(local_18), address_of(local_C));
    add_vector3(game, &local_18, &local_18, &local_0);
    copy_vector(game, out, address_of(local_18));
}

} // namespace gt::game
