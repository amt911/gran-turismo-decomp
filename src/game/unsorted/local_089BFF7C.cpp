// Functions that share the helpers of this file.
#include "gt/globals/08CA5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089B.hpp"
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

// 0x089BFF7C: the same wrapper, reading through get_end_pts.
GT_FUNCTION(0x089BFF7Cu, MMovieFace_getEndPts, Word, (Game &game, u32 destination, u32 a1)) {
    GT_FRAME(0x20u);
    {
        const u32 out = destination;
        const Ptr<Object_089BF1B0> object = produce(game, 0x089BEE4Cu, frame.at(0u), text_08CA5EB4);
        const u64 value = get_end_pts(game, object);
        new_long_holder_from_words(game, frame.at(4u), a1, static_cast<u32>(value), static_cast<u32>(value >> 32));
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
