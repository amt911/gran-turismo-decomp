// Functions that share the helpers of this file.
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CAC.hpp"
#include "gt/types/08A1.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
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

GT_FUNCTION(0x08A103E0u, mActor_prev_actor, Word, (Game &game, u32 value, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const u32 out = value;
        const Ptr<Object_08A103E0_object> object = produce(game, 0x08A0FD80u, frame.at(0u), text_08CA97A4);
        local_4 = object->prev_actor;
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

GT_FUNCTION(0x08A358F0u, MSound_isPlayingStream, Word, (Game &game, u32 result_holder, u32)) {
    GT_FRAME(0x20u);
    {
        const u32 out = result_holder;
        const Ptr<Object_08A34F08> object = produce(game, 0x08A354ECu, frame.at(0u), text_08CACF04);
        const u32 value = is_playing_2(game, object);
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
