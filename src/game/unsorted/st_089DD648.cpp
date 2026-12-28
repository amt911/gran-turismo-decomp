// Structured rewrites of functions from 089DD648 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/089F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089DD648 {

using namespace gt::game::structured;

namespace {

// Consumes a one-shot flag word: if it is 1 it is cleared to 0; returns the old value.
static u32 take_flag_r123(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    if (old == 1u) put(rt, address, 0u);
    return old;
}

} // namespace

} // namespace st_089DD648
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089DD648;

// Resets the shared pointer at self->+0x20[index] to the one at `source`, unless they are the same slot; tail-calls 0x08A5BAD8.
GT_FUNCTION(0x089F107Cu, func_089F107C, Void, (Game &game, Ptr<Object_089F107C> self, u32 index, Ptr<Object_08808608> source)) {
    const u32 slot = self->f20 + index * 4u;
    if (slot == source) {
        return;
    }
    gt_core_holder_reset(game, slot, source->f0[0u]);
}

} // namespace gt::game
