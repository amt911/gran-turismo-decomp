// Functions from 08A40000 on, in address order.
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A40024u, func_08A40024, Word, (Game &game, Ptr<mGameInputData> self)) {
    self->method_table = methods_of_mGameInputData;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A40034u, mGameInputData_destroy, Word, (Game &game, Ptr<mGameInputData> self)) {
    self->method_table = methods_of_mGameInputData;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A40044u, mGameInputData_destroy_and_free, Void, (Game &game, Ptr<mGameInputData> self)) {
    self->method_table = methods_of_mGameInputData;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// 0x08A40104: stores the vtable 0x08CD12A0, releases the shared string at +0x108, then calls 0x08A780B0(self).
GT_FUNCTION(0x08A40104u, mGamePort_destroy, Word, (Game &game, Ptr<mGamePort> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<mGamePort> self = value;
        const u32 characters = self->f108;
        const u32 header = characters - 0xCu;
        self->method_table = methods_of_mGamePort;
        if (header != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, header);
        }
        return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
}

// 0x08A40178: the release_inner_block shape with link 0x108, vtable 0x08CD12A0, finish 0x08A780B0.
GT_FUNCTION(0x08A40178u, mGamePort_destroy_2, Word, (Game &game, Ptr<mGamePort> self)) {
    GT_FRAME(0x20u);
    const u32 inner = self->f108;
    const u32 block = inner - 0xCu;
    self->method_table = methods_of_mGamePort;
    if (block != &g_empty_string_sentinel) {
        const s32 status = static_cast<s32>(exchange_and_add(game, inner - 4u, 0xFFFFFFFFu));
        if (status <= 0) String_free_block(game, block);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A401ECu, mGamePort_construct, Void, (Game &game, Ptr<mGamePort> self)) {
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = methods_of_mGamePort;
        self->f14 = 0u;
        String_copy(game, self + 0x108u, &g_gameport_string);
    }
    build_packet(game, self + 0x18u, 0u, 0u, 0u, 0u);
}

GT_FUNCTION(0x08A40244u, mGamePort_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mGamePort> object = allocate_memory(game, 0x10Cu, 0x4u);
    mGamePort_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A40294u, mGamePort_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mGamePort_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x08A402D4 (size 0x10C): mGamePort_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A402D4u, mGamePort_new_object_2, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<mGamePort> object = allocate_memory(game, 0x10Cu, 4u);
    mGamePort_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, container, frame.at(0u));
}

// 0x08A40324 (a0 = self): 0x08A76ACC(self); vtable 0x08CD12A0; self+0x14 = 0; 0x08B88F44(self+0x108, 0x08CF6848);
// tail call 0x08B215B8(self+0x18, 0, 0, 0, 0): a0-a3 and t0 carry the arguments.
GT_FUNCTION(0x08A40324u, mGamePort_construct_2, Word, (Game &game, Ptr<mGamePort> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mGamePort;
    self->f14 = 0u;
    String_copy(game, self + 0x108u, &g_gameport_string);
    frame.close();
    return build_packet(game, self + 0x18u, 0u, 0u, 0u, 0u);
}

// Opens a widget: runs its virtual hook with a name, swaps its resource and registers three handlers.
GT_FUNCTION(0x08A40524u, mGameInputData_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0880FA20_table> table = self->method_table;
    const u32 hook = table->registration_method;
    String_from_text(game, frame.at(4u), text_08CADA84, frame.at(1u));
    call_address(game, hook, {self, frame.at(4u)});
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, header);
    }
    const Ptr<Object_08808D54> resource = hObject_the_class(game);
    if (resource != 0u) gt_core_object_retain_weak(game, resource);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, resource);
    register_attribute_with_one_handler(game, self, text_08CADAA8, 0x08A3FAD8u, 0u);
    register_attribute_with_one_handler(game, self, text_08CADAB0, 0x08A3FB80u, 0u);
    return register_attribute_with_one_handler(game, self, text_08CADAF0, 0x08A406E4u, 0u);
}

GT_FUNCTION(0x08A40AD0u, mDomNode_the_class, Word, (Game &game)) {
    return g_mdomnode_class;
}

GT_FUNCTION(0x08A40ADCu, mDomNodeList_the_class, Word, (Game &game)) {
    return g_mdomnodelist_class;
}

GT_FUNCTION(0x08A40AE8u, mDomNode_holder_class, Word, (Game &game)) {
    return mDomNode_the_class(game);
}

GT_FUNCTION(0x08A40AF0u, mDomNode_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mdomnode_class = result;
    return result;
}

