// Functions that share the helpers of this file.
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The gated pair. The word at a1 is held_object. first(a0, a1) answers; then 0x08A76F20(held_object, answer) must be nonzero, and then
// 0x08A5BAD8(a0, word(a1)) runs and v0 = 1. Any other path gives v0 = 0.
u32 gated_pair(Game &game, u32 self, u32 slot, u32 first) {
    GT_FRAME(0x10u);
    const u32 held_object = word(game, slot);
    if (held_object == 0u) {
        low_word_before(game, 0u); return 0u;
    }
    const u32 answer = call_address(game, first, {self, slot}).v0;
    if (gt_game_isInstanceOf(game, held_object, answer) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, self, word(game, slot));
    return 1u;
}

} // namespace

// 0x088087B0 family: gated pair on 0x08808524.
GT_FUNCTION(0x088087B0u, hMapArray_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return gated_pair(game, self, slot, 0x08808524u);
}

GT_FUNCTION(0x0880EF48u, mRaceDisplayFace_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return gated_pair(game, self, slot, 0x0880DB84u);
}

GT_FUNCTION(0x0881BC80u, mCarCollection_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return gated_pair(game, self, slot, 0x0881B060u);
}

GT_FUNCTION(0x088247ACu, mRaceOperator_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return gated_pair(game, self, slot, 0x08824668u);
}

GT_FUNCTION(0x08846ED0u, mRaceParameter_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return gated_pair(game, self, slot, 0x08846E48u);
}

GT_FUNCTION(0x08854844u, mCarParameter_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return gated_pair(game, self, slot, 0x08854670u);
}

GT_FUNCTION(0x088588ECu, mCarObject_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return gated_pair(game, self, slot, 0x088586F0u);
}

GT_FUNCTION(0x089692C4u, mWidget_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return gated_pair(game, self, slot, 0x08965B94u);
}

} // namespace gt::game
