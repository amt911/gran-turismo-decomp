// Functions that share the helpers of this file.
#include "gt/types/088F.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 wsbw(u32 value) {
    return ((value & 0x000000FFu) << 24) | ((value & 0x0000FF00u) << 8) |
           ((value & 0x00FF0000u) >> 8) | ((value & 0xFF000000u) >> 24);
}

} // namespace

// 0x088FDD68: func_088FD9AC(a0) runs under a 0x10 frame; v1 = the word at +8 of its answer, byte-reversed (`wsbw v1, v1`),
// and f0 = those bits as a float (`mtc1 v1, f0`).
GT_FUNCTION(0x088FDD68u, func_088FDD68, Float, (Game &game, Ptr<Object_088FD9AC> a0)) {
    u32 kept_v1 = 0u;
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_088FD9AC(game, a0);
    }
    kept_v1 = wsbw(Ptr<Object_088FDD68_object>(object)->f8);
    return std::bit_cast<float>(kept_v1);
}

} // namespace gt::game
