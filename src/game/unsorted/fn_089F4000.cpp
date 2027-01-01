// Functions from 089F4000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089F4630u, func_089F4630, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76EFC;
    StringTree_erase_subtree(game, &g_08D76EF4, argument_value);
}

GT_FUNCTION(0x089F4680u, clear_string_tree, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = func_08C0B478(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089F46C4u, func_089F46C4, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = func_08C0B478(game);
    }
    func_089F450C(game, object);
}

GT_FUNCTION(0x089F5228u, func_089F5228, Word, (Game &)) {
    return 1u;
}

// Class_08CCFB80_init_size_from_texture(this) -> 1: the texture size (func_08AFAA04's +0x18 / +0x1C) as halves +0x12 / +0x14, scales 1.
GT_FUNCTION(0x089F5230u, Class_08CCFB80_init_size_from_texture, Word, (Game &game, Ptr<Object_089F51E4> self)) {
    u32 texture;
    {
        GT_FRAME(0x10u);
        texture = func_08AFAA04(game);
    }
    self->width = static_cast<u16>(Ptr<Object_089F5230_texture>(texture)->f18);
    self->f1C = 1.0f;
    self->height = static_cast<u16>(Ptr<Object_089F5230_texture>(texture)->f1C);
    self->f18 = 1.0f;
    return 1u;
}

// Jumps to the virtual method at slot +0x17C of the object in a1.
GT_FUNCTION(0x089F527Cu, func_089F527C, Word, (Game &game, Ptr<Object_089F51E4>, Ptr<Object_089F527C_1> object)) {
    const Ptr<Object_089F527C_vtable> vtable = object->f0;
    const u32 method = vtable->method;
    low_word_before(game, vtable);
    return call_address(game, method, {object}).v0;
}

// func_088EB6C4 with other constants:
GT_FUNCTION(0x089F528Cu, Class_08CCFB80_call_held_object_method, Word, (Game &game, Ptr<Object_089F51E4> self)) {
    GT_FRAME(0x10u);
    {
        Ptr<Object_089F528C_object> object = self->held_object;
        return call_pointer(game, object->method_table->f178, {object}).v0;
    }
}

GT_FUNCTION(0x089F52B4u, func_089F52B4, Word, (Game &)) {
    return 0u;
}

// Class_08CCFB80_new_object_for(out, x): out = func_089E4C0C of a new 36-byte Class_08CCFB80_construct(x).
GT_FUNCTION(0x089F52BCu, Class_08CCFB80_new_object_for, Void, (Game &game, Ptr<u32> out, Ptr<Object_089A41A8> x)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089F51E4> object = allocate_memory(game, 36u, 4u);
    (void)Class_08CCFB80_construct(game, object, x);
    put(game, frame.at(0u), object);
    func_089E4C0C(game, out, frame.at(0u));
}

GT_FUNCTION(0x089F5360u, func_089F5360, Word, (Game &game, u32 target, u32 source)) {
    return func_089E4C0C(game, target, source);
}

GT_FUNCTION(0x089F5368u, func_089F5368, Word, (Game &game, u32 target, u32 source)) {
    return func_089E4C0C(game, target, source);
}

GT_FUNCTION(0x089F5370u, func_089F5370, Word, (Game &game, u32 target, u32 source)) {
    return func_089E4C1C(game, target, source);
}

GT_FUNCTION(0x089F5378u, func_089F5378, Word, (Game &game, u32 target, u32 source)) {
    return func_089E4C1C(game, target, source);
}

GT_FUNCTION(0x089F53E0u, func_089F53E0, Word, (Game &game, Ptr<Object_089F51E4> self)) {
    self->method_table = methods_08CCFB80;
    return func_089E4C98(game, pointer_cast<Object_089E4AEC>(self));
}

GT_FUNCTION(0x089F53F0u, Class_08CCFB80_destroy, Word, (Game &game, Ptr<Object_089F51E4> self)) {
    self->method_table = methods_08CCFB80;
    return func_089E4C98(game, pointer_cast<Object_089E4AEC>(self));
}

GT_FUNCTION(0x089F5400u, Class_08CCFB80_destroy_and_free, Void, (Game &game, Ptr<Object_089F51E4> self)) {
    self->method_table = methods_08CCFB80;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x089E4C98u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089F543Cu, mFocusLeaveEvent_the_class, Word, (Game &game)) {
    return g_m_focus_leave_event_class;
}

GT_FUNCTION(0x089F5448u, mFocusLeaveEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_focus_leave_event_class = result;
    return result;
}

