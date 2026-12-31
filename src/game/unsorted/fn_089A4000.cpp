// Functions from 089A4000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// mRootWindow_initialize_root_window(this): mNode_run_initialize_event, build_default_focus_list, then the shared object of get_shared_instance gets this's
// name +0x12C (start_named_playback_2).
GT_FUNCTION(0x089A40F4u, mRootWindow_initialize_root_window, Void, (Game &game, Ptr<Object_08968668> self, u32 a1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mNode_run_initialize_event(game, self, a1);
    (void)build_default_focus_list(game, self);
    (void)get_shared_instance(game, address_of(local_0));
    const Ptr<Object_08A34F44> shared = local_0;
    if (shared == 0u) (void)gt_core_null_object_check(game);
    (void)start_named_playback_2(game, shared, self->playback_name);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x089A415Cu, MRootWindow_buildDefaultList, Word, (Game &game, u32, Ptr<Object_0880B184_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mRootWindow_holder_from(game, address_of(local_0), source);
    const Ptr<Object_08968668> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    build_default_focus_list(game, object);
    return gt_core_holder_destroy(game, &local_0);
}

// Registers the root window's script handlers and static label entries, returning the last registration call's result.
// Takes the root window object.
GT_FUNCTION(0x089A4648u, mRootWindow_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0xA0u);
    Game &context_game = game;
    SavedAndReloaded saved(context_game.rt, context_game.ctx, frame,
                           {{31, 0x9Cu}, {18, 0x98u}, {16, 0x90u}, {17, 0x94u}});
    const Ptr<Object_0880FA20_table> vtable = object->method_table;
    const u32 handler = vtable->registration_method;
    const u32 slot = frame.at(4u);
    String_from_text(game, slot, text_08CA4D28, frame.at(1u));
    (void)call_pointer(game, handler, {object, slot});
    const u32 built = word(game, frame.at(4u));
    const u32 representation = built - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, built - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, representation);
    }
    const Ptr<Object_08808D54> handle = mSBox_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x089A5D40u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x089A361Cu);
    register_native_method(game, object, text_08CA4DFC, 0x089A358Cu);
    register_native_method(game, object, text_08CA4E08, 0x089A3F54u);
    register_attribute(game, object, text_08CA4E1C, 0x089A3F54u, 0x089A358Cu);
    {
        const u32 first = method_08C8C6A0[0u];
        const u32 second = g_08C8C6A4;
        const u32 third = method_08C8C698[0u];
        const u32 fourth = g_08C8C69C;
        put(game, frame.at(0x80u), first);
        put(game, frame.at(0x84u), second);
        put(game, frame.at(0x78u), third);
        put(game, frame.at(0x7Cu), fourth);
        func_08BF5E10(game, object, text_08CA4CCC, frame.at(0x80u), frame.at(0x78u));
    }
    {
        const u32 first = method_08C8C690[0u];
        const u32 second = g_08C8C694;
        const u32 third = method_08C8C688[0u];
        const u32 fourth = g_08C8C68C;
        put(game, frame.at(0x70u), first);
        put(game, frame.at(0x74u), second);
        put(game, frame.at(0x68u), third);
        put(game, frame.at(0x6Cu), fourth);
        func_08BF6108(game, object, text_08CA4C28, frame.at(0x70u), frame.at(0x68u));
    }
    {
        const u32 first = method_08C8C680[0u];
        const u32 second = g_08C8C684;
        const u32 third = method_08C8C678[0u];
        const u32 fourth = g_08C8C67C;
        put(game, frame.at(0x60u), first);
        put(game, frame.at(0x64u), second);
        put(game, frame.at(0x58u), third);
        put(game, frame.at(0x5Cu), fourth);
        func_08BF5E10(game, object, text_08CA4C74, frame.at(0x60u), frame.at(0x58u));
    }
    {
        const u32 first = method_08C8C670[0u];
        const u32 second = g_08C8C674;
        const u32 third = method_08C8C668[0u];
        const u32 fourth = g_08C8C66C;
        put(game, frame.at(0x50u), first);
        put(game, frame.at(0x54u), second);
        put(game, frame.at(0x48u), third);
        put(game, frame.at(0x4Cu), fourth);
        func_08BF5E10(game, object, text_08CA4C8C, frame.at(0x50u), frame.at(0x48u));
    }
    {
        const u32 first = method_08C8C660[0u];
        const u32 second = g_08C8C664;
        const u32 third = method_08C8C658[0u];
        const u32 fourth = g_08C8C65C;
        put(game, frame.at(0x40u), first);
        put(game, frame.at(0x44u), second);
        put(game, frame.at(0x38u), third);
        put(game, frame.at(0x3Cu), fourth);
        func_08BF5E10(game, object, text_08CA4CA0, frame.at(0x40u), frame.at(0x38u));
    }
    {
        const u32 first = method_08C8C650[0u];
        const u32 second = g_08C8C654;
        const u32 third = method_08C8C648[0u];
        const u32 fourth = g_08C8C64C;
        put(game, frame.at(0x30u), first);
        put(game, frame.at(0x34u), second);
        put(game, frame.at(0x28u), third);
        put(game, frame.at(0x2Cu), fourth);
        func_08BF5E10(game, object, text_08CA4CB4, frame.at(0x30u), frame.at(0x28u));
    }
    {
        const u32 first = method_08C8C640[0u];
        const u32 second = g_08C8C644;
        const u32 third = method_08C8C638[0u];
        const u32 fourth = g_08C8C63C;
        put(game, frame.at(0x20u), first);
        put(game, frame.at(0x24u), second);
        put(game, frame.at(0x18u), third);
        put(game, frame.at(0x1Cu), fourth);
        func_08BF5F8C(game, object, text_08CA4C38, frame.at(0x20u), frame.at(0x18u));
    }
    {
        const u32 first = method_08C8C630[0u];
        const u32 second = g_08C8C634;
        const u32 third = method_08C8C628[0u];
        const u32 fourth = g_08C8C62C;
        put(game, frame.at(0x10u), first);
        put(game, frame.at(0x14u), second);
        put(game, frame.at(0x08u), third);
        put(game, frame.at(0x0Cu), fourth);
        func_08BF5E10(game, object, text_08CA4CE0, frame.at(0x10u), frame.at(0x08u));
    }
    register_native_method(game, object, text_08CA4E2C, 0x089A3F54u);
    register_native_method(game, object, text_08CA4E3C, 0x089A358Cu);
    register_native_method(game, object, text_08CA4E4C, 0x089A415Cu);
    register_native_method(game, object, text_08CA4E60, 0x089A2B94u);
    register_native_method(game, object, text_08CA4E68, 0x089A2B9Cu);
    register_native_method(game, object, text_08CA4E70, 0x089A2BA4u);
    register_native_method(game, object, text_08CA4E7C, 0x089A3FECu);
    register_native_method(game, object, text_08CA4E88, 0x089A4D6Cu);
    register_method(game, object, text_08CA4E98, 0u, 0x089A324Cu);
    register_native_method(game, object, text_08CA4EB0, 0x089A53B0u);
    register_native_method(game, object, text_08CA4EC8, 0x089A43E8u);
    return register_native_method(game, object, text_08CA4ED8, 0x089A44F0u);
}

