// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 run_while_flag_and_take(Game &game, u32 self) {
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, self + 0x60u);
    while (u8_at(game, self + 0x8Du) != 0u) wait_releasing_lock(game, self + 0x60u);
    const u32 vtable = word(game, self);
    call_pointer(game, word(game, vtable + 0x20u), {self});
    const u32 result = word(game, self + 0x90u);
    RecursiveLock_release(game, self + 0x60u);
    return result;
}

} // namespace

GT_FUNCTION(0x08ACC640u, run_while_flagged_and_take, Word, (Game &game, Ptr<Object_08ACB30C> self)) {
    return run_while_flag_and_take(game, self);
}

} // namespace gt::game
