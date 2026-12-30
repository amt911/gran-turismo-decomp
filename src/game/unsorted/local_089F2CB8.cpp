// Functions that share the helpers of this file.
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CAD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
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

GT_FUNCTION(0x089F2CB8u, MFrameImageFace_getTRImagePath, Word, (Game &game, u32 destination, u32)) {
    GT_FRAME(0x20u);
    {
        const u32 out = destination;
        const u32 object = produce(game, 0x089F2518u, frame.at(4u), text_08CA8158);
        const u32 value = func_089F1754(game, object);
        StringObject_make(game, frame.at(0u), value);
        {
            u32 temporary = frame.at(0u);
            u32 object_address = frame.at(4u);
            {
                if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
                gt_core_holder_destroy(game, temporary);
            }
            return gt_core_holder_destroy(game, object_address);
        }
    }
}

GT_FUNCTION(0x089F2D40u, MFrameImageFace_getBLImagePath, Word, (Game &game, u32 destination, u32)) {
    GT_FRAME(0x20u);
    {
        const u32 out = destination;
        const u32 object = produce(game, 0x089F2518u, frame.at(4u), text_08CA8158);
        const u32 value = func_089F175C(game, object);
        StringObject_make(game, frame.at(0u), value);
        {
            u32 temporary = frame.at(0u);
            u32 object_address = frame.at(4u);
            {
                if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
                gt_core_holder_destroy(game, temporary);
            }
            return gt_core_holder_destroy(game, object_address);
        }
    }
}

GT_FUNCTION(0x08A396A4u, MProgress_getRemainSecond, Word, (Game &game, u32 result_holder, u32)) {
    GT_FRAME(0x20u);
    {
        const u32 out = result_holder;
        const Ptr<Object_08A38B2C> object = produce(game, 0x08A391F0u, frame.at(0u), text_08CAD378);
        const u32 value = round_down_remaining_seconds(game, object);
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

GT_FUNCTION(0x08A3AFC8u, mMusic_volume, Word, (Game &game, u32 destination, u32)) {
    GT_FRAME(0x20u);
    {
        const u32 out = destination;
        const Ptr<Object_08A3A310> object = produce(game, 0x08A3A9D0u, frame.at(0u), text_08CAD544);
        const float value = func_08A3A320(game, object);
        adhoc_new_float_object(game, frame.at(4u), value);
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

GT_FUNCTION(0x08A3B050u, mMusic_repeat, Word, (Game &game, u32 destination_holder, u32)) {
    GT_FRAME(0x20u);
    {
        const u32 out = destination_holder;
        const Ptr<Object_08A3A310> object = produce(game, 0x08A3A9D0u, frame.at(0u), text_08CAD544);
        const u32 value = func_08A3A318(game, object);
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
