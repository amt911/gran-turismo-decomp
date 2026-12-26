// Functions that share the helpers of this file.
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

// func_08843F04(target): the same wrapper reading the byte at +0x81.
GT_FUNCTION(0x08843F04u, func_08843F04, Word, (Game &game, u32 target, u32)) {
    Frame frame(game, 0x20u);
    const u32 object = produce(game, 0x088435A8u, frame.at(0u), 0x08C9C7CCu);
    const u32 entry = func_08843404(game, object);
    adhoc_new_bool_object(game, frame.at(4u), u8_at(game, entry + 0x81u));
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

GT_FUNCTION(0x0896DC4Cu, func_0896DC4C, Word, (Game &game, u32 a0, u32)) {
    Frame frame(game, 0x20u);
    {
        const u32 out = a0;
        const u32 object = produce(game, 0x08969244u, frame.at(0u), 0x08CA2880u);
        put(game, frame.at(4u), word(game, object + 0x94u));
        func_08A76AAC(game, frame.at(8u), frame.at(4u));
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
