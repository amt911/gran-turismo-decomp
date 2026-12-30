// Functions that share the helpers of this file.
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds a temporary holder, attaches it by mode (0: first callback and transfer, 1: second callback), then destroys it.
u32 bind_by_mode(Game &game, u32 target, u32 source, u32 mode, u32 argument, u32 attach_first, u32 attach_second) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, slot, 4u);
    mImageShape_holder_from(game, address_of(slot), source);
    if (mode == 0u) {
        const u32 object = slot;
        if (object == 0u) gt_core_null_object_check(game);
        call_address(game, attach_first, {address_of(local_0), object});
        if (target != address_of(local_0)) gt_core_holder_reset(game, target, local_0);
        gt_core_holder_destroy(game, &local_0);
    } else if (mode == 1u) {
        const u32 object = slot;
        if (object == 0u) gt_core_null_object_check(game);
        call_address(game, attach_second, {object, argument});
    }
    return gt_core_holder_destroy(game, &slot);
}

} // namespace

// Fills a holder from `source` and binds it by `mode`, using the first callback when mode is 0 or the second when mode is 1.
GT_FUNCTION(0x089DD580u, mImageShape_color, Word, (Game &game, u32 target, u32 source, u32 mode, u32 argument)) {
    return bind_by_mode(game, target, source, mode, argument, 0x089DCADCu, 0x089DCE68u);
}

// Fills a holder from `source` and binds it by `mode`, using the first callback when mode is 0 or the second when mode is 1.
GT_FUNCTION(0x089DE5C0u, mImageShape_texcoord, Word, (Game &game, u32 target, u32 source, u32 mode, u32 argument)) {
    return bind_by_mode(game, target, source, mode, argument, 0x089DDEA4u, 0x089DE324u);
}

} // namespace gt::game
