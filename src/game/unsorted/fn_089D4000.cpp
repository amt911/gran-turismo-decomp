// Functions from 089D4000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFD.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089D4CA0u, mLeaveEvent_the_class, Word, (Game &game)) {
    return g_m_leave_event_class;
}

GT_FUNCTION(0x089D4CACu, mLeaveEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_leave_event_class = result;
    return result;
}

GT_FUNCTION(0x089D4CD0u, mLeaveEvent_forget_class, Word, (Game &game)) {
    g_m_leave_event_class = 0u;
    return ((data_leave_event_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089D4CDCu, mLeaveEvent_holder_class, Word, (Game &game)) {
    return mLeaveEvent_the_class(game);
}

// Virtual +0x1E8 of the object in a2, with a0 passed as the third argument; 0 for none.
GT_FUNCTION(0x089D4CE4u, mLeaveEvent_dispatch_to_target, Word, (Game &game, Ptr<mLeaveEvent> self, u32 a1, Ptr<Object_089D4CE4_2> object)) {
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_089D4CE4_table> table = object->table;
    const u32 target = table->target;
    low_word_before(game, target);
    return call_pointer(game, target, {object, a1, self}).v0;
}

GT_FUNCTION(0x089D4D10u, mLeaveEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_leave_event_class_record, text_08CA6C64, 0x24u, 0x089D4CACu, 0x089D4E34u, 0x089D4CD0u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089D4E40u, mLeaveEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089D4E40_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mLeaveEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089D4F58u, mLeaveEvent_holder_from, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_089FF120(game, object, &g_empty_holder);
    }
    return mLeaveEvent_take_or_empty(game, object, argument_value);
}

GT_FUNCTION(0x089D4F98u, func_089D4F98, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF120(game, target, source);
}

GT_FUNCTION(0x089D4FA0u, func_089D4FA0, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF120(game, target, source);
}

GT_FUNCTION(0x089D4FA8u, func_089D4FA8, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF110(game, target, source);
}

GT_FUNCTION(0x089D4FB0u, func_089D4FB0, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF110(game, target, source);
}

GT_FUNCTION(0x089D4FB8u, mLeaveEvent_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_089FF120(game, out, &g_empty_holder);  // a holder that holds nothing
    mLeaveEvent_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089D4FF8u, mKeyReleaseEvent_the_class, Word, (Game &game)) {
    return g_m_key_release_event_class;
}

GT_FUNCTION(0x089D5004u, mKeyReleaseEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_key_release_event_class = result;
    return result;
}

GT_FUNCTION(0x089D5028u, mKeyReleaseEvent_forget_class, Word, (Game &game)) {
    g_m_key_release_event_class = 0u;
    return ((data_key_release_event_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089D5034u, mKeyReleaseEvent_holder_class, Word, (Game &game)) {
    return mKeyReleaseEvent_the_class(game);
}

GT_FUNCTION(0x089D50BCu, mKeyReleaseEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_key_release_event_class_record, text_08CA6CD4, 0x3Cu, 0x089D5004u, 0x089D53B0u, 0x089D5028u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089D5118u, mKeyReleaseEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089D5118_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mKeyReleaseEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089D5230u, mKeyReleaseEvent_holder_from, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_089D5E8C(game, self, &g_empty_holder);
    }
    return mKeyReleaseEvent_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x089D5270u, mKeyReleaseEvent_holder_from_2, Word, (Game &game, u32 self, u32 name)) {
    {
        GT_FRAME(0x10u);
        func_089D5E8C(game, self, &g_empty_holder);
    }
    return mKeyReleaseEvent_take_or_empty(game, self, name);
}

GT_FUNCTION(0x089D52B0u, func_089D52B0, Word, (Game &game, u32 target, u32 source)) {
    return func_089D5E7C(game, target, source);
}

GT_FUNCTION(0x089D52B8u, func_089D52B8, Word, (Game &game, u32 target, u32 source)) {
    return func_089D5E7C(game, target, source);
}

GT_FUNCTION(0x089D52C0u, func_089D52C0, Word, (Game &game, u32 target, u32 source)) {
    return func_089D5E8C(game, target, source);
}

GT_FUNCTION(0x089D52C8u, func_089D52C8, Word, (Game &game, u32 target, u32 source)) {
    return func_089D5E8C(game, target, source);
}

GT_FUNCTION(0x089D5458u, mKeyPressEvent_the_class, Word, (Game &game)) {
    return g_m_key_press_event_class;
}

GT_FUNCTION(0x089D5464u, mKeyPressEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_key_press_event_class = result;
    return result;
}

GT_FUNCTION(0x089D5488u, mKeyPressEvent_forget_class, Word, (Game &game)) {
    g_m_key_press_event_class = 0u;
    return ((data_key_press_event_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089D5494u, mKeyPressEvent_holder_class, Word, (Game &game)) {
    return mKeyPressEvent_the_class(game);
}

GT_FUNCTION(0x089D551Cu, mKeyPressEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_key_press_event_class_record, text_08CA6D50, 0x40u, 0x089D5464u, 0x089D5A84u, 0x089D5488u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089D5578u, mKeyPressEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089D5578_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mKeyPressEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089D55E4u, mKeyPressEvent_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089D55E4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mKeyPressEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

// 0x089D57EC (a0 = self): fetches a pointer into the frame slot through 0x089D57AC; a null pointer makes 0x08A5BB7C report 0x08CA6DB0;
// then 0x08A85B1C on (slot, the byte +0x3C != 0), 0x08A5BAD8 on (self, word) when the slot differs from self, and 0x08A5B9EC twice.
GT_FUNCTION(0x089D57ECu, mKeyPressEvent_repeat, Word, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    GT_LOCAL(u32, out, 4u);
    mKeyPressEvent_holder_from(game, address_of(slot), source);
    const Ptr<Object_089D57EC_found> found = slot;
    if (found == 0u) gt_core_null_object_check(game);
    const u32 flag = found->repeat_flag != 0u ? 1u : 0u;
    adhoc_new_integer_object(game, address_of(out), flag);
    if (self != address_of(out)) gt_core_holder_reset(game, self, out);
    gt_core_holder_destroy(game, &out);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x089D5870u, mKeyPressEvent_holder_from_2, Word, (Game &game, u32 self, u32 name)) {
    {
        GT_FRAME(0x10u);
        func_089D5E8C(game, self, &g_empty_holder);
    }
    return mKeyPressEvent_take_or_empty(game, self, name);
}

GT_FUNCTION(0x089D58B0u, func_089D58B0, Word, (Game &game, u32 target, u32 source)) {
    return func_089D5E7C(game, target, source);
}

GT_FUNCTION(0x089D58B8u, func_089D58B8, Word, (Game &game, u32 target, u32 source)) {
    return func_089D5E7C(game, target, source);
}

GT_FUNCTION(0x089D58C0u, func_089D58C0, Word, (Game &game, u32 target, u32 source)) {
    return func_089D5E8C(game, target, source);
}

GT_FUNCTION(0x089D58C8u, func_089D58C8, Word, (Game &game, u32 target, u32 source)) {
    return func_089D5E8C(game, target, source);
}

GT_FUNCTION(0x089D58D0u, make_key_press_event, Void, (Game &game, u32 a0, u32 first, u32 kind, Ptr<Object_089D58D0_3> source)) {
    // For kind 7, stores whether the source's query answers non-zero into the object just made.
    if (kind != 7u) return;
    GT_FRAME(0x20u);
    fill_key_event(game, a0, first, 6u, source);
    GT_LOCAL(u32, holder, 0u);
    mKeyPressEvent_holder_from(game, address_of(holder), first);
    const Ptr<Object_089D58D0_made> made = holder;
    if (made == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089D58D0_object> object = source->f18;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_pointer(game, object->method_table->f3C, {object}).v0;
    made->f3C = answer != 0u ? 1u : 0u;
    gt_core_holder_destroy(game, &holder);
}

GT_FUNCTION(0x089D5A90u, create_key_press_event, Void, (Game &game, u32 result)) {
    // Creates a 0x40-byte object and assigns it to the shared pointer in a0.
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    const Ptr<mKeyPressEvent> object = allocate_memory(game, 0x40u, 4u);
    construct_key_event(game, pointer_cast<mKeyEvent>(object), 0u, 0u, 0u, 0u, 0u, 0.0f, 0.0f);
    object->method_table = methods_of_mKeyPressEvent;
    object->f3C = 0u;
    local_0 = object;
    func_089D5E8C(game, address_of(temporary), address_of(local_0));
    if (result != address_of(temporary)) gt_core_holder_reset(game, result, temporary);
    gt_core_holder_destroy(game, &temporary);
}

GT_FUNCTION(0x089D5B30u, mKeyEvent_the_class, Word, (Game &game)) {
    return g_m_key_event_class;
}

GT_FUNCTION(0x089D5B3Cu, mKeyEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_key_event_class = result;
    return result;
}

GT_FUNCTION(0x089D5B60u, mKeyEvent_forget_class, Word, (Game &game)) {
    g_m_key_event_class = 0u;
    return ((data_key_event_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089D5B6Cu, mKeyEvent_holder_class, Word, (Game &game)) {
    return mKeyEvent_the_class(game);
}

GT_FUNCTION(0x089D5B74u, func_089D5B74, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x089D5B7Cu, set_weak_reference_2, Void, (Game &game, Ptr<Object_089D5B7C> self, u32 replacement)) {
    GT_FRAME(0x10u);
    if (replacement != 0u) gt_core_object_retain_weak(game, replacement);
    const u32 previous = self->weak_reference;
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    self->weak_reference = replacement;
}

// mKeyEvent_get_focused_widget_or_self(this) -> get_focused_widget(o) or else o, for the live object o at +0x24; 0 without one.
GT_FUNCTION(0x089D5BD0u, mKeyEvent_get_focused_widget_or_self, Word, (Game &game, Ptr<Object_089D5BD0> self)) {
    const Ptr<Object_08968668> object = self->focused_widget;
    Ptr<Object_08968668> result = 0u;
    if (object != 0u && object->f4 != 0u) {
        GT_FRAME(0x10u);
        const Ptr<Object_08968668> found = get_focused_widget(game, object);
        result = found != 0u ? found : object;
    }
    return result;
}

GT_FUNCTION(0x089D5C34u, mKeyEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_key_event_class_record, text_08CA6DD4, 0x3Cu, 0x089D5B3Cu, 0x089D6608u, 0x089D5B60u);
    }
    return 0xFFFFu;
}

// Hands two values of this object to the target at +0x1C.
GT_FUNCTION(0x089D5C90u, mKeyEvent_pass_event_classes_to_target, Void, (Game &game, Ptr<mKeyEvent> self)) {
    Ptr<Object_089A930C> target = 0u;
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        target = self->target;
        const u32 first = mKeyEvent_the_class(game);
        func_089A930C(game, target, first);
        target = self->target;
        value = mButtonEvent_the_class(game);
    }
    func_089A930C(game, target, value);
}

GT_FUNCTION(0x089D5D48u, mKeyEvent_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089D5D48_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mKeyEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x089D5DF4u, mKeyEvent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08965854(game, out, &g_empty_holder);  // a holder that holds nothing
    mKeyEvent_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089D5E34u, mKeyEvent_holder_from_2, Word, (Game &game, u32 self, u32 name)) {
    {
        GT_FRAME(0x10u);
        func_08965854(game, self, &g_empty_holder);
    }
    return mKeyEvent_take_or_empty(game, self, name);
}

GT_FUNCTION(0x089D5E74u, func_089D5E74, Word, (Game &game, u32 target, u32 source)) {
    return func_08965844(game, target, source);
}

GT_FUNCTION(0x089D5E7Cu, func_089D5E7C, Word, (Game &game, u32 target, u32 source)) {
    return func_08965844(game, target, source);
}

GT_FUNCTION(0x089D5E84u, func_089D5E84, Word, (Game &game, u32 target, u32 source)) {
    return func_08965854(game, target, source);
}

GT_FUNCTION(0x089D5E8Cu, func_089D5E8C, Word, (Game &game, u32 target, u32 source)) {
    return func_08965854(game, target, source);
}

// Builds a context and two temporaries from the values, fills the context's fields from four objects through their vtables,
// and destroys the temporaries and context. Parameters: source (passed on to the context builder), opcode (must be 6,
// else returns 6), values (the four objects and the words copied at +0 and +4); the leading unused argument is unnamed.
// Returns the last release's word.
GT_FUNCTION(0x089D5E94u, fill_key_event, Word, (Game &game, u32, u32 source, u32 opcode, Ptr<Object_089D58D0_3> values)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, context, 0u);
    GT_LOCAL(u32, first, 4u);
    GT_LOCAL(u32, second, 8u);
    if (opcode != 6u) return 6u;
    mKeyEvent_holder_from(game, address_of(context), source);
    mRenderContext_holder_from(game, &first, pointer_cast<Object_089AB2C4_1>(values));
    mRootWindow_holder_from(game, address_of(second), address_of(values->root_window));
    u32 owner = context;
    if (owner == 0u) gt_core_null_object_check(game);
    Ptr<Object_089D5E94_owner>(owner)->f1C = first;
    owner = context;
    if (owner == 0u) gt_core_null_object_check(game);
    set_weak_reference_2(game, owner, second);

    struct Field { u32 source, slot, target; bool is_float; };
    static constexpr Field fields[] = {
        {0x8u, 0x3Cu, 0x28u, false}, {0xCu, 0x3Cu, 0x2Cu, false},
        {0x10u, 0x54u, 0x34u, true}, {0x14u, 0x54u, 0x38u, true}};
    for (const Field &field : fields) {
        owner = context;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 value = word(game, values + field.source);
        if (value == 0u) gt_core_null_object_check(game);
        const GuestResult answer = call_virtual(game, value, field.slot, {value});
        if (field.is_float) put_float(game, owner + field.target, answer.f0);
        else put(game, owner + field.target, answer.v0);
    }
    gt_core_holder_destroy(game, &second);
    gt_core_holder_destroy(game, &first);
    return gt_core_holder_destroy(game, &context);
}

// 0x089D6070: calls 0x089D5DF4(sp) (a pair of words at sp); with the first word as a pointer, calls 0x08A85B1C(sp+4, word(record+0x2C) & 0xF),
// 0x08A5BAD8(a0, word(sp+4)) when a0 != sp+4, then 0x08A5B9EC(sp+4) and 0x08A5B9EC(sp).
GT_FUNCTION(0x089D6070u, mKeyEvent_port, Word, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);
    const Ptr<u32> pair_value = sp + 4u;
    mKeyEvent_holder_from(game, sp, source);
    const Ptr<Object_089D6070_s0> record = word(game, sp);
    if (record == 0u) gt_core_null_object_check(game);
    const u32 mask = record->port_mask & 0xFu;
    adhoc_new_integer_object(game, pair_value, mask);
    if (self != pair_value) gt_core_holder_reset(game, self, *pair_value);
    gt_core_holder_destroy(game, pair_value);
    return gt_core_holder_destroy(game, sp);
}

// mKeyEvent_state(target, record_source, mode, holder): a record r is the word of a value object mKeyEvent_holder_from fills
// (gt_core_null_object_check(0x08CA6E2C) when 0). Mode 0: adhoc_new_integer_object(temp, r->+0x2C) builds a value object that goes to target.
// Mode 1: r->+0x2C = holder->+0's virtual slot 0x3C (gt_core_null_object_check(0x08CA6DE0) first when that object is 0). Other modes:
// nothing (v0 = 1).
GT_FUNCTION(0x089D6284u, mKeyEvent_state, Word, (Game &game, u32 target, u32 record_source, u32 mode, Ptr<Object_089D6284_3> holder)) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, source, 4u);
        GT_LOCAL(u32, temporary, 8u);
        mKeyEvent_holder_from(game, address_of(source), record_source);
        const Ptr<Object_089D6284_record> record = source;
        if (record == 0u) gt_core_null_object_check(game);
        adhoc_new_integer_object(game, address_of(temporary), record->f2C);
        {
            if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
            gt_core_holder_destroy(game, &temporary);
        }
        return gt_core_holder_destroy(game, &source);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, source, 0u);
    mKeyEvent_holder_from(game, address_of(source), record_source);
    const Ptr<Object_089D6284_record_v2> record = source;
    if (record == 0u) gt_core_null_object_check(game);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    record->f2C = call_virtual(game, object, 0x3Cu, {object}).v0;
    return gt_core_holder_destroy(game, &source);
}