GT_FUNCTION(0x089A4C08u, func_089A4C08, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_root_window_map_root;
    StringTree_erase_subtree(game, &g_root_window_property_map, argument_value);
}

GT_FUNCTION(0x089A4C58u, func_089A4C58, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_root_window_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089A4C9Cu, func_089A4C9C, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_root_window_property_map(game);
    }
    func_089A4AE4(game, object);
}

GT_FUNCTION(0x089A4D6Cu, MRootWindow_resetToolTip, Word, (Game &game, u32, Ptr<Object_0880B184_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mRootWindow_holder_from(game, address_of(local_0), source);
    const Ptr<Object_08968668> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    update_tooltip_label(game, object);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x089A5360u, load_localized_resource_once, Void, (Game &game, Ptr<Object_08968668> self)) {
    GT_FRAME(0x10u);
    const u32 answer = word(game, self + 0x138u) & 1u;
    if (answer == 0u) {
        clear_tree_2(game, self);
        reset_held_handle(game, self);
        load_localized_resource(game, self);
        const u32 answer_2 = word(game, self + 0x138u) | 1u;
        put(game, self + 0x138u, answer_2);
    }
}

// --- 0x089A53B0: MRootWindow::setPreloadAfterRealized (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x089A53B0u, MRootWindow_setPreloadAfterRealized, Word, (Game &game, u32, Ptr<Object_0880B184_2> source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mRootWindow_holder_from(game, address_of(holder), source);
                                    const Ptr<Object_08968668> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    load_localized_resource_once(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// mRootWindow_reset_tree_and_focus(this): mComposite_reset_tree_and_values, reset_held_handle unless bits 0/2 of +0x138, clear_tree_2,
// set_focused_widget(this, 0), then clears +0x14C.
GT_FUNCTION(0x089A53FCu, mRootWindow_reset_tree_and_focus, Void, (Game &game, Ptr<Object_08968668> self, u32 a1)) {
    {
        GT_FRAME(0x10u);
        (void)mComposite_reset_tree_and_values(game, pointer_cast<Object_08A02244>(self), a1);
        if ((word(game, self + 0x138u) & 5u) == 0u) (void)reset_held_handle(game, self);
        (void)clear_tree_2(game, self);
        set_focused_widget(game, self, 0u);
    }
    self->f14C = 0u;
}

// mRootWindow_reload_and_clear_tree(this): mComposite_set_owner_and_reload_object, clear_tree_2, load_localized_resource unless bits 0/2 of +0x138, then
// clears bit 9 there.
GT_FUNCTION(0x089A5450u, mRootWindow_reload_and_clear_tree, Void, (Game &game, Ptr<Object_08968668> self, u32 a1)) {
    {
        GT_FRAME(0x10u);
        (void)mComposite_set_owner_and_reload_object(game, pointer_cast<Object_08A02110>(self), a1);
        (void)clear_tree_2(game, self);
        if ((word(game, self + 0x138u) & 5u) == 0u) (void)load_localized_resource(game, self);
    }
    const u32 value = word(game, self + 0x138u) & ~0x200u;
    put(game, self + 0x138u, value);
}

// mRootWindow_reload_name_and_resource(this): refresh — mNode_set_low_flags_to_one, the name +0x130 = func_08A7BDB0's text (assign_chars),
// clear_tree_3 and clear_tree_2; then load_localized_resource when +0x138 & 5 is 1.
GT_FUNCTION(0x089A57D0u, mRootWindow_reload_name_and_resource, Void, (Game &game, Ptr<Object_08968668> self)) {
    {
        GT_FRAME(0x10u);
        (void)mNode_set_low_flags_to_one(game, pointer_cast<mNode>(self));
        const Ptr<u8> text = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(self));
        const u32 length = gt_libc_strlen(game, text);
        (void)assign_chars(game, self + 304u, text, length);
        (void)clear_tree_3(game, self);
        (void)clear_tree_2(game, self);
    }
    const u32 answer = word(game, self + 312u) & 5u;
    if (answer == 1u) load_localized_resource(game, self);
}

GT_FUNCTION(0x089A5CF0u, mRootWindow_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08968668> object = allocate_memory(game, 0x190u, 0x4u);
    mRootWindow_construct(game, object);
    put(game, frame.at(0u), object);
    func_089A274C(game, out, frame.at(0u));
}

GT_FUNCTION(0x089A5D40u, mRootWindow_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mRootWindow_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089A5D80u, mRootWindow_new_object_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<Object_08968668> object = allocate_memory(game, 0x190u, 4u);
    mRootWindow_construct(game, object);
    put(game, block, object);
    return func_089A274C(game, out, block);
}

GT_FUNCTION(0x089A6920u, mRootTransition_the_class, Word, (Game &game)) {
    return g_root_transition_class;
}

GT_FUNCTION(0x089A692Cu, mRootTransition_holder_class, Word, (Game &game)) {
    return mRootTransition_the_class(game);
}

GT_FUNCTION(0x089A6934u, mRootTransition_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_root_transition_class = result;
    return result;
}

GT_FUNCTION(0x089A6958u, mRootTransition_forget_class, Word, (Game &game)) {
    g_root_transition_class = 0u;
    return ((data_root_transition_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089A6964u, MRootTransition_start, Void, (Game &)) {
}

GT_FUNCTION(0x089A696Cu, mRootTransition_get_on_page_out_start, Word, (Game &, u32 self)) {
    return self + 40u;
}

GT_FUNCTION(0x089A6974u, mRootTransition_get_on_page_out_end, Word, (Game &, u32 self)) {
    return self + 44u;
}

GT_FUNCTION(0x089A697Cu, mRootTransition_get_on_page_in_start, Word, (Game &, u32 self)) {
    return self + 48u;
}

GT_FUNCTION(0x089A6984u, mRootTransition_get_on_page_in_end, Word, (Game &, u32 self)) {
    return self + 52u;
}

// assign_held_reference_2 with other constants:
GT_FUNCTION(0x089A6A34u, mRootTransition_set_on_page_in_end, Word, (Game &game, u32 owner, Ptr<Object_089A6A34_1> object)) {
    const u32 member = owner + 0x34u;
    if (member == object) return member;
    return gt_core_holder_reset(game, member, object->f0);
}

GT_FUNCTION(0x089A6A50u, func_089A6A50, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x089A6A58u, func_089A6A58, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x089A6A60u, func_089A6A60, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x089A6A68u, func_089A6A68, Void, (Game &game, u32 target, u32 source)) {
    Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x089A6A70u, func_089A6A70, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x089A6A7Cu, func_089A6A7C, Void, (Game &game, Ptr<u32> first)) {
    (void)first;
    Holder_copy(game, first, &g_empty_holder);
}

GT_FUNCTION(0x089A6A88u, mRootTransition_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_089A6A88_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mRootTransition_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x089A6B34u, mRootTransition_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mRootTransition_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089A6B74u, mRootTransition_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 name)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mRootTransition_take_or_empty(game, self, name);
}

// 0x089A6C20 (a0 = an object, a1 = a new value): under the lock 0x08CF4994, hands the value to the holder at a0 + 0x14
// (0x089A32B4 with the value staged on the frame), releases the replaced holder and the staged temporary, sets 0x64 at the
// new holder's +0x134 and unlocks (0x08B3457C).
GT_FUNCTION(0x089A6C20u, set_root_transition_held_value, Void, (Game &game, Ptr<mRootTransition> self, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    gt_libc_page_heap_heap_lock(game, data_root_transition_lock);
    local_0 = value;
    GT_LOCAL(u32, staged, 4u);
    func_089A32B4(game, address_of(staged), address_of(local_0));
    if (self + 0x14u != address_of(staged)) gt_core_holder_reset(game, self + 0x14u, staged);
    gt_core_holder_destroy(game, &staged);
    const Ptr<Object_089A717C_result> holder = self->root_window;
    if (holder != 0u) holder->held_value = 0x64u;
    gt_libc_page_heap_heap_unlock(game, data_root_transition_lock);
}

// 0x089A6CBC (a0 = object, source = pointer stored on the frame): 0x08A76ACC constructor, the 0x08CBAF98 vtable, the
// 0x089A32B4 block at +0x14 that reads the frame slot, then 0x08A0FD28 twice and 0x08A76AAC four times with the
// 0x08CF6ED8 table; +0x18 and +0x38 are 3, +0x1C is 2.
GT_FUNCTION(0x089A6CBCu, mRootTransition_construct_2, Word, (Game &game, Ptr<mRootTransition> self, u32 source)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mRootTransition;
    put(game, frame.at(0u), source);
    func_089A32B4(game, self + 0x14u, frame.at(0u));
    self->second_state = 2u;
    self->first_state = 3u;
    func_08A0FD28(game, self + 0x20u, &g_empty_holder);
    func_08A0FD28(game, self + 0x24u, &g_empty_holder);
    Holder_copy_2(game, self + 0x28u, &g_empty_holder);
    Holder_copy_2(game, self + 0x2Cu, &g_empty_holder);
    Holder_copy_2(game, self + 0x30u, &g_empty_holder);
    const u32 result = Holder_copy_2(game, self + 0x34u, &g_empty_holder);
    self->current_state = 3u;
    return result;
}

// 0x089A6D70 (a0 = an object, a1 = an argument; nothing): the constructor: 0x08A76ACC on the object, vtable
// 0x08CBAF98 at +0, 0x089A32B4(+0x14, &a1), 3 at +0x18 and 2 at +0x1C, 0x08A0FD28 at +0x20 and +0x24, 0x08A76AAC at
// +0x28, +0x2C, +0x30 and +0x34 (all with the tag 0x08CF6ED8) and 3 at +0x38.
GT_FUNCTION(0x089A6D70u, mRootTransition_construct, Void, (Game &game, Ptr<mRootTransition> self, u32 argument1)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mRootTransition;
    put(game, frame.at(0u), argument1);
    func_089A32B4(game, self + 0x14u, frame.at(0u));
    self->first_state = 3u;
    self->second_state = 2u;
    func_08A0FD28(game, self + 0x20u, &g_empty_holder);
    func_08A0FD28(game, self + 0x24u, &g_empty_holder);
    Holder_copy_2(game, self + 0x28u, &g_empty_holder);
    Holder_copy_2(game, self + 0x2Cu, &g_empty_holder);
    Holder_copy_2(game, self + 0x30u, &g_empty_holder);
    Holder_copy_2(game, self + 0x34u, &g_empty_holder);
    self->current_state = 3u;
}

// set_held_from_window_holder(_, holder, n, x): for n > 0, the held object (mRootTransition_holder_from) takes mRootWindow_holder_from(x)
// (set_root_transition_held_value).
GT_FUNCTION(0x089A6E24u, set_held_from_window_holder, Void, (Game &game, u32, u32 holder, u32 n, Ptr<Object_0880B184_2> x)) {
    if (static_cast<s32>(n) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)mRootWindow_holder_from(game, address_of(local_4), x);
    (void)mRootTransition_holder_from(game, &local_0, holder);
    const Ptr<mRootTransition> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)set_root_transition_held_value(game, object, local_4);
    (void)gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x089A6FCCu, mRootTransition_get_page_out, Word, (Game &game, u32 self, Ptr<mRootTransition> source)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, data_root_transition_lock);
    func_08A0FD38(game, self, source + 0x20u);
    gt_libc_page_heap_heap_unlock(game, data_root_transition_lock);
    return self;
}

GT_FUNCTION(0x089A7024u, mRootTransition_get_page_in, Word, (Game &game, u32 self, Ptr<mRootTransition> source)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, data_root_transition_lock);
    func_08A0FD38(game, self, source + 0x24u);
    gt_libc_page_heap_heap_unlock(game, data_root_transition_lock);
    return self;
}

