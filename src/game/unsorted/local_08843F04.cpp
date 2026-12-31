// Functions that share the helpers of this file.
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0896.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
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

// mRaceBuildParameter_eligibleBackupHost(target): the same wrapper reading the byte at +0x81.
GT_FUNCTION(0x08843F04u, mRaceBuildParameter_eligibleBackupHost, Word, (Game &game, u32 target, u32)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08843404> object = produce(game, 0x088435A8u, frame.at(0u), text_08C9C7CC);
    const Ptr<Object_08843F04_entry> entry = func_08843404(game, object);
    adhoc_new_bool_object(game, frame.at(4u), entry->eligible_backup_host);
    {
        u32 temporary = frame.at(4u);
        u32 object_address = frame.at(0u);
        {
            if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        return gt_core_holder_destroy(game, object_address);
    }
}

GT_FUNCTION(0x0896DC4Cu, mWidget_last_actor, Word, (Game &game, u32 value, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const u32 out = value;
        const Ptr<Object_0896DC4C_object> object = produce(game, 0x08969244u, frame.at(0u), text_08CA2880);
        local_4 = object->f94;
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
