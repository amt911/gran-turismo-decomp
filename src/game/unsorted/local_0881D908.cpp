// Functions that share the helpers of this file.
#include "gt/globals/08C98.hpp"
#include "gt/types/0881.hpp"
#include "gt/functions/0881.hpp"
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

// 0x0881D908 (value = the destination string): the same shape, the value being the word at +0.
GT_FUNCTION(0x0881D908u, MCarCollection_getAllCarTypeCount, Word, (Game &game, u32 value, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const u32 out = value;
        const Ptr<Object_0881B068> object = produce(game, 0x0881BD98u, address_of(local_4), text_08C98F48);
        const Ptr<Object_0881D908_record> record = func_0881B068(game, object);
        gt_core_holder_destroy(game, &local_4);
        adhoc_new_integer_object(game, frame.at(0u), record->count);
        {
            u32 temporary = frame.at(0u);
            if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
            return gt_core_holder_destroy(game, temporary);
        }
    }
}

} // namespace gt::game
