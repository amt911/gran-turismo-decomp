// Functions that share the helpers of this file.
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
    if (block == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, object - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, block);
}

} // namespace

// ---- 0x089EF980 ----
// Destructor: two vtables (0x08CBF080, then 0x08CBF2BC at +0x38), two COW strings released (the blocks at +0x23C and
// +0x238, each with a byte of this frame as the deallocator's scratch), then the base destructor 0x089E2430(self).
// v0 = that last call's answer.
GT_FUNCTION(0x089EF980u, func_089EF980, Word, (Game &game, Ptr<Object_089EDA30> self)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    self->f0 = 0x08CBF080u;
    self->f38 = 0x08CBF2BCu;
    gt_core_holder_destroy(game, self + 0x244u);
    gt_core_holder_destroy(game, self + 0x240u);
    release_shared_string(game, self->f23C.f0[0u], sp + 1u);
    release_shared_string(game, self->f238[0u], sp);
    return func_089E2430(game, pointer_cast<Object_08966878>(self));
}

} // namespace gt::game
