// Functions from 08A10000 on, in address order.
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/transforms.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A10144u, func_08A10144, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_mactor_map_root;
    StringTree_erase_subtree(game, &g_mactor_property_map, argument_value);
}

GT_FUNCTION(0x08A10194u, func_08A10194, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_mactor_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

// Call, then tail call with the result (12 instructions): r = first(a0, ...) (no argument set here); then second(r.v0) as a tail call. v0 / v1 / f0 are
// first's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08A101D8u, register_property_map_names, Void, (Game &game)) {
    Ptr<Object_0896BF44> result = 0u;
    {
        GT_FRAME(0x10u);
        result = get_mactor_property_map(game);
    }
    register_two_name_lists(game, result);
}

// mActor_destroy_2(this): destructor — two vtables, +0x74 released (gt_core_object_release_weak), the members
// +0x70..+0x64 released, then mNode_destroy_2(this).
GT_FUNCTION(0x08A101F8u, mActor_destroy_2, Word, (Game &game, Ptr<mActor> self)) {
    const u32 object = word(game, self + 0x74u);
    self->method_table = methods_of_mActor;
    self->second_method_table = methods_08CB92DC;
    {
        GT_FRAME(0x10u);
        if (object != 0u) (void)gt_core_object_release_weak(game, object);
        for (const u32 member : {0x70u, 0x6Cu, 0x68u, 0x64u}) gt_core_holder_destroy(game, self + member);
    }
    return mNode_destroy_2(game, pointer_cast<mNode>(self));
}

// mActor_next_actor(holder *out): out = Holder_copy_2 of the +0x54 member of the object mActor_holder_from_2 gives.
GT_FUNCTION(0x08A10358u, mActor_next_actor, Void, (Game &game, u32 out, Ptr<Object_08969500_3> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)mActor_holder_from_2(game, address_of(local_0), source);
    const Ptr<Object_08A10358_object> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    local_4 = object->next_actor;
    (void)Holder_copy_2(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
    (void)gt_core_holder_destroy(game, &local_8);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A106C0u, mActor_set_on_effect_start, Word, (Game &game, u32 owner, Ptr<Object_08A106C0_1> source)) {
    u32 target = owner + 0x64u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, &g_m_actor_effect_mutex);
        if (target != source) gt_core_holder_reset(game, target, source->on_effect_start);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_m_actor_effect_mutex));
}

// mActor_set_on_effect_end(this, value*): the smart pointer at +0x68 = *value, under kLock61B0.
GT_FUNCTION(0x08A10718u, mActor_set_on_effect_end, Word, (Game &game, u32 owner, Ptr<Object_08A10718_1> value)) {
    constexpr u32 kLock61B0 = &g_m_actor_effect_mutex;
    const u32 member = owner + 0x68u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, kLock61B0);
        if (member != value) gt_core_holder_reset(game, member, value->on_effect_end);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kLock61B0));
}

GT_FUNCTION(0x08A10770u, mActor_set_rt_effect_start, Word, (Game &game, u32 owner, Ptr<Object_08A10770_1> source)) {
    u32 target = owner + 0x6Cu;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, &g_m_actor_effect_mutex);
        if (target != source) gt_core_holder_reset(game, target, source->rt_effect_start);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_m_actor_effect_mutex));
}

GT_FUNCTION(0x08A107C8u, mActor_set_rt_effect_end, Word, (Game &game, u32 owner, Ptr<Object_08A107C8_1> source)) {
    u32 target = owner + 0x70u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, &g_m_actor_effect_mutex);
        if (target != source) gt_core_holder_reset(game, target, source->rt_effect_end);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_m_actor_effect_mutex));
}

GT_FUNCTION(0x08A1170Cu, mActivateEvent_the_class, Word, (Game &game)) {
    return g_m_activate_event_class;
}

GT_FUNCTION(0x08A11718u, mActivateEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_activate_event_class = result;
    return result;
}

