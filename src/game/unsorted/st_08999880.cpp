// Structured rewrites of functions from 08999880 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/types/0899.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08999784 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08999880u, mScrollBox_enlist_at_start, Word, (Game &game)) {
    return mScrollBox_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08999784 with the fixed arguments (0, 0xFFFF).
GT_FUNCTION(0x0899988Cu, mScrollBox_enlist_at_end, Word, (Game &game)) {
    return mScrollBox_enlist_class(game, 0u, 0xFFFFu);
}

// Constructor of the object in a0: runs 0x089FB918 on it, installs the tables at +0 and +0x38, clears the seven words
// at +0x120..+0x138 and continues in 0x089689C8 with (object, 0).
GT_FUNCTION(0x0899A300u, mScrollBox_construct, Void, (Game &game, Ptr<mScrollBox> object)) {
    {
        GT_FRAME(0x10u);
        construct_scroll_box_base(game, object);
        object->method_table = methods_of_mScrollBox;
        object->second_method_table = methods_08CCBE00;
        for (u32 offset = 0x120u; offset <= 0x138u; offset += 4u) put(game, object + offset, 0u);
    }
    mWidget_set_pack_children(game, pointer_cast<Object_08808D54>(object), 0u);
}

// Destructor of the object in a0: reinstalls its tables at +0 and +0x38, drops the weak reference held at +0x138 and
// continues in 0x089FC750 with the object.
GT_FUNCTION(0x0899A490u, mScrollBox_destroy, Word, (Game &game, Ptr<mScrollBox> object)) {
    {
        GT_FRAME(0x10u);
        const u32 member = object->weak_slot.held_object;
        object->method_table = methods_of_mScrollBox;
        object->second_method_table = methods_08CCBE00;
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return mFBox_destroy_2(game, pointer_cast<mFBox>(object));
}

// Calls 0x0899A540 on the object whose pointer is stored at 0x08CF45E4.
GT_FUNCTION(0x0899A654u, mScrollBox_fill_class, Word, (Game &game)) {
    return mScrollBox_register_members(game, g_scroll_box_class);
}

// Passes the object to 0x08A0E050 unless the word at +0x14 of what 0x08BF3384 returns is set.
GT_FUNCTION(0x0899A794u, mScrollBox_property_map, Word, (Game &game, Ptr<mScrollBox> object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0899A794_state> state = get_scroll_box_property_map(game);
        if (state->f14 != 0u) return state;
    }
    return mBox_property_map(game, object);
}

// Calls 0x0899AAD0 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x0899AC90u, mScrollArea_enlist_at_start, Word, (Game &game)) {
    return mScrollArea_enlist_class(game, 1u, 0xFFFFu);
}

// Passes the object to 0x08A027C8 unless the word at +0x14 of what 0x08BF37C0 returns is set.
GT_FUNCTION(0x0899B180u, mScrollArea_property_map, Word, (Game &game, Ptr<mScrollArea> object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0899B180_state> state = get_scroll_area_property_map(game);
        if (state->f14 != 0u) return state;
    }
    return mComposite_property_map(game, object);
}

// Calls 0x0899B224 on the object whose pointer is stored at 0x08CF4648.
GT_FUNCTION(0x0899B490u, mScrollArea_fill_class, Word, (Game &game)) {
    return mScrollArea_register_members(game, g_scroll_area_class);
}

// Calls 0x0899B8F0 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x0899B940u, mScriptWatcher_enlist_at_start, Word, (Game &game)) {
    return mScriptWatcher_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x0899C0C4 on the object whose pointer is stored at 0x08CF46C4.
GT_FUNCTION(0x0899C204u, mScriptWatcher_fill_class, Word, (Game &game)) {
    return mScriptWatcher_register_members(game, g_script_watcher_class);
}

// Calls 0x0899C254 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x0899C2A4u, mScriptEvent_enlist_at_start, Word, (Game &game)) {
    return mScriptEvent_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game
