// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Two functions (a0 = a 3-word container): the container is emptied into a local {unused, word +0, word +4, word +8} and
// the target gets (word +0, word +4, &local); the word at +0 the call leaves in the local is released by 0x08B35254 when it
// is set, and v0 holds it (or the release's answer).
void container_step(Game &game, u32 self, u32 target) {
    Frame frame(game, 0x20u);
    const u32 first = word(game, self);
    const u32 second = word(game, self + 4u);
    const u32 third = word(game, self + 8u);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, frame.at(4u), first);
    put(game, frame.at(8u), second);
    put(game, frame.at(0xCu), third);
    call_address(game, target, {first, second, frame.at(0u)});
    const u32 leftover = word(game, frame.at(4u));
    if (leftover != 0u) gt_libc_free(game, leftover);
}

} // namespace

GT_FUNCTION(0x08C4B740u, func_08C4B740, Void, (Game &game, Ptr<Object_08B05DC4> self)) {
    container_step(game, self, 0x08C498B4u);
}

} // namespace gt::game
