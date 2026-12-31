// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_shared_string(Game &game, u32 object, u32 scratch) {
    const u32 block = object - 0xCu;
    if (block == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, object - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, block);
}

} // namespace

// ---- 0x089EF980 ----
// Destructor: two vtables (0x08CBF080, then 0x08CBF2BC at +0x38), two COW strings released (the blocks at +0x23C and
// +0x238, each with a byte of this frame as the deallocator's scratch), then the base destructor 0x089E2430(self).
// v0 = that last call's answer.
GT_FUNCTION(0x089EF980u, mGraphFace_destroy, Word, (Game &game, Ptr<mGraphFace> self)) {
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);
    self->method_table = methods_of_mGraphFace;
    self->secondary_method_table = methods_08CBF2BC;
    gt_core_holder_destroy(game, self + 0x244u);
    gt_core_holder_destroy(game, self + 0x240u);
    release_shared_string(game, self->string, sp + 1u);
    release_shared_string(game, self->text[0u], sp);
    return mImageFace_destroy_2(game, pointer_cast<mImageFace>(self));
}

} // namespace gt::game