GT_FUNCTION(0x089A707Cu, mRootTransition_set_page_in, Word, (Game &game, u32 destination, Ptr<Object_089A707C_1> source)) {
    u32 target = destination + 0x24u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, data_root_transition_lock);
        if (target != source) gt_core_holder_reset(game, target, source->f0);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, data_root_transition_lock));
}

// mRootTransition_root_window(this) -> the word at +0x14, read under the lock at 0x08CF4994.
GT_FUNCTION(0x089A717Cu, mRootTransition_root_window, Word, (Game &game, Ptr<mRootTransition> self)) {
    constexpr u32 kOwnerLock = data_root_transition_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kOwnerLock);
    const Ptr<Object_089A717C_result> value = self->root_window;
    (void)gt_libc_page_heap_heap_unlock(game, kOwnerLock);
    return value;
}

// relink_held_object_to_owner(this, b): relink_to_owner(b, mRootTransition_root_window(this)) when there is an owner and this's
// state (+0x38) isn't 3.
GT_FUNCTION(0x089A73B8u, relink_held_object_to_owner, Void, (Game &game, Ptr<mRootTransition> self, Ptr<Object_08809BB0_1> b)) {
    u32 owner;
    {
        GT_FRAME(0x10u);
        owner = mRootTransition_root_window(game, self);
    }
    if (owner != 0u && self->current_state != 3u) relink_to_owner(game, b, owner);
}

