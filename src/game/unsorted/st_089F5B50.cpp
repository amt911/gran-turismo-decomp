// Structured rewrites of functions from 089F5B50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF5.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089F5B50 {

using namespace gt::game::structured;

} // namespace st_089F5B50
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089F5B50;

// Tail call to 0x089F5B00 with a0 = 1 and a1 = 0xFFFF (a priority of 0xFFFF for group 1).
GT_FUNCTION(0x089F5B50u, mFocusEnterEvent_enlist_at_start, Word, (Game &game)) {
    return mFocusEnterEvent_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x089F5DFC with a0 = the word at 0x08CF59C8; v0 holds 0x08CF0000 on entry.
GT_FUNCTION(0x089F5EF4u, mFocusEnterEvent_fill_class, Word, (Game &game)) {
    return mFocusEnterEvent_register_members(game, g_m_focus_enter_event_class);
}

// Tail call to 0x089F63BC with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x089F65E4u, mFadeActor_enlist_at_start, Word, (Game &game)) {
    return mFadeActor_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x089F7298 with a0 = the word at 0x08CF59F4; v0 holds 0x08CF0000 on entry.
GT_FUNCTION(0x089F7534u, mFadeActor_fill_class, Word, (Game &game)) {
    return mFadeActor_register_members(game, g_m_fade_actor_class);
}

// Tail call to 0x089F7944 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x089F7B08u, mFaceColorInterpolator_enlist_at_start, Word, (Game &game)) {
    return mFaceColorInterpolator_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x089F8F9C with a0 = the word at 0x08CF5AB0; v0 holds 0x08CF0000 on entry.
GT_FUNCTION(0x089F9164u, mFaceColorInterpolator_fill_class, Word, (Game &game)) {
    return mFaceColorInterpolator_register_members(game, g_m_face_color_interpolator_class);
}

// Forwards to 0x08C0CA90(self + 0xA8, array + index * 64) for the 64-byte element `index` (a1) of the array at self +
// 0xA8; a negative index returns self in v0 without calling.
GT_FUNCTION(0x089F9170u, mFaceColorInterpolator_erase_record_at_index, Word, (Game &game, Ptr<mFaceColorInterpolator> self, u32 index)) {
    const u32 offset = index << 6u;
    if (signed_of(index) >= 0) {
        const Ptr<Object_08BE834C> array = pointer_cast<Object_08BE834C>(self->records.begin);
        return erase_record_2(game, address_of(self->records), array + offset);
    } else {
        return self;
    }
}

// Picks a field of the record at self: the word at +0x10 of its first element when it holds exactly one 32-byte element,
// otherwise the word at +0xC.
GT_FUNCTION(0x089FAEC0u, get_single_or_cached_value, Word, (Game &game, Ptr<Object_089F9B24> self)) {
    const Ptr<Object_089FAEC0_first> first = self->f0;
    const u32 end = self->f4;
    const s32 count = signed_of(end - first) >> 5;
    if (count == 1) return first->f10;
    else return self->cached_value;
}

// Tail call to 0x089FC45C with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x089FC4ACu, mFBox_enlist_at_start, Word, (Game &game)) {
    return mFBox_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game

