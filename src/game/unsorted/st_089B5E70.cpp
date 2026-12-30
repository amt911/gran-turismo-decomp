// Structured rewrites of functions from 089B5E70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF4.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Moves the object's list (+0x138) by `step` and, with a cursor (+0x124, byte +0x158), searches the next position (restoring the old head
// if none) and scrolls (+0x168..+0x174) to keep the node in the window [+0x160, +0x164]. Returns whether it moved, or the plain list step.
GT_FUNCTION(0x089B5E70u, mOptionMenu_incIndex, Word, (Game &game, Ptr<Object_0896F9DC> object, u32 step)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(float, local_18, 0x18u);
    GT_LOCAL(float, local_1C, 0x1Cu);
    const Ptr<Object_08B2068C> list = object + 0x138u;
    if (object->child_list == 0u || u8_at(game, object + 0x158u) == 0u) {
        return move_position_in_range(game, list, step);
    }
    const u32 old_head = list->head;
    u32 moved = 0u;
    if (move_position_in_range(game, list, step) != 0u) {
        const u32 head = list->head;
        const u32 position = signed_of(step) > 0 ? find_unflagged_index_from(game, object, head)
                                                 : find_child_position_at_or_before(game, object, head);
        if (signed_of(position) >= 0) {
            func_08B207A4(game, list, position);
            moved = 1u;
        } else {
            func_08B207A4(game, list, old_head);
        }
    }
    const u32 node = func_089B5E10(game, object);
    if (node != 0u) {
        // Each rectangle is four floats: the second is its top, the fourth its height.
        get_screen_box(game, node, &local_0, &local_4, &local_8, &local_C);
        const float top = local_4;
        if (top < float_at(game, object + 0x160u)) {
            get_screen_box(game, pointer_cast<Object_08965BE0>(object->fader), &local_10, &local_14, &local_18, &local_1C);
            const float other = local_14;
            object->motion.f4 = 0u;
            object->motion.z_position = other;
            const float node_top = local_4;
            const float window_start = float_at(game, object + 0x160u);
            object->motion.f0 = 0u;
            object->target_level = (window_start - node_top) + other;
        } else if (object->upper_bound < top + local_C) {
            get_screen_box(game, pointer_cast<Object_08965BE0>(object->fader), &local_10, &local_14, &local_18, &local_1C);
            const float height = local_C;
            const float other = local_14;
            const float node_top = local_4;
            object->motion.z_position = other;
            object->motion.f4 = 0u;
            const float window_end = object->upper_bound;
            object->motion.f0 = 0u;
            object->target_level = other - ((node_top + height) - window_end);
        }
    }
    return moved;
}

// Hands the object to 0x08A0E050 unless the word at +0x14 of what 0x08BFE51C returns is set.
GT_FUNCTION(0x089B72F4u, mOptionMenu_property_map, Word, (Game &game, Ptr<Object_0896F9DC> object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089B72F4_state> state = get_option_menu_property_map(game);
        if (state->f14 != 0u) return state;
    }
    return mBox_property_map(game, object);
}

// With the word at +0x124 set, runs 0x089B7574 or, when the byte at +0x158 is set, 0x089B80AC and returns 2; else goes to 0x0896F9DC.
GT_FUNCTION(0x089B82A0u, mOptionMenu_handle_item_with_flag_override, Word, (Game &game, Ptr<Object_0896F9DC> object, u32 item, u32 value)) {
    {
        GT_FRAME(0x10u);
        if (object->child_list != 0u) {
            const u32 handler = u8_at(game, object + 0x158u) != 0u ? 0x089B80ACu : 0x089B7574u;
            call_address(game, handler, {object, item, 0u});
            return 2u;
        }
    }
      // the zero word at +0x124
    return func_0896F9DC(game, object, item, value);
}

// Calls 0x089B837C on the object held by the global at 0x08CF4C00.
GT_FUNCTION(0x089B8574u, mOptionMenu_fill_class, Word, (Game &game)) {
    return mOptionMenu_register_members(game, g_option_menu_class);
}

// 0x089B88A4 with (1, 0xFFFF).
GT_FUNCTION(0x089B88E8u, func_089B88E8, Word, (Game &game)) {
    return init_or_destroy_static_lock(game, 1u, 0xFFFFu);
}

// 0x089B88A4 with (0, 0xFFFF).
GT_FUNCTION(0x089B88F4u, func_089B88F4, Word, (Game &game)) {
    return init_or_destroy_static_lock(game, 0u, 0xFFFFu);
}

// Forwards its three arguments to 0x089B8DA0 with a null fourth one.
GT_FUNCTION(0x089B8EDCu, func_089B8EDC, Word, (Game &game, Ptr<Object_089B8804> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object)) {
    return attach_child_before(game, self, flag, object, 0u);
}

// 0x089B93AC with (1, 0xFFFF).
GT_FUNCTION(0x089B94A0u, mNodeGroup_enlist_at_start, Word, (Game &game)) {
    return mNodeGroup_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x089B99E4 on the object held by the global at 0x08CF4C7C.
GT_FUNCTION(0x089B9B3Cu, mNodeGroup_fill_class, Word, (Game &game)) {
    return mNodeGroup_register_members(game, g_node_group_class);
}

// Hands the object to 0x089BCC58 unless the word at +0x14 of what 0x08BFE5F4 returns is set.
GT_FUNCTION(0x089B9C7Cu, mNodeGroup_property_map, Word, (Game &game, Ptr<mNodeGroup> object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089B9C7C_state> state = get_node_group_property_map(game);
        if (state->f14 != 0u) return state;
    }
    return mNode_property_map(game, pointer_cast<mNode>(object));
}

// 0x089B9F24 with (1, 0xFFFF).
GT_FUNCTION(0x089B9F74u, mNodeEvent_enlist_at_start, Word, (Game &game)) {
    return mNodeEvent_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x089B9F80 on the object held by the global at 0x08CF4CB8.
GT_FUNCTION(0x089BA0A0u, mNodeEvent_fill_class, Word, (Game &game)) {
    return mNodeEvent_register_members(game, g_node_event_class);
}

} // namespace gt::game
