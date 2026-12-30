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

// 0x088FDD68: get_current_table_word(self) runs under a 0x10 frame; v1 = the word at +8 of its answer, byte-reversed (`wsbw v1, v1`),
// and f0 = those bits as a float (`mtc1 v1, f0`).
GT_FUNCTION(0x088FDD68u, get_current_entry_third_float, Float, (Game &game, Ptr<Object_088FD9AC> self)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_current_table_word(game, self);
    }
    const u32 value = wsbw(Ptr<Object_088FDD68_object>(object)->f8);
    return std::bit_cast<float>(value);
}

} // namespace gt::game
