// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Shared by 08A93944, 08A979A0, 08A9855C, 08A9BA28, 08AAF6B4, 08AB3E48 (they differ only in `first`):
// item = *(a1); item == 0 -> 0. x = first(a0, a1); g(item, x) == 0 -> 0. Else h(a0, *(a1)) and 1.
u32 chain_check(Game &game, u32 self, u32 pointer, u32 first) {
    GT_FRAME(0x10u);
    const u32 item = word(game, pointer);
    if (item == 0u) {
        low_word_before(game, 0u); return 0u;
    }
    const u32 x = call_address(game, first, {self, pointer}).v0;
    if (gt_game_isInstanceOf(game, item, x) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, self, word(game, pointer));
    return 1u;
}

} // namespace

GT_FUNCTION(0x08A93944u, hByteStream_take_if_class, Word, (Game &game, u32 self, u32 pointer)) {
    return chain_check(game, self, pointer, 0x08A93690u);
}

GT_FUNCTION(0x08A979A0u, hBool_take_if_class, Word, (Game &game, u32 self, u32 pointer)) {
    return chain_check(game, self, pointer, 0x08A97344u);
}

GT_FUNCTION(0x08AAF6B4u, hVoid_take_if_class, Word, (Game &game, u32 self, u32 pointer)) {
    return chain_check(game, self, pointer, 0x08AAF4BCu);
}

GT_FUNCTION(0x08AB3E48u, hRegexp_take_if_class, Word, (Game &game, u32 self, u32 pointer)) {
    return chain_check(game, self, pointer, 0x08AB3D54u);
}

} // namespace gt::game