GT_FUNCTION(0x08A40B14u, mDomNode_forget_class, Word, (Game &game)) {
    g_mdomnode_class = 0u;
    return ((data_dom_node_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A40B20u, mDomNodeList_holder_class, Word, (Game &game)) {
    return mDomNodeList_the_class(game);
}

GT_FUNCTION(0x08A40B28u, mDomNodeList_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mdomnodelist_class = result;
    return result;
}

GT_FUNCTION(0x08A40B4Cu, mDomNodeList_forget_class, Word, (Game &game)) {
    g_mdomnodelist_class = 0u;
    return ((data_dom_list_class_id) & 0xFFFF0000u);
}

// func_08A40BF8(this) -> the number of words between +0x14 and +0x18 (a vector's size).
GT_FUNCTION(0x08A40BF8u, func_08A40BF8, Word, (Game &game, Ptr<Object_08A40BF8> self)) {
    const Ptr<u32> inner = self->begin;
    return static_cast<u32>(static_cast<s32>(self->end - inner) >> 2);
}

GT_FUNCTION(0x08A40C0Cu, func_08A40C0C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A40C14u, func_08A40C14, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A40C1Cu, func_08A40C1C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A40C24u, func_08A40C24, Void, (Game &game, u32 target, Ptr<u32> source)) {
    Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A40C2Cu, func_08A40C2C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A40C34u, func_08A40C34, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A40C3Cu, func_08A40C3C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A40C44u, func_08A40C44, Void, (Game &game, Ptr<u32> target, Ptr<u32> source)) {
    Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A40C4Cu, mDomNodeList_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A40C4C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mDomNodeList_holder_class(game);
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

GT_FUNCTION(0x08A40CF8u, mDomNodeList_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mDomNodeList_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A40D38u, mDomNodeList_holder_from_2, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, slot, &g_empty_holder);
    }
    return mDomNodeList_take_or_empty(game, slot, object);
}

GT_FUNCTION(0x08A40D78u, mDomNodeList_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A40D78_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->record;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = mDomNodeList_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->record);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A40DE4u, mDomNode_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A40DE4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mDomNode_holder_class(game);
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

GT_FUNCTION(0x08A40E90u, mDomNode_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mDomNode_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A40ED0u, mDomNode_holder_from_2, Word, (Game &game, Ptr<u32> object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, object, &g_empty_holder);
    }
    return mDomNode_take_or_empty(game, object, argument_value);
}

GT_FUNCTION(0x08A40F10u, mDomNode_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A40F10_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->record;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = mDomNode_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->record);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A41088u, mDomNodeList_construct, Void, (Game &game, Ptr<mDomNodeList> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    const Ptr<Object_08A41088_tail> tail = address_of(self->f14);
    self->method_table = methods_of_mDomNodeList;
    self->f14.f0 = 0u;
    tail->f8 = 0u;
    tail->f4 = 0u;
}

GT_FUNCTION(0x08A410C8u, mDomNodeList_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mDomNodeList> object = allocate_memory(game, 0x20u, 0x4u);
    mDomNodeList_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

// 0x08A41118 (size 0x20): mDomNodeList_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A41118u, mDomNodeList_new_object_2, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<mDomNodeList> object = allocate_memory(game, 0x20u, 4u);
    mDomNodeList_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, container, frame.at(0u));
}