GT_FUNCTION(0x089D6614u, Class_08CCF440_invoke_member_function_pointer, Word, (Game &game, Ptr<u32> self, Ptr<Object_089D6614_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089D6614_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089D6614_slot> slot = object->f0 + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Class_08CCF440_construct_2 with other constants:
GT_FUNCTION(0x089D6650u, Class_08CCF440_construct, Word, (Game &game, Ptr<Object_089D6650> self)) {
    constexpr u32 kVtableF440 = methods_08CCF440;
    self->f0 = kVtableF440;
    self->f14 = std::bit_cast<u32>(1.0f);
    for (const u32 offset : {0x1Cu, 0x4u, 0x8u, 0xCu, 0x10u, 0x18u}) put(game, self + offset, 0u);
    return kVtableF440;
}

GT_FUNCTION(0x089D6684u, func_089D6684, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCF440;
    return func_0897D548(game, self);
}

GT_FUNCTION(0x089D6694u, Class_08CCF440_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCF440;
    return func_0897D548(game, self);
}

GT_FUNCTION(0x089D66A4u, Class_08CCF440_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCF440;
    {
        GT_FRAME(0x10u);
        func_0897D548(game, self);
    }
    operator_delete(game, self);
}

// Easing curve: back, with overshoot f15.
GT_FUNCTION(0x089D66D8u, ease_in_back, Float, (Game &, float t, float offset, float half_change, float overshoot)) {
    const float factor = overshoot + 1.0f;
    const float square = hot::psp_mul(t, t);
    const float term = hot::psp_mul(t, factor) - overshoot;
    return hot::psp_mul(hot::psp_mul(square, term), half_change) + offset;
}

// Back ease out: ((t-1)^2 * ((overshoot+1)(t-1) + overshoot) + 1) * change + start.
GT_FUNCTION(0x089D6700u, ease_out_back, Float, (Game &, float time, float start, float change, float overshoot)) {
    const float one = std::bit_cast<float>(0x3F800000u);
    const float t = time - one;
    const float slope = overshoot + one;
    const float t_squared = hot::psp_mul(t, t);
    const float inner = overshoot + hot::psp_mul(t, slope);
    const float eased = hot::psp_mul(t_squared, inner) + one;
    return hot::psp_mul(eased, change) + start;
}

// Back ease in and out: two cubic pieces over twice the time, scaled by half the change and offset by the base.
GT_FUNCTION(0x089D6730u, ease_in_out_back, Float, (Game &, float t, float base, float change, float overshoot)) {
    const float time = t + t;
    const float half = hot::psp_mul(change, 0.5f);
    const float wide_overshoot = hot::psp_mul(overshoot, std::bit_cast<float>(0x3FC33333u));  // times 1.525
    const float back = time - 2.0f;
    const float time_squared = hot::psp_mul(time, time);
    const float back_squared = hot::psp_mul(back, back);
    if (time < 1.0f) {
        const float inner = hot::psp_mul(time, wide_overshoot + 1.0f) - wide_overshoot;
        return base + hot::psp_mul(half, hot::psp_mul(time_squared, inner));
    }
    const float inner = wide_overshoot + hot::psp_mul(back, wide_overshoot + 1.0f);
    const float curve = hot::psp_mul(back_squared, inner) + 2.0f;
    return hot::psp_mul(half, curve) + base;
}

// Splits a doubled parameter at one half and goes on to the curve of that half.
GT_FUNCTION(0x089D67C0u, ease_out_in_back, Float, (Game &game, float t, float start, float change, float overshoot)) {
    static_cast<void>(game.rt);
    const float twice = t + t;
    const float half_change = hot::psp_mul(change, std::bit_cast<float>(0x3F000000u));
    const bool first_half = t < std::bit_cast<float>(0x3F000000u);
    if (first_half) {
        return ease_out_back(game, twice, start, half_change, overshoot);
    }
    const float second_time = twice - std::bit_cast<float>(0x3F800000u);
    const float middle = half_change + start;
    return ease_in_back(game, second_time, middle, half_change, overshoot);
}

// Bounce ease-out: base + range * curve(t).
GT_FUNCTION(0x089D6804u, ease_out_bounce, Float, (Game &, float t, float base, float range)) {
    const auto f = [](u32 bits) { return std::bit_cast<float>(bits); };
    float curve;
    if (t < f(0x3EBA2E8Cu)) {
        curve = hot::psp_mul(t, hot::psp_mul(t, f(0x40F20000u)));
    } else {
        const float second = t - f(0x3F0BA2E9u);
        if (t < f(0x3F3A2E8Cu)) {
            curve = hot::psp_mul(second, hot::psp_mul(second, f(0x40F20000u))) + f(0x3F400000u);
        } else {
            const float third = t - f(0x3F51745Du);
            const float fourth = t - f(0x3F745D17u);
            if (t < f(0x3F68BA2Fu)) {
                curve = hot::psp_mul(third, hot::psp_mul(third, f(0x40F20000u))) + f(0x3F700000u);
            } else {
                return hot::psp_mul(hot::psp_mul(fourth, hot::psp_mul(fourth, f(0x40F20000u))) + f(0x3F7C0000u), range) + base;
            }
        }
    }
    return base + hot::psp_mul(range, curve);
}

// (f14 - curve(1 - f12, 0, f14)) + f13, the curve at 0x089D6804.
GT_FUNCTION(0x089D68FCu, ease_in_bounce, Float, (Game &game, float time, float offset, float height)) {
    const float flipped = 1.0f - time;
    GT_FRAME(0x20u);
    const float result = ease_out_bounce(game, flipped, 0.0f, height);
    return (height - result) + offset;
}

GT_FUNCTION(0x089D6944u, ease_in_out_bounce, Float, (Game &game, float time, float base, float target)) {
    // Piecewise curve of f12 (split at 0.5) from f13 towards f14, using two helper curves.
    const float doubled = time + time;
    GT_FRAME(0x20u);
    if (time < 0.5f) {
        const float inner = ease_in_bounce(game, doubled, 0.0f, target);
        return base + hot::psp_mul(inner, 0.5f);
    }
    const float inner = ease_out_bounce(game, doubled - 1.0f, 0.0f, target);
    const float first = hot::psp_mul(inner, 0.5f);
    const float second = hot::psp_mul(target, 0.5f);
    return first + second + base;
}

// ease_out_in_back with other constants:
GT_FUNCTION(0x089D69D0u, ease_out_in_bounce, Float, (Game &game, float t, float base, float change)) {
    static_cast<void>(game.rt);
    const float twice = t + t;
    const float scaled = hot::psp_mul(change, std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    if (low) {
        return ease_out_bounce(game, twice, base, scaled);
    }
    const float second_time = twice - std::bit_cast<float>(0x3F800000u);
    const float middle = scaled + base;
    return ease_in_bounce(game, second_time, middle, scaled);
}

// f12 * (f12 * (f14 * f12)) + f13.
GT_FUNCTION(0x089D6A14u, func_089D6A14, Float, (Game &game, float x, float start, float scaled)) {
    static_cast<void>(game.rt);
    const float square_term = hot::psp_mul(x, hot::psp_mul(scaled, x));
    return hot::psp_mul(x, square_term) + start;
}

// Cubic ease out: ((t-1)^3 + 1) * change + start.
GT_FUNCTION(0x089D6A28u, ease_out_cubic, Float, (Game &, float time, float start, float change)) {
    const float t = time - 1.0f;
    const float t_squared = hot::psp_mul(t, t);
    const float eased = hot::psp_mul(t, t_squared) + 1.0f;
    return hot::psp_mul(eased, change) + start;
}

// Cubic ease in / out of 2 * f12, from f13 with amplitude f14.
GT_FUNCTION(0x089D6A4Cu, ease_in_out_cubic, Float, (Game &, float progress, float start, float amplitude)) {
    const float time = progress + progress;
    const float half = hot::psp_mul(amplitude, 0.5f);
    const float back = time - 2.0f;
    const float square = hot::psp_mul(back, back);
    if (time < 1.0f) {
        return start + hot::psp_mul(time, hot::psp_mul(time, hot::psp_mul(time, half)));
    }
    return hot::psp_mul(half, hot::psp_mul(back, square) + 2.0f) + start;
}

GT_FUNCTION(0x089D6AA4u, ease_out_in_cubic, Float, (Game &game, float t, float start, float amplitude)) {
    static_cast<void>(game.rt);
    const float twice = t + t;
    const float scaled = hot::psp_mul(amplitude, std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    if (low) {
        return ease_out_cubic(game, twice, start, scaled);
    }
    const float shifted_time = twice - std::bit_cast<float>(0x3F800000u);
    const float midpoint_value = scaled + start;
    return func_089D6A14(game, shifted_time, midpoint_value, scaled);
}

// Offsets a value by a sine wave: the phase comes from t, with a rising and a falling half-period; returns the new value.
GT_FUNCTION(0x089D6AE8u, ease_in_out_elastic, Float, (Game &game, float t, float value, float low, float limit, float ratio)) {
    GT_FRAME(0x30u);
    if (!(t == 0.0f)) {
        float doubled = t + t;
        if (doubled == 2.0f) {
            value = value + low;
        } else {
            if (ratio == 0.0f) ratio = std::bit_cast<float>(0x3EE66667u);
            float ramp;
            if (limit == 0.0f || limit < std::fabs(low)) {
                ramp = hot::psp_mul(ratio, 0.25f);
                limit = low;
            } else {
                const float circle = std::bit_cast<float>(0x40C90FDBu);
                const float scale = ratio / circle;
                const float quotient = low / limit;
                const float angle = compute_arcsine_checked(game, quotient);
                ramp = hot::psp_mul(scale, angle);
            }
            const float one = 1.0f;
            const float circle = std::bit_cast<float>(0x40C90FDBu);
            if (doubled < one) {
                const float phase = doubled - one;
                const float power = raise_to_power_checked(game, 2.0f, hot::psp_mul(phase, 10.0f));
                const float shifted = phase - ramp;
                const float scaled = hot::psp_mul(limit, power);
                const float wave = compute_sine_2(game, hot::psp_mul(shifted, circle) / ratio);
                value = value + hot::psp_mul(hot::psp_mul(scaled, wave), -0.5f);
            } else {
                doubled = doubled - one;
                const float power = raise_to_power_checked(game, 2.0f, hot::psp_mul(doubled, -10.0f));
                const float shifted = doubled - ramp;
                const float scaled = hot::psp_mul(limit, power);
                const float wave = compute_sine_2(game, hot::psp_mul(shifted, circle) / ratio);
                value = value + (hot::psp_mul(hot::psp_mul(scaled, wave), 0.5f) + low);
            }
        }
    }
    return value;
}

// Exponential ease-in: base + range * 2^(10 (x - 1)), base at x == 0.
GT_FUNCTION(0x089D6CA4u, ease_in_exponential, Float, (Game &game, float x, float result, float range)) {
    GT_FRAME(0x20u);
    if (!(x == 0.0f)) {
        const float power = raise_to_power_checked(game, 2.0f, hot::psp_mul(x - 1.0f, 10.0f));
        result = result + hot::psp_mul(power, range);
    }
    return result;
}

GT_FUNCTION(0x089D6D14u, ease_out_exponential, Float, (Game &game, float time, float start, float change)) {
    // Exponential ease-out from f13 by f14 at time f12.
    GT_FRAME(0x20);
    if (time == 1.0f) {
        return change + start;
    } else {
        const float power = raise_to_power_checked(game, 2.0f, hot::psp_mul(time, -10.0f));
        return hot::psp_mul(1.0f - power, change) + start;
    }
}

// Easing curve: base plus an exponential in-out step of height delta over t in [0, 1].
GT_FUNCTION(0x089D6D8Cu, ease_in_out_exponential, Float, (Game &game, float t, float base, float delta)) {
    GT_FRAME(0x20u);
    float result = base;
    if (t == 0.0f) {
        return result;
    }
    if (t == 1.0f) {
        result = base + delta;
    } else {
        const float doubled = t + t;
        const float shifted = doubled - 1.0f;
        const float half = hot::psp_mul(delta, 0.5f);
        if (doubled < 1.0f) {
            const float power = raise_to_power_checked(game, 2.0f, hot::psp_mul(shifted, 10.0f));
            result = base + hot::psp_mul(half, power);
        } else {
            const float power = raise_to_power_checked(game, 2.0f, hot::psp_mul(shifted, -10.0f));
            result = base + hot::psp_mul(half, 2.0f - power);
        }
    }
    return result;
}

GT_FUNCTION(0x089D6E58u, ease_out_in_exponential, Float, (Game &game, float t, float start, float amplitude)) {
    static_cast<void>(game.rt);
    const float twice = t + t;
    const float scaled = hot::psp_mul(amplitude, std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    if (low) {
        return ease_out_exponential(game, twice, start, scaled);
    }
    const float shifted_time = twice - std::bit_cast<float>(0x3F800000u);
    const float midpoint_value = scaled + start;
    return ease_in_exponential(game, shifted_time, midpoint_value, scaled);
}

// f14 * f12 * f12 + f13.
GT_FUNCTION(0x089D6E9Cu, func_089D6E9C, Float, (Game &, float x, float start, float scaled)) {
    const float square_term = hot::psp_mul(hot::psp_mul(scaled, x), x);
    return square_term + start;
}

// -f14 * f12 * (f12 - 2) + f13: a quadratic ease.
GT_FUNCTION(0x089D6EACu, ease_out_quadratic, Float, (Game &, float t, float base, float scaled)) {
    const float change = -scaled;
    const float rest = t - 2.0f;
    return hot::psp_mul(hot::psp_mul(change, t), rest) + base;
}

// Easing curve in two halves (quadratic).
GT_FUNCTION(0x089D6ECCu, ease_in_out_quadratic, Float, (Game &, float progress, float base, float range)) {
    const float t = progress + progress;
    const float shifted = t - 1.0f;
    if (t < 1.0f) {
        const float half = hot::psp_mul(range, 0.5f);
        return base + hot::psp_mul(t, hot::psp_mul(t, half));
    } else {
        const float minus_half = hot::psp_mul(range, -0.5f);
        const float curve = hot::psp_mul(shifted, shifted - 2.0f) - 1.0f;
        return hot::psp_mul(minus_half, curve) + base;
    }
}

GT_FUNCTION(0x089D6F2Cu, ease_out_in_quadratic, Float, (Game &game, float t, float base, float change)) {
    static_cast<void>(game.rt);
    const float twice = t + t;
    const float scaled = hot::psp_mul(change, std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    if (low) {
        return ease_out_quadratic(game, twice, base, scaled);
    }
    const float second_time = twice - std::bit_cast<float>(0x3F800000u);
    const float middle = scaled + base;
    return func_089D6E9C(game, second_time, middle, scaled);
}

// Easing curve: quartic out.
GT_FUNCTION(0x089D6F88u, ease_out_quartic, Float, (Game &, float time, float start, float change)) {
    const float t = time - 1.0f;
    const float t_squared = hot::psp_mul(t, t);
    const float t_cubed = hot::psp_mul(t, t_squared);
    const float curve = hot::psp_mul(t, t_cubed) - 1.0f;
    return start - hot::psp_mul(change, curve);
}

// Easing curve in two halves (quartic).
GT_FUNCTION(0x089D6FB0u, ease_in_out_quartic, Float, (Game &, float progress, float base, float range)) {
    const float t = progress + progress;
    const float shifted = t - 2.0f;
    if (t < 1.0f) {
        float curve = hot::psp_mul(t, hot::psp_mul(range, 0.5f));
        for (int i = 0; i < 3; ++i) curve = hot::psp_mul(t, curve);
        return base + curve;
    } else {
        float curve = hot::psp_mul(shifted, hot::psp_mul(shifted, shifted));
        curve = hot::psp_mul(shifted, curve) - 2.0f;
        return hot::psp_mul(hot::psp_mul(range, -0.5f), curve) + base;
    }
}

GT_FUNCTION(0x089D701Cu, ease_out_in_quartic, Float, (Game &game, float t, float start, float amplitude)) {
    static_cast<void>(game.rt);
    const float twice = t + t;
    const float scaled = hot::psp_mul(amplitude, std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    if (low) {
        return ease_out_quartic(game, twice, start, scaled);
    }
    const float shifted_time = twice - std::bit_cast<float>(0x3F800000u);
    const float midpoint_value = scaled + start;
    return func_089D6F70(game, shifted_time, midpoint_value, scaled);
}

// Quintic ease out: ((t-1)^5 + 1) * change + start.
GT_FUNCTION(0x089D707Cu, ease_out_quintic, Float, (Game &, float time, float start, float change)) {
    const float one = std::bit_cast<float>(0x3F800000u);
    const float t = time - one;
    const float t_squared = hot::psp_mul(t, t);
    const float t_cubed = hot::psp_mul(t, t_squared);
    const float t_fourth = hot::psp_mul(t, t_cubed);
    const float eased = hot::psp_mul(t, t_fourth) + one;
    return hot::psp_mul(eased, change) + start;
}

// Easing curve in two halves (quintic).
GT_FUNCTION(0x089D70A8u, ease_in_out_quintic, Float, (Game &, float progress, float base, float range)) {
    const float t = progress + progress;
    const float half = hot::psp_mul(range, 0.5f);
    const float shifted = t - 2.0f;
    if (t < 1.0f) {
        float curve = hot::psp_mul(t, half);
        for (int i = 0; i < 4; ++i) curve = hot::psp_mul(t, curve);
        return base + curve;
    } else {
        float curve = hot::psp_mul(shifted, hot::psp_mul(shifted, shifted));
        curve = hot::psp_mul(shifted, curve);
        curve = hot::psp_mul(shifted, curve) + 2.0f;
        return hot::psp_mul(half, curve) + base;
    }
}

GT_FUNCTION(0x089D7110u, ease_out_in_quintic, Float, (Game &game, float t, float start, float amplitude)) {
    static_cast<void>(game.rt);
    const float twice = t + t;
    const float scaled = hot::psp_mul(amplitude, std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    if (low) {
        return ease_out_quintic(game, twice, start, scaled);
    }
    const float shifted_time = twice - std::bit_cast<float>(0x3F800000u);
    const float midpoint_value = scaled + start;
    return ease_in_quintic(game, shifted_time, midpoint_value, scaled);
}

// Sine ease: f14 - f14 * f(f12 * pi / 2) + f13.
GT_FUNCTION(0x089D7154u, ease_in_sine, Float, (Game &game, float progress, float start, float amplitude)) {
    const float angle = hot::psp_mul(progress, std::bit_cast<float>(0x3FC90FDBu));
    GT_FRAME(0x20u);
    const float result = compute_cosine_2(game, angle);
    return (amplitude + hot::psp_mul(-amplitude, result)) + start;
}

// f(f12 * pi/2) * f14 + f13, f at 0x08B66524.
GT_FUNCTION(0x089D71ACu, ease_out_sine, Float, (Game &game, float twice, float offset, float height)) {
    const float angle = hot::psp_mul(twice, std::bit_cast<float>(0x3FC90FDBu));
    GT_FRAME(0x20u);
    const float result = compute_sine_2(game, angle);
    return hot::psp_mul(result, height) + offset;
}

// Cosine ease: f13 - f14 / 2 * (f(f12 * pi) - 1).
GT_FUNCTION(0x089D71F4u, ease_in_out_sine, Float, (Game &game, float progress, float start, float amplitude)) {
    const float angle = hot::psp_mul(progress, std::bit_cast<float>(0x40490FDBu));
    const float scale = hot::psp_mul(amplitude, -0.5f);
    GT_FRAME(0x20u);
    const float result = compute_cosine_2(game, angle);
    return hot::psp_mul(scale, result - 1.0f) + start;
}

GT_FUNCTION(0x089D7250u, ease_out_in_sine, Float, (Game &game, float t, float offset, float amplitude)) {
    static_cast<void>(game.rt);
    const float twice = t + t;
    const float scaled = hot::psp_mul(amplitude, std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    if (low) {
        return ease_out_sine(game, twice, offset, scaled);
    }
    const float shifted_time = twice - std::bit_cast<float>(0x3F800000u);
    const float midpoint_value = scaled + offset;
    return ease_in_sine(game, shifted_time, midpoint_value, scaled);
}

// 0x089D7294: virtual dispatch. The index at +4 selects a handler from the 12-byte-stride table at 0x08CDE8CC
// (a1 = the selected entry) and the handler runs as a tail call (`jr $t9`) with f13 = 0, f14 = 1,
// f15 = self->[0x18], f16 = self->[0x1C].
// 0x089D7294: virtual dispatch. The index at self + 4 selects a 12-byte entry of the table at 0x08CDE8CC; its handler is
// tail-called with a0 = self, a1 = the entry, f13 = 0, f14 = 1, f15 = self->[0x18] and f16 = self->[0x1C].
GT_FUNCTION(0x089D7294u, evaluate_selected_easing, Float, (Game &game, Ptr<Object_089D7294> self, float f0_given)) {
    const Ptr<Object_089D7294_entry> table = pointer_cast<Object_089D7294_entry>(method_08CDE8CC);
    const Ptr<Object_089D7294_entry> entry = table + self->easing_index * 12u;
    const u32 handler = entry->handler;
    const float start_value = 0.0f;
    const float range = 1.0f;
    const float next_f3 = self->f18;
    const float next_f4 = self->f1C;
    low_word_before(game, table);
    return call_address(game, handler, {self, entry}, {f0_given, start_value, range, next_f3, next_f4}).f0;
}

// 0x089D72D0: records a1 and copies the two floats of table entry 0x08CDE8CC + a1 * 0xC into a0 + 0x18 / +0x1C;
// v0 = the table base 0x08CDE8CC.
GT_FUNCTION(0x089D72D0u, set_easing_type, Word, (Game &game, Ptr<Object_089D72D0> self, u32 index)) {
    const Ptr<Object_089D72D0_entry> entry = method_08CDE8CC + index * 0xCu;
    self->f18 = entry->f4;
    self->easing_index = index;
    self->f1C = entry->f8;
    return method_08CDE8CC;
}

GT_FUNCTION(0x089D7530u, set_value_from_name_2, Word, (Game &game, Ptr<Object_089D7530> self, Ptr<Object_089D7530_1> source)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, text, 0u);
    set_entries_and_count_2(game, &text, data_value_name_table);
    self->f8 = (result = get_value_or_default(game, pointer_cast<Object_08B209C4>(&text), source->default_value, 0u));
    return result;
}

GT_FUNCTION(0x089D76A8u, Class_08CCF440_construct_2, Void, (Game &game, Ptr<Object_089D76A8> self)) {
    constexpr u32 kVtableF440 = methods_08CCF440;
    self->element[0u].f0 = kVtableF440;
    self->element[0u].f14 = 1.0f;
    for (const u32 offset : {0x1Cu, 0x4u, 0x8u, 0xCu, 0x10u, 0x18u}) put(game, self + offset, 0u);
}

// Eases f12 with two cubic segments split at f16, blended with the identity by the signed weight f15.
GT_FUNCTION(0x089D76DCu, apply_weighted_cubic_ease, Float, (Game &, float x, float, float, float weight, float split)) {
    if (!(weight == 0.0f && split == 0.0f)) {
        bool blend = false;
        float eased = 0.0f;
        if (weight < 0.0f) {
            weight = -weight;
            blend = true;
            if (x < split) {
                if (0.0f < split) {
                    float t = x / split - 1.0f;
                    const float square = hot::psp_mul(t, t);
                    t = hot::psp_mul(t, square) + 1.0f;
                    eased = hot::psp_mul(split, t);
                }
            } else {
                const float rest = 1.0f - split;
                float t = 0.0f;
                if (t < rest) {
                    t = (x - split) / rest;
                    const float square = hot::psp_mul(t, t);
                    t = hot::psp_mul(t, square);
                    t = hot::psp_mul(rest, t);
                }
                eased = t + split;
            }
        } else if (0.0f < weight) {
            blend = true;
            if (x < split) {
                if (0.0f < split) {
                    float t = x / split;
                    const float square = hot::psp_mul(t, t);
                    t = hot::psp_mul(t, square);
                    eased = hot::psp_mul(split, t);
                }
            } else {
                const float rest = 1.0f - split;
                float t = 0.0f;
                if (t < rest) {
                    t = (x - split) / rest - 1.0f;
                    const float square = hot::psp_mul(t, t);
                    t = hot::psp_mul(t, square) + 1.0f;
                    t = hot::psp_mul(rest, t);
                }
                eased = t + split;
            }
        }
        if (blend) {
            const float keep = 1.0f - weight;
            const float part = hot::psp_mul(eased, weight);
            x = part + hot::psp_mul(x, keep);
        }
    }
    return x;
}

// Easing curve: circular in.
GT_FUNCTION(0x089D7824u, ease_in_circular, Float, (Game &, float t, float start, float scaled)) {
    const float root = std::sqrt(1.0f - hot::psp_mul(t, t));
    return start - hot::psp_mul(scaled, root - 1.0f);
}

// Easing curve: circular out.
GT_FUNCTION(0x089D7848u, ease_out_circular, Float, (Game &, float time, float start, float change)) {
    const float t = time - 1.0f;
    const float height = std::sqrt(1.0f - hot::psp_mul(t, t));
    return hot::psp_mul(height, change) + start;
}

GT_FUNCTION(0x089D786Cu, ease_out_in_circular, Float, (Game &game, float t, float start, float amplitude)) {
    static_cast<void>(game.rt);
    const float twice = t + t;
    const float scaled = hot::psp_mul(amplitude, std::bit_cast<float>(0x3F000000u));
    const bool low = t < std::bit_cast<float>(0x3F000000u);
    if (low) {
        return ease_out_circular(game, twice, start, scaled);
    }
    const float shifted_time = twice - std::bit_cast<float>(0x3F800000u);
    const float midpoint_value = scaled + start;
    return ease_in_circular(game, shifted_time, midpoint_value, scaled);
}

// Easing curve in two halves (circular).
GT_FUNCTION(0x089D78B0u, ease_in_out_circular, Float, (Game &, float progress, float base, float range)) {
    const float t = progress + progress;
    const float shifted = t - 2.0f;
    if (t < 1.0f) {
        const float root = std::sqrt(1.0f - hot::psp_mul(t, t)) - 1.0f;
        return base + hot::psp_mul(hot::psp_mul(range, -0.5f), root);
    } else {
        const float root = std::sqrt(1.0f - hot::psp_mul(shifted, shifted)) + 1.0f;
        return hot::psp_mul(hot::psp_mul(range, 0.5f), root) + base;
    }
}

// Elastic ease-in: (t, b, c, amplitude, period).
GT_FUNCTION(0x089D7920u, ease_in_elastic, Float, (Game &game, float t, float base, float change, float amplitude, float period)) {
    GT_FRAME(0x30u);
    if (t == 0.0f) {
        return base;
    }
    if (t == 1.0f) {
        return base + change;
    }
    if (period == 0.0f) period = std::bit_cast<float>(0x3E99999Au);
    float shift;
    if (amplitude == 0.0f || amplitude < std::fabs(change)) {
        shift = hot::psp_mul(period, 0.25f);
        amplitude = change;
    } else {
        const float ratio = change / amplitude;
        const float turn = period / std::bit_cast<float>(0x40C90FDBu);
        const float angle = compute_arcsine_checked(game, ratio);
        shift = hot::psp_mul(turn, angle);
    }
    const float previous = t - 1.0f;
    const float exponent = hot::psp_mul(previous, 10.0f);
    const float offset = previous - shift;
    const float power = raise_to_power_checked(game, 2.0f, exponent);
    const float scaled = hot::psp_mul(amplitude, power);
    const float phase = hot::psp_mul(offset, std::bit_cast<float>(0xC0C90FDBu)) / period;
    const float wave = compute_sine_2(game, phase);
    base = base + hot::psp_mul(scaled, wave);
    return base;
}

// Elastic ease-out: (t, b, c, amplitude, period).
GT_FUNCTION(0x089D7A60u, ease_out_elastic, Float, (Game &game, float t, float base, float change, float amplitude, float period)) {
    GT_FRAME(0x30u);
    if (t == 0.0f) {
        return base;
    }
    if (t == 1.0f) {
        return base + change;
    }
    if (period == 0.0f) period = std::bit_cast<float>(0x3E99999Au);
    float shift;
    if (amplitude == 0.0f || amplitude < std::fabs(change)) {
        shift = hot::psp_mul(period, 0.25f);
        amplitude = change;
    } else {
        const float ratio = change / amplitude;
        const float turn = period / std::bit_cast<float>(0x40C90FDBu);
        const float angle = compute_arcsine_checked(game, ratio);
        shift = hot::psp_mul(turn, angle);
    }
    const float power = raise_to_power_checked(game, 2.0f, hot::psp_mul(t, -10.0f));
    const float offset = t - shift;
    const float scaled = hot::psp_mul(amplitude, power);
    const float phase = hot::psp_mul(offset, std::bit_cast<float>(0x40C90FDBu)) / period;
    const float wave = compute_sine_2(game, phase);
    base = base + (hot::psp_mul(scaled, wave) + change);
    return base;
}

// Splits a doubled parameter at one half and goes on to the curve of that half.
GT_FUNCTION(0x089D7B9Cu, ease_out_in_elastic, Float, (Game &game, float t, float start, float change, float amplitude, float period)) {
    static_cast<void>(game.rt);
    const float twice = t + t;
    const float half_change = hot::psp_mul(change, std::bit_cast<float>(0x3F000000u));
    const bool first_half = t < std::bit_cast<float>(0x3F000000u);
    if (first_half) {
        return ease_out_elastic(game, twice, start, half_change, amplitude, period);
    }
    const float second_time = twice - std::bit_cast<float>(0x3F800000u);
    const float middle = half_change + start;
    return ease_in_elastic(game, second_time, middle, half_change, amplitude, period);
}

GT_FUNCTION(0x089D7D04u, func_089D7D04, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_static_map_property_root;
    StringTree_erase_subtree(game, &g_static_map_property_map, argument_value);
}

GT_FUNCTION(0x089D7D54u, func_089D7D54, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_static_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089D7D98u, register_static_map_names, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_static_map(game);
    }
    register_listed_names_3(game, object);
}

} // namespace gt::game
