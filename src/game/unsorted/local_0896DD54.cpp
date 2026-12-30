// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08B5.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

u32 convert_vector(Game &game, u32 destination, u32 source, u32 mode, u32 extra, u32 mode_0_call, u32 mode_1_call) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08BE9708_1, local_10, 0x10u);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    if (mode == 0u) {
        GT_LOCAL(u32, holder, 8u);
        local_20 = 0u;
        local_24 = 0u;
        local_28 = 0u;
        put(game, frame.at(0x2Cu), 0u);
        mWidget_holder_from(game, address_of(holder), source);
        const u32 handle = holder;
        if (handle == 0u) gt_core_null_object_check(game);
        call_address(game, mode_0_call, {handle, address_of(local_20), address_of(local_24), address_of(local_28), frame.at(0x2Cu)});
        gt_core_holder_destroy(game, &holder);
        GT_LOCAL(u32, temporary, 4u);
        local_10.f0 = local_20;
        local_10.f4 = local_24;
        local_10.f8 = local_28;
        local_10.fC = word(game, frame.at(0x2Cu));
        make_vector4_object(game, address_of(temporary), &local_10);
        const u32 new_value = temporary;
        if (destination != address_of(temporary)) gt_core_holder_reset(game, destination, new_value);
        return gt_core_holder_destroy(game, &temporary);
    } else if (mode == 1u) {
        const u32 vector = frame.at(0x20u);
        get_object_vector(game, vector, extra);
        mWidget_holder_from(game, address_of(local_0), source);
        const u32 handle = local_0;
        if (handle == 0u) gt_core_null_object_check(game);
        call_address(game, mode_1_call, {handle, vector, frame.at(0x24u), frame.at(0x28u), frame.at(0x2Cu)});
        return gt_core_holder_destroy(game, &local_0);
    } else {
        return 1u;
    }
}

} // namespace

GT_FUNCTION(0x0896DD54u, mWidget_window_geometry, Word, (Game &game, u32 destination, u32 source, u32 mode, u32 extra)) {
    return convert_vector(game, destination, source, mode, extra, 0x0896A35Cu, 0x0896A9C4u);
}

// Same shape as 0x0896DD54 (convert_vector), with the callees 0x08969B98 (mode 0) and 0x08969D2C (mode 1).
GT_FUNCTION(0x0896DE90u, mWidget_screen_geometry, Word, (Game &game, u32 destination, u32 source, u32 mode, u32 extra)) {
    return convert_vector(game, destination, source, mode, extra, 0x08969B98u, 0x08969D2Cu);
}

} // namespace gt::game