GT_FUNCTION(0x089F546Cu, mFocusLeaveEvent_forget_class, Word, (Game &game)) {
    g_m_focus_leave_event_class = 0u;
    return ((data_focus_leave_event_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089F5478u, mFocusLeaveEvent_holder_class, Word, (Game &game)) {
    return mFocusLeaveEvent_the_class(game);
}

// mLeaveEvent_dispatch_to_target with other constants:
GT_FUNCTION(0x089F5480u, mFocusLeaveEvent_dispatch_to_target, Word, (Game &game, Ptr<mFocusLeaveEvent> self, u32 a1, Ptr<Object_089F5480_2> object)) {
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_089F5480_table> table = object->target_table;
    const u32 target = table->target;
    low_word_before(game, target);
    return call_pointer(game, target, {object, a1, self}).v0;
}

GT_FUNCTION(0x089F54ACu, mFocusLeaveEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_focus_leave_event_class_record, text_08CA8278, 0x24u, 0x089F5448u, 0x089F58A0u, 0x089F546Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089F5508u, mFocusLeaveEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089F5508_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mFocusLeaveEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089F5620u, mFocusLeaveEvent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089FF120(game, out, &g_empty_holder);  // a holder that holds nothing
    mFocusLeaveEvent_take_or_empty(game, out, source);
}

// 0x0899AF8C: call 0x089948F4(this, 0x08CF6ED8); tail 0x0899AEA0(this, a1).
// 0x0899BAC4: call 0x08973D98; tail 0x0899B9D8.
// 0x089F0E20: call 0x089FDAB0; tail 0x089F0D34.
// 0x089F5748: call 0x089FF120; tail 0x089F5574.
GT_FUNCTION(0x089F5748u, mFocusLeaveEvent_holder_from_2, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_089FF120(game, object, &g_empty_holder);
    }
    return mFocusLeaveEvent_take_or_empty(game, object, argument_value);
}

GT_FUNCTION(0x089F5788u, func_089F5788, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF110(game, target, source);
}

GT_FUNCTION(0x089F5790u, func_089F5790, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF110(game, target, source);
}

GT_FUNCTION(0x089F5798u, func_089F5798, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF120(game, target, source);
}

GT_FUNCTION(0x089F57A0u, func_089F57A0, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF120(game, target, source);
}

GT_FUNCTION(0x089F58ACu, mFocusLeaveEvent_destroy_and_free, Void, (Game &game, Ptr<mFocusLeaveEvent> self)) {
    self->method_table = methods_of_mCrossingEvent;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    free_memory(game, self);
}

// 0x089F58E8: 0x08965984(a0) then the vtable 0x08CC8158 at +0.
GT_FUNCTION(0x089F58E8u, mFocusLeaveEvent_construct_2, Word, (Game &game, Ptr<mFocusLeaveEvent> self, u32 x, u32 value)) {
    GT_FRAME(0x10u);
    mWidgetEvent_construct(game, pointer_cast<Object_08965984>(self), x, value);
    self->method_table = methods_of_mFocusLeaveEvent;
    return methods_of_mFocusLeaveEvent;
}

GT_FUNCTION(0x089F5918u, mFocusLeaveEvent_construct, Void, (Game &game, Ptr<mFocusLeaveEvent> self, u32 x, u32 value)) {
    GT_FRAME(0x10u);
    mWidgetEvent_construct(game, pointer_cast<Object_08965984>(self), x, value);
    self->method_table = methods_of_mFocusLeaveEvent;
}

// send_focus_leave_event: wrap_new2 (36 bytes, mFocusLeaveEvent_construct, func_089FF120).
GT_FUNCTION(0x089F5948u, send_focus_leave_event, Void, (Game &game, u32 self, Ptr<Object_08809BB0_1> x, Ptr<Object_089F5948_2> y)) {
    GT_FRAME(0x30u);
    const Ptr<mFocusLeaveEvent> object = allocate_memory(game, 36u, 4u);
    (void)mFocusLeaveEvent_construct(game, object, x, y);
    put(game, frame.at(0u), object);
    func_089FF120(game, self, frame.at(0u));
}

// 0x089F5948(slot, 0, 0) into a slot at sp + 0; then 0x08A5BAD8(self, word(slot)) unless self is the slot, then 0x08A5B9EC(slot).
GT_FUNCTION(0x089F59B8u, send_focus_leave_into_holder, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    send_focus_leave_event(game, address_of(slot), 0u, 0u);
    if (self != address_of(slot)) gt_core_holder_reset(game, self, slot);
    return gt_core_holder_destroy(game, &slot);
}

// 0x089F5A00 (a0 = this, a1, a2): a 0x24-byte record is allocated by 0x08A5BC20(0x24, 4), built by 0x089F5918(record, a1,
// a2), stored on the stack and handed to 0x089FF120(this, sp).
GT_FUNCTION(0x089F5A00u, send_focus_leave_event_2, Word, (Game &game, u32 self, u32 second, u32 third)) {
    GT_FRAME(0x30u);
    const Ptr<mFocusLeaveEvent> record = allocate_memory(game, 0x24u, 4u);
    mFocusLeaveEvent_construct(game, record, second, third);
    put(game, frame.at(0u), record);
    return func_089FF120(game, self, frame.at(0u));
}

GT_FUNCTION(0x089F5A70u, func_089F5A70, Word, (Game &game, Ptr<mCrossingEvent> self)) {
    self->method_table = methods_of_mCrossingEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x089F5A80u, mFocusLeaveEvent_destroy, Word, (Game &game, Ptr<mFocusLeaveEvent> self)) {
    self->method_table = methods_of_mCrossingEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x089F5A90u, mFocusEnterEvent_the_class, Word, (Game &game)) {
    return g_m_focus_enter_event_class;
}

GT_FUNCTION(0x089F5A9Cu, mFocusEnterEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_focus_enter_event_class = result;
    return result;
}

GT_FUNCTION(0x089F5AC0u, mFocusEnterEvent_forget_class, Word, (Game &game)) {
    g_m_focus_enter_event_class = 0u;
    return ((data_focus_enter_event_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089F5ACCu, mFocusEnterEvent_holder_class, Word, (Game &game)) {
    return mFocusEnterEvent_the_class(game);
}

GT_FUNCTION(0x089F5AD4u, mFocusEnterEvent_dispatch_to_target, Word, (Game &game, Ptr<mFocusEnterEvent> self, u32 a1, Ptr<Object_089F5AD4_2> object)) {
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_089F5AD4_table> table = object->target_table;
    const u32 target = table->f1FC;
    low_word_before(game, target);
    return call_pointer(game, target, {object, a1, self}).v0;
}

GT_FUNCTION(0x089F5B00u, mFocusEnterEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_focus_enter_event_class_record, text_08CA82F4, 0x24u, 0x089F5A9Cu, 0x089F5EF4u, 0x089F5AC0u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089F5B5Cu, mFocusEnterEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089F5B5C_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mFocusEnterEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089F5BC8u, mFocusEnterEvent_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089F5BC8_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mFocusEnterEvent_holder_class(game);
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

GT_FUNCTION(0x089F5C74u, mFocusEnterEvent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089FF120(game, out, &g_empty_holder);  // a holder that holds nothing
    mFocusEnterEvent_take_or_empty(game, out, source);
}

// set_context_and_widget(_, _, n, holder): with n == 2, the object mFocusEnterEvent_holder_from gives takes the holder's context
// (mRenderContext_holder_from, at +0x1C) and its retained value (mWidget_holder_from of +0x4, at +0x20, the old one released).
GT_FUNCTION(0x089F5CB4u, set_context_and_widget, Void, (Game &game, u32, u32 source, u32 argument_count, Ptr<Object_089F5CB4_3> holder)) {
    if (argument_count != 2u) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    (void)mFocusEnterEvent_holder_from(game, frame.at(0u), source);
    (void)mRenderContext_holder_from(game, &local_4, pointer_cast<Object_089AB2C4_1>(holder));
    (void)mWidget_holder_from(game, frame.at(8u), address_of(holder->widget_holder));
    u32 object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    Ptr<Object_089F5CB4_object>(object)->f1C = local_4;
    object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    u32 retained = 0u;
    if (const u32 value = word(game, frame.at(8u)); value != 0u) {
        retained = value;
        (void)gt_core_object_retain_weak(game, value);
    }
    if (const u32 old = Ptr<Object_089F5CB4_object_v2>(object)->f20; old != 0u) (void)gt_core_object_release_weak(game, old);
    Ptr<Object_089F5CB4_object_v2>(object)->f20 = retained;
    for (const u32 slot : {8u, 4u, 0u}) gt_core_holder_destroy(game, frame.at(slot));
}

GT_FUNCTION(0x089F5D9Cu, mFocusEnterEvent_holder_from_2, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_089FF120(game, object, &g_empty_holder);
    }
    return mFocusEnterEvent_take_or_empty(game, object, argument_value);
}

GT_FUNCTION(0x089F5DDCu, func_089F5DDC, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF110(game, target, source);
}

GT_FUNCTION(0x089F5DE4u, func_089F5DE4, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF110(game, target, source);
}

GT_FUNCTION(0x089F5DECu, func_089F5DEC, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF120(game, target, source);
}

GT_FUNCTION(0x089F5DF4u, func_089F5DF4, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF120(game, target, source);
}

GT_FUNCTION(0x089F5F00u, mFocusEnterEvent_destroy_and_free, Void, (Game &game, Ptr<mFocusEnterEvent> self)) {
    self->method_table = methods_of_mCrossingEvent;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    free_memory(game, self);
}

// 0x089F5F3C: 0x08965984(a0) then the vtable 0x08CC8028 at +0 (the sibling of 0x089F58E8).
GT_FUNCTION(0x089F5F3Cu, mFocusEnterEvent_construct_2, Word, (Game &game, Ptr<mFocusEnterEvent> self, u32 x, u32 value)) {
    GT_FRAME(0x10u);
    mWidgetEvent_construct(game, pointer_cast<Object_08965984>(self), x, value);
    self->method_table = methods_of_mFocusEnterEvent;
    return methods_of_mFocusEnterEvent;
}

GT_FUNCTION(0x089F5F6Cu, mFocusEnterEvent_construct, Void, (Game &game, Ptr<mFocusEnterEvent> self, u32 x, u32 value)) {
    GT_FRAME(0x10u);
    mWidgetEvent_construct(game, pointer_cast<Object_08965984>(self), x, value);
    self->method_table = methods_of_mFocusEnterEvent;
}

// send_focus_enter_event: wrap_new2 (36 bytes, mFocusEnterEvent_construct, func_089FF120).
GT_FUNCTION(0x089F5F9Cu, send_focus_enter_event, Void, (Game &game, u32 self, Ptr<Object_08809BB0_1> x, Ptr<Object_08808D54> y)) {
    GT_FRAME(0x30u);
    const Ptr<mFocusEnterEvent> object = allocate_memory(game, 36u, 4u);
    (void)mFocusEnterEvent_construct(game, object, x, y);
    put(game, frame.at(0u), object);
    func_089FF120(game, self, frame.at(0u));
}

// send_focus_enter_into_holder(holder *out): out = send_focus_enter_event(0, 0).
GT_FUNCTION(0x089F600Cu, send_focus_enter_into_holder, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)send_focus_enter_event(game, address_of(local_0), 0u, 0u);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// 0x089F6054: the same shape as 0x089F5A00 with the builder 0x089F5F6C.
GT_FUNCTION(0x089F6054u, send_focus_enter_event_2, Word, (Game &game, u32 self, u32 second, u32 third)) {
    GT_FRAME(0x30u);
    const Ptr<mFocusEnterEvent> record = allocate_memory(game, 0x24u, 4u);
    mFocusEnterEvent_construct(game, record, second, third);
    put(game, frame.at(0u), record);
    return func_089FF120(game, self, frame.at(0u));
}

GT_FUNCTION(0x089F60C4u, func_089F60C4, Word, (Game &game, Ptr<mCrossingEvent> self)) {
    self->method_table = methods_of_mCrossingEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x089F60D4u, mFocusEnterEvent_destroy, Word, (Game &game, Ptr<mFocusEnterEvent> self)) {
    self->method_table = methods_of_mCrossingEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x089F60E4u, mFadeActor_the_class, Word, (Game &game)) {
    return g_m_fade_actor_class;
}

GT_FUNCTION(0x089F60F0u, mFadeActor_holder_class, Word, (Game &game)) {
    return mFadeActor_the_class(game);
}

GT_FUNCTION(0x089F60F8u, mFadeActor_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_fade_actor_class = result;
    return result;
}

GT_FUNCTION(0x089F611Cu, mFadeActor_forget_class, Word, (Game &game)) {
    g_m_fade_actor_class = 0u;
    return ((data_fade_actor_class_id) & 0xFFFF0000u);
}

// 0x089F6128 (a0 = this): the vtables, the 1.0 / 2.0 floats at +0x80 / +0x88, the zeroed fields. v0 = 0x08CC7E40.
GT_FUNCTION(0x089F6128u, mFadeActor_construct_2, Word, (Game &game, Ptr<mFadeActor> self)) {
    GT_FRAME(0x10u);
    mActor_construct(game, pointer_cast<mActor>(self));
    self->method_table = pointer_cast<Object_089F6270_table>(methods_of_mFadeActor);
    self->secondary_method_table = methods_08CC800C;
    self->start = 1.0f;
    self->scale = 2.0f;
    self->stored_item = 0u;
    self->widget = 0u;
    self->opacity = 0.0f;
    self->end = 0.0f;
    self->slope = 0.0f;
    self->src_over = 0.0f;
    self->dest_over = 0.0f;
    self->reversing = 0u;
    self->repeat = 0u;
    return methods_of_mFadeActor;
}

GT_FUNCTION(0x089F6268u, func_089F6268, Word, (Game &game, Ptr<mFadeActor> self, u32 style)) {
    return mActor_set_style(game, pointer_cast<Object_08A0FEC8>(self), style);
}

GT_FUNCTION(0x089F6270u, mFadeActor_refresh_item_from_first_child, Word, (Game &game, Ptr<mFadeActor> self)) {
    // When flag 0x200 is set, refreshes the object through its virtuals.
    GT_FRAME(0x10);
    const u32 flag = self->flags & 0x200;
    if (flag == 0) return flag;
    const Ptr<Object_08808D54> value = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
    set_item(game, self, value);
    Ptr<Object_089F6270_table> table = self->method_table;
    call_pointer(game, table->refresh_item_arg, {self, 0});
    table = self->method_table;
    call_pointer(game, table->refresh_item, {self});
    table = self->method_table;
    frame.close();
    return call_address(game, table->refresh_item_arg, {self, 1}).v0;
}

GT_FUNCTION(0x089F62F4u, func_089F62F4, Void, (Game &game, Ptr<mFadeActor> self, u32 flag)) {
    self->reversing = static_cast<u8>(flag ^ 0x1u);
}

GT_FUNCTION(0x089F6300u, mFadeActor_call_member, Word, (Game &game, Ptr<mFadeActor> self, Ptr<Object_089F6300_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089F6300_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089F6300_slot> slot = object->slot_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089F633Cu, mFadeActor_copy_from, Void, (Game &game, Ptr<mFadeActor> self, Ptr<Object_089F633C_1> source)) {
    // Assignment: the base part, then six floats and two bytes; clears the cache words.
    GT_FRAME(0x10);
    mActor_copy_from(game, pointer_cast<mActor>(self), pointer_cast<Object_08835168_1>(source));
    if (source == 0) return;
    const u32 byte_99 = source->f99;
    const u32 word_80 = source->f80;
    const Ptr<Object_089F633C_f1> word_84 = source->first_child;
    const u32 word_88 = source->f88;
    const u32 word_8C = source->f8C;
    const u32 word_90 = source->f90;
    const u32 word_94 = source->f94;
    const u32 byte_98 = source->f98;
    self->repeat = byte_99;
    bits(self->start) = word_80;
    bits(self->end) = word_84;
    bits(self->scale) = word_88;
    bits(self->slope) = word_8C;
    bits(self->src_over) = word_90;
    bits(self->dest_over) = word_94;
    self->reversing = byte_98;
    self->widget = 0;
    self->opacity = 0.0f;
}

// Stores sixty times the magnitude at +0x88.
GT_FUNCTION(0x089F6624u, func_089F6624, Void, (Game &game, Ptr<Object_089F6624> self, float magnitude)) {
    const float scaled = hot::psp_mul(std::fabs(magnitude), 60.0f);
    self->f88 = scaled;
}

// Distance of the value from zero over the range (1.0 when the range is not positive), stored at +0x88.
GT_FUNCTION(0x089F663Cu, compute_distance_ratio, Float, (Game &game, Ptr<Object_089F663C> self, float range)) {
    const float value = self->f84;
    if (range <= 0.0f) range = 1.0f;
    const float ratio = std::fabs(value - float(self->reference_value)) / range;
    self->ratio = ratio;
    return ratio;
}

// Aim point at +0x7C: the current side's value offset towards the other by the margin.
GT_FUNCTION(0x089F6670u, mFadeActor_compute_aim_point, Float, (Game &game, Ptr<mFadeActor> self)) {
    const u32 reversed = self->reversing;
    float aim;
    if (reversed == 0u) {
        const float value = self->end;
        const bool below = self->start < value;
        const float margin = std::fabs(float(self->src_over));
        aim = below ? value + margin : value - margin;
    } else {
        const float value = self->start;
        const bool below = value < self->end;
        const float margin = std::fabs(float(self->dest_over));
        aim = below ? value - margin : value + margin;
    }
    self->opacity = aim;
    return aim;
}

// Aim point at +0x7C, with the two sides swapped.
GT_FUNCTION(0x089F66DCu, mFadeActor_compute_swapped_aim_point, Float, (Game &game, Ptr<mFadeActor> self)) {
    const u32 reversed = self->reversing;
    float aim;
    if (reversed != 0u) {
        const float value = self->end;
        const bool below = self->start < value;
        const float margin = std::fabs(float(self->src_over));
        aim = below ? value + margin : value - margin;
    } else {
        const float value = self->start;
        const bool below = value < self->end;
        const float margin = std::fabs(float(self->dest_over));
        aim = below ? value - margin : value + margin;
    }
    self->opacity = aim;
    return aim;
}

// mFadeActor_advance(self, argument): a scrolling value. step = self[0x88] * func_089A8E8C(argument); start / end = self[0x80], self[0x84]. With the byte
// self[0x98] set the limit is self[0x84] + |self[0x94]| and the signed step is +step when self[0x80] < self[0x84], else the limit is
// self[0x84] - |self[0x94]| and the signed step -step; with it clear the limit is self[0x80] - |self[0x90]| and the signed step -step when
// self[0x80] < self[0x84], else self[0x80] + |self[0x90]| and +step.
// Unless the flag word self[0x60] has bit 0x80000, the signed step is added to self[0x7C]. When the value has passed the limit (a negative step:
// self[0x7C] < limit; else limit < self[0x7C]) self[0x7C] = limit and the result is 1, but when the byte self[0x99] is set, self[0x98] ^= 1 and
// the result is 0; otherwise the result is 0. Without bit 0x40000 nothing more happens and the result is 1.
// With it, the clamp range [min(start, end), max(start, end)] is used on the value (not above the minimum gives the minimum, then not below the
// maximum gives the maximum): when self[0x8C] is 0.0f or self[0x9C] is null mWidget_set_opacity(self[0x78], clamp(self[0x7C])) runs; otherwise the
// virtual slot 0x1B8 of o = self[0x9C] runs with (o, 0; clamp(v)), (o, 1; clamp(v +- |self[0x8C]|)), (o, 2; the same, both re-read from memory),
// (o, 3; clamp(self[0x7C] re-read)) where v = self[0x7C] and the sign is + when the signed step is negative.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and
// delay slots included): `if (start < end) {`; `} else if (start < end) {`; `if (self->f99 != 0u) {`;
// `const float lo = start < end ? start : end, hi = start < end ? end : start;`; `if (!(lo < value)) value = lo;`;
// `if (offset == 0.0f || self->f9C == 0u) {`; `const auto shifted = [&]() { return plus ? self->f7C + std::fabs(float(self->f8C)) : ...`
GT_FUNCTION(0x089F6748u, mFadeActor_advance, Word, (Game &game, Ptr<mFadeActor> self, Ptr<Object_08809BB0_1> argument)) {
    const float scale = self->scale;
    const float step = hot::psp_mul(scale, func_089A8E8C(game, argument));
    const u32 reversing = self->reversing;
    const float end = self->end, start = self->start;
    float signed_step, limit;
    if (reversing != 0u) {
        if (start < end) {
            signed_step = step;
            limit = end + std::fabs(float(self->dest_over));
        } else {
            signed_step = -step;
            limit = end - std::fabs(float(self->dest_over));
        }
    } else if (start < end) {
        signed_step = -step;
        limit = start - std::fabs(float(self->src_over));
    } else {
        signed_step = step;
        limit = start + std::fabs(float(self->src_over));
    }
    const u32 flags = self->flags;
    float position = self->opacity;
    if ((flags & 0x00080000u) == 0u) {
        position = signed_step + position;
        self->opacity = position;
    }
    u32 finished = 0u;
    const bool passed = signed_step < 0.0f ? (position < limit) : (limit < position);
    if (passed) {
        self->opacity = limit;
        finished = 1u;
        if (self->repeat != 0u) {
            self->reversing = reversing ^ 1u;
            finished = 0u;
        }
    }
    if ((flags & 0x00040000u) == 0u) {
        return 1u;
    }
    const float lo = start < end ? start : end, hi = start < end ? end : start;
    const auto clamp = [&](float value) {
        if (!(lo < value)) value = lo;
        if (!(value < hi)) value = hi;
        return value;
    };
    const float offset = self->slope;
    if (offset == 0.0f || self->stored_item == 0u) {
        mWidget_set_opacity(game, self->widget, clamp(self->opacity));
    } else {
        const auto invoke = [&](u32 index, float value) {
            const Ptr<Object_08808D54> object = self->stored_item;
            const u32 target = object->method_table->f1B8;
            call_pointer(game, target, {object, index}, {clamp(value)});
        };
        const bool plus = signed_step < 0.0f;
        invoke(0u, self->opacity);
        const auto shifted = [&]() { return plus ? self->opacity + std::fabs(float(self->slope)) : self->opacity - std::fabs(float(self->slope)); };
        invoke(1u, shifted());  // re-read after each call, like the asm
        invoke(2u, shifted());
        invoke(3u, self->opacity);
    }
    return finished;
}

GT_FUNCTION(0x089F6AE8u, mFadeActor_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089F6AE8_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mFadeActor_holder_class(game);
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

GT_FUNCTION(0x089F6B94u, mFadeActor_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A0FD20(game, out, &g_empty_holder);  // a holder that holds nothing
    mFadeActor_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089F6BD4u, mFadeActor_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A0FD20(game, self, &g_empty_holder);
    }
    return mFadeActor_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x089F6C14u, func_089F6C14, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD30(game, target, source);
}

GT_FUNCTION(0x089F6C1Cu, func_089F6C1C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD30(game, target, source);
}

GT_FUNCTION(0x089F6C24u, func_089F6C24, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD20(game, target, source);
}

GT_FUNCTION(0x089F6C2Cu, func_089F6C2C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD20(game, target, source);
}

// With a positive argument count, builds a widget, reads up to two numbers and applies them to it.
GT_FUNCTION(0x089F6C34u, set_item_from_arguments, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_089F6C34_3> arguments)) {
    GT_FRAME(0x40u);
    if (count <= 0) return;
    GT_LOCAL(u32, holder, 0u);
    mFadeActor_holder_from(game, address_of(holder), source);
    GT_LOCAL(u32, text, 4u);
    mWidget_holder_from(game, address_of(text), address_of(arguments->widget_holder));
    float first = 1.0f;
    if (count >= 2) {
        const Ptr<Object_089F6C34_object> object = arguments->f4;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089F6C34_table> table = object->f0;
        const float answer = call_pointer(game, table->f54, {object}).f0;
        first = answer;
    }
    float second = 0.0f;
    if (count >= 3) {
        const Ptr<Object_089F6C34_object_v2> object = arguments->f8;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089F6C34_table_v2> table = object->f0;
        const float answer_2 = call_pointer(game, table->f54, {object}).f0;
        second = answer_2;
    }
    u32 widget = holder;
    if (widget == 0u) gt_core_null_object_check(game);
    set_item(game, widget, text);
    widget = holder;
    if (widget == 0u) gt_core_null_object_check(game);
    Ptr<Object_089F6C34_widget>(widget)->f80 = first;
    widget = holder;
    if (widget == 0u) gt_core_null_object_check(game);
    Ptr<Object_089F6C34_widget_v2>(widget)->f84 = second;
    widget = holder;
    if (widget == 0u) gt_core_null_object_check(game);
    u32 table = Ptr<Object_089F6C34_widget_v3>(widget)->f0;
    call_pointer(game, Ptr<Object_089F6C34_table_v3>(table)->f1A8, {widget, 0u});
    widget = holder;
    if (widget == 0u) gt_core_null_object_check(game);
    table = Ptr<Object_089F6C34_widget_v4>(widget)->f0;
    call_pointer(game, Ptr<Object_089F6C34_table_v4>(table)->f1A0, {widget});
    widget = holder;
    if (widget == 0u) gt_core_null_object_check(game);
    table = Ptr<Object_089F6C34_widget_v5>(widget)->f0;
    call_pointer(game, Ptr<Object_089F6C34_table_v5>(table)->f1A8, {widget, 1u});
    gt_core_holder_destroy(game, &text);
    gt_core_holder_destroy(game, &holder);
}

GT_FUNCTION(0x089F6E50u, mFadeActor_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mFadeActor> object = allocate_memory(game, 0xA0u, 0x4u);
    mFadeActor_construct(game, object);
    put(game, frame.at(0u), object);
    func_08A0FD20(game, out, frame.at(0u));
}

GT_FUNCTION(0x089F6EA0u, mFadeActor_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mFadeActor_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089F6EE0u, func_089F6EE0, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_fade_actor_map_root;
    StringTree_erase_subtree(game, &g_fade_actor_property_map, argument_value);
}

GT_FUNCTION(0x089F6F30u, func_089F6F30, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_fade_actor_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089F7098u, func_089F7098, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_fade_actor_property_map(game);
    }
    func_089F6F74(game, object);
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
GT_FUNCTION(0x089F7540u, mFadeActor_load_source, Void, (Game &game, u32 self, Ptr<Object_089F7540_1> visitor)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089F7540_table> table = visitor->f0;
    put(game, frame.at(0x8u), &g_empty_string_table);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x4u), methods_08CCD9F0);
    put(game, frame.at(0x10u), self + 0x80u);
    call_pointer(game, table->f8, {visitor, frame.at(0x4u), self + 0x80u, table});
    const u32 text = word(game, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(game, frame.at(0x4u), methods_08CCD990);
    if (header == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, header);
}

GT_FUNCTION(0x089F7860u, mFaceColorInterpolator_the_class, Word, (Game &game)) {
    return g_m_face_color_interpolator_class;
}

GT_FUNCTION(0x089F786Cu, mFaceColorInterpolator_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_face_color_interpolator_class = result;
    return result;
}

GT_FUNCTION(0x089F7890u, mFaceColorInterpolator_forget_class, Word, (Game &game)) {
    g_m_face_color_interpolator_class = 0u;
    return ((data_face_color_interpolator_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089F789Cu, mFaceColorInterpolator_holder_class, Word, (Game &game)) {
    return mFaceColorInterpolator_the_class(game);
}

// func_08B11A70 with other constants:
GT_FUNCTION(0x089F78A4u, mFaceColorInterpolator_release_references, Word, (Game &game, Ptr<mFaceColorInterpolator> self)) {
    GT_FRAME(0x10u);
    const u32 result = mActor_release_references(game, pointer_cast<Object_08A105B8>(self));
    self->answer = 0u;
    return result;
}

GT_FUNCTION(0x089F78CCu, mFaceColorInterpolator_call_member, Word, (Game &game, Ptr<mFaceColorInterpolator> self, Ptr<Object_089F78CC_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089F78CC_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089F78CC_slot> slot = object->slot_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089F7908u, Class_08CCFC90_call_member_pointer, Word, (Game &game, Ptr<Object_089F7908> self, Ptr<Object_089F7908_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089F7908_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089F7908_slot> slot = object->slot_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089F7944u, mFaceColorInterpolator_enlist_class, Word, (Game &game, u32 initialise, u32 priority)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08C0C368_2, local_0, 0u);
    GT_LOCAL(Object_08C0C368_2, local_8, 8u);
    GT_LOCAL(Object_08C0C330_2, local_10, 0x10u);
    GT_LOCAL(Object_08C0C330_2, local_18, 0x18u);
    GT_LOCAL(Object_08C0C330_2, local_20, 0x20u);
    if (initialise != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    ClassRecord_enlist(game, &g_face_color_interpolator_class_record, text_08CA84B4, 0xB8u, 0x089F786Cu, 0x089F9164u, 0x089F7890u);
    func_0897D534(game, &g_08CF5A8C, text_08CA84B4, 0x089F8B0Cu, 0x089F8AC8u);
    u32 first = method_08C8DA88[0u];
    u32 second = g_08C8DA8C;
    local_20.f0 = first;
    local_20.f4 = second;
    func_08C0C330(game, &g_08CF5AF8, text_08CA84CC, &local_20);
    first = method_08C8DA80[0u];
    second = g_08C8DA84;
    local_18.f0 = first;
    local_18.f4 = second;
    func_08C0C330(game, &g_08CF5AE8, text_08CA84D8, &local_18);
    first = method_08C8DA78[0u];
    second = g_08C8DA7C;
    local_10.f0 = first;
    local_10.f4 = second;
    func_08C0C330(game, &g_08CF5AD8, text_08CA84E4, &local_10);
    func_0897D534(game, &g_08CF5A7C, text_08CA84EC, 0x089F8A68u, 0x089F8A24u);
    first = method_08C8DA70[0u];
    second = g_08C8DA74;
    local_8.f0 = first;
    local_8.f4 = second;
    func_08C0C368(game, &g_08CF5AC8, text_08CA84CC, &local_8);
    first = method_08C8DA68[0u];
    second = g_08C8DA6C;
    local_0.f0 = first;
    local_0.f4 = second;
    return func_08C0C368(game, &g_08CF5AB8, text_08CA84D8, &local_0);
}

GT_FUNCTION(0x089F7B14u, mFaceColorInterpolator_set_style_and_load_value, Void, (Game &game, Ptr<mFaceColorInterpolator> self, u32 style)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_089E8408_current, local_8, 8u);
    mActor_set_style(game, pointer_cast<Object_08A0FEC8>(self), style);
    func_08A5D438(game, &local_4);
    const Ptr<Object_089F7B14_object> object = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
    const Ptr<Object_089F7B14_table> table = object->method_table;
    const Ptr<Object_08808D54> made = call_pointer(game, table->make_method, {object}).v0;
    func_08A76724(game, &local_8, self + 0x78u);
    evaluate_path_in_scope_chain(game, &local_0, made, &local_4, address_of(local_8));
    gt_core_holder_destroy(game, &local_0);
    destroy_symbol_vector(game, &local_8.f0[0]);
    const Ptr<Object_089F7B14_result> result = local_4;
    if (result != 0u) {
        const Ptr<Object_089F7B14_resultTable> resultTable = result->f0;
        self->answer = call_pointer(game, resultTable->answer_method, {result}).v0;
    }
    gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x089F7D1Cu, mFaceColorInterpolator_getStartValue, Word, (Game &game, Ptr<Object_089F7D1C> owner, u32 index)) {
    return owner->fA8 + index * 64u + 0x20u;
}

GT_FUNCTION(0x089F7D30u, mFaceColorInterpolator_getEndValue, Word, (Game &game, Ptr<Object_089F7D30> self, u32 index)) {
    return self->fA8 + index * 64u + 0x30u;
}

GT_FUNCTION(0x089F7E5Cu, mFaceColorInterpolator_holder_from, Void, (Game &game, Ptr<Object_089F7E5C> out, u32 source)) {
    func_089D8A60(game, out, &g_empty_holder);  // a holder that holds nothing
    mFaceColorInterpolator_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089F7E9Cu, mFaceColorInterpolator_holder_from_2, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_089D8A60(game, object, &g_empty_holder);
    }
    return mFaceColorInterpolator_take_or_empty(game, object, argument_value);
}

GT_FUNCTION(0x089F7EDCu, func_089F7EDC, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A70(game, target, source);
}

GT_FUNCTION(0x089F7EE4u, func_089F7EE4, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A70(game, target, source);
}

GT_FUNCTION(0x089F7EECu, func_089F7EEC, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A60(game, target, source);
}

GT_FUNCTION(0x089F7EF4u, func_089F7EF4, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A60(game, target, source);
}

// mFaceColorInterpolator_apply_blended_colors(self): blends the keyframes of an animation. self[0xB4] == 0 returns 0; get_eased_part_fraction(self, sp) == 0 (the blend factor t is the float at sp[0])
// returns 0. The object at sp + 4 is filled by the slot 0x38 of self[0xB4]'s vtable (slot(sp + 4, self[0xB4], query_first_unflagged_object(self)));
// first = get_record_third_quarter(self), second = get_record_fourth_quarter(self).
// With func_089FA8A0(first) == 1 and func_089FA8A0(second) == 1 (a single track): resize_entries(sp + 4, 1), (1 - t) * P + t * Q for the four floats of
// func_089F9B54(first, 0) = P and func_089F9B54(second, 0) = Q go to sp[0x20..0x2C], sp[0x30] = -1 and by the mode self[0x7C] (== 1: add into /
// 2: multiply into / 0: copy to) func_089F9B34(sp + 4, 0). Otherwise (func_089FA8A0(sp + 4) == 4 skips the resize_entries(sp + 4, 4)) the same for each of
// the four tracks i = 0..3 with (1 - t) * P_i + Q_i (Q is not scaled by t there, as the original does).
// The vtable slot 0x3C of self[0xB4] is then called with (self[0xB4], query_first_unflagged_object(self), sp + 4) and destroy_range_and_free(sp + 4) ends it.
GT_FUNCTION(0x089F7F64u, mFaceColorInterpolator_apply_blended_colors, Void, (Game &game, Ptr<mFaceColorInterpolator> self)) {
    GT_FRAME(0x70u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const Ptr<Object_089F7F64_answer> answer = self->answer;
    if (answer == 0u) return;
    if (get_eased_part_fraction(game, pointer_cast<Object_089D83F4>(self), at(0u)) == 0u) return;
    Ptr<Object_089F7F64_answer> animation = self->answer;
    const Ptr<Object_089F9B34> output = at(4u);
    {
        const u32 slot = animation->slot_source->f38;
        const u32 arg = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
        call_address(game, slot, {output, animation, arg});
    }
    const u32 first = get_record_third_quarter(game, self);
    const u32 second = get_record_fourth_quarter(game, self);
    const u32 first_tracks = func_089FA8A0(game, first);
    // destination op= sp[0x20..0x2C]: add (mode 1) or multiply (mode 2) the four floats of destination.
    const auto combine = [&](u32 destination, bool add) {
        for (u32 offset = 0u; offset != 0x10u; offset += 4u) {
            const float value = float_at(game, destination + offset);
            const float operand = float_at(game, at(0x20u + offset));
            put_float(game, destination + offset, add ? value + operand : hot::psp_mul(value, operand));
        }
    };
    bool single = false;
    u32 second_tracks = 0u;
    if (first_tracks == 1u) {
        second_tracks = func_089FA8A0(game, second);
        single = (second_tracks == first_tracks);
    }
    if (single) {
        resize_entries(game, output, 1u);
        const Ptr<Vector4> p = func_089F9B54(game, first, 0u);
        const float keep = 1.0f - float_at(game, at(0u));
        const float p_w = p->w, p_x = p->x, p_z = p->z, p_y = p->y;
        const float kept_w = hot::psp_mul(keep, p_w);
        const float kept_x = hot::psp_mul(keep, p_x);
        const float kept_y = hot::psp_mul(keep, p_y);
        const Ptr<Vector4> q = func_089F9B54(game, second, 0u);
        const float kept_z = hot::psp_mul(keep, p_z);
        const float q_w = q->w, q_x = q->x, q_y = q->y, q_z = q->z;
        const float t = float_at(game, at(0u));
        const u32 mode = self->mode;
        const float w = kept_w + hot::psp_mul(t, q_w);
        const float x = kept_x + hot::psp_mul(t, q_x);
        const float y = kept_y + hot::psp_mul(t, q_y);
        const float z = kept_z + hot::psp_mul(t, q_z);
        put_float(game, at(0x2Cu), w);
        put_float(game, at(0x20u), x);
        put_float(game, at(0x24u), y);
        put_float(game, at(0x28u), z);
        put(game, at(0x30u), 0xFFFFFFFFu);
        if (mode == second_tracks) {
            combine(func_089F9B34(game, output, 0u), true);
        } else if (mode == 2u) {
            combine(func_089F9B34(game, output, 0u), false);
        } else if (mode == 0u) {
            const Ptr<Object_089F7F64_r> destination = func_089F9B34(game, output, 0u);
            if (destination != at(0x20u)) {
                Vector4_assign(game, destination, at(0x20u));
                destination->f10 = word(game, at(0x30u));
            }
        }
    } else {
        const u32 output_tracks = func_089FA8A0(game, pointer_cast<Object_089FA8A0>(output));
        if (output_tracks != 4u) (void)resize_entries(game, output, 4u);
        const u32 blended = at(0x20u);
        for (u32 track = 0u; track != 4u; ++track) {
            const Ptr<Vector4> p = func_089F9B54(game, first, track);
            const float keep = 1.0f - float_at(game, at(0u));
            const float p_w = p->w, p_x = p->x, p_z = p->z, p_y = p->y;
            const float kept_w = hot::psp_mul(keep, p_w);
            const float kept_x = hot::psp_mul(keep, p_x);
            const float kept_y = hot::psp_mul(keep, p_y);
            const Ptr<Vector4> q = func_089F9B54(game, second, track);
            const float kept_z = hot::psp_mul(keep, p_z);
            const float q_w = q->w, q_x = q->x, q_y = q->y, q_z = q->z;
            const float x = kept_x + q_x;
            const float y = kept_y + q_y;
            const float z = kept_z + q_z;
            const float w = kept_w + q_w;
            const u32 mode = self->mode;
            put_float(game, at(0x20u), x);
            put_float(game, at(0x24u), y);
            put_float(game, at(0x28u), z);
            put_float(game, at(0x2Cu), w);
            put(game, at(0x30u), 0xFFFFFFFFu);
            if (mode == 1u) {
                combine(func_089F9B34(game, output, track), true);
            } else if (mode == 2u) {
                combine(func_089F9B34(game, output, track), false);
            } else if (mode == 0u) {
                const Ptr<Object_089F7F64_r_v2> destination = func_089F9B34(game, output, track);
                if (destination != blended) {
                    Vector4_assign(game, destination, blended);
                    destination->f10 = word(game, at(0x30u));
                }
            }
        }
    }
    animation = self->answer;
    {
        const u32 slot = animation->slot_source->f3C;
        const u32 arg = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
        call_address(game, slot, {animation, arg, output});
    }
    destroy_range_and_free(game, output);
}

} // namespace gt::game
