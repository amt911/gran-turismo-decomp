// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 checked_holder(Game &game, u32 holder, u32 message) {
    if (holder == 0u) {
        Frame frame(game, 0x10u);
        (void)gt_core_null_object_check(game);
    }
    return holder;
}

} // namespace

// func_08AA2A74 / func_08AA2AB8(this): the holder this[0] (checked), then its vtable method at offset 0x38 / 0x34 called with a0 = holder; v0 = its result.
GT_FUNCTION(0x08AA2A74u, func_08AA2A74, Word, (Game &game, u32 a0)) {
    const u32 holder = checked_holder(game, word(game, a0), 0x08CB2B50u);
    const u32 method = word(game, word(game, holder) + 0x38u);
    Frame frame(game, 0x10u);
    return call_pointer(game, method, {holder}).v0;
}

GT_FUNCTION(0x08AA2AB8u, func_08AA2AB8, Word, (Game &game, u32 a0)) {
    const u32 holder = checked_holder(game, word(game, a0), 0x08CB2B50u);
    const u32 method = word(game, word(game, holder) + 0x34u);
    Frame frame(game, 0x10u);
    return call_pointer(game, method, {holder}).v0;
}

// func_08C2822C(this) -> whether the record this[2] has a nonzero word at +0x50 (a null record calls func_08A5BB7C first).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a zero word at +0x50 (v0 = 0), and a null record (the assert call, then the load goes on).
GT_FUNCTION(0x08C2822Cu, func_08C2822C, Word, (Game &game, u32 a0)) {
    const u32 record = checked_holder(game, word(game, a0 + 8u), 0x08CB14E0u);
    return word(game, record + 0x50u) != 0u ? 1u : 0u;
}

} // namespace gt::game
