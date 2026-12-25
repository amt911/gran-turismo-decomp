// Structured rewrites of functions from 089DD648 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Resets the shared pointer at self->+0x20[index] to the one at `source`, unless they are the same slot; tail-calls 0x08A5BAD8.
void func_089F107C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 slot = word(rt, self + 0x20u) + index * 4u;
    if (slot == source) {
        give(ctx, slot);
        return;
    }
    give(ctx, slot);
    tail_call(ctx, 0x08A5BAD8u, {slot, word(rt, source)});
}

} // namespace st_089DD648
} // namespace gt::game

GT_DECOMP(0x089F107Cu, gt::game::st_089DD648::func_089F107C, gt::ReturnKind::Word);
