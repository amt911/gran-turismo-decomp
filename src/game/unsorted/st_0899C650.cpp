// Structured rewrites of functions from 0899C650 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns the global object at 0x08CF46E0 by tail-calling 0x0899C558 with it; v0 holds 0x08CF0000 at entry.
GT_FUNCTION(0x0899C650u, mScriptEvent_fill_class, Word, (Game &game)) {
    return mScriptEvent_register_members(game, g_script_event_class);
}

// Runs the update for self: 0x0897006C(self), then 0x0899D0D0 and 0x0899D108 with self and the float at self+0x120; returns 1.
GT_FUNCTION(0x0899D38Cu, mScaleBar_apply_value_after_base_handler, Word, (Game &game, Ptr<mScaleBar> self, Ptr<Object_08809BB0_1> child, u32 sender)) {
    GT_FRAME(0x10u);
    mWidget_notify_object_of_child(game, pointer_cast<Object_08808D54>(self), child, sender);
    set_clamped_position(game, pointer_cast<Object_0899D06C>(self), self->position);
    clamp_scalebar_value_set_flag(game, pointer_cast<Object_0899D06C>(self), self->position);
    return 1u;
}

// Tail-calls 0x0899D690 with the constants (1, 0xFFFF).
GT_FUNCTION(0x0899D8B8u, mScaleBar_enlist_at_start, Word, (Game &game)) {
    return mScaleBar_enlist_class(game, 1u, 0xFFFFu);
}

// If the record from 0x08BF4318() has its word at +0x14 set, returns it; otherwise tail-calls 0x08A0E050(self).
GT_FUNCTION(0x0899E1A8u, mScaleBar_property_map, Word, (Game &game, Ptr<mScaleBar> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0899E1A8_answer> answer = get_scale_bar_property_map(game);
        if (answer->f14 != 0u) return answer;
    }
    return mBox_property_map(game, self);
}

// Returns the global object at 0x08CF470C by tail-calling 0x0899E370 with it; v0 holds 0x08CF0000 at entry.
GT_FUNCTION(0x0899E65Cu, mScaleBar_fill_class, Word, (Game &game)) {
    return mScaleBar_register_members(game, g_scale_bar_class);
}

// Rebuilds the list of owner (a0) and walks it (rebuilding through 0x08A36C3C when 0x0899D044 and 0x0899D3CC accept it), then
// hands argument (a1) to the object at owner+0x160 and runs 0x089AA910, 0x089AF5E8 and 0x089AB114 on it; copies the float
// at owner+0x120 to owner+0x150 (also the returned f0) and sets the flags at owner+0x13C.
GT_FUNCTION(0x0899FAB0u, begin_scalebar_edit, Void, (Game &game, Ptr<mScaleBar> owner, Ptr<Object_08809BB0_1> argument_value)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(u32, cursor, 8u);
    if (func_0899D044(game, owner) != 0u) {
        if (mScaleBar_get_horizontal(game, owner) != 0u) {
            bits(local_C) = 0u;
            set_bounds_2(game, pointer_cast<Object_08808D54>(owner->track_bar), &local_C, 0u, 0u, 0u);
            const Ptr<mScaleBar> holder = owner->track_bar;
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(owner), 0u, 0u, &local_C, 0u);
            set_bounds_2(game, pointer_cast<Object_08808D54>(holder), 0u, 0u, &local_C, 0u);
        } else {
            bits(local_C) = 0u;
            set_bounds_2(game, pointer_cast<Object_08808D54>(owner->track_bar), 0u, &local_C, 0u, 0u);
            const Ptr<mScaleBar> holder = owner->track_bar;
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(owner), 0u, 0u, 0u, &local_C);
            set_bounds_2(game, pointer_cast<Object_08808D54>(holder), 0u, 0u, 0u, &local_C);
        }
    }
    get_shared_instance(game, address_of(cursor));
    const Ptr<Object_08A34DA8> head = cursor;
    if (head == 0u) gt_core_null_object_check(game);
    func_08A34DA8(game, head, text_08CA4A14);
    gt_core_holder_destroy(game, &cursor);
    owner->flags = (owner->flags | 8u) & ~0x10u;
    if (owner->holder != 0u) {
        GT_LOCAL(u32, first, 0x10u);
        GT_LOCAL(Object_08A5BAD8, second, 0x14u);
        GT_LOCAL(u32, temporary, 4u);
        Holder_make_empty(game, address_of(first));
        Holder_make_empty(game, address_of(second));
        local_0 = argument_value;
        Holder_copy_2(game, address_of(temporary), address_of(local_0));
        if (address_of(second) != address_of(temporary)) gt_core_holder_reset(game, &second, temporary);
        gt_core_holder_destroy(game, &temporary);
        const u32 target = owner->holder;
        if (target == 0u) gt_core_null_object_check(game);
        call_virtual(game, target, 0xCCu, {target, address_of(first), 1u, address_of(second)});
        gt_core_holder_destroy(game, &second.core);
        gt_core_holder_destroy(game, &first);
    }
    const u32 state = mRenderContext_get_cursor_visible(game, argument_value);
    owner->flags = with_bit_field(owner->flags, state, 2u, 1u);
    mRenderContext_set_cursor_visible(game, argument_value, 0u);
    set_selected_object(game, argument_value, pointer_cast<Object_089AB114_1>(owner->main_bar));
    const float moved = owner->position;
    owner->f150 = moved;
}

