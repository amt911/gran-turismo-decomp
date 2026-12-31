// Functions that share the helpers of this file.
#include "gt/globals/08C9C.hpp"
#include "gt/types/0884.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/08A5.hpp"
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

// mRaceBuildParameter_hostMigration(target): mRaceBuildParameter_holder_from builds an object in the frame, func_08843404(object) an entry whose byte at +0x80
// goes into adhoc_new_bool_object(string, byte); the string is assigned to target, then both temporaries are destroyed.
GT_FUNCTION(0x08843E7Cu, mRaceBuildParameter_hostMigration, Word, (Game &game, u32 target, u32)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08843404> object = produce(game, 0x088435A8u, frame.at(0u), text_08C9C7CC);
    const Ptr<Object_08843E7C_entry> entry = func_08843404(game, object);
    adhoc_new_bool_object(game, frame.at(4u), entry->host_migration);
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

} // namespace gt::game
