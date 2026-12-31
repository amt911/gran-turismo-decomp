// Structured rewrites of functions from 0898FF88 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08BF08A8() (which ignores the argument and answers an object) and reads its field +0x14 into v1.
// If that field is non-zero the function returns it with v0 left as the object; otherwise it tail-calls 0x089959D4(self).
GT_FUNCTION(0x0898FF88u, mTextBoxFace_property_map, Word, (Game &game, Ptr<mTextBoxFace> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0898FF88_answer> answer = get_empty_textbox_face_property_map(game);
        const u32 field_14 = answer->property_map;
        if (field_14 != 0u) return answer;  // v0 stays the object the call answered
    }
    return mScrollRange_property_map(game, pointer_cast<mScrollRange>(self));
}

// Calls 0x08BF09B0() (which ignores the argument and answers an object) and reads its field +0x14 into v1.
// If that field is non-zero the function returns it with v0 left as the object; otherwise it tail-calls 0x08A0E050(self).
GT_FUNCTION(0x089941F0u, mScrollbar_property_map, Word, (Game &game, u32 self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089941F0_answer> answer = get_empty_scrollbar_property_map(game);
        const u32 field_14 = answer->property_map;
        if (field_14 != 0u) return answer;  // v0 stays the object the call answered
    }
    return mBox_property_map(game, self);
}

} // namespace gt::game