// If bit 3 of owner's flags at +0x13C is set, sets bit 4 and calls 0x0899FD68, returning 2; otherwise returns 0.
GT_FUNCTION(0x089A0120u, mScaleBar_finish_scalebar_edit_if_active, Word, (Game &game, Ptr<mScaleBar> owner, Ptr<Object_08809BB0_1> a1)) {
    GT_FRAME(0x10u);
    const u32 flags = owner->flags;
    u32 result = 0u;
    if ((flags & 8u) != 0u) {
        owner->flags = flags | 0x10u;
        finish_scalebar_edit(game, pointer_cast<Object_0899D06C>(owner), a1);
        result = 2u;
    }
    return result;
}

// Tail-calls 0x089A07B0 with the constants (1, 0xFFFF).
GT_FUNCTION(0x089A0974u, mScalarInterpolator_enlist_at_start, Word, (Game &game)) {
    return mScalarInterpolator_enlist_class(game, 1u, 0xFFFFu);
}

// Returns the float at table (at object+0xA8) + index * 40 + 0x20.
GT_FUNCTION(0x089A0B98u, mScalarInterpolator_getStartValue, Float, (Game &game, Ptr<Object_089A0B98> object, u32 index)) {
    const Ptr<Object_089A0B98_table> table = object->table;
    return table[index].f20;
}

// Returns the float at table (at object+0xA8) + index * 40 + 0x24.
GT_FUNCTION(0x089A0BB4u, mScalarInterpolator_getEndValue, Float, (Game &game, Ptr<Object_089A0BB4> object, u32 index)) {
    const Ptr<Object_089A0BB4_table> table = object->table;
    return table[index].f24;
}

// If the record from 0x08BF4B68() has its word at +0x14 set, returns it; otherwise tail-calls 0x089D7D14(self).
GT_FUNCTION(0x089A1584u, Class_08CCE6E0_forward_unless_record_flag_set, Word, (Game &game, Ptr<Object_089A0774> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089A1584_answer> answer = func_08BF4B68(game);
        if (answer->f14 != 0u) return answer;
    }
    return func_089D7D14(game, pointer_cast<u32>(self));
}

// Calls 0x08BF4BE8(self); if its word at +0x14 is set returns it, otherwise tail-calls 0x089D8EB8(self).
GT_FUNCTION(0x089A1628u, mScalarInterpolator_property_map, Word, (Game &game, Ptr<mScalarInterpolator> self)) {
    u32 record;
    {
        GT_FRAME(0x10u);
        record = func_08BF4BE8(game);
    }
    const Ptr<Object_089A1628_record> result = record;
    if (Ptr<Object_089A1628_record>(record)->f14 == 0u) return mInterpolator_property_map(game, pointer_cast<mInterpolator>(self));
    return result;
}

} // namespace gt::game