// 0x08A41168 (a0 = this): base constructor 0x08A76ACC, then its own vtable at +0 and +0x14 / +0x18 / +0x1C cleared;
// v0 is left holding the vtable.
GT_FUNCTION(0x08A41168u, mDomNodeList_construct_2, Word, (Game &game, Ptr<mDomNodeList> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mDomNodeList;
    const Ptr<Object_08A41088_tail> link = address_of(self->f14); // v1 = s0 + 0x14, the base of the three cleared words
    self->f14.f0 = 0u;
    link->f8 = 0u;
    link->f4 = 0u;
    return methods_of_mDomNodeList;
}

// 0x08A411A8 (a0 = object with a word vector at +0x14/+0x18, a1 = holder pointer, a2 = a value): the holder's
// index (virtual +0x3C) picks an element of the vector (each 4 bytes); a negative index leaves v0 = the index
// and an index past the end leaves v0 = the vector's begin (the asm's v0 at that point); otherwise
// mDomNode_holder_from(sp, a2) fills a value object that gt_core_holder_reset assigns to the element unless it is the frame
// address, and gt_core_holder_destroy releases it.
GT_FUNCTION(0x08A411A8u, mDomNodeList_set_item, Word, (Game &game, Ptr<mDomNodeList> self, Ptr<Object_08A411A8_1> holder_ref, u32 argument_value)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A411A8_holder> holder = holder_ref->holder;
    if (holder == 0u) gt_core_null_object_check(game);
    const s32 index = static_cast<s32>((result = call_pointer(game, holder->method_table->f3C, {holder}).v0));
    if (index < 0) return result;
    const u32 begin = self->f14.f0;
    const u32 end = self->f14.f4;
    const u32 element = begin + (static_cast<u32>(index) << 2);
    const s32 count = static_cast<s32>(end - begin) >> 2;
    if (!(index < count)) {
        return begin;
    }
    mDomNode_holder_from(game, &local_0, argument_value);
    if (element != address_of(local_0)) gt_core_holder_reset(game, element, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// get_item_or_default(out, source, i) -> out: func_08A40C24(out, &element i of source's vector at +0x14) for a
// valid i, else func_08A40C14(out, kLookupTable).
GT_FUNCTION(0x08A41258u, get_item_or_default, Void, (Game &game, u32 out, Ptr<Object_08A40BF8> source, u32 index)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    const auto i = static_cast<s32>(index);
    const Ptr<u32> begin = source->begin;
    GT_FRAME(0x10u);
    if (i >= 0 && i < (static_cast<s32>(source->end - begin) >> 2))
        (void)func_08A40C24(game, out, begin + (index << 2));
    else
        (void)func_08A40C14(game, out, kLookupTable);
}

// mDomNodeList_get_item(value *out, a, holder) -> out: out = get_item_or_default(a, the held object's virtual +0x3C).
GT_FUNCTION(0x08A412C4u, mDomNodeList_get_item, Word, (Game &game, Ptr<mDomNodeList> out, Ptr<Object_08A40BF8> a, Ptr<Object_08A412C4_2> holder)) {
    const Ptr<Object_08A412C4_object> object = holder->f0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 other = call_pointer(game, object->method_table->f3C, {object}).v0;
    (void)get_item_or_default(game, address_of(local_0), a, other);
    (void)Holder_copy_3(game, out, &local_0);
    (void)gt_core_holder_destroy(game, &local_0);
    return out;
}

GT_FUNCTION(0x08A4148Cu, mDomNodeList_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mDomNodeList_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// mDomNodeList_size(holder *out): out = an int value (adhoc_new_integer_object) of func_08A40BF8 of the object
// mDomNodeList_holder_from gives.
GT_FUNCTION(0x08A414CCu, mDomNodeList_size, Void, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)mDomNodeList_holder_from(game, &local_0, source);
    const Ptr<Object_08A40BF8> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)adhoc_new_integer_object(game, address_of(local_4), func_08A40BF8(game, object));
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

// 0x08A41554 (a0 = object returned and read at +0, a1 = list): walks the list from *(a1+0x38) to the sentinel
// a1+0x30; for each node builds a temporary from its +0x10 and pushes it into the vector at (*(a0))+0x14.
GT_FUNCTION(0x08A41554u, collect_names_into_array, Void, (Game &game, Ptr<u32> self, Ptr<Object_08A40FB0_1> container)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, sp, 0u);
    hArray_new_object(game, self);
    Ptr<Object_08A41554_node> node = word(game, container + 0x38u);
    const u32 sentinel = container + 0x30u;
    while (node != sentinel) {
        const Ptr<Object_08A8220C> object = *self;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08B8A03C> member = address_of(object->container);
        StringObject_make(game, &sp, address_of(node->name));
        bool empty_slot = false;  // begin == 0: a1 / a2 = sp stay set from the branch delay slots until 0x08A5B9EC
        const Ptr<Object_08B859C4_1> begin = member->end;
        const u32 end = member->capacity;
        if (begin != end) {
            if (begin != 0u) {
                Holder_copy_3(game, begin, &sp);  // a2 = sp is set in the beq's delay slot
                member->end = member->end + 4u;
            } else {
                member->end = 4u;
                empty_slot = true;
            }
        } else {
            insert_into_holder_vector(game, member, begin, &sp);  // a1 = the vector begin, a2 = sp (delay slot)
        }
        if (empty_slot) gt_core_holder_destroy(game, &sp);
        else gt_core_holder_destroy(game, &sp);
        node = func_08B5F16C(game, node);
    }
}

GT_FUNCTION(0x08A416BCu, collect_keys_into_array, Void, (Game &game, Ptr<u32> self, Ptr<Object_08A40FB0_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 sentinel = source + 0x18u;
    (void)hArray_new_object(game, self);
    Ptr<Object_08A416BC_node> node = pointer_cast<Object_08A416BC_node>(source->map.string_tree.leftmost.leftmost);
    if (node != sentinel) {
        do {
            const Ptr<Object_08A8220C> holder = *self;
            if (holder == 0u) (void)gt_core_null_object_check(game);
            const Ptr<Object_08B8A03C> vector = address_of(holder->container);
            (void)StringObject_make(game, &temporary, address_of(node->key));
            const Ptr<Object_08B859C4_1> end = vector->end;
            const u32 limit = vector->capacity;
            if (end == limit) {
                (void)insert_into_holder_vector(game, vector, end, &temporary);
            } else {
                if (end != 0u) (void)Holder_copy_3(game, end, &temporary);
                vector->end = vector->end + 4u;
            }
            (void)gt_core_holder_destroy(game, &temporary);
            node = func_08B5F16C(game, node);
        } while (node != sentinel);
    }
}

// MDomNode_getAttributeMap(holder *out): out = build_attribute_map of the map mDomNode_holder_from gives (asserting 0x08CADBFC).
GT_FUNCTION(0x08A41B28u, MDomNode_getAttributeMap, Void, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)mDomNode_holder_from(game, &local_0, source);
    const Ptr<mDomNode> map = local_0;
    if (map == 0u) (void)gt_core_null_object_check(game);
    (void)build_attribute_map(game, pointer_cast<Object_08A419E0>(&local_4), map);
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

// Builds a child through the object's virtual factory from a string and installs it with its callbacks.
GT_FUNCTION(0x08A4221Cu, mDomNodeList_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x30u);
    const u32 factory = self->method_table->registration_method;
    String_from_text(game, frame.at(0x4u), text_08CADBCC, frame.at(0x1u));
    call_pointer(game, factory, {self, frame.at(0x4u)});
    const u32 text = word(game, frame.at(0x4u));
    const u32 rep = text - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, rep);
    }
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A4148Cu);
    const Ptr<Object_08808D54> child = hObject_the_class(game);
    if (child != 0u) gt_core_object_retain_weak(game, child);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, child);
    register_native_method(game, self, text_08CADCF8, 0x08A41414u);
    register_native_method(game, self, text_08CADCCC, 0x08A424A0u);
    register_native_method(game, self, text_08CADCD4, 0x08A424A0u);
    return register_attribute_with_one_handler(game, self, text_08CADD00, 0x08A414CCu, 0u);
}

