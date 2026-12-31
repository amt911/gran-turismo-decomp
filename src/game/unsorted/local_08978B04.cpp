// Functions that share the helpers of this file.
#include "gt/globals/08CBB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08978B04 and 0x08978BBC (a0 = an object; the two bodies are byte-identical): a destructor. Vtable 0x08CBB740
// at +0; the four reference cells at +0x1A8, +0x1A4, +0x1A0 and +0x19C are released with gt_core_holder_destroy in that
// (descending) order; clear_reset_holder_list runs on +0x18C and +0x184; the block at +0x74, its end at +0x84 rounded down
// to words, is released with free_memory; then func_08B28BE0(+0x48), LightMutex_delete_mutex(+0x20), clear_release_handle_holder_list(+0x18)
// and the work ends in a tail call of SlotObject_destroy(a0). (The original also tests `a0 + 0x19C` for null and skips
// the four releases then, which no object address can satisfy; the count is the loop's own 4.)
u32 release_reference_destructor(Game &game, u32 self) {
    {
        GT_FRAME(0x10u);
        put(game, self, methods_of_mUpdateContext);
        for (u32 step = 0u; step < 4u; ++step) {
            gt_core_holder_destroy(game, self + 0x1A8u - step * 4u);
        }
        clear_reset_holder_list(game, self + 0x18Cu);
        clear_reset_holder_list(game, self + 0x184u);
        const u32 block = word(game, self + 0x74u);
        if (block != 0u) {
            free_memory(game, block);
        }
        func_08B28BE0(game);
        LightMutex_delete_mutex(game, self + 0x20u);
        clear_release_handle_holder_list(game, self + 0x18u);
    }
    return SlotObject_destroy(game, self);
}

} // namespace

GT_FUNCTION(0x08978B04u, release_update_context_reference, Word, (Game &game, Ptr<mUpdateContext> self)) {
    return release_reference_destructor(game, self);
}

GT_FUNCTION(0x08978BBCu, mUpdateContext_destroy, Word, (Game &game, Ptr<mUpdateContext> self)) {
    return release_reference_destructor(game, self);
}

} // namespace gt::game
