// Structured rewrites of functions from 08A91AEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Takes the object at self+0x1C (when null, checks the default 0x08CB208C via 0x08A5BB7C),
// then tail-jumps to its slot 0xD8 with a0 = the object.
GT_FUNCTION(0x08A939B0u, hByteStream_byte_count, Word, (Game &game, Ptr<hByteStream> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0881B068> object = self->holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 target = word(game, object->interface_objects[0u].begin + 0xD8u);
    frame.close();
    return call_pointer(game, target, {object}).v0;
}

// Stores `value` (a1) into the word table at 0x08D40674 + 4*`index` (a0) when index < 0x20, otherwise asserts when the
// flag word at 0x08CDFB3C is odd. Returns the table slot address in v0.
GT_FUNCTION(0x08ADEA5Cu, set_table_word, Void, (Game &game, u32 index, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADEA5C_slot> slot = &g_settings_pool + index * 4u;
    if (index >= 0x20u) {
        if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 0x2C9u, text_08C9101C, index);
            return;
        }
        return;
    }
    slot->table_word = value;
}

} // namespace gt::game
