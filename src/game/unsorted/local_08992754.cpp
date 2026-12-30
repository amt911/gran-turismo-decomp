// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- the conditional copy assignment (0x08A5BAD8 / 0x08A76F20 / 0x08A76AA0 / 0x08A5B9EC) ---
// a0 = the destination holder, a1 = the source holder. The source word at +0 is the object: null moves null into the
// destination and answers 1. Otherwise `accessor(a0, 0)` builds a handle, 0x08A76F20(object, handle) answers whether
// the source's object can be adopted (non-zero: 0x08A5BAD8(destination, source word) and 1), and the fallback builds
// a temporary at sp (0x08A76AA0), moves its word into the destination when it is not null (answering 1) and releases
// it (0x08A5B9EC). v0 = the flag the original keeps in s3.
u32 assign_from_holder(Game &game, u32 destination, u32 source, u32 accessor) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, destination, 0u);
        low_word_before(game, 1u); return 1u;
    }
    const u32 handle = call_address(game, accessor, {destination, 0u}).v0;
    if (gt_game_isInstanceOf(game, object, handle) != 0u) {
        gt_core_holder_reset(game, destination, word(game, source));
        return 1u;
    }
    // 08A76AA0 sets its own a1 (lui a1, 0x08CF6ED8): the original leaves the previous callee's a1, which it ignores.
    Holder_make_empty(game, address_of(local_0));
    u32 moved = 0u;
    if (local_0 != 0u) {
        gt_core_holder_reset(game, destination, local_0);
        moved = 1u;
    }
    gt_core_holder_destroy(game, &local_0);
    return moved;
}

} // namespace

// --- the conditional copy assignments, one per accessor ---
GT_FUNCTION(0x08992754u, mScrolledWindow_take_or_empty, Word, (Game &game, u32 destination, Ptr<Object_08992754_1> source)) {
    return assign_from_holder(game, destination, source, 0x089922E8u);
}

} // namespace gt::game
