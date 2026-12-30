// Functions that share the helpers of this file.
#include "gt/globals/08CA2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 produce(Game &game, u32 producer, u32 object_address, u32 message) {
    call_address(game, producer, {object_address});
    const u32 object = word(game, object_address);
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

} // namespace

// 0x0896DB38: the same wrapper, reading through find_previous_window.
GT_FUNCTION(0x0896DB38u, mWidget_prev_window, Word, (Game &game, u32 value, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const u32 out = value;
        const Ptr<Object_08808D54> object = produce(game, 0x08969244u, frame.at(0u), text_08CA2880);
        local_4 = find_previous_window(game, object);
        Holder_copy_2(game, frame.at(8u), address_of(local_4));
        {
            u32 temporary = frame.at(8u);
            u32 object_address = frame.at(0u);
            {
                if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
                gt_core_holder_destroy(game, temporary);
            }
            return gt_core_holder_destroy(game, object_address);
        }
    }
}

} // namespace gt::game
