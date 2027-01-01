// Structured rewrites of functions from 089D0358 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089D.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Asks 0x08C03524 for an object and, while its field_14 is zero, hands self on to 0x089959D4.
GT_FUNCTION(0x089D0358u, mListBox_property_map, Word, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089D0358_object> object = get_listbox_property_map(game);
        if (object->f14 != 0u) return object;
    }
    return mScrollRange_property_map(game, pointer_cast<mScrollRange>(self));
}

// (destination, unused, mode, source handle): mode 0 assigns destination a new float object made from the float at +0x138 of the
// object from 0x089CD62C; mode 1 stores two virtual +0x54 results of the source object at +0x138 and +0x13C of that object.
GT_FUNCTION(0x089D15E0u, mListBox_magnify_ratio, Word, (Game &game, u32 destination, u32 target_handle, u32 mode, Ptr<Object_089D15E0_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, temporary, 0u);
    GT_LOCAL(u32, holder, 4u);
    if (mode == 0u) {
        mListBox_holder_from(game, address_of(holder), target_handle);
        const Ptr<Object_089D15E0_object> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        adhoc_new_float_object(game, address_of(temporary), object->f138);
        const u32 created = temporary;
        if (destination != address_of(temporary)) gt_core_holder_reset(game, destination, created);
        gt_core_holder_destroy(game, &temporary);
        return gt_core_holder_destroy(game, &holder);
    }
    if (mode != 1u) {
        return 1u;
    }
    mListBox_holder_from(game, address_of(holder), target_handle);
    for (u32 offset = 0x138u; offset <= 0x13Cu; offset += 4u) {
        const u32 owner = holder;
        if (owner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089D15E0_object_v2> object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 method = object->f0->f54;
        low_word_before(game, method);
        const float value = call_pointer(game, method, {object}).f0;
        put_float(game, owner + offset, value);
    }
    return gt_core_holder_destroy(game, &holder);
}

// Calls 0x089D31C0 on the global object pointer at 0x08CF4F8C.
GT_FUNCTION(0x089D3CB0u, mListBox_fill_class, Word, (Game &game)) {
    return mListBox_register_members(game, g_m_list_box_class);
}

// Calls 0x089D4D10 with (1, 0xFFFF).
GT_FUNCTION(0x089D4D60u, mLeaveEvent_enlist_at_start, Word, (Game &game)) {
    return mLeaveEvent_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x089D4D6C on the global object pointer at 0x08CF5170.
GT_FUNCTION(0x089D4E34u, mLeaveEvent_fill_class, Word, (Game &game)) {
    return mLeaveEvent_register_members(game, g_m_leave_event_class);
}

// Calls 0x089D50BC with (1, 0xFFFF).
GT_FUNCTION(0x089D510Cu, mKeyReleaseEvent_enlist_at_start, Word, (Game &game)) {
    return mKeyReleaseEvent_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x089D52D0 on the global object pointer at 0x08CF518C.
GT_FUNCTION(0x089D53B0u, mKeyReleaseEvent_fill_class, Word, (Game &game)) {
    return mKeyReleaseEvent_register_members(game, g_m_key_release_event_class);
}

// Calls 0x089D551C with (1, 0xFFFF).
GT_FUNCTION(0x089D556Cu, mKeyPressEvent_enlist_at_start, Word, (Game &game)) {
    return mKeyPressEvent_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x089D5970 on the global object pointer at 0x08CF51A8.
GT_FUNCTION(0x089D5A84u, mKeyPressEvent_fill_class, Word, (Game &game)) {
    return mKeyPressEvent_register_members(game, g_m_key_press_event_class);
}

// Calls 0x089D5C34 with (1, 0xFFFF).
GT_FUNCTION(0x089D5C84u, mKeyEvent_enlist_at_start, Word, (Game &game)) {
    return mKeyEvent_enlist_class(game, 1u, 0xFFFFu);
}

// (target, key): 0x089D5DF4 makes a value object for the key; its node at +0x24, if the node's +4 is set, is turned by
// 0x08A76AAC into a second object, which is assigned to target.
GT_FUNCTION(0x089D60F4u, mKeyEvent_root_window, Word, (Game &game, u32 target, u32 key)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, first, 0u);
    GT_LOCAL(u32, node_slot, 4u);
    GT_LOCAL(u32, second, 8u);
    mKeyEvent_holder_from(game, address_of(first), key);
    const Ptr<Object_089D60F4_value> value = first;
    if (value == 0u) gt_core_null_object_check(game);
    Ptr<Object_089D60F4_node> node = value->node;
    if (node != 0u) {
        const u32 field_4 = node->f4;
        if (field_4 == 0u) node = 0u;
    }
    node_slot = node;
    Holder_copy_2(game, address_of(second), address_of(node_slot));
    if (target != address_of(second)) gt_core_holder_reset(game, target, second);
    gt_core_holder_destroy(game, &second);
    return gt_core_holder_destroy(game, &first);
}

// Calls 0x089D64B8 on the global object pointer at 0x08CF51C4.
GT_FUNCTION(0x089D6608u, mKeyEvent_fill_class, Word, (Game &game)) {
    return mKeyEvent_register_members(game, g_m_key_event_class);
}

} // namespace gt::game
