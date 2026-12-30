// Functions that share the helpers of this file.
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

enum class Reported { Word, Float };

// A constructor (`constructor`) fills a stack temporary; the object it leaves there (`object_below`: at sp, its value
// at sp+4; otherwise at sp+4, its value at sp) is reported through 0x08A85B1C (word) or 0x08A87EEC (float, the field at
// `offset`); a null object goes through 0x08A5BB7C(error_text). The value is moved into the caller's holder unless
// the holder is the temporary itself (0x08A5BAD8) and both temporaries are released (0x08A5B9EC), the value first.
u32 report_value(Game &game, u32 holder, u32 source, u32 constructor, u32 error_text, Reported reported, u32 offset, bool object_below) {
    GT_FRAME(0x20u);
    const u32 object_slot = frame.at(object_below ? 0u : 4u);
    const u32 value_slot = frame.at(object_below ? 4u : 0u);
    call_address(game, constructor, {object_slot, source});
    const u32 object = word(game, object_slot);
    if (object == 0u) gt_core_null_object_check(game);
    if (reported == Reported::Word) {
        adhoc_new_integer_object(game, value_slot, word(game, object + offset));
    } else {
        adhoc_new_float_object(game, value_slot, float_at(game, object + offset));
    }
    if (holder != value_slot) gt_core_holder_reset(game, holder, word(game, value_slot));
    gt_core_holder_destroy(game, value_slot);
    return gt_core_holder_destroy(game, object_slot);
}

} // namespace

// 0x0896DCD4 (a0 = the caller's holder): 0x08969244 builds the object at sp + 4, its word at +0x8C is reported as a
// word, the value is moved to the holder unless it is the temporary, and both temporaries are released.
GT_FUNCTION(0x0896DCD4u, MWidget_countActor, Word, (Game &game, u32 holder, u32 source)) {
    return report_value(game, holder, source, 0x08969244u, text_08CA2880, Reported::Word, 0x8Cu, false);
}

// 0x089C3A14: the same shape as 0x0896DCD4 with 0x089C39D4, 0x08CA62A0 and the float at +0x28 (0x08A87EEC).
GT_FUNCTION(0x089C3A14u, mMotionEvent_y, Word, (Game &game, u32 holder, u32 source)) {
    return report_value(game, holder, source, 0x089C39D4u, text_08CA62A0, Reported::Float, 0x28u, false);
}

// mMotionEvent_y with other constants:
GT_FUNCTION(0x089C3AF4u, mMotionEvent_x, Word, (Game &game, u32 holder, u32 source)) {
    return report_value(game, holder, source, 0x089C39D4u, text_08CA62A0, Reported::Float, 0x24u, false);
}

} // namespace gt::game
