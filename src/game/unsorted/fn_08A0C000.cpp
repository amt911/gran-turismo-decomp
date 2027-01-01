// Functions from 08A0C000 on, in address order.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFD.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

#include <array>
#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A0C060u, mButtonReleaseEvent_the_class, Word, (Game &game)) {
    return g_m_button_release_event_class;
}

GT_FUNCTION(0x08A0C06Cu, mButtonReleaseEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_button_release_event_class = result;
    return result;
}

GT_FUNCTION(0x08A0C090u, mButtonReleaseEvent_forget_class, Word, (Game &game)) {
    g_m_button_release_event_class = 0u;
    return ((data_button_release_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A0C09Cu, mButtonReleaseEvent_holder_class, Word, (Game &game)) {
    return mButtonReleaseEvent_the_class(game);
}

GT_FUNCTION(0x08A0C124u, mButtonReleaseEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_button_release_event_class_record, text_08CA92F8, 0x34u, 0x08A0C06Cu, 0x08A0C418u, 0x08A0C090u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A0C180u, mButtonReleaseEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A0C180_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mButtonReleaseEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A0C298u, func_08A0C298, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0CB9C(game, target, source);
}

GT_FUNCTION(0x08A0C2A0u, func_08A0C2A0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0CB9C(game, target, source);
}

GT_FUNCTION(0x08A0C2A8u, func_08A0C2A8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0CB8C(game, target, source);
}

GT_FUNCTION(0x08A0C2B0u, func_08A0C2B0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0CB8C(game, target, source);
}

GT_FUNCTION(0x08A0C2B8u, mButtonReleaseEvent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A0CB9C(game, out, &g_empty_holder);  // a holder that holds nothing
    mButtonReleaseEvent_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A0C2F8u, mButtonReleaseEvent_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A0CB9C(game, self, &g_empty_holder);
    }
    return mButtonReleaseEvent_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A0C424u, create_button_release_event, Word, (Game &game, u32 out)) {
    // Creates a 0x34-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<mButtonReleaseEvent> object = allocate_memory(game, 0x34u, 4u);
    mWidgetEvent_construct(game, pointer_cast<Object_08965984>(object), 0u, 0u);
    object->method_table = methods_of_mButtonReleaseEvent;
    object->f24 = 0u;
    object->f28 = 0u;
    object->f2C = 0u;
    object->f30 = 0u;
    local_0 = object;
    func_08A0CB9C(game, address_of(local_4), address_of(local_0));
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    return gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x08A0C4BCu, mButtonPressEvent_the_class, Word, (Game &game)) {
    return g_m_button_press_event_class;
}

GT_FUNCTION(0x08A0C4C8u, mButtonPressEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_button_press_event_class = result;
    return result;
}

GT_FUNCTION(0x08A0C4ECu, mButtonPressEvent_forget_class, Word, (Game &game)) {
    g_m_button_press_event_class = 0u;
    return ((data_button_press_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A0C4F8u, mButtonPressEvent_holder_class, Word, (Game &game)) {
    return mButtonPressEvent_the_class(game);
}

GT_FUNCTION(0x08A0C580u, mButtonPressEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_button_press_event_class_record, text_08CA9378, 0x34u, 0x08A0C4C8u, 0x08A0C874u, 0x08A0C4ECu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A0C5DCu, mButtonPressEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A0C5DC_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mButtonPressEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A0C6F4u, func_08A0C6F4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0CB9C(game, target, source);
}

GT_FUNCTION(0x08A0C6FCu, func_08A0C6FC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0CB9C(game, target, source);
}

GT_FUNCTION(0x08A0C704u, func_08A0C704, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0CB8C(game, target, source);
}

GT_FUNCTION(0x08A0C70Cu, func_08A0C70C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0CB8C(game, target, source);
}

GT_FUNCTION(0x08A0C714u, mButtonPressEvent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A0CB9C(game, out, &g_empty_holder);  // a holder that holds nothing
    mButtonPressEvent_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A0C754u, mButtonPressEvent_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A0CB9C(game, self, &g_empty_holder);
    }
    return mButtonPressEvent_take_or_empty(game, self, argument_value);
}

// create_button_release_event with other constants:
GT_FUNCTION(0x08A0C880u, create_button_press_event, Word, (Game &game, u32 out)) {
    // Creates a 0x34-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<mButtonPressEvent> object = allocate_memory(game, 0x34u, 4u);
    mWidgetEvent_construct(game, pointer_cast<Object_08965984>(object), 0u, 0u);
    object->method_table = methods_of_mButtonPressEvent;
    object->f24 = 0u;
    object->f28 = 0u;
    object->f2C = 0u;
    object->f30 = 0u;
    local_0 = object;
    func_08A0CB9C(game, address_of(local_4), address_of(local_0));
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    return gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x08A0C918u, mButtonEvent_the_class, Word, (Game &game)) {
    return g_m_button_event_class;
}

// Function-local statics (create_flagged_module() stored in a word, static_init_store).
GT_FUNCTION(0x08A0C924u, mButtonEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_button_event_class = result;
    return result;
}

GT_FUNCTION(0x08A0C948u, mButtonEvent_forget_class, Word, (Game &game)) {
    g_m_button_event_class = 0u;
    return ((data_button_event_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A0C954u, mButtonEvent_holder_class, Word, (Game &game)) {
    return mButtonEvent_the_class(game);
}

// Passes what 08A0C918 answers to 089A930C, on the object at +0x1C.
GT_FUNCTION(0x08A0C95Cu, mButtonEvent_pass_class_to_member, Word, (Game &game, Ptr<mButtonEvent> self)) {
    Ptr<Object_089A930C> object = 0u;
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        object = self->target;
        value = mButtonEvent_the_class(game);
    }
    return func_089A930C(game, object, value);
}

GT_FUNCTION(0x08A0C988u, func_08A0C988, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A0C990u, mButtonEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_button_event_class_record, text_08CA93F4, 0x34u, 0x08A0C924u, 0x08A0CF74u, 0x08A0C948u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A0C9ECu, mButtonEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A0C9EC_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mButtonEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A0CA58u, mButtonEvent_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08A0CA58_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mButtonEvent_holder_class(game);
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

GT_FUNCTION(0x08A0CB04u, mButtonEvent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08965854(game, out, &g_empty_holder);  // a holder that holds nothing
    mButtonEvent_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A0CB44u, mButtonEvent_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08965854(game, self, &g_empty_holder);
    }
    return mButtonEvent_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A0CB84u, func_08A0CB84, Word, (Game &game, u32 target, u32 source)) {
    return func_08965844(game, target, source);
}

GT_FUNCTION(0x08A0CB8Cu, func_08A0CB8C, Word, (Game &game, u32 target, u32 source)) {
    return func_08965844(game, target, source);
}

GT_FUNCTION(0x08A0CB94u, func_08A0CB94, Word, (Game &game, u32 target, u32 source)) {
    return func_08965854(game, target, source);
}

GT_FUNCTION(0x08A0CB9Cu, func_08A0CB9C, Word, (Game &game, u32 target, u32 source)) {
    return func_08965854(game, target, source);
}

// Builds three strings from a definition and copies them, and four of its virtual results, into an object.
GT_FUNCTION(0x08A0CBA4u, initialize_from_arguments_2, Word, (Game &game, u32, u32 destination, u32 kind, Ptr<Object_08A0CBA4_3> source)) {
    if (kind != 6u) {
        return 6u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, object, 0u);
    GT_LOCAL(u32, first, 4u);
    GT_LOCAL(u32, second, 8u);
    mButtonEvent_holder_from(game, address_of(object), destination);
    mRenderContext_holder_from(game, &first, pointer_cast<Object_089AB2C4_1>(source));
    mWidget_holder_from(game, address_of(second), address_of(source->widget_holder));
    u32 target = object;
    u32 value = first;
    if (target == 0u) {
        gt_core_null_object_check(game);
        value = first;
    }
    Ptr<Object_08A0CBA4_target>(target)->f1C = value;
    target = object;
    value = second;
    if (target == 0u) {
        gt_core_null_object_check(game);
        value = second;
    }
    u32 copy = 0u;
    if (value != 0u) {
        copy = value;
        gt_core_object_retain_weak(game, value);
    }
    const u32 old = Ptr<Object_08A0CBA4_target_v2>(target)->f20;
    if (old != 0u) gt_core_object_release_weak(game, old);
    Ptr<Object_08A0CBA4_target_v2>(target)->f20 = copy;

    u32 out = object;
    if (out == 0u) gt_core_null_object_check(game);
    u32 item = source->first_item;
    if (item == 0u) gt_core_null_object_check(game);
    Ptr<Object_08A0CBA4_out>(out)->f24 = call_pointer(game, Ptr<Object_08A0CBA4_item>(item)->f0->f3C, {item}).v0;

    out = object;
    if (out == 0u) gt_core_null_object_check(game);
    item = source->second_item;
    if (item == 0u) gt_core_null_object_check(game);
    Ptr<Object_08A0CBA4_out_v2>(out)->f28 = call_pointer(game, Ptr<Object_08A0CBA4_item_v2>(item)->f0->f3C, {item}).v0;

    out = object;
    if (out == 0u) gt_core_null_object_check(game);
    item = source->third_item;
    if (item == 0u) gt_core_null_object_check(game);
    Ptr<Object_08A0CBA4_out_v3>(out)->f2C = call_pointer(game, Ptr<Object_08A0CBA4_item_v3>(item)->f0->f54, {item}).f0;

    out = object;
    if (out == 0u) gt_core_null_object_check(game);
    item = source->fourth_item;
    if (item == 0u) gt_core_null_object_check(game);
    Ptr<Object_08A0CBA4_out_v4>(out)->f30 = call_pointer(game, Ptr<Object_08A0CBA4_item_v4>(item)->f0->f54, {item}).f0;

    gt_core_holder_destroy(game, &second);
    gt_core_holder_destroy(game, &first);
    return gt_core_holder_destroy(game, &object);
}

GT_FUNCTION(0x08A0CF80u, mBox_the_class, Word, (Game &game)) {
    return g_m_box_class;
}

GT_FUNCTION(0x08A0CF8Cu, mBox_holder_class, Word, (Game &game)) {
    return mBox_the_class(game);
}

GT_FUNCTION(0x08A0CF94u, mBox_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_box_class = result;
    return result;
}

GT_FUNCTION(0x08A0CFB8u, mBox_forget_class, Word, (Game &game)) {
    g_m_box_class = 0u;
    return ((data_box_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A0D024u, set_height_2, Word, (Game &game, Ptr<mVBox> self, u32 value)) {
    const u32 current = static_cast<u32>(static_cast<s32>(static_cast<s16>(self->height)));
    if (current != value) {
        const u32 flags = self->flags | 8u;
        self->height = value;
        self->flags = flags;
        return flags;
    }
    return current;
}

GT_FUNCTION(0x08A0D090u, mBox_call_member, Word, (Game &game, u32 self, Ptr<Object_08A0D090_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed_value;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08A0D090_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_08A0D090_slot> slot = object->slot_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// mBox_copy_from(this, other): mComposite_copy_from(this, other), then other's halfwords +0x118..+0x11E.
GT_FUNCTION(0x08A0D0CCu, mBox_copy_from, Void, (Game &game, u32 self, Ptr<Object_0896E9F4_1> other)) {
    {
        GT_FRAME(0x10u);
        mComposite_copy_from(game, self, other);
    }
    if (other == 0u) return;
    for (u32 offset = 0x118u; offset < 0x120u; offset += 2u) put16(game, self + offset, u16_at(game, other + offset));
}

// Each of the four layout values that `node` allows (mWidget_get_pack_allocate_x, mWidget_get_pack_allocate_y, mWidget_get_pack_allocate_w, mWidget_get_pack_allocate_h) is set
// through set_bounds_2 in its slot.
GT_FUNCTION(0x08A0D124u, set_allowed_bounds, Void, (Game &game, Ptr<Object_08966DA4>, Ptr<Object_08808D54> node, float x, float y, float width, float height)) {
    const float values[4] = {x, y, width, height};
    constexpr u32 kAllows[4] = {0x08966FB0u, 0x08966FECu, 0x08967028u, 0x08967064u};
    GT_FRAME(0x30u);
    for (unsigned i = 0; i < 4u; ++i) {
        if (call_address(game, kAllows[i], {node}).v0 == 0u) continue;
        put(game, frame.at(0u), std::bit_cast<u32>(values[i]));
        u32 slots[4] = {0u, 0u, 0u, 0u};
        slots[i] = frame.at(0u);
        (void)set_bounds_2(game, node, slots[0], slots[1], slots[2], slots[3]);
    }
}

GT_FUNCTION(0x08A0D4B0u, set_x_2, Word, (Game &game, Ptr<mVBox> self, u32 value)) {
    const u32 current = static_cast<u32>(static_cast<s32>(static_cast<s16>(self->x)));
    if (current != value) {
        const u32 flags = self->flags | 8u;
        self->x = value;
        self->flags = flags;
        return flags;
    }
    return current;
}

GT_FUNCTION(0x08A0D4D4u, set_y_2, Word, (Game &game, Ptr<mVBox> self, u32 value)) {
    const u32 current = static_cast<u32>(static_cast<s32>(static_cast<s16>(self->y)));
    if (current != value) {
        const u32 flags = self->flags | 8u;
        self->y = value;
        self->flags = flags;
        return flags;
    }
    return current;
}

GT_FUNCTION(0x08A0D4F8u, set_width_2, Word, (Game &game, Ptr<mVBox> self, u32 value)) {
    const u32 current = static_cast<u32>(static_cast<s32>(static_cast<s16>(self->width)));
    if (current != value) {
        const u32 flags = self->flags | 8u;
        self->width = value;
        self->flags = flags;
        return flags;
    }
    return current;
}

// mBox_construct_2(this): base mComposite_construct_2, vtables at +0x0 / +0x38, bit 0 of +0x110, the halfwords
// +0x118..+0x11E cleared, then mWidget_set_packing(this, 1).
GT_FUNCTION(0x08A0D658u, mBox_construct_2, Void, (Game &game, Ptr<mBox> self)) {
    {
        GT_FRAME(0x10u);
        (void)mComposite_construct_2(game, pointer_cast<mComposite>(self));
    }
    const u32 flags = self->flags | 1u;
    self->method_table = methods_of_mBox;
    self->secondary_method_table = methods_08CBAA88;
    self->flags = flags;
    for (u32 offset = 0x118u; offset < 0x120u; offset += 2u) put16(game, self + offset, 0u);
    mWidget_set_packing(game, pointer_cast<Object_08808D54>(self), 1u);
}

GT_FUNCTION(0x08A0D724u, mBox_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08A0D724_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mBox_holder_class(game);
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

GT_FUNCTION(0x08A0D7D0u, mBox_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A013D0(game, out, &g_empty_holder);  // a holder that holds nothing
    mBox_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A0D810u, mBox_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A013D0(game, self, &g_empty_holder);
    }
    return mBox_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A0D850u, func_08A0D850, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013C0(game, target, source);
}

GT_FUNCTION(0x08A0D858u, func_08A0D858, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013C0(game, target, source);
}

GT_FUNCTION(0x08A0D860u, func_08A0D860, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013D0(game, target, source);
}

GT_FUNCTION(0x08A0D868u, func_08A0D868, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013D0(game, target, source);
}

GT_FUNCTION(0x08A0D9BCu, mBox_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mBox> object = allocate_memory(game, 0x120u, 0x4u);
    mBox_construct(game, object);
    put(game, frame.at(0u), object);
    func_08A013D0(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A0DA0Cu, mBox_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mBox_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A0DD78u, mBox_destroy_and_free, Void, (Game &game, Ptr<mBox> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mBox;
        self->secondary_method_table = methods_08CBAA88;
        mComposite_destroy_2(game, pointer_cast<mComposite>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A0E040u, func_08A0E040, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D770A4;
    StringTree_erase_subtree(game, &g_08D7709C, argument_value);
}

GT_FUNCTION(0x08A0E090u, clear_singleton_string_tree, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = func_08C14764(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

// Singleton forwarders: the guarded static getter `getter(...)` runs, then `target(object)` (tail call).
GT_FUNCTION(0x08A0E0D4u, register_singleton_names, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = func_08C14764(game);
    }
    register_singleton_instance_names(game, object);
}

GT_FUNCTION(0x08A0E844u, mAdjustment_the_class, Word, (Game &game)) {
    return g_m_adjustment_class;
}

GT_FUNCTION(0x08A0E850u, mAdjustment_holder_class, Word, (Game &game)) {
    return mAdjustment_the_class(game);
}

GT_FUNCTION(0x08A0E858u, mAdjustment_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_adjustment_class = result;
    return result;
}

GT_FUNCTION(0x08A0E87Cu, mAdjustment_forget_class, Word, (Game &game)) {
    g_m_adjustment_class = 0u;
    return ((data_adjustment_class_id) & 0xFFFF0000u);
}

// set_fade_window(this, start, end, length, margin): a fade window of a track — +0x14 / +0x18 = start / end
// over length, with flags +0x1C (fade in) and +0x1D (fade out) cleared when the window leaves no room
// for them; reset (0, 1, no fades) for an empty or inverted window.
GT_FUNCTION(0x08A0E918u, set_fade_window, Void, (Game &game, Ptr<Object_08A0E918> self, float start, float end, float length, float margin)) {
    if (length <= 0.0f || end <= 0.0f || length <= end) {
        self->f18 = 1.0f;
        self->f1D = 0u;
        self->fade_start = 0.0f;
        self->f1C = 0u;
        return;
    }
    float half = hot::psp_mul(margin, 0.5f) / length;
    const float from = start / length, to = end / length;
    self->f1C = 1u;
    half = half + std::bit_cast<float>(0x34000000u);
    self->fade_start = from;
    self->f18 = to;
    if (from <= half) {
        self->fade_start = 0.0f;
        self->f1C = 0u;
    }
    const float rest = 1.0f - self->f18;
    self->f1D = 1u;
    if (rest - half <= self->fade_start) {
        self->fade_start = rest;
        self->f1D = 0u;
    }
}

GT_FUNCTION(0x08A0E9E0u, mAdjustment_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_adjustment_class_record, text_08CA9588, 0x20u, 0x08A0E858u, 0x08A0F030u, 0x08A0E87Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A0EA3Cu, mAdjustment_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A0EA3C_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mAdjustment_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A0EAA8u, mAdjustment_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A0EAA8_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = mAdjustment_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A0EB54u, func_08A0EB54, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A0EB5Cu, func_08A0EB5C, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A0EB64u, func_08A0EB64, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A0EB6Cu, func_08A0EB6C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A0EB74u, mAdjustment_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mAdjustment_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A0EBB4u, mAdjustment_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mAdjustment_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A0EE4Cu, mAdjustment_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mAdjustment> object = allocate_memory(game, 0x20u, 0x4u);
    mAdjustment_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A0EE9Cu, mAdjustment_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mAdjustment_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A0EEDCu, func_08A0EEDC, Word, (Game &game, Ptr<mAdjustment> self)) {
    self->method_table = methods_of_mAdjustment;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A0EEECu, mAdjustment_destroy, Word, (Game &game, Ptr<mAdjustment> self)) {
    self->method_table = methods_of_mAdjustment;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A0EEFCu, mAdjustment_destroy_and_free, Void, (Game &game, Ptr<mAdjustment> self)) {
    self->method_table = methods_of_mAdjustment;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A0F03Cu, mActor_the_class, Word, (Game &game)) {
    return g_m_actor_class;
}

GT_FUNCTION(0x08A0F048u, mActor_holder_class, Word, (Game &game)) {
    return mActor_the_class(game);
}

GT_FUNCTION(0x08A0F050u, mActor_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_actor_class = result;
    return result;
}

GT_FUNCTION(0x08A0F074u, mActor_forget_class, Word, (Game &game)) {
    g_m_actor_class = 0u;
    return ((data_actor_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A0F080u, mActor_call_member, Word, (Game &game, u32 self, Ptr<Object_08A0F080_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed_value;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08A0F080_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_08A0F080_slot> slot = object->slot_table + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x08A0F0CCu, mActor_restart, Word, (Game &game, Ptr<Object_089D83F4> self)) {
    {
        GT_FRAME(0x10u);
        (void)call_slot(game, self, 0x1B8u, {self});
        call_pointer(game, self->method_table->f19C, {self});
    }
    const Ptr<Object_089D842C_table> inner = self->method_table;
    return call_address(game, word(game, inner + 0x1B0u), {self}).v0;
}

// mActor_reset / mActor_restart(this): the virtuals +0x1B8 and +0x19C, then +0x1B4 / +0x1B0.
GT_FUNCTION(0x08A0F114u, mActor_reset, Word, (Game &game, Ptr<Object_089D83F4> self)) {
    {
        GT_FRAME(0x10u);
        (void)call_slot(game, self, 0x1B8u, {self});
        call_pointer(game, self->method_table->f19C, {self});
    }
    const Ptr<Object_089D842C_table> inner = self->method_table;
    return call_address(game, word(game, inner + 0x1B4u), {self}).v0;
}

// apply_inverted_enabled_virtuals(this, on): this's virtual +0x1A8(!on), then its virtual +0x1B0.
GT_FUNCTION(0x08A0F4D4u, apply_inverted_enabled_virtuals, Void, (Game &game, Ptr<Object_08A0F4D4> self, u32 enabled)) {
    const u32 off = (enabled & 0xFFu) ^ 1u;
    {
        GT_FRAME(0x10u);
        call_pointer(game, self->method_table->f1A8, {self, off});
    }
    call_address(game, self->method_table->f1B0, {self, off});
}

// call_virtual_if_allowed(this): the virtual +0x1B8 when the virtual +0x1AC holds.
GT_FUNCTION(0x08A0F514u, call_virtual_if_allowed, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08809BB0_1> a1)) {
    u32 holds;
    {
        GT_FRAME(0x10u);
        holds = call_pointer(game, self->method_table->f1AC, {self, a1}).v0;
    }
    if (holds != 0u) call_slot(game, self, 0x1B8u, {self});
}

// mActor_copy_from(this, other): mNode_copy_from(this, other), then other's flag bits 16, 17, 20..23 and 24..27
// (from +0x62, +0x60 and +0x63).
GT_FUNCTION(0x08A0F560u, mActor_copy_from, Void, (Game &game, Ptr<mActor> self, Ptr<Object_08835168_1> other)) {
    {
        GT_FRAME(0x10u);
        mNode_copy_from(game, pointer_cast<mNode>(self), pointer_cast<Object_0896E9F4_1>(other));
    }
    if (other == 0u) return;
    u32 flags = (self->flags & ~0x10000u) | ((u16_at(game, other + 0x62u) & 1u) << 16);
    self->flags = flags;
    flags = (flags & ~0x20000u) | (((other->flags >> 17) & 1u) << 17);
    self->flags = flags;
    flags = (flags & ~0x00F00000u) | (((other->flags >> 20) & 15u) << 20);
    self->flags = flags;
    const u32 value = u8_at(game, other + 0x63u);
    flags = (flags & ~0x0F000000u) | ((value & 15u) << 24);
    self->flags = flags;
}

// --- 0x08A0F5D4 ---
// a0 = a mode, a1 = a selector: mode 1 with selector 0xFFFF runs the init batch (0x08A92114 with six arguments,
// 0x08B28DCC, 0x08B2095C, 0x0897D534, then six 64-bit constants copied to the frame and formatted by 0x08C14850);
// mode 0 with selector 0xFFFF ends in a tail call of 0x08B28DC4 with the state 0x08CF61B0; every other combination
// returns 0xFFFF (the init batch returns the last 0x08C14850's result).
GT_FUNCTION(0x08A0F5D4u, mActor_enlist_class, Word, (Game &game, u32 mode, u32 selector)) {
    GT_FRAME(0x40u);
    if (mode == 1u) {
        if (selector != 0xFFFFu) {
            return 0xFFFFu;
        }
        ClassRecord_enlist(game, &g_actor_class_record, text_08CA96B4, 0x78u, 0x08A0F050u, 0x08A11700u, 0x08A0F074u);
        LightMutex_create(game, &g_m_actor_effect_mutex);
        func_08B2095C(game, &g_focus_action_name_table, data_focus_action_names, 0x10u);
        u32 result = func_0897D534(game, &g_08CF611C, text_08CA96B4, 0x08A101D8u, 0x08A10194u);
        static constexpr u32 kValues[] = {method_08C8E138, method_08C8E130, method_08C8E128,
                                          method_08C8E120, method_08C8E118, method_08C8E110};
        static constexpr u32 kDestinations[] = {data_08CF6198, data_08CF6188, data_08CF6178,
                                                data_08CF6168, data_08CF6158, data_08CF6148};
        static constexpr u32 kFormats[] = {text_08CA96BC, text_08CA96CC, text_08CA96D4,
                                           text_08CA9604, text_08CA96E4, text_08CA96FC};
        static constexpr u32 kSlots[] = {0x28u, 0x20u, 0x18u, 0x10u, 0x8u, 0x0u};
        for (unsigned i = 0; i < 6u; ++i) {
            put(game, frame.at(kSlots[i]), word(game, kValues[i]));
            put(game, frame.at(kSlots[i]) + 4u, word(game, kValues[i] + 4u));
            result = format_actor_constant(game, kDestinations[i], kFormats[i], frame.at(kSlots[i]));
        }
        return result;
    }
    if (mode == 0u && selector == 0xFFFFu) { frame.close(); return LightMutex_delete_mutex(game, &g_m_actor_effect_mutex); }
    return 0xFFFFu;
}

// query_first_unflagged_object(this) -> the virtual +0x16C of the first object in the chain from +0x4C (next +0x4C)
// whose virtual +0x178 is 0; 0 when none.
GT_FUNCTION(0x08A0F8C8u, query_first_unflagged_object, Word, (Game &game, Ptr<Object_08A0F8C8> self)) {
    Ptr<Object_08A0F8C8_object> object = self->f4C;
    {
        GT_FRAME(0x10u);
        for (; object != 0u; object = object->next)
            if (call_pointer(game, object->method_table->f178, {object}).v0 == 0u) break;
    }
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_08A0F8C8_kept_v1> inner = object->method_table;
    low_word_before(game, word(game, inner + 0x16Cu));
    const u32 answer = word(game, inner + 0x16Cu);
    return call_pointer(game, answer, {object}).v0;
}

// mActor_set_focus_enter_action_name(this, p) -> get_value_or_default(&f, *p, 0) after set_entries_and_count_2(&f, 0x08C8E004); its low 4 bits go to bits
// 20-23 of this->+0x60.
GT_FUNCTION(0x08A0F938u, mActor_set_focus_enter_action_name, Word, (Game &game, Ptr<mActor> self, Ptr<Object_08A0F938_1> p)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, local_0, 0u);
    set_entries_and_count_2(game, &local_0, data_focus_action_names);
    const u32 value = get_value_or_default(game, pointer_cast<Object_08B209C4>(&local_0), p->action_name, 0u);
    const u32 loaded = (self->flags & ~(0xFu << 20)) | (value & 0xFu) << 20;
    self->flags = loaded;
    return value;
}

GT_FUNCTION(0x08A0FAA8u, mActor_get_on_effect_start, Word, (Game &game, u32 self, Ptr<Object_08A0FAA8_1> object)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_actor_effect_mutex);
    Holder_copy_3(game, self, address_of(object->on_effect_start));
    gt_libc_page_heap_heap_unlock(game, &g_m_actor_effect_mutex);
    return self;
}

GT_FUNCTION(0x08A0FB00u, mActor_get_on_effect_end, Word, (Game &game, u32 self, Ptr<Object_08A0FB00_1> object)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_actor_effect_mutex);
    Holder_copy_3(game, self, address_of(object->on_effect_end));
    gt_libc_page_heap_heap_unlock(game, &g_m_actor_effect_mutex);
    return self;
}

GT_FUNCTION(0x08A0FB58u, mActor_get_rt_effect_start, Word, (Game &game, u32 self, Ptr<Object_08A0FB58_1> object)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_actor_effect_mutex);
    Holder_copy_3(game, self, address_of(object->rt_effect_start));
    gt_libc_page_heap_heap_unlock(game, &g_m_actor_effect_mutex);
    return self;
}

GT_FUNCTION(0x08A0FBB0u, mActor_get_rt_effect_end, Word, (Game &game, u32 self, Ptr<Object_08A0FBB0_1> object)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_actor_effect_mutex);
    Holder_copy_3(game, self, address_of(object->f70));
    gt_libc_page_heap_heap_unlock(game, &g_m_actor_effect_mutex);
    return self;
}

GT_FUNCTION(0x08A0FC74u, mActor_take_or_empty, Void, (Game &game, u32 out, Ptr<Object_08A0FC74_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = mActor_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A0FD20u, func_08A0FD20, Word, (Game &game, u32 target, u32 source)) {
    return func_089BAC44(game, target, source);
}

GT_FUNCTION(0x08A0FD28u, func_08A0FD28, Void, (Game &game, u32 target, u32 source)) {
    func_089BAC44(game, target, source);
}

GT_FUNCTION(0x08A0FD30u, func_08A0FD30, Word, (Game &game, u32 target, u32 source)) {
    return func_089BAC34(game, target, source);
}

GT_FUNCTION(0x08A0FD38u, func_08A0FD38, Void, (Game &game, u32 target, u32 source)) {
    func_089BAC34(game, target, source);
}

GT_FUNCTION(0x08A0FD40u, mActor_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089BAC44(game, out, &g_empty_holder);  // a holder that holds nothing
    mActor_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A0FD80u, mActor_holder_from_2, Void, (Game &game, u32 out, Ptr<Object_08969500_3> source)) {
    func_089BAC44(game, out, &g_empty_holder);  // a holder that holds nothing
    mActor_take_or_empty(game, out, pointer_cast<Object_08A0FC74_1>(source));
}

GT_FUNCTION(0x08A0FDC0u, func_08A0FDC0, Word, (Game &game, u32 target)) {
    return func_089BAC44(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A0FDCCu, func_08A0FDCC, Word, (Game &game, u32 target)) {
    return func_089BAC44(game, target, &g_empty_holder);
}

// mActor_construct(this): base mNode_construct, two vtables, flags at +0x60 (bit 16 set, bits 17..23 and
// 24..27 cleared), the four values +0x64..+0x70 emptied (Holder_make_empty), +0x74 cleared.
GT_FUNCTION(0x08A0FDD8u, mActor_construct, Void, (Game &game, Ptr<mActor> self)) {
    GT_FRAME(0x10u);
    (void)mNode_construct(game, pointer_cast<mNode>(self));
    const u32 flags = ((self->flags | 0x10000u) & ~0x00FE0000u) & ~0x0F000000u;
    self->method_table = methods_of_mActor;
    self->second_method_table = methods_08CB92DC;
    self->flags = flags;
    for (const u32 member : {0x64u, 0x68u, 0x6Cu, 0x70u}) Holder_make_empty(game, self + member);
    put(game, self + 0x74u, 0u);
}

// 0x08A0FE50 (a0 = this): the flags word at +0x60 gets bit 16 set and bits 17..23 and 24..27 cleared; four 0x08A76AA0
// calls on the sub-objects at +0x64..+0x70; +0x74 zeroed. v0 = the last call's result.
GT_FUNCTION(0x08A0FE50u, mActor_construct_2, Word, (Game &game, Ptr<mActor> self)) {
    GT_FRAME(0x10u);
    mNode_construct(game, pointer_cast<mNode>(self));
    u32 flags = self->flags | 0x10000u;
    flags &= ~(0x7Fu << 17);
    flags &= ~(0xFu << 24);
    self->method_table = methods_of_mActor;
    self->second_method_table = methods_08CB92DC;
    self->flags = flags;
    Holder_make_empty(game, self + 0x64u);
    Holder_make_empty(game, self + 0x68u);
    Holder_make_empty(game, self + 0x6Cu);
    const u32 result = Holder_make_empty(game, self + 0x70u);
    put(game, self + 0x74u, 0u);
    return result;
}

// mActor_set_style(this, style): with flag 4 of +0x60, the four style slots +0x64..+0x70 are reloaded from
// their names (0x08CA976C, ...; Symbol_from_text / lookup_named_value_by_key); the style (+0x74) is replaced (retained),
// bits 16 / 17 of +0x60 copied to 18 / 19, and the virtual +0x198 refreshes this.
GT_FUNCTION(0x08A0FEC8u, mActor_set_style, Word, (Game &game, Ptr<Object_08A0FEC8> self, u32 style)) {
    GT_FRAME(0x30u);
    if ((self->flags & 4u) != 0u) {
        for (const auto [member, slot, name] : {std::array<u32, 3>{100u, 12u, text_08CA976C}, std::array<u32, 3>{104u, 8u, text_08CA977C},
                                                std::array<u32, 3>{108u, 4u, text_08CA9788}, std::array<u32, 3>{112u, 0u, text_08CA9798}}) {
            (void)Symbol_from_text(game, frame.at(slot), name);
            (void)lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), self + member, frame.at(slot));
            (void)Symbol_release(game, frame.at(slot));
        }
    }
    if (style != 0u) (void)gt_core_object_retain_weak(game, style);
    if (const u32 old = self->f74; old != 0u) (void)gt_core_object_release_weak(game, old);
    u32 flags = self->flags;
    const u32 refresh = self->method_table->f198;
    self->f74 = style;
    flags = (flags & ~0x80000u) | (((flags >> 17) & 1u) << 19);
    flags = (flags & ~0x40000u) | (((flags >> 16) & 1u) << 18);
    self->flags = flags;
    return call_pointer(game, refresh, {self}).v0;
}

} // namespace gt::game
