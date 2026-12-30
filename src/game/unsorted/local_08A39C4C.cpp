// Functions that share the helpers of this file.
#include "gt/globals/08CAD.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call_float(Game &game, u32 target, std::initializer_list<u32> arguments, float value) {
    u32 answer = 0u;
    answer = call_address(game, target, arguments, {value}).v0;
    return answer;
}

enum class Reported { Word, UnsignedHalf, UnsignedByte, Object, Address, Float };

// The reporting shape every function of the family has: a 0x20-byte frame, a constructor on a temporary (`object_below`
// false: it builds at sp+4 and the report builds at sp — true: the constructor builds at sp and the report at sp+4),
// the object read back from that slot, one build call with the value, then 0x08A5BAD8 for the caller's holder a0
// (unless the holder *is* the temporary: `beq a0, sp+4`) and 0x08A5B9EC on both temporaries, the first-built one last.
u32 report_value(Game &game, u32 holder, u32 source, u32 constructor, u32 error_text, u32 report, Reported reported, u32 offset, bool object_below) {
    GT_FRAME(0x20u);
    const u32 object_slot = frame.at(object_below ? 0u : 4u);
    const u32 value_slot = frame.at(object_below ? 4u : 0u);
    call_address(game, constructor, {object_slot, source});
    const u32 object = word(game, object_slot);
    if (object == 0u) gt_core_null_object_check(game);
    switch (reported) {
    case Reported::Word: call_address(game, report, {value_slot, word(game, object + offset)}).v0; break;
    case Reported::UnsignedHalf: call_address(game, report, {value_slot, u16_at(game, object + offset)}).v0; break;
    case Reported::UnsignedByte: call_address(game, report, {value_slot, u8_at(game, object + offset)}).v0; break;
    case Reported::Object: call_address(game, report, {value_slot, object}).v0; break;
    case Reported::Address: call_address(game, report, {value_slot, object + offset}).v0; break;
    case Reported::Float: own_call_float(game, report, {value_slot}, float_at(game, object + offset)); break;
    }
    if (holder != value_slot) gt_core_holder_reset(game, holder, word(game, value_slot));
    gt_core_holder_destroy(game, value_slot);
    return gt_core_holder_destroy(game, object_slot);
}

} // namespace

GT_FUNCTION(0x08A39C4Cu, MPipe_size, Word, (Game &game, u32 holder, u32 source)) {
    return report_value(game, holder, source, 0x08A39AF0u, text_08CAD480, 0x08A85B1Cu, Reported::Word, 0x20u, true);
}

GT_FUNCTION(0x08A4163Cu, mDomNode_attrs, Word, (Game &game, u32 holder, u32 source)) {
    return report_value(game, holder, source, 0x08A40E90u, text_08CADBFC, 0x08A41554u, Reported::Object, 0u, true);
}

} // namespace gt::game