GT_FUNCTION(0x089A758Cu, mRootTransition_set_page_out, Word, (Game &game, u32 destination, Ptr<Object_089A758C_1> source)) {
    u32 target = destination + 0x20u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, data_root_transition_lock);
        if (target != source) gt_core_holder_reset(game, target, source->f0);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, data_root_transition_lock));
}

// mRootTransition_new_object_for_2(this, x): a new 60-byte object (allocate_memory(60, 4)) constructed by mRootTransition_construct(object, x), handed in
// a local holder to Holder_copy(this, &holder).
GT_FUNCTION(0x089A7644u, mRootTransition_new_object_for_2, Void, (Game &game, Ptr<u32> self, u32 x)) {
    GT_FRAME(0x20u);
    const Ptr<mRootTransition> object = allocate_memory(game, 60u, 4u);
    (void)mRootTransition_construct(game, object, x);
    put(game, frame.at(0u), object);
    (void)Holder_copy(game, self, frame.at(0u));
}

// assign_new_calendar_object with other constants:
GT_FUNCTION(0x089A79F4u, assign_new_transition_object, Void, (Game &game, u32 self)) {
    std::initializer_list<u32> arguments = {0u};
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    u32 list[8] = {address_of(local_0)};
    unsigned count = 1;
    for (const u32 argument : arguments) list[count++] = argument;
    switch (count) {
    case 2: (void)mRootTransition_new_object_for_2(game, list[0], list[1]); break;
    case 3: (void)mRootTransition_new_object_for_2(game, list[0], list[1]); break;
    case 4: (void)mRootTransition_new_object_for_2(game, list[0], list[1]); break;
    default: (void)mRootTransition_new_object_for_2(game, list[0], list[1]); break;
    }
    if (self != address_of(local_0)) (void)gt_core_holder_reset(game, self, local_0);
    (void)gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
