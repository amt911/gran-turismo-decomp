// Functions that share the helpers of this file.
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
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

GT_FUNCTION(0x089F2C30u, MFrameImageFace_getTLImagePath, Word, (Game &game, u32 destination, u32)) {
    GT_FRAME(0x20u);
    {
        const u32 out = destination;
        const u32 object = produce(game, 0x089F2518u, frame.at(4u), text_08CA8158);
        const u32 value = func_089F174C(game, object);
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

// 0x08A406E4: the object mGameInputData_holder_from_2 builds at frame+4 (null trips 0x08CADA84); make_formatted_string_object formats it into the
// string at frame+0 with a 0x80-byte buffer at frame+8.
GT_FUNCTION(0x08A406E4u, mGameInputData_name, Word, (Game &game, u32 target, u32)) {
    GT_FRAME(0xA0u);
    const Ptr<Object_08A4064C_1> object = produce(game, 0x08A3F684u, frame.at(4u), text_08CADA84);
    make_formatted_string_object(game, frame.at(0u), object, frame.at(8u), 0x80u);
    {
        u32 temporary = frame.at(0u);
        u32 object_address = frame.at(4u);
        {
            if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        return gt_core_holder_destroy(game, object_address);
    }
}

GT_FUNCTION(0x08A71594u, adhoc_init_26D844_peek, Word, (Game &game, u32 result_holder, u32)) {
    GT_FRAME(0x20u);
    {
        const u32 out = result_holder;
        const Ptr<Object_08A70D40> object = produce(game, 0x08A70F28u, frame.at(0u), text_08CB0A14);
        const u32 value = read_and_append_byte(game, object);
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