GT_FUNCTION(0x08A1173Cu, mActivateEvent_forget_class, Word, (Game &game)) {
    g_m_activate_event_class = 0u;
    return ((data_activate_event_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A11748u, mActivateEvent_holder_class, Word, (Game &game)) {
    return mActivateEvent_the_class(game);
}

GT_FUNCTION(0x08A11750u, mActivateEvent_construct_2, Word, (Game &game, Ptr<mActivateEvent> self, u32 x, u32 value)) {
    GT_FRAME(0x10u);
    mWidgetEvent_construct(game, pointer_cast<Object_08965984>(self), x, value);
    self->method_table = methods_of_mActivateEvent;
    return methods_of_mActivateEvent;
}

GT_FUNCTION(0x08A11780u, mActivateEvent_construct, Void, (Game &game, Ptr<mActivateEvent> self, u32 x, u32 value)) {
    GT_FRAME(0x10u);
    mWidgetEvent_construct(game, pointer_cast<Object_08965984>(self), x, value);
    self->method_table = methods_of_mActivateEvent;
}

GT_FUNCTION(0x08A117B0u, mActivateEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_activate_event_class_record, text_08CA986C, 0x24u, 0x08A11718u, 0x08A11DFCu, 0x08A1173Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A1180Cu, mActivateEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A1180C_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mActivateEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A11878u, mActivateEvent_take_or_empty, Void, (Game &game, u32 out, Ptr<Object_08A11878_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = mActivateEvent_holder_class(game);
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

// mActivateEvent_dispatch_to_node(this, a, node) -> node's virtual +0x1F0(a, this) for a plain node (mWidget_get_insensitive), else its
// virtual +0x1F4(a, this) — whose failure is reported to the shared object (func_08A34DA8 with 0x08CA98D0).
GT_FUNCTION(0x08A11924u, mActivateEvent_dispatch_to_node, Word, (Game &game, Ptr<mActivateEvent> self, u32 a, Ptr<Object_08808D54> node)) {
    if (node == 0u) return 0u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (mWidget_get_insensitive(game, node) == 0u) {
        return call_pointer(game, node->method_table->f1F0, {node, a, self}).v0;
    }
    const u32 result = call_pointer(game, node->method_table->f1F4, {node, a, self}).v0;
    if (result == 0u) {
        (void)get_shared_instance(game, address_of(local_0));
        const Ptr<Object_08A34DA8> shared = local_0;
        if (shared == 0u) (void)gt_core_null_object_check(game);
        (void)func_08A34DA8(game, shared, text_08CA98D0);
        (void)gt_core_holder_destroy(game, &local_0);
    }
    return result;
}

GT_FUNCTION(0x08A119F8u, func_08A119F8, Word, (Game &game, u32 target, u32 source)) {
    return func_08965854(game, target, source);
}

GT_FUNCTION(0x08A11A00u, func_08A11A00, Word, (Game &game, u32 target, u32 source)) {
    return func_08965854(game, target, source);
}

GT_FUNCTION(0x08A11A08u, func_08A11A08, Word, (Game &game, u32 target, u32 source)) {
    return func_08965844(game, target, source);
}

GT_FUNCTION(0x08A11A10u, func_08A11A10, Word, (Game &game, u32 target, u32 source)) {
    return func_08965844(game, target, source);
}

GT_FUNCTION(0x08A11A18u, mActivateEvent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08965854(game, out, &g_empty_holder);  // a holder that holds nothing
    mActivateEvent_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A11A58u, mActivateEvent_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_08965854(game, out, &g_empty_holder);  // a holder that holds nothing
    mActivateEvent_take_or_empty(game, out, source);
}

// 0x08A11B80 (a0 = object, a1, value): a 0x24-byte record, filled by 0x08A11780, then 0x08965854 with the record in the stack word.
GT_FUNCTION(0x08A11B80u, create_activate_event, Word, (Game &game, u32 object, u32 a1, u32 value)) {
    GT_FRAME(0x30u);
    const Ptr<mActivateEvent> record = allocate_memory(game, 0x24u, 4u);
    mActivateEvent_construct(game, record, a1, value);
    put(game, frame.at(0), record);
    return func_08965854(game, object, frame.at(0));
}

// make_activate_event(out, a, b): out = func_08965854 of a new 36-byte mActivateEvent_construct(a, b).
GT_FUNCTION(0x08A11BF0u, make_activate_event, Void, (Game &game, u32 out, Ptr<Object_08809BB0_1> a, Ptr<Object_08968668> b)) {
    GT_FRAME(0x30u);
    const Ptr<mActivateEvent> object = allocate_memory(game, 36u, 4u);
    (void)mActivateEvent_construct(game, object, a, b);
    put(game, frame.at(0u), object);
    func_08965854(game, out, frame.at(0u));
}

// 0x08A11BF0(slot, 0, 0) into a slot at sp + 0; then 0x08A5BAD8(self, word(slot)) unless self is the slot, then 0x08A5B9EC(slot).
GT_FUNCTION(0x08A11C60u, assign_new_activate_event, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    make_activate_event(game, address_of(slot), 0u, 0u);
    if (self != address_of(slot)) gt_core_holder_reset(game, self, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08A11CA8u, func_08A11CA8, Word, (Game &game, Ptr<mActivateEvent> self)) {
    self->method_table = methods_of_mActivateEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x08A11CB8u, mActivateEvent_destroy, Word, (Game &game, Ptr<mActivateEvent> self)) {
    self->method_table = methods_of_mActivateEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x08A11CC8u, mActivateEvent_destroy_and_free, Void, (Game &game, Ptr<mActivateEvent> self)) {
    self->method_table = methods_of_mActivateEvent;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A11E08u, MSystemOSK_open, Void, (Game &)) {
}

GT_FUNCTION(0x08A11E10u, MSystemOSK_end, Void, (Game &)) {
}

GT_FUNCTION(0x08A11E18u, MSystemOSK_abort, Void, (Game &)) {
}

GT_FUNCTION(0x08A11E20u, MSystemOSK_reserveMemory, Void, (Game &)) {
}

GT_FUNCTION(0x08A11E28u, MSystemOSK_clearReservedMemory, Void, (Game &)) {
}

GT_FUNCTION(0x08A11E30u, mStream_the_class, Word, (Game &game)) {
    return g_m_stream_class;
}

GT_FUNCTION(0x08A11E3Cu, mStream_holder_class, Word, (Game &game)) {
    return mStream_the_class(game);
}

GT_FUNCTION(0x08A11E44u, mStream_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_stream_class = result;
    return result;
}

GT_FUNCTION(0x08A11E68u, mStream_forget_class, Word, (Game &game)) {
    g_m_stream_class = 0u;
    return ((data_stream_class_id) & 0xFFFF0000u);
}

// mStream_construct (a0 = the object built here).
GT_FUNCTION(0x08A11E74u, mStream_construct, Word, (Game &game, Ptr<mStream> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mStream;
    self->f1D = 1u;
    self->f20 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f1C = 0u;
    self->f1E = 0u;
    return methods_of_mStream;
}

// mStream_construct_2: byte-identical body to mStream_construct.
GT_FUNCTION(0x08A11EC0u, mStream_construct_2, Word, (Game &game, Ptr<mStream> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mStream;
    self->f1D = 1u;
    self->f20 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f1C = 0u;
    self->f1E = 0u;
    return methods_of_mStream;
}

// Sets the word at +0x14 and clears the state after it.
GT_FUNCTION(0x08A11F0Cu, reset_counter_with_limit, Void, (Game &game, Ptr<Object_08A11F0C> self, u32 value)) {
    self->f14 = value;
    self->f20 = 0u;
    self->f18 = 0u;
    self->f1C = 0u;
    self->f1D = 0u;
    self->f1E = 0u;
}

GT_FUNCTION(0x08A11F28u, func_08A11F28, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A11F30u, advance_counter, Word, (Game &game, Ptr<Object_08A11F30> self)) {
    GT_FRAME(0x10u);
    if (self->f1E != 0u) {
        return func_08A11F28(game);
    }
    if (self->f1C != 0u) {
        return 0u;  // the delay slot of the branch clears a0, the value returned
    }
    const u32 counter = self->f18 + 1u;
    const s32 limit = static_cast<s32>(self->limit);
    self->f18 = counter;
    if (static_cast<s32>(counter) < limit) {
        return 0u;
    }
    if (self->f1D != 0u) {
        self->f18 = 0u;
        return 0u;
    } else {
        self->f18 = static_cast<u32>(limit - 1);
        return 1u;
    }
}

GT_FUNCTION(0x08A11FA4u, mStream_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_stream_class_record, text_08CA98FC, 0x24u, 0x08A11E44u, 0x08A124F0u, 0x08A11E68u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A12000u, mStream_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A12000_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mStream_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A1206Cu, func_08A1206C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A12074u, func_08A12074, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A1207Cu, func_08A1207C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A12084u, func_08A12084, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A1208Cu, func_08A1208C, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A12098u, func_08A12098, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A120A4u, mStream_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A120A4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mStream_holder_class(game);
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

GT_FUNCTION(0x08A122A0u, mStream_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mStream_take_or_empty(game, self, argument_value);
}

// 0x08A122E0 (a0 = the caller's holder): builds a temporary at sp + 4, and when the object its word 0 points to has a
// non-zero byte at +0x1E, emits a true bool into sp; then resets a0 from it and destroys both holders.
GT_FUNCTION(0x08A122E0u, mStream_sync_mpeg, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20u);
    const u32 temp = frame.at(0u) + 4u;
    mStream_holder_from(game, temp, source);
    const Ptr<Object_08A122E0_object> object = word(game, temp);
    if (object == 0u) gt_core_null_object_check(game);
    adhoc_new_integer_object(game, frame.at(0u), object->f1E != 0u ? 1u : 0u);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
    return gt_core_holder_destroy(game, temp);
}

// 0x08A12364: the same body as 0x08A122E0 with the byte at +0x1D instead of +0x1E.
GT_FUNCTION(0x08A12364u, mStream_repeat, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20u);
    const u32 temp = frame.at(0u) + 4u;
    mStream_holder_from(game, temp, source);
    const Ptr<Object_08A12364_object> object = word(game, temp);
    if (object == 0u) gt_core_null_object_check(game);
    adhoc_new_integer_object(game, frame.at(0u), object->repeat != 0u ? 1u : 0u);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
    return gt_core_holder_destroy(game, temp);
}

// Class_08CD03E0_construct_2(this): the base constructor Class_08CCF8B0_construct(this), then the vtable and two cleared fields.
GT_FUNCTION(0x08A12534u, Class_08CD03E0_construct_2, Void, (Game &game, Ptr<Object_089E4AEC> self, u32 a1)) {
    constexpr u32 kVtable03E0 = methods_08CD03E0;
    {
        GT_FRAME(0x10u);
        (void)Class_08CCF8B0_construct(game, self, a1);
    }
    self->method_table = kVtable03E0;
    self->f24 = 0u;
    self->f20 = 0u;
}

GT_FUNCTION(0x08A12650u, func_08A12650, Word, (Game &game, Ptr<Object_08A1256C> self)) {
    return self->track;
}

// Class_08CD03E0_attach_texture_block(this, track, _, flag) -> whether track is usable (has_3sxt_tag): it is reset
// (relocate_track_block(track, 0), place_all_textures(track, -1)) and attached — +0x12 / +0x14 from its header
// (+0x1C's +0xC / +0xE), scales +0x18 / +0x1C = 1, +0x24 = flag, +0x20 = track.
GT_FUNCTION(0x08A12790u, Class_08CD03E0_attach_texture_block, Word, (Game &game, Ptr<Object_08A1256C> self, Ptr<Object_0890153C> track, u32, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    if (track == 0u) return 0u;
    GT_FRAME(0x10u);
    if (has_3sxt_tag(game, pointer_cast<Object_08AF6CE8>(track)) == 0u) {
        return 0u;
    }
    (void)relocate_track_block(game, track, 0u);
    (void)place_all_textures(game, track, 0xFFFFFFFFu);
    self->f12 = u16_at(game, track->texture_rows.array + 0xCu);
    self->f14 = u16_at(game, track->texture_rows.array + 0xEu);
    const u32 one = std::bit_cast<u32>(1.0f);
    self->f1C = one;
    self->owned = static_cast<u8>(flag);
    self->f18 = one;
    self->track = track;
    return 1u;
}

GT_FUNCTION(0x08A12868u, Class_08CD03E0_destroy, Word, (Game &game, Ptr<Object_08A1256C> self)) {
    self->method_table = pointer_cast<Object_08A1256C_0>(methods_08CD03E0);
    {
        GT_FRAME(0x10u);
        release_holder_object_and_free(game, self);
    }
    return func_089E4C98(game, pointer_cast<Object_089E4AEC>(self));
}

// Class_08CD03E0_destroy_and_free(this): deleting destructor (vtable, release_holder_object_and_free, func_089E4C98, 40 bytes freed).
GT_FUNCTION(0x08A1289Cu, Class_08CD03E0_destroy_and_free, Void, (Game &game, Ptr<Object_08A1256C> self)) {
    constexpr u32 kVtable03E0 = methods_08CD03E0;
    self->method_table = kVtable03E0;
    {
        GT_FRAME(0x10u);
        (void)release_holder_object_and_free(game, self);
        func_089E4C98(game, pointer_cast<Object_089E4AEC>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A128E0u, func_08A128E0, Void, (Game &game, Ptr<Object_08A128E0> self, u32 second, u32 first)) {
    self->limit = first;
    self->fC = second;
}

GT_FUNCTION(0x08A128ECu, func_08A128EC, Void, (Game &game, Ptr<Object_08A128E0> self)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
}

GT_FUNCTION(0x08A128FCu, advance_wrapping_accumulator, Void, (Game &game, Ptr<Object_08A128E0> block)) {
    const u32 sum = block->f8 + block->fC;
    const u32 limit = block->limit;
    block->f0 += 1u;
    block->f8 = sum;
    if (sum < limit) {
        return;
    }
    block->f8 = sum - limit;
    const u32 answer = block->f4 + 1u;
    block->f4 = answer;
}

// 0x08A12980 (a0 = a record of three words): (word(+8):word(+4)) * 1000000 is added to the 64-bit value
// 0x08B6F518(low, high, word(+0x10), 0) answers. v0 = the low word, v1 = the high one.
GT_FUNCTION(0x08A12980u, get_total_microseconds, DoubleWord, (Game &game, Ptr<Object_08A12980> self)) {
    GT_FRAME(0x10u);
    const u64 scale = 1000000ull;
    const u64 low = static_cast<u64>(self->low_part) * scale;
    const u64 high = static_cast<u64>(self->high_part) * scale;
    const u64 result = divide_signed_int64(game, static_cast<u32>(low), static_cast<u32>(low >> 32), self->f10, 0u);
    const u64 total = high + ((static_cast<u64>(static_cast<u32>(result >> 32)) << 32) | static_cast<u32>(result));
    return pair(static_cast<u32>(total), static_cast<u32>(total >> 32));
}

GT_FUNCTION(0x08A12AE0u, free_buffer, Void, (Game &game, Ptr<Object_08A12AE0> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08A12AE0> self = value;
        const Ptr<Object_08ACCF00> member = self->lock.node.f8.count;
        if (member != 0u) {
            gt_libc_free(game, member);
            self->lock.node.f8.count = 0u;
        }
    }
}

GT_FUNCTION(0x08A12B18u, func_08A12B18, Void, (Game &)) {
}

GT_FUNCTION(0x08A12B20u, func_08A12B20, Void, (Game &)) {
}

// Calls the shared routine with four factors of 1.
GT_FUNCTION(0x08A12B28u, func_08A12B28, Word, (Game &game)) {
    const float red_factor = 1.0f;
    const float green_factor = 1.0f;
    const float blue_factor = 1.0f;
    const float alpha_factor = 1.0f;
    return render::set_colour_from(game, red_factor, green_factor, blue_factor, alpha_factor);
}

GT_FUNCTION(0x08A12B40u, func_08A12B40, Void, (Game &)) {
}

GT_FUNCTION(0x08A12B48u, func_08A12B48, Float, (Game &game, Ptr<Object_08A12AE0> self)) {
    return self->f140.outline_value;
}

GT_FUNCTION(0x08A12B50u, func_08A12B50, Float, (Game &game, Ptr<Object_08A12AE0> self)) {
    return float_at(game, self + 436u);
}

GT_FUNCTION(0x08A12B58u, func_08A12B58, Word, (Game &game, Ptr<Object_08A12AE0> self)) {
    return u8_at(game, self + 505u);
}

// The word at +0x80 as a 64-bit value.
GT_FUNCTION(0x08A12C40u, func_08A12C40, DoubleWord, (Game &game, Ptr<Object_08A12AE0> self)) {
    return pair(word(game, self + 0x80u), 0x0u);
}

GT_FUNCTION(0x08A12C4Cu, func_08A12C4C, Void, (Game &)) {
}

// 0x08A12C54 (a0 = this): a constructor. 0x089C1614(this), the vtable word, members made by 0x08B28D34 (+0x10, +0x200), 0x08C15D40 (+0x5C), 0x08B2410C (+0xA0),
// 0x08A19CC0 (+0x140, +0x178), 0x08ACECFC / 0x08ACCF00 / 0x08A128E0 / 0x08ACCC38 / 0x08ACCBA0 on +0x240, +0x78, +0x8C, +0x1CC, +0x1E0; a callback
// record (0, 0x10000, 0x08A13BE0, this) in the frame goes through 0x08B2E314 / 0x08B2E134 / 0x08B1B92C into +0x3C; the other words and bytes are
// zeroed (1.0f at +0x1B0 / +0x1B4, 4 at +0x1B8) and 0x08ACF184(word 0x08CFFAAC, 1) ends it. v0 = that call's result.
GT_FUNCTION(0x08A12C54u, Class_08CD0418_construct, Void, (Game &game, Ptr<Object_08A12AE0> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], local_0, 0u);
    const Ptr<Object_08ACCB50> control = address_of(self->stream_control);
    Class_08CCEFF8_construct(game, pointer_cast<u32>(self));
    self->method_table = pointer_cast<Object_08A12AE0_0>(methods_08CD0418);
    self->state = 0u;
    RecursiveLock_reset(game, address_of(self->lock));
    put(game, frame.at(8u), 0x08A13BE0u);
    put(game, frame.at(0xCu), self);
    local_0[1] = 0x10000u;
    local_0[0] = 0u;
    const u32 handle = get_ranged_priority(game, 3u, 0u);
    const u32 queue = func_08B2E134(game, handle);
    self->lock.node.f0 = create_tagged_thread_record(game, frame.at(8u), address_of(local_0[0]), queue, 0u);
    put8(game, self + 0x40u, 0u);
    put8(game, self + 0x41u, 0u);
    for (const u32 offset : {0x44u, 0x48u, 0x4Cu, 0x50u, 0x54u, 0x58u}) put(game, self + offset, 0u);
    Class_08CD04A0_construct(game, self + 0x5Cu);
    for (const u32 offset : {0x78u, 0x7Cu, 0x80u, 0x84u, 0x88u, 0x8Cu, 0x90u, 0x94u, 0x98u, 0x9Cu}) put(game, self + offset, 0u);
    Class_08CD9600_construct_2(game, self + 0xA0u);
    Class_08CD0658_construct_2(game, self + 0x140u);
    Class_08CD0658_construct_2(game, self + 0x178u);
    put(game, self + 0x1B8u, 4u);
    put(game, self + 0x1C0u, 0u);
    put(game, self + 0x1C4u, 0u);
    self->f140.outline_value = float_of(0x3F800000u);
    put(game, self + 0x1B4u, 0x3F800000u);
    put(game, self + 0x1BCu, 0u);
    put(game, self + 0x1C8u, 0u);
    for (u32 offset = 0x1F4u; offset <= 0x1FBu; ++offset) put8(game, self + offset, 0u);
    self->f140.scale_x = 0.0f;
    RecursiveLock_reset(game, self + 0x200u);
    Class_08CD6B28_construct_2(game, control);
    put8(game, self + 0x780u, 0u);
    put8(game, self + 0x781u, 0u);
    put8(game, self + 0x782u, 0u);
    put(game, self + 0x784u, 0u);
    initialize_entries_with_slices(game, self + 0x78u, 1u, 0u, 0u);
    initialize_entries_with_slices(game, self + 0x8Cu, 1u, 0u, 0u);
    func_08A128E0(game, self + 0x1CCu, 0u, 0u);
    func_08A128E0(game, self + 0x1E0u, 0u, 0u);
    func_08ACCC38(game);
    set_mode_and_value_pair(game, control, 0u);
    func_08ACF184(game, g_global_manager, 1u);
}

// 0x08A12E38 (a0 = an object): a block of 0x7C0 bytes (0x08A5BC20(0x7C0, 4)) goes through 0x08A12C54 and its address
// sits at sp for 0x089C15F4(object, sp).
GT_FUNCTION(0x08A12E38u, create_and_attach_block, Void, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_08A12AE0> block = allocate_memory(game, 0x7C0u, 4u);
    Class_08CD0418_construct(game, block);
    put(game, sp, block);
    func_089C15F4(game, self, sp);
}

GT_FUNCTION(0x08A12F98u, func_08A12F98, Word, (Game &game, u32 target, u32 source)) {
    return func_089C15F4(game, target, source);
}

GT_FUNCTION(0x08A12FA0u, func_08A12FA0, Word, (Game &game, u32 target, u32 source)) {
    return func_089C15F4(game, target, source);
}

GT_FUNCTION(0x08A12FA8u, func_08A12FA8, Word, (Game &game, u32 target, u32 source)) {
    return func_089C1604(game, target, source);
}

GT_FUNCTION(0x08A12FB0u, func_08A12FB0, Word, (Game &game, u32 target, u32 source)) {
    return func_089C1604(game, target, source);
}

// Class_08CD0418_get_third_locked_byte with other constants:
GT_FUNCTION(0x08A12FB8u, func_08A12FB8, Word, (Game &game, Ptr<Object_08A12AE0> self)) {
    const Ptr<Object_08ACD404_1> handle = address_of(self->lock);
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, handle);
    const u32 value = u8_at(game, self + 0x1F5u);
    RecursiveLock_release(game, handle);
    return value;
}

// Class_08CD0418_update_locked_row_entries(self): under the lock at self + 0x10 (RecursiveLock_acquire; the unlock RecursiveLock_release is the tail call). Nothing
// when byte +0x1F4 is 0, or when byte +0x782 is set and byte +0x1F7 is 0. Two five-word records sit at +0x1CC and +0x1E0
// (the second's first word is the one the comparisons use), a third at +0x78..+0x88 (+0x8C..+0x9C is its previous copy).
// With byte +0x1F7 set and func_08ACCC20(self + 0x240) == 0 the pair +0x1C0 / +0x1C4 is cleared. When both are zero:
// +0x84 / +0x98 = 0, func_08A128EC / advance_wrapping_accumulator reset the records, pick_row_entry(self + 0x240, 0, rec->+0x1E0, 0) finds
// an entry (none: done) that update_scales_and_timers and the copy +0x78..+0x88 take (byte +0x1F8 cleared unless byte +0x18D, byte
// +0x781 = old +0x1F7, +0x1F7 = 0). Otherwise the records are saved in the frame, and with byte +0x18D set
// get_entry_locked_word(self + 0x240, +0x784) minus +0x80 decides: below -6006 the saved records are written back, from 3004 up
// the records are re-synchronised (is_not_before_advanced / advance_wrapping_accumulator), in between nothing. The previous copy +0x8C..+0x9C is
// taken, pick_row_entry looks up again and refreshes +0x78..+0x88, and while +0x84 < +0x1E0 the saved records come back
// (byte +0x1FB clear) or the synchronising loop runs. The end sets +0x1C0 = +0x84, +0x1C4 = 0, byte +0x1F5 = 1 and,
// when byte +0x1FA is 0 and are_all_entries_flagged(self + 0x240) is not 0, the bytes +0x780 / +0x1FB / +0x1FA = 1.
GT_FUNCTION(0x08A13004u, Class_08CD0418_update_locked_row_entries, Word, (Game &game, Ptr<Object_08A12AE0> self)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    GT_FRAME(0x50u);
    RecursiveLock_acquire(game, lock);
    u32 guard = u8_at(game, self + 0x782u);
    const u32 pending = u8_at(game, self + 0x1F7u);
    const u32 active = u8_at(game, self + 0x1F4u);
    const auto unlock = [&]() -> u32 {
        frame.close();
        return static_cast<u32>(RecursiveLock_release(game, lock));
    };
    if (active == 0u) return unlock();
    if (pending != 0u) guard = 0u;
    if (guard != 0u) return unlock();
    const Ptr<Object_08ACCB50> table = address_of(self->stream_control);
    const Ptr<Object_08A128E0> first = self + 0x1CCu;
    const Ptr<Object_08A128E0> second = self + 0x1E0u;
    if (pending != 0u) {
        if (func_08ACCC20(game) == 0u) {
            put(game, self + 0x1C0u, 0u);
            put(game, self + 0x1C4u, 0u);
        }
    }
    // The end: +0x1C0 = +0x84, +0x1C4 = 0, byte +0x1F5 = 1, and the flags when the table accepts.
    const auto finish = [&]() -> u32 {
        const u32 value = word(game, self + 0x84u);
        const u32 done = u8_at(game, self + 0x1FAu);
        put(game, self + 0x1C0u, value);
        put(game, self + 0x1C4u, 0u);
        put8(game, self + 0x1F5u, 1u);
        if (done != 0u) return unlock();
        if (are_all_entries_flagged(game, table) == 0u) return unlock();
        put8(game, self + 0x780u, 1u);
        put8(game, self + 0x1FBu, 1u);
        put8(game, self + 0x1FAu, 1u);
        return unlock();
    };
    if ((word(game, self + 0x1C0u) | word(game, self + 0x1C4u)) == 0u) {
        put(game, self + 0x84u, 0u);
        put(game, self + 0x98u, 0u);
        func_08A128EC(game, first);
        func_08A128EC(game, second);
        advance_wrapping_accumulator(game, second);
        const Ptr<Object_08ACCFF8_result> entry = pick_row_entry(game, table, 0u, bits(self->f140.nextline_offset), 0u);
        if (entry == 0u) return unlock();
        update_scales_and_timers(game, self);
        const u32 w4 = entry->f10;
        const u32 w0 = entry->f0;
        const u32 w1 = entry->f4;
        const u32 w2 = entry->f8;
        const u32 w3 = entry->fC;
        const u32 kept = u8_at(game, self + 0x18Du);
        put(game, self + 0x78u, w0);
        put(game, self + 0x7Cu, w1);
        put(game, self + 0x80u, w2);
        put(game, self + 0x84u, w3);
        put(game, self + 0x88u, w4);
        if (kept == 0u) put8(game, self + 0x1F8u, 0u);
        put8(game, self + 0x781u, pending);
        put8(game, self + 0x1F7u, 0u);
        return finish();
    }
    // The saved records.
    constexpr u32 kSaved[10] = {0x1CCu, 0x1D0u, 0x1D4u, 0x1D8u, 0x1DCu, 0x1E0u, 0x1E4u, 0x1E8u, 0x1ECu, 0x1F0u};
    for (u32 index = 0u; index < 10u; ++index) put(game, frame.at(index * 4u), word(game, self + kSaved[index]));
    // Writes the saved records back.
    const auto restore = [&] {
        for (u32 index = 0u; index < 10u; ++index) put(game, self + kSaved[index], word(game, frame.at(index * 4u)));
    };
    // The synchronising loop over the two records.
    const auto synchronise = [&] {
        while (is_not_before_advanced(game, first, second) == 0u) advance_wrapping_accumulator(game, first);
        advance_wrapping_accumulator(game, second);
    };
    advance_wrapping_accumulator(game, first);
    if (is_not_before_advanced(game, first, second) != 0u) advance_wrapping_accumulator(game, second);
    if (u8_at(game, self + 0x18Du) != 0u) {
        const u32 reading = get_entry_locked_word(game, table, word(game, self + 0x784u));
        const s32 difference = signed_of(reading - word(game, self + 0x80u));
        if (difference < -0x1776) {
            restore();
        } else if (difference >= 0xBBC) {
            synchronise();
        }
    }
    const u32 copy_a = word(game, self + 0x78u);
    const u32 copy_b = word(game, self + 0x7Cu);
    const u32 copy_c = word(game, self + 0x84u);
    const u32 copy_d = word(game, self + 0x88u);
    const u32 key = bits(self->f140.nextline_offset);
    const u32 copy_e = word(game, self + 0x80u);
    put(game, self + 0x8Cu, copy_a);
    put(game, self + 0x90u, copy_b);
    put(game, self + 0x94u, copy_e);
    put(game, self + 0x98u, copy_c);
    put(game, self + 0x9Cu, copy_d);
    const Ptr<Object_08ACCFF8_result> entry = pick_row_entry(game, table, 0u, key, 0u);
    if (entry != 0u) {
        const u32 w2 = entry->f10;
        const u32 w1 = entry->f4;
        const u32 w3 = entry->f8;
        const u32 w0 = entry->f0;
        const u32 w4 = entry->fC;
        put(game, self + 0x7Cu, w1);
        put(game, self + 0x78u, w0);
        put(game, self + 0x80u, w3);
        put(game, self + 0x84u, w4);
        put(game, self + 0x88u, w2);
    }
    const u32 limit = word(game, self + 0x84u);
    const u32 current = bits(self->f140.nextline_offset);
    if (limit < current) {
        bool again;
        if (u8_at(game, self + 0x1FBu) == 0u) {
            restore();
            again = word(game, frame.at(0x14u)) < limit;
        } else {
            again = current < limit;
        }
        if (again) {
            do {
                synchronise();
            } while (bits(self->f140.nextline_offset) < word(game, self + 0x84u));
        }
    }
    func_08B2DBE0(game);
    return finish();
}

// Class_08CD0418_update_and_draw_texture(this): under the lock +0x10, the virtual +0x18 updates this and the five words +0x78..+0x88
// are copied out; with a texture (+0x78) the GU draws it (render::set_texture and the 2D states), ending with
// render::flush_texture.
GT_FUNCTION(0x08A133DCu, Class_08CD0418_update_and_draw_texture, Void, (Game &game, Ptr<Object_08A12AE0> self)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    u32 texture;
    {
        GT_FRAME(0x30u);
        GT_LOCAL(u32, local_0, 0u);
        GT_LOCAL(u32, local_4, 4u);
        GT_LOCAL(u32, local_8, 8u);
        GT_LOCAL(u32, local_C, 0xCu);
        GT_LOCAL(u32, local_10, 0x10u);
        (void)RecursiveLock_acquire(game, lock);
        call_pointer(game, self->method_table->f18, {self});
        const u32 e = word(game, self + 136u);
        texture = word(game, self + 120u);
        const u32 d = word(game, self + 132u);
        local_C = d;
        local_10 = e;
        local_4 = word(game, self + 124u);
        local_8 = word(game, self + 128u);
        local_0 = texture;
        (void)RecursiveLock_release(game, lock);
        if (texture == 0u) return;
        (void)render::set_texture(game, 0u, texture, 3u, 512u);
        (void)render::set_texture_size_powers(game, 0u, 9u, 9u);
        (void)render::set_texture_scale(game, 1.0f, 1.0f);
        (void)func_08B570E4(game);
        (void)render::set_texture_offset(game, 0.0f, 0.0f);
        for (const auto [state, value] : {std::pair{9u, 0u}, std::pair{5u, 1u}, std::pair{6u, 1u}, std::pair{8u, 0u},
                                          std::pair{3u, 1u}, std::pair{4u, 1u}})
            (void)render::set_texture_option(game, state, value);
        (void)render::enable(game, 2u);
        (void)render::disable(game, 109u);
    }
    render::flush_texture(game);
}

GT_FUNCTION(0x08A13518u, Class_08CD0418_take_first_pending_flag, Word, (Game &game, Ptr<Object_08A12AE0> self)) {
    GT_FRAME(0x10u);
    (void)RecursiveLock_acquire(game, address_of(self->lock));
    const u32 flag = u8_at(game, self + 0x780u);
    put8(game, self + 0x780u, 0u);
    (void)RecursiveLock_release(game, address_of(self->lock));
    return flag;
}

// Flags taken (returned and cleared): Class_08CD0418_take_second_pending_flag (+0x781), Class_08CD0418_take_first_pending_flag (+0x780).
GT_FUNCTION(0x08A13568u, Class_08CD0418_take_second_pending_flag, Word, (Game &game, Ptr<Object_08A12AE0> self)) {
    GT_FRAME(0x10u);
    (void)RecursiveLock_acquire(game, address_of(self->lock));
    const u32 flag = u8_at(game, self + 0x781u);
    put8(game, self + 0x781u, 0u);
    (void)RecursiveLock_release(game, address_of(self->lock));
    return flag;
}

// ---- 0x08A13654: 0x08B34888(this + 0x10); this->+0x1F6 = byte_word & 0xFF (stored between the two calls); tail
// 0x08B34B24(this + 0x10). ----
GT_FUNCTION(0x08A13654u, set_third_status_flag, Void, (Game &game, Ptr<Object_08A13604> self, u32 byte_word)) {
    GT_FRAME(0x10u);
    const u32 byte = byte_word & 0xFFu;
    const Ptr<Object_08ACD404_1> block = address_of(self->lock);
    RecursiveLock_acquire(game, block);
    self->third_status_flag = static_cast<u8>(byte);
    frame.close();
    RecursiveLock_release(game, block);
}

// 0x08A1369C (a0 = object, a1 = state): locks the object's +0x10 area with 0x08B34888; the state is stored into +0xC —
// always, unless it is 2 and one of the bytes at +0x40 and +0x41 is set — and v0 = 1 only when it was stored; unlock
// with 0x08B34B24.
GT_FUNCTION(0x08A1369Cu, try_set_state, Word, (Game &game, Ptr<Object_08A13604> self, u32 state)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    GT_FRAME(0x20u);
    RecursiveLock_acquire(game, lock);
    u32 result = 1u;
    if (state != 2u) {
        self->state = state;
    } else if (u8_at(game, self + 0x40u) == 0u && u8_at(game, self + 0x41u) == 0u) {
        self->state = state;
    } else {
        result = 0u;
    }
    RecursiveLock_release(game, lock);
    return result;
}

// Class_08CD0418_open_named_screen(this, const screen *s): with a named screen, under the lock +0x10: update_by_state_locked(this), the
// state cleared, the descriptor +0x140 takes s (assign_screen_descriptor), initialize_work_memory when there is no layer
// (+0x58), and the lock is signalled (pulse_waiter_or_set_pending).
GT_FUNCTION(0x08A13784u, Class_08CD0418_open_named_screen, Void, (Game &game, Ptr<Object_08A12AE0> self, Ptr<Object_08A13784_1> screen)) {
    if (word(game, screen->name - 12u) == 0u) return;
    {
        GT_FRAME(0x10u);
        (void)RecursiveLock_acquire(game, address_of(self->lock));
        (void)update_by_state_locked(game, self);
        put8(game, self + 506u, 0u);
        put(game, self + 448u, 0u);
        put(game, self + 452u, 0u);
        put8(game, self + 507u, 0u);
        self->f140.scale_x = 0.0f;
        put8(game, self + 1920u, 0u);
        put8(game, self + 1921u, 0u);
        (void)assign_screen_descriptor(game, address_of(self->f140), screen);
        if (word(game, self + 88u) == 0u) (void)initialize_work_memory(game, self);
        (void)pulse_waiter_or_set_pending(game, address_of(self->lock));
    }
    RecursiveLock_release(game, address_of(self->lock));
}

// 0x08A13844 (a0 = the object): constructor-shaped - the vtable 0x08CD0418 at +0, 0x08ACF184(word(0x08CFFAAC), 0), the byte at
// +0x41 set, then 0x08A1371C(this), the members at +0x10, +0x3C (through its word), this again, +0x240, +0x200, +0x178, +0x140,
// +0xA0, +0x5C and +0x10 again each torn down, 0x089C16C8(this), and the tail call 0x08A5BC54(this, 0x7C0, 4).
GT_FUNCTION(0x08A13844u, Class_08CD0418_destroy_and_free, Void, (Game &game, Ptr<Object_08A12AE0> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_08A12AE0_0>(methods_08CD0418);
    func_08ACF184(game, g_global_manager, 0u);
    put8(game, self + 0x41u, 1u);
    update_by_state_locked(game, self);
    signal_waiter_locked(game, address_of(self->lock));
    destroy_and_delete_global_thread(game, self->lock.node.f0);
    free_buffer(game, self);
    Class_08CD6B28_destroy(game, address_of(self->stream_control));
    func_08B28BE0(game);
    Class_08CD0658_destroy(game, self + 0x178u);
    Class_08CD0658_destroy(game, self + 0x140u);
    Class_08CD9600_destroy(game, self + 0xA0u);
    Class_08CD04A0_destroy(game, self + 0x5Cu);
    func_08B28BE0(game);
    func_089C16C8(game, pointer_cast<u32>(self));
    frame.close();
    free_memory(game, self);
}

// 0x08A13900 (a0 = the object, a2 / a3 = arguments): under 0x08B34888(object + 0x10), 0x08ACCE9C(object + 0x240, 0,
// a2, a3); a non-null answer sets the bytes at +0x1F7 / +0x1F8 and clears the four bytes at +0x1FA; v0 = the answer,
// read after 0x08B34B24 releases the guard.
GT_FUNCTION(0x08A13900u, Class_08CD0418_start_at_entry_point, Word, (Game &game, Ptr<Object_08A12AE0> self, u32, u32 third, u32 fourth)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ACD404_1> guard = address_of(self->lock);
    RecursiveLock_acquire(game, guard);
    const u32 answer = find_stream_entry_point(game, address_of(self->stream_control), 0u, third);
    if (answer != 0u) {
        put8(game, self + 0x1F8u, 1u);
        self->f140.scale_x = 0.0f;
        put8(game, self + 0x1F7u, 1u);
        put8(game, self + 0x1FAu, 0u);
        put8(game, self + 0x1FBu, 0u);
    }
    RecursiveLock_release(game, guard);
    return answer;
}

// Class_08CD0418_set_all_entry_flags_locked(this, flag): under the lock +0x10 (RecursiveLock_acquire / RecursiveLock_release): byte +0x782 = flag and
// set_all_entry_flags_2(this + 0x240, flag).
GT_FUNCTION(0x08A13990u, Class_08CD0418_set_all_entry_flags_locked, Void, (Game &game, Ptr<Object_08A12AE0> self, u32 enabled)) {
    const u32 flag = enabled & 255u;
    {
        GT_FRAME(0x10u);
        (void)RecursiveLock_acquire(game, address_of(self->lock));
        put8(game, self + 1922u, flag);
        (void)set_all_entry_flags_2(game, address_of(self->stream_control), flag);
    }
    RecursiveLock_release(game, address_of(self->lock));
}

// 0x08A139E4 (a0 = object): lock object + 0x10, read the byte at +0x782, unlock; v0 = the byte.
GT_FUNCTION(0x08A139E4u, Class_08CD0418_get_third_locked_byte, Word, (Game &game, Ptr<Object_08A12AE0> self)) {
    const Ptr<Object_08ACD404_1> handle = address_of(self->lock);
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, handle);
    const u32 value = u8_at(game, self + 0x782u);
    RecursiveLock_release(game, handle);
    return value;
}

// Class_08CD0418_get_entry_word_pair_locked(this, a, b): get_entry_word_pair(this + 0x240, 0, a, b) between RecursiveLock_acquire / RecursiveLock_release
// (this + 0x10).
GT_FUNCTION(0x08A13B34u, Class_08CD0418_get_entry_word_pair_locked, Word, (Game &game, Ptr<Object_08A12AE0> self, Ptr<Object_08A13B34_1> a, Ptr<u32> b)) {
    {
        GT_FRAME(0x20u);
        (void)RecursiveLock_acquire(game, address_of(self->lock));
        get_entry_word_pair(game, address_of(self->stream_control), 0u, a, b);
    }
    return static_cast<u32>(RecursiveLock_release(game, address_of(self->lock)));
}

// ---- 0x08A13B98: 0x08B34888(this + 0x10); this->+0x784 = new_value; tail 0x08B34B24(this + 0x10). ----
GT_FUNCTION(0x08A13B98u, Class_08CD0418_set_locked_word, Word, (Game &game, Ptr<Object_08A12AE0> self, u32 new_value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ACD404_1> block = address_of(self->lock);
    RecursiveLock_acquire(game, block);
    put(game, self + 0x784u, new_value);
    frame.close();
    return static_cast<u32>(RecursiveLock_release(game, block));
}

// Runs a state loop for the object at self, calling its enter/leave lock helpers and player setup; returns the quit byte when set.
GT_FUNCTION(0x08A13BE0u, run_movie_playback_loop, Word, (Game &game, Ptr<Object_08A13604> self)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(u8, path, 0u);
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    const Ptr<Object_08A19728> request = address_of(self->request);
    const Ptr<Object_08ACCB50> player = self + 0x240u;
    const Ptr<Object_08ACE9DC_2> size = self + 0x5Cu;
    for (u32 running = 0u;; running = 1u) {
        (void)try_set_state(game, self, 0u);
        (void)RecursiveLock_acquire(game, lock);
        self->running = running;
        put8(game, self + 0x40u, 0u);
        (void)wait_for_signal(game, lock);
        self->running = 0u;
        (void)RecursiveLock_release(game, lock);
        const u32 quit = u8_at(game, self + 0x41u);
        if (quit != 0u) {
            return quit;
        }
        (void)set_first_status_flag(game, self, 0u);
        (void)RecursiveLock_acquire(game, lock);
        (void)assign_screen_descriptor(game, pointer_cast<Object_0897D5D0>(request), address_of(self->f140));
        put(game, self + 0x1C4u, 0u);
        put(game, self + 0x1C0u, 0u);
        size->f4 = 0u;
        size->f8 = 0u;
        size->fC = 0u;
        request->f15 = 0u;
        self->state = 1u;
        (void)RecursiveLock_release(game, lock);
        (void)build_file_path(game, request, address_of(path), 0x80u);
        const Ptr<Object_08AC04B4_4> candidate = self + 0x1A0u;
        const Ptr<Object_08AC04B4_4> extra = (candidate->f0 != 0u && candidate->f4 != 0u) ? candidate : nullptr;
        (void)func_08ACCCA0(game);
        (void)open_movie_stream(game, player, address_of(path), extra);
        if (func_08ACCCA8(game, player) != 0u && try_set_state(game, self, 2u) != 0u) {
            (void)func_08ACCD2C(game, player);
            (void)start_record_worker_once(game, player, 0u, size);
            (void)func_08ACCDFC(game);
            if (func_08ACCC60(game, player) != 0u) {
                (void)start_element_threads_once(game, player, word(game, self + 0x784u), self + 0xA0u);
                (void)func_08ACCC50(game);
                const u32 state = func_08ACCC60(game, player);
                request->f15 = state;
            }
            (void)RecursiveLock_acquire(game, lock);
            (void)set_all_entry_values(game, player, request->f18);
            (void)set_third_status_flag(game, self, 1u);
            (void)RecursiveLock_release(game, lock);
            (void)set_first_status_flag(game, self, 1u);
            (void)wait_for_signal_locked(game, address_of(self->signal));
            (void)func_08ACE760(game, player);
            (void)set_third_status_flag(game, self, 0u);
        }
        (void)try_set_state(game, self, 3u);
        (void)tear_down_mpeg_player(game, player);
    }
}

// 0x08A13E20 (a0 = object): block = 0x08A5BC20(0x7C0, 4); 0x08A12C54(block) (its result is v0 and is not stored); the word `block`
// (s0, set in the delay slot of that call) is stored at the frame's bottom, then 0x089C15F4(object, sp) returns v0.
GT_FUNCTION(0x08A13E20u, create_and_attach_block_2, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A12AE0> block = allocate_memory(game, 0x7C0u, 4u);
    Class_08CD0418_construct(game, block);
    put(game, frame.at(0u), block);
    return func_089C15F4(game, self, frame.at(0u));
}

} // namespace gt::game
