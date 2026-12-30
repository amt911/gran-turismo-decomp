// Functions that share the helpers of this file.
#include "gt/globals/08CAD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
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

GT_FUNCTION(0x08A3B0D8u, mMusic_number, Word, (Game &game, u32 destination_holder, u32)) {
    GT_FRAME(0x20u);
    {
        const u32 out = destination_holder;
        const Ptr<Object_08A3A310> object = produce(game, 0x08A3A9D0u, frame.at(0u), text_08CAD544);
        const u32 value = func_08A3A310(game, object);
        adhoc_new_integer_object(game, frame.at(4u), value);
        {
            u32 temporary = frame.at(4u);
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
