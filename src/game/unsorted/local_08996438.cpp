// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 find_check_apply(Game &game, u32 self, u32 slot, u32 find) {
    GT_FRAME(0x10u);
    const u32 object = word(game, slot);
    if (object == 0u) {
        low_word_before(game, 0u); return 0u;
    }
    const u32 found = call_address(game, find, {self, slot}).v0;
    if (gt_game_isInstanceOf(game, object, found) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, self, word(game, slot));
    return 1u;
}

} // namespace

GT_FUNCTION(0x08996438u, mScrollClip_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08996438_1> slot)) {
    return find_check_apply(game, self, slot, 0x08995C78u);
}

} // namespace gt::game
