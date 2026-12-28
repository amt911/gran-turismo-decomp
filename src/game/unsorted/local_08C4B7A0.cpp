// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- containers -----------------------------------------------------------------------------------------------------
// 0x08C4B740 and 0x08C4B7A0 (a0 = a three-word container): its three words are taken (begin, end, capacity), the
// container is emptied, the words go to a stack triple (sp+4, sp+8, sp+0xC) and `target` runs with
// (begin, end, sp, end, capacity); the word at sp+4 the call leaves behind is released by 0x08B35254 when it is set.
// v0 is that call's result, or the word at sp+4 when it stayed.
void drain_container(Game &game, u32 self, u32 target) {
    Frame frame(game, 0x20u);
    const u32 second = word(game, self + 4u);
    const u32 first = word(game, self);
    const u32 third = word(game, self + 8u);
    put(game, self + 8u, 0u);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put(game, frame.at(0xCu), third);
    put(game, frame.at(4u), first);
    put(game, frame.at(8u), second);
    call_address(game, target, {first, second, frame.at(0u), second, third});
    const u32 held = word(game, frame.at(4u));
    if (held != 0u) gt_libc_free(game, held);
}

} // namespace

GT_FUNCTION(0x08C4B7A0u, func_08C4B7A0, Void, (Game &game, Ptr<Object_08C4B43C> self)) {
    drain_container(game, self, 0x08C498C4u);
}

} // namespace gt::game
