// Functions that share the helpers of this file.
#include "gt/globals/08D75.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_element(Game &game, u32 chars, Frame &frame) {
    constexpr u32 kEmptyRep = data_shared_empty_cell;
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyRep) return;
    const u32 previous = exchange_and_add(game, chars - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(previous) <= 0) free_memory_3(game, rep);
}

} // namespace

GT_FUNCTION(0x08BBEBE4u, destroy_record_range_3, Void, (Game &game, u32 element, Ptr<Object_088B0AA0> end)) {
    Frame frame(game, 0x30u);
    if (element == end) return;
    u32 chars = word(game, element);
    for (;;) {
        element += 0x10u;
        release_element(game, chars, frame);
        if (element == end) break;
        chars = word(game, element);
    }
}

} // namespace gt::game