// 0x08A42370 (a0 = the object, a1 = a source, a2 / a3 = two values passed on; returns a0): the object's first word is set to the link
// 0x08D74FDC (the sentinel 0x08D74FD0 + 0xC). Then, for each index below the count 0x08A40BF8(source) returns: 0x08A41258 fills a pointer
// (frame+4), a null pointer is reported through 0x08A5BB7C, 0x08A425E4 works on that pointer with a2 / a3, and 0x08B89054 on the object and
// frame+8. A node in frame+8 that is not the sentinel goes through 0x08B60804 and, when that returns 0 or less, 0x08B8542C. 0x08A5B9EC
// closes each index.
GT_FUNCTION(0x08A42370u, serialize_items_to_xml, Void, (Game &game, Ptr<Object_08A42370> self, Ptr<Object_08A40BF8> source, Ptr<u32> arg2, u32 arg3)) {
    const u32 sentinel = &g_empty_string_sentinel;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    self->string = sentinel + 0xCu;
    u32 index = 0u;
    for (;;) {
        const u32 count = func_08A40BF8(game, source);
        const u32 current = index;
        index += 1u;
        if (static_cast<s32>(current) >= static_cast<s32>(count)) break;
        get_item_or_default(game, address_of(local_4), source, current);
        const Ptr<Object_08A40FB0_1> pointer = local_4;
        if (pointer == 0u) gt_core_null_object_check(game);
        serialize_to_xml(game, &local_8, pointer, arg2, arg3);
        append_byte_string_in_place(game, pointer_cast<Object_08B89054>(self), pointer_cast<Object_08B89054_1>(&local_8));
        const u32 node = local_8;
        const u32 cell = node - 0xCu;
        if (cell != sentinel) {
            const u32 released = exchange_and_add(game, node - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(released) <= 0) String_free_block(game, cell);
        }
        gt_core_holder_destroy(game, &local_4);
    }
}

