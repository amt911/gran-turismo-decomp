// Functions that share the helpers of this file.
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds a temporary holder, attaches it by mode (0: first callback and transfer, 1: second callback), then destroys it.
u32 bind_by_mode(Game &game, u32 target, u32 source, u32 mode, u32 argument, u32 attach_first, u32 attach_second) {
    Frame frame(game, 0x30u);
    const u32 slot = frame.at(4u);
    func_089DB3B4(game, slot, source);
    if (mode == 0u) {
        const u32 object = word(game, slot);
        if (object == 0u) gt_core_null_object_check(game);
        call_address(game, attach_first, {frame.at(0u), object});
        if (target != frame.at(0u)) gt_core_holder_reset(game, target, word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
    } else if (mode == 1u) {
        const u32 object = word(game, slot);
        if (object == 0u) gt_core_null_object_check(game);
        call_address(game, attach_second, {object, argument});
    }
    return gt_core_holder_destroy(game, slot);
}

} // namespace

// Fills a holder from `source` and binds it by `mode`, using the first callback when mode is 0 or the second when mode is 1.
GT_FUNCTION(0x089DD580u, func_089DD580, Word, (Game &game, u32 target, u32 source, u32 mode, u32 argument)) {
    return bind_by_mode(game, target, source, mode, argument, 0x089DCADCu, 0x089DCE68u);
}

// Fills a holder from `source` and binds it by `mode`, using the first callback when mode is 0 or the second when mode is 1.
GT_FUNCTION(0x089DE5C0u, func_089DE5C0, Word, (Game &game, u32 target, u32 source, u32 mode, u32 argument)) {
    return bind_by_mode(game, target, source, mode, argument, 0x089DDEA4u, 0x089DE324u);
}

} // namespace gt::game
