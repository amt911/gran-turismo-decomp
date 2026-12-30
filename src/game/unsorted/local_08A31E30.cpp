// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 holder_cast(Game &game, u32 out, u32 source, u32 class_of, u32 fallback, bool fallback_takes_source) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        low_word_before(game, 1u);
        return 1u;
    }
    const u32 cls = call_address(game, class_of, {out, 0u}).v0;
    if (gt_game_isInstanceOf(game, object, cls) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        low_word_before(game, 1u);
        return 1u;
    }
    call_address(game, fallback, {address_of(local_0), fallback_takes_source ? source : cls});
    u32 holds = 0u;
    if (const u32 made = local_0; made != 0u) {
        gt_core_holder_reset(game, out, made);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &local_0);
    return holds;
}

} // namespace

GT_FUNCTION(0x08A31E30u, mNetworkPlatform_take_or_empty, Word, (Game &game, Ptr<u32> out, u32 source)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, out, source, 0x08A31CC8u, kNilHolder, false); }

GT_FUNCTION(0x08A55984u, stShort_take_or_empty, Word, (Game &game, u32 out, u32 source)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, out, source, 0x08A55884u, kNilHolder, false); }

} // namespace gt::game