GT_FUNCTION(0x08A431F8u, mDomNode_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mDomNode> object = allocate_memory(game, 0x48u, 0x4u);
    mDomNode_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A43248u, mDomNode_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mDomNode_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x089A4070: a list head at +0x13C (self-linked), a frame record {vtable 0x08CCE7C0, this} handed to the virtual at slot 0x134,
// then move_focus_in_direction(this, 1, 0.0, 0.0) unless get_focused_widget(this) answers non-zero.
// 0x089FD8B0: vtable at +0, then for each node of the list at this + 4 (head at +8): the payload at node+0x14 gets its virtual
// (slot 4); the node is stepped by tree_increment. Tail call destroy_list_holder_tree_nodes(this + 4, this + 0xC's last word).
// 0x08A436A0: scope: mDomNode_new_object fills the frame slot, null-checked; String_assign(object + 0x44, a2); push_or_erase_by_key(a0, a1, slot); slot destroyed.
GT_FUNCTION(0x08A436A0u, set_string_item_by_key, Void, (Game &game, Ptr<mDomNode> self, Ptr<u32> second, Ptr<u32> third)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    mDomNode_new_object(game, &local_0);
    const Ptr<Object_08A436A0_object> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    String_assign(game, address_of(object->string_value), third);
    push_or_erase_by_key(game, self, second, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

// 0x08A43BC8 (size 0x48): mDomNode_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A43BC8u, mDomNode_new_object_2, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<mDomNode> object = allocate_memory(game, 0x48u, 4u);
    mDomNode_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, container, frame.at(0u));
}

// 0x08A43C18 (a0 = this): the vtable, the two list headers at +0x14 and +0x2C pointing at their own fields, +0x44 = 0x08D74FDC.
GT_FUNCTION(0x08A43C18u, mDomNode_construct_2, Word, (Game &game, Ptr<mDomNode> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mDomNode;
    const Ptr<Object_0896BF44> head1 = address_of(self->item_map);
    const Ptr<Object_08B87B60> head2 = self + 0x2Cu;
    const Ptr<Object_08B5F174> node1 = address_of(self->item_map.string_tree);
    const u32 node2 = self + 0x30u;
    head1->string_tree.entry.f0 = 0u;
    head1->string_tree.rightmost.f0 = node1;
    head1->string_tree.node_colour = 0u;
    head1->string_tree.parent.root = 0u;
    head1->string_tree.leftmost.leftmost = node1;
    head2->f10 = node2;
    head2->f4 = 0u;
    head2->f14 = 0u;
    head2->f8 = 0u;
    head2->fC = node2;
    put(game, self + 0x44u, &g_empty_string_table);
    return &g_empty_string_table;
}

GT_FUNCTION(0x08A43C90u, mCipher_the_class, Word, (Game &game)) {
    return g_mcipher_class;
}

GT_FUNCTION(0x08A43C9Cu, mCipher_holder_class, Word, (Game &game)) {
    return mCipher_the_class(game);
}

GT_FUNCTION(0x08A43CA4u, mCipher_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mcipher_class = result;
    return result;
}

GT_FUNCTION(0x08A43CC8u, mCipher_forget_class, Word, (Game &game)) {
    g_mcipher_class = 0u;
    return ((data_cipher_class_id) & 0xFFFF0000u);
}

// 0x08A43CD4: 0x08A76ACC(a0) then the vtable 0x08CD0E60 at +0.
GT_FUNCTION(0x08A43CD4u, mCipher_construct, Word, (Game &game, Ptr<mCipher> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mCipher;
    return methods_of_mCipher;
}

// 0x08A43D04: the same body as 0x08A43CD4 (a second constructor of the same class).
GT_FUNCTION(0x08A43D04u, mCipher_construct_2, Word, (Game &game, Ptr<mCipher> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mCipher;
    return methods_of_mCipher;
}

GT_FUNCTION(0x08A43D34u, mCipher_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_cipher_class_record, text_08CADD30, 0x14u, 0x08A43CA4u, 0x08A443D4u, 0x08A43CC8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A43D90u, mCipher_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A43D90_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mCipher_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A43EA8u, func_08A43EA8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A43EB0u, func_08A43EB0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A43EB8u, func_08A43EB8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A43EC0u, func_08A43EC0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A43EC8u, mCipher_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mCipher_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A43F08u, mCipher_holder_from_2, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, slot, &g_empty_holder);
    }
    return mCipher_take_or_empty(game, slot, object);
}

GT_FUNCTION(0x08A43F48u, func_08A43F48, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A43F54u, func_08A43F54, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

} // namespace gt::game
