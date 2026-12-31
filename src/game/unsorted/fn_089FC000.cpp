// Functions from 089FC000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089FC45Cu, mFBox_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_f_box_class_record, text_08CA86B4, 0x120u, 0x089FB8E8u, 0x089FC8B0u, 0x089FB90Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089FC4B8u, mFBox_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089FC4B8_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mFBox_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089FC5D0u, func_089FC5D0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D868(game, target, source);
}

GT_FUNCTION(0x089FC5D8u, func_089FC5D8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D868(game, target, source);
}

GT_FUNCTION(0x089FC5E0u, func_089FC5E0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D858(game, target, source);
}

GT_FUNCTION(0x089FC5E8u, func_089FC5E8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D858(game, target, source);
}

GT_FUNCTION(0x089FC5F0u, mFBox_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A0D868(game, out, &g_empty_holder);  // a holder that holds nothing
    mFBox_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089FC630u, mFBox_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A0D868(game, self, &g_empty_holder);
    }
    return mFBox_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x089FC6C0u, mFBox_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mBox> object = allocate_memory(game, 0x120u, 0x4u);
    mFBox_construct(game, object);
    put(game, frame.at(0u), object);
    func_08A0D868(game, out, frame.at(0u));
}

GT_FUNCTION(0x089FC710u, mFBox_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mFBox_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// mFBox_destroy_2(this): vtable 0x08CC79C0, +0x38 = 0x08CC7C18, then mBox_destroy_2(this) (tail call).
GT_FUNCTION(0x089FC750u, mFBox_destroy_2, Word, (Game &game, Ptr<mFBox> self)) {
    self->secondary_method_table = methods_08CC7C18;
    self->method_table = methods_of_mFBox;
    return mBox_destroy_2(game, pointer_cast<mBox>(self));
}

GT_FUNCTION(0x089FC76Cu, mFBox_destroy, Word, (Game &game, Ptr<mFBox> self)) {
    self->secondary_method_table = methods_08CC7C18;
    self->method_table = methods_of_mFBox;
    return mBox_destroy_2(game, pointer_cast<mBox>(self));
}

GT_FUNCTION(0x089FC788u, mFBox_destroy_and_free, Void, (Game &game, Ptr<mFBox> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mFBox;
        self->secondary_method_table = methods_08CC7C18;
        mBox_destroy_2(game, pointer_cast<mBox>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089FC8BCu, mExternalNode_the_class, Word, (Game &game)) {
    return g_m_external_node_class;
}

GT_FUNCTION(0x089FC8C8u, mExternalNode_holder_class, Word, (Game &game)) {
    return mExternalNode_the_class(game);
}

GT_FUNCTION(0x089FC8D0u, mExternalNode_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_external_node_class = result;
    return result;
}

GT_FUNCTION(0x089FC8F4u, mExternalNode_forget_class, Word, (Game &game)) {
    g_m_external_node_class = 0u;
    return ((data_external_node_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089FC900u, func_089FC900, Word, (Game &, u32 self)) {
    return self + 100u;
}

GT_FUNCTION(0x089FC908u, mExternalNode_call_member, Word, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_089FC908_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089FC908_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089FC908_slot> slot = object->method_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// func_0886B120 with other constants:
GT_FUNCTION(0x089FCA10u, func_089FCA10, Word, (Game &game, Ptr<Object_089FCA10> self)) {
    return word(game, self->f64 + 4294967284u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x089FCA20u, mExternalNode_copy_from, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_0896E9F4_1> other)) {
    {
        GT_FRAME(0x10u);
        mNode_copy_from(game, pointer_cast<mNode>(self), other);
    }
    if (other != 0u) String_assign(game, self + 0x64u, address_of(other->f64));
}

GT_FUNCTION(0x089FCA70u, func_089FCA70, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<u32> source)) {
    String_assign(game, self + 100u, source);
}

GT_FUNCTION(0x089FCA78u, mExternalNode_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089FCA78_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mExternalNode_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089FCAE4u, mExternalNode_take_or_empty, Void, (Game &game, u32 out, Ptr<Object_089FCAE4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = mExternalNode_holder_class(game);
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

GT_FUNCTION(0x089FCB90u, func_089FCB90, Word, (Game &game, u32 target, u32 source)) {
    return func_089BAC44(game, target, source);
}

GT_FUNCTION(0x089FCB98u, func_089FCB98, Void, (Game &game, u32 holder, u32 source)) {
    func_089BAC44(game, holder, source);
}

// Notifies the member at +0x4C through a temporary holder, then finishes the object.
GT_FUNCTION(0x089FCBA0u, mExternalNode_add_name_and_mark, Void, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_089BB9DC_1, holder, 4u);
    const Ptr<Object_08808D54> member = self->parent;
    if (member != 0u) {
        local_0 = self;
        func_089FCB98(game, address_of(holder), address_of(local_0));
        add_object_name_to_list(game, member, &holder);
        gt_core_holder_destroy(game, pointer_cast<u32>(&holder));
        mNode_mark_and_lookup_in_scene(game, self);
    } else {
        mNode_mark_and_lookup_in_scene(game, self);
    }
}

GT_FUNCTION(0x089FCC08u, func_089FCC08, Word, (Game &game, u32 target, u32 source)) {
    return func_089BAC34(game, target, source);
}

GT_FUNCTION(0x089FCC10u, func_089FCC10, Void, (Game &game, u32 target, Ptr<Object_089BB9DC_1> source)) {
    func_089BAC34(game, target, source);
}

GT_FUNCTION(0x089FCC18u, mExternalNode_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089BAC44(game, out, &g_empty_holder);  // a holder that holds nothing
    mExternalNode_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089FCC58u, mExternalNode_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_089BAC44(game, out, &g_empty_holder);  // a holder that holds nothing
    mExternalNode_take_or_empty(game, out, source);
}

// 0x089FCC98 (a0 = this, a1): base 0x089BB804, vtables 0x08CC7808 / +0x38 = 0x08CC79A4, 0x08B85EB8 into this+0x64 and
// sp+4, 0x08A5D414(this+0x68, 0x08CF6ED8), 0x089FCA70(this, sp+4); word(sp+4)-0xC compared with 0x08D74FD0, else
// 0x08B60804(word(sp+4)-4, -1) and 0x08B8542C(word(sp+4)-0xC, sp) when it answers <= 0.
// v0 = 0x08D74FD0 on the sentinel path, else 0x08B60804's result, else 0x08B8542C's.
GT_FUNCTION(0x089FCC98u, mExternalNode_construct_2, Void, (Game &game, Ptr<Object_08808D54> self, u32 arg)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, first, 4u);
    mNode_construct(game, pointer_cast<mNode>(self));
    self->method_table = pointer_cast<Object_0880FA20_table>(methods_of_mExternalNode);
    put(game, self + 0x38u, methods_08CC79A4);
    String_from_text(game, self + 0x64u, arg, frame.at(2u));
    func_08A5D414(game, self + 0x68u, &g_empty_holder);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&first), arg, frame.at(1u));
    func_089FCA70(game, self, &first);
    const u32 value = first;
    if (value - 0xCu == &g_empty_string_sentinel) return;
    const u32 checked = exchange_and_add(game, value - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(checked) > 0) {
        return;
    }
    String_free_block(game, value - 0xCu);
}

// 0x089FCE28: allocates a 0x6C-byte object filled with 4 (0x08A5BC20), builds it with 0x089FCD60(allocated, second), then hands it to
// 0x089BAC44(self, &allocated).
GT_FUNCTION(0x089FCE28u, mExternalNode_new_object_for, Void, (Game &game, u32 self, u32 second)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08808D54> allocated = allocate_memory(game, 0x6Cu, 4u);
    mExternalNode_construct(game, allocated, second);
    put(game, frame.at(0u), allocated);
    func_089BAC44(game, self, frame.at(0u));
}

GT_FUNCTION(0x089FCE88u, create_external_node, Void, (Game &game, u32 self)) {
    std::initializer_list<u32> arguments = {data_external_node_argument};
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    u32 list[8] = {address_of(local_0)};
    unsigned count = 1;
    for (const u32 argument : arguments) list[count++] = argument;
    switch (count) {
    case 2: (void)mExternalNode_new_object_for(game, list[0], list[1]); break;
    case 3: (void)mExternalNode_new_object_for(game, list[0], list[1]); break;
    case 4: (void)mExternalNode_new_object_for(game, list[0], list[1]); break;
    default: (void)mExternalNode_new_object_for(game, list[0], list[1]); break;
    }
    if (self != address_of(local_0)) (void)gt_core_holder_reset(game, self, local_0);
    (void)gt_core_holder_destroy(game, &local_0);
}

// 0x089FCF30 (a0 = the object, a destructor): vtable 0x08CC7808 at +0 and 0x08CC79A4 at +0x38, the holder at +0x68
// destroyed, and the block at +0x64 released (its -0xC not being the shared empty 0x08D74FD0: exchange_and_add(block - 4,
// -1) and, unless that answered positive, String_free_block(block - 0xC, sp)); mNode_destroy_2(self) ends it.
GT_FUNCTION(0x089FCF30u, mExternalNode_destroy_2, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_0880FA20_table>(methods_of_mExternalNode);
    put(game, self + 0x38u, methods_08CC79A4);
    gt_core_holder_destroy(game, self + 0x68u);
    const u32 block = word(game, self + 0x64u);
    const u32 shared = block - 0xCu;
    if (shared != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, block - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, shared);
        }
    }
    return mNode_destroy_2(game, pointer_cast<mNode>(self));
}

// mExternalNode_destroy(self), a destructor: vtable 0x08CC7808 at +0, 0x08CC79A4 at +0x38, the string at +0x68 destroyed, and the
// reference-counted block at +0x64 (0x08D74FD0 is the shared empty one) released when exchange_and_add(block - 4) answers
// non-positive through String_free_block(block - 0xC, temporary); mNode_destroy_2(self) ends it.
GT_FUNCTION(0x089FCFB8u, mExternalNode_destroy, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_0880FA20_table>(methods_of_mExternalNode);
    put(game, self + 0x38u, methods_08CC79A4);
    gt_core_holder_destroy(game, self + 0x68u);
    const u32 data = word(game, self + 0x64u);
    if (data - 0xCu != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, data - 0xCu);
        }
    }
    return mNode_destroy_2(game, pointer_cast<mNode>(self));
}

GT_FUNCTION(0x089FD3E4u, func_089FD3E4, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_external_node_map_root;
    StringTree_erase_subtree(game, &g_external_node_property_map, argument_value);
}

GT_FUNCTION(0x089FD434u, func_089FD434, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_external_node_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089FD478u, func_089FD478, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_external_node_property_map(game);
    }
    func_089FD2C0(game, object);
}

// Walks the circular list until it is back at its head.
GT_FUNCTION(0x089FD58Cu, walk_circular_list, Word, (Game &game, Ptr<Object_089FD58C> head)) {
    Ptr<Object_089FD58C_result> node = head->next;
    if (node != head) {
        node = node->f0;
        while (head != node) node = node->f0;
    }
    return node;
}

// dispatch_to_class_handler(this, x) -> the handler registered (tree at +0x4, find_class_handler_node) for x's class (virtual
// +0x24) or the nearest base class (+0x38 chain), called as its virtual +0x8(this, x); 0 when none.
GT_FUNCTION(0x089FD6E0u, dispatch_to_class_handler, Word, (Game &game, u32 self, Ptr<Object_089FD6E0_1> x)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<Object_089FD6E0_type> type = call_pointer(game, x->method_table->f24, {x}).v0;
    local_0 = type;
    while (type != 0u) {
        const Ptr<Object_08B5F174> found = find_class_handler_node(game, self + 0x4u, address_of(local_0));
        if (found != self + 0x8u) {
            const Ptr<Object_08A5D460> handler = found->entry.key;
            return call_pointer(game, handler->method_table->f8, {handler, self, x}).v0;
        }
        type = word(game, local_0 + 0x38u);
        if (type != 0u && type->f4 == 0u) type = 0u;
        local_0 = type;
    }
    return 0u;
}

// destroy_tree_object_registry(this): destructor of a registry — vtable 0x08CCFD88, each tree node's object (+0x14)
// deleted (virtual +0x4), then the tree at +0x4 erased (destroy_list_holder_tree_nodes).
GT_FUNCTION(0x089FD82Cu, destroy_tree_object_registry, Void, (Game &game, Ptr<Object_089FD794> self)) {
    self->method_table = methods_08CCFD88;
    const u32 header = self + 0x8u;
    {
        GT_FRAME(0x10u);
        for (Ptr<Object_089FD794_node> node = pointer_cast<Object_089FD794_node>(self->list.fC); node != header; node = tree_increment(game, pointer_cast<Object_08B5F100>(node))) {
            const u32 object = node->f14;
            if (object != 0u) (void)call_slot(game, object, 0x4u, {object});
        }
    }
    destroy_list_holder_tree_nodes(game, address_of(self->list), self->list.f8);
}

// 0x089FD8B0 (a0 = object): stores the vtable word, then walks the list at +0x10 down to the sentinel a0 + 8, calling
// the virtual at +4 of each node's word +0x14 and advancing with 0x08B5F100(node); then tail-calls 0x08BF913C with
// (a0 + 4, word(a0 + 0xC)) — note the advance's result is what sits in v0 when the loop ends.
GT_FUNCTION(0x089FD8B0u, Class_08CCFD88_destroy, Void, (Game &game, Ptr<Object_089FD794> self)) {
    const Ptr<Object_08BF913C> list = address_of(self->list);  // s2
    const u32 sentinel = self + 8u;  // s1
    GT_FRAME(0x10u);
    self->method_table = methods_08CCFD88;
    Ptr<Object_089FD8B0_node> node = list->fC;
    while (node != sentinel) {
        const Ptr<Object_089FD8B0_inner> inner = node->f14;
        if (inner != 0u) {
            const Ptr<Object_089FD8B0_table> table = inner->method_table;
            call_pointer(game, table->method, {inner});
        }
        node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
    }
    const u32 argument_value = list->f8;
      // v0: the sentinel, at the jump
    frame.close();
    destroy_list_holder_tree_nodes(game, list, argument_value);
}

GT_FUNCTION(0x089FD934u, mEvent_the_class, Word, (Game &game)) {
    return g_m_event_class;
}

GT_FUNCTION(0x089FD940u, mEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_event_class = result;
    return result;
}

GT_FUNCTION(0x089FD964u, mEvent_forget_class, Word, (Game &game)) {
    g_m_event_class = 0u;
    return ((data_event_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089FD970u, mEvent_holder_class, Word, (Game &game)) {
    return mEvent_the_class(game);
}

// mEvent_construct(this): the base constructor SlotObject_construct(this), then the vtable and two cleared words;
// mNodeEvent_construct(this, x): mEvent_construct(this), x at +0x1C and the derived vtable.
GT_FUNCTION(0x089FD978u, mEvent_construct, Void, (Game &game, Ptr<Object_089FD978> self)) {
    constexpr u32 kVtable8D28 = methods_of_mEvent;
    {
        GT_FRAME(0x10u);
        (void)SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = kVtable8D28;
    self->f18 = 0u;
    self->f14 = 0u;
}

GT_FUNCTION(0x089FD9E8u, mEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_event_class_record, text_08CA87C0, 0x1Cu, 0x089FD940u, 0x089FDF74u, 0x089FD964u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089FDA44u, mEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089FDA44_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089FDAB0u, func_089FDAB0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x089FDAB8u, func_089FDAB8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x089FDAC0u, func_089FDAC0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x089FDAC8u, func_089FDAC8, Void, (Game &game, u32 target, Ptr<u32> source)) {
    Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x089FDAD0u, mEvent_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_089FDAD0_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mEvent_holder_class(game);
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

GT_FUNCTION(0x089FDB7Cu, mEvent_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mEvent_take_or_empty(game, out, source);
}

// 0x089FDC4C: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x089FDAD0(a0, a1).
GT_FUNCTION(0x089FDC4Cu, mEvent_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 other)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mEvent_take_or_empty(game, self, other);
}

GT_FUNCTION(0x089FDE00u, func_089FDE00, Word, (Game &game, Ptr<mEvent> self)) {
    self->method_table = methods_of_mEvent;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x089FDE10u, mEvent_destroy, Word, (Game &game, Ptr<mEvent> self)) {
    self->method_table = methods_of_mEvent;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x089FDE20u, mEvent_destroy_and_free, Void, (Game &game, Ptr<mEvent> self)) {
    self->method_table = methods_of_mEvent;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089FDF80u, mEnterEvent_the_class, Word, (Game &game)) {
    return g_m_enter_event_class;
}

GT_FUNCTION(0x089FDF8Cu, mEnterEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_enter_event_class = result;
    return result;
}

GT_FUNCTION(0x089FDFB0u, mEnterEvent_forget_class, Word, (Game &game)) {
    g_m_enter_event_class = 0u;
    return ((data_enter_event_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089FDFBCu, mEnterEvent_holder_class, Word, (Game &game)) {
    return mEnterEvent_the_class(game);
}

GT_FUNCTION(0x089FDFC4u, mEnterEvent_dispatch_to_target, Word, (Game &game, Ptr<mEnterEvent> self, u32 a1, Ptr<Object_089FDFC4_2> object)) {
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_089FDFC4_table> table = object->table;
    const u32 target = table->target;
    low_word_before(game, target);
    return call_pointer(game, target, {object, a1, self}).v0;
}

GT_FUNCTION(0x089FDFF0u, mEnterEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_enter_event_class_record, text_08CA8850, 0x24u, 0x089FDF8Cu, 0x089FE114u, 0x089FDFB0u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089FE120u, mEnterEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089FE120_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mEnterEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089FE238u, mEnterEvent_holder_from, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_089FF120(game, self, &g_empty_holder);
    }
    return mEnterEvent_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x089FE278u, func_089FE278, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF120(game, target, source);
}

GT_FUNCTION(0x089FE280u, func_089FE280, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF120(game, target, source);
}

GT_FUNCTION(0x089FE288u, func_089FE288, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF110(game, target, source);
}

GT_FUNCTION(0x089FE290u, func_089FE290, Word, (Game &game, u32 target, u32 source)) {
    return func_089FF110(game, target, source);
}

GT_FUNCTION(0x089FE298u, mEnterEvent_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_089FF120(game, out, &g_empty_holder);  // a holder that holds nothing
    mEnterEvent_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089FE2D8u, func_089FE2D8, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x089FE2E0u, func_089FE2E0, Void, (Game &game, u32 target, u32 source)) {
    gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x089FE2E8u, func_089FE2E8, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x089FE2F0u, func_089FE2F0, Void, (Game &game, u32 target, Ptr<u32> source)) {
    gt_core_holder_copy(game, target, pointer_cast<Object_08A5BA78_1>(source));
}

// Class_08CCFD98_construct(this, x): base Class_08CD2318_construct(this, x), the vtable, +0xC = x, bytes +0x10 = 0 / +0x11 = 1.
GT_FUNCTION(0x089FE2F8u, Class_08CCFD98_construct, Void, (Game &game, Ptr<Object_089E4B34> self, u32 x)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    }
    self->f11 = 1u;
    self->method_table = methods_08CCFD98;
    self->fC = x;
    self->f10 = 0u;
}

GT_FUNCTION(0x089FE390u, Class_08CCFD98_destroy_and_free, Void, (Game &game, Ptr<Object_089E4B34> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_08CCFD98;
            func_08A5BB5C(game, address_of(self->method_table));
        }
    }
    free_memory(game, self);
}

// func_089FE3CC(this): cancel_entry_by_key(this), then func_08A5B8B8(this), which leaves the first call's v0.
GT_FUNCTION(0x089FE3CCu, func_089FE3CC, Void, (Game &game, u32 self)) {
    {
        GT_FRAME(0x10u);
        cancel_entry_by_key(game, self);
    }
    func_08A5B8B8(game);
}

GT_FUNCTION(0x089FE3F4u, func_089FE3F4, Word, (Game &game, Ptr<Object_089E4B34> self)) {
    self->method_table = methods_08CCFD98;
    return func_08A5BB5C(game, address_of(self->method_table));
}

GT_FUNCTION(0x089FE404u, Class_08CCFD98_destroy, Word, (Game &game, Ptr<Object_089E4B34> self)) {
    self->method_table = methods_08CCFD98;
    return func_08A5BB5C(game, address_of(self->method_table));
}

GT_FUNCTION(0x089FE414u, mDBox_the_class, Word, (Game &game)) {
    return g_m_d_box_class;
}

GT_FUNCTION(0x089FE420u, mDBox_holder_class, Word, (Game &game)) {
    return mDBox_the_class(game);
}

GT_FUNCTION(0x089FE428u, mDBox_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_d_box_class = result;
    return result;
}

GT_FUNCTION(0x089FE44Cu, mDBox_forget_class, Word, (Game &game)) {
    g_m_d_box_class = 0u;
    return ((data_dbox_class_id) & 0xFFFF0000u);
}

// mDBox_construct(this, x): base mBox_construct_2(this, x), vtables at +0x0 / +0x38, func_08A17B10(this + 0x120, x).
GT_FUNCTION(0x089FE458u, mDBox_construct, Void, (Game &game, Ptr<mDBox> self, u32 x)) {
    {
        GT_FRAME(0x10u);
        (void)mBox_construct_2(game, pointer_cast<mBox>(self));
    }
    self->method_table = methods_of_mDBox;
    self->secondary_method_table = methods_08CC8738;
    func_08A17B10(game, address_of(self->f120), x);
}

GT_FUNCTION(0x089FE4F8u, mDBox_call_member, Word, (Game &game, u32 self, Ptr<Object_089FE4F8_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089FE4F8_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_089FE4F8_slot> slot = object->method_table + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Copy assignment: the base, then the word at +0x128 and the byte at +0x124.
GT_FUNCTION(0x089FE534u, mDBox_copy_from, Void, (Game &game, Ptr<Object_089FE534> self, Ptr<Object_089FE534_1> source)) {
    GT_FRAME(0x10u);
    mBox_copy_from(game, self, pointer_cast<Object_0896E9F4_1>(source));
    if (source == 0u) return;
    const u32 value = source->f128;
    const u32 flag = source->f124;
    self->f128 = value;
    self->f124 = static_cast<u8>(flag);
}

// mDBox_layout_children_in_line(this, flag): when func_089673F4(this) answers non-zero, a temporary holder (the frame) is filled from this + 0x120 (construct_layout_transform) and
// from this (fit_layout), then every element of the chain that starts at this[0x3D] (the next element = func_08968A38(element)) for which
// are_both_checks_passed(this, element) answers non-zero is added to the holder (place_item_in_line(&holder, element)). In every case mComposite_apply_to_each_child(this, flag) ends the
// function, and its v0 / v1 / f0 are the result.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): every iteration of the chain (the compared cases all have an empty chain: the first
// `beqz` lands on the final call). The loop was read word by word: are_both_checks_passed(this, element) answering 0 skips place_item_in_line (the `beqz` lands on the call for the next element, whose delay
// slot already sets a1), and the `bnez` on the next element jumps back to the top of the body (a0 = this).
GT_FUNCTION(0x089FE57Cu, mDBox_layout_children_in_line, Void, (Game &game, Ptr<Object_08966DA4> self, Ptr<Object_08809BB0_1> flag)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A17B38, local_0, 0u);
    if (func_089673F4(game, pointer_cast<Object_089673F4>(self)) != 0u) {
        construct_layout_transform(game, pointer_cast<Object_08A17C10>(&local_0), self + 0x120u);
        fit_layout(game, pointer_cast<Object_08A17C80>(&local_0), self);
        Ptr<Object_08808D54> element = self->first_child;
        while (element != 0u) {
            if (are_both_checks_passed(game, pointer_cast<Object_08965BE0>(self), pointer_cast<Object_08965BE0>(element)) != 0u) (void)place_item_in_line(game, &local_0, element);
            element = func_08968A38(game, element);
        }
    }
    mComposite_apply_to_each_child(game, pointer_cast<Object_08A01C30>(self), flag);
}

GT_FUNCTION(0x089FE71Cu, mDBox_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089FE71C_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mDBox_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

// mDBox_update_size_from_children(this): after mComposite_update_children_inherit_flags, when move_flag_bit_up allows, a bound accumulator from +0x120
// (construct_bound_accumulator) grows by each child are_both_checks_passed accepts (add_item_to_line), is finished
// (add_spacing_and_margins) and applied with its two floats (set_second_float_pair_oriented).
GT_FUNCTION(0x089FE834u, mDBox_update_size_from_children, Void, (Game &game, Ptr<Object_08966DA4> self, Ptr<Object_08809BB0_1> context)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A17D7C, local_0, 0u);
    (void)mComposite_update_children_inherit_flags(game, pointer_cast<Object_08A00AB0>(self), context);
    const u32 answer = move_flag_bit_up(game, pointer_cast<Object_08968DE4>(self));
    if (answer == 0u) return;
    (void)construct_bound_accumulator(game, pointer_cast<Object_08A17BD0>(&local_0), self + 0x120u);
    for (Ptr<Object_08808D54> child = self->first_child; child != 0u; child = func_08968A38(game, child))
        if (are_both_checks_passed(game, pointer_cast<Object_08965BE0>(self), pointer_cast<Object_08965BE0>(child)) != 0u) (void)add_item_to_line(game, &local_0, child);
    (void)add_spacing_and_margins(game, pointer_cast<Object_08A17F08>(&local_0), self);
    set_second_float_pair_oriented(game, pointer_cast<Object_08A17B68>(&local_0), self, local_0.width, local_0.height);
}

GT_FUNCTION(0x089FE8D8u, func_089FE8D8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D868(game, target, source);
}

GT_FUNCTION(0x089FE8E0u, func_089FE8E0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D868(game, target, source);
}

GT_FUNCTION(0x089FE8E8u, func_089FE8E8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D858(game, target, source);
}

GT_FUNCTION(0x089FE8F0u, func_089FE8F0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D858(game, target, source);
}

GT_FUNCTION(0x089FE8F8u, mDBox_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A0D868(game, out, &g_empty_holder);  // a holder that holds nothing
    mDBox_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089FE938u, mDBox_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A0D868(game, self, &g_empty_holder);
    }
    return mDBox_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x089FE978u, func_089FE978, Word, (Game &game, u32 target)) {
    return func_08A0D868(game, target, &g_empty_holder);
}

GT_FUNCTION(0x089FE984u, func_089FE984, Word, (Game &game, u32 target)) {
    return func_08A0D868(game, target, &g_empty_holder);
}

GT_FUNCTION(0x089FE9C8u, mDBox_destroy_and_free, Void, (Game &game, Ptr<mDBox> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mDBox;
        self->secondary_method_table = methods_08CC8738;
        mBox_destroy_2(game, pointer_cast<mBox>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089FEC08u, func_089FEC08, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76FBC;
    StringTree_erase_subtree(game, &g_08D76FB4, argument_value);
}

GT_FUNCTION(0x089FEC58u, clear_name_tree_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = func_08C0EEA8(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089FEC9Cu, func_089FEC9C, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = func_08C0EEA8(game);
    }
    func_089FEAE4(game, object);
}

GT_FUNCTION(0x089FEDFCu, mCrossingEvent_the_class, Word, (Game &game)) {
    return g_m_crossing_event_class;
}

GT_FUNCTION(0x089FEE08u, mCrossingEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_crossing_event_class = result;
    return result;
}

GT_FUNCTION(0x089FEE2Cu, mCrossingEvent_forget_class, Word, (Game &game)) {
    g_m_crossing_event_class = 0u;
    return ((data_crossing_event_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089FEE38u, mCrossingEvent_holder_class, Word, (Game &game)) {
    return mCrossingEvent_the_class(game);
}

GT_FUNCTION(0x089FEE40u, mCrossingEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_crossing_event_class_record, text_08CA893C, 0x24u, 0x089FEE08u, 0x089FEF64u, 0x089FEE2Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089FEF70u, mCrossingEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089FEF70_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mCrossingEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

// 0x089FF088 (a0, a1 = object): 0x08965854(a0, 0x08CF6ED8); tail 0x089FEFDC(a0, a1).
GT_FUNCTION(0x089FF088u, mCrossingEvent_holder_from, Word, (Game &game, u32 object, u32 second)) {
    {
        GT_FRAME(0x10u);
        func_08965854(game, object, &g_empty_holder);
    }
    return mCrossingEvent_take_or_empty(game, object, second);
}

GT_FUNCTION(0x089FF0C8u, mCrossingEvent_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08965854(game, self, &g_empty_holder);
    }
    return mCrossingEvent_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x089FF108u, func_089FF108, Word, (Game &game, u32 target, u32 source)) {
    return func_08965844(game, target, source);
}

GT_FUNCTION(0x089FF110u, func_089FF110, Word, (Game &game, u32 target, u32 source)) {
    return func_08965844(game, target, source);
}

GT_FUNCTION(0x089FF118u, func_089FF118, Word, (Game &game, u32 target, u32 source)) {
    return func_08965854(game, target, source);
}

GT_FUNCTION(0x089FF120u, func_089FF120, Word, (Game &game, u32 target, u32 source)) {
    return func_08965854(game, target, source);
}

GT_FUNCTION(0x089FF128u, mCompositeActor_the_class, Word, (Game &game)) {
    return g_m_composite_actor_class;
}

GT_FUNCTION(0x089FF134u, mCompositeActor_holder_class, Word, (Game &game)) {
    return mCompositeActor_the_class(game);
}

GT_FUNCTION(0x089FF13Cu, mCompositeActor_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_composite_actor_class = result;
    return result;
}

GT_FUNCTION(0x089FF160u, mCompositeActor_forget_class, Word, (Game &game)) {
    g_m_composite_actor_class = 0u;
    return ((data_composite_actor_class_id) & 0xFFFF0000u);
}

// mCompositeActor_construct(this): base mActor_construct, vtables at +0x0 / +0x38, Class_08CCEF10_construct_2(this + 0x78, this),
// +0x94 = 1, the byte at +0x98 cleared.
GT_FUNCTION(0x089FF16Cu, mCompositeActor_construct, Void, (Game &game, Ptr<mCompositeActor> self)) {
    {
        GT_FRAME(0x10u);
        (void)mActor_construct(game, pointer_cast<mActor>(self));
        self->method_table = methods_of_mCompositeActor;
        self->f38 = methods_08CC7588;
        (void)Class_08CCEF10_construct_2(game, address_of(self->child_list), pointer_cast<Object_08808D54>(self));
    }
    self->loop_count = 1u;
    self->f98 = 0u;
}

GT_FUNCTION(0x089FF214u, mCompositeActor_call_member, Word, (Game &game, u32 self, Ptr<Object_089FF214_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089FF214_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_089FF214_slot> slot = object->f0 + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089FF250u, func_089FF250, Void, (Game &game, Ptr<Object_089FF250> self, Ptr<Object_08808D54> a1)) {
    set_reference_and_cached_word(game, a1, address_of(self->reference));
}

// mComposite_update_layout_with_children with other constants:
GT_FUNCTION(0x089FF394u, mCompositeActor_mark_and_notify_children, Void, (Game &game, Ptr<Object_08808D54> self)) {
    {
        GT_FRAME(0x10u);
        (void)mNode_mark_and_lookup_in_scene(game, self);
    }
    {
        GT_FRAME(0x10u);
        for (Ptr<Object_089FF394_child> child = self->children.f0; child != 0u; child = child->next_sibling)
            call_pointer(game, child->method_table->f12C, {child});
    }
}

// mCompositeActor_set_flag_with_children(this, flag): the byte at +0x98 = flag, handed to every child's virtual +0x1A8.
GT_FUNCTION(0x089FF3E0u, mCompositeActor_set_flag_with_children, Void, (Game &game, Ptr<Object_089FF3E0> object, u32 value)) {
    object->f98 = static_cast<u8>(value);
    {
        const Ptr<Object_089FF3E0> self = object;
        GT_FRAME(0x10u);
        for (Ptr<Object_089FF3E0_child> child = self->f84; child != 0u; child = child->next_sibling)
            call_slot(game, child, 0x1A8u, {child, self->f98});
    }
}

GT_FUNCTION(0x089FF4A0u, mCompositeActor_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089FF4A0_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mCompositeActor_holder_class(game);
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

// func_089FF54C(this): mNode_clear_and_detach_object(this), then func_089B8BA0(this + 0x78) (as mWidget_clear_node_and_member).
GT_FUNCTION(0x089FF54Cu, func_089FF54C, Word, (Game &game, Ptr<Object_089675A0> self)) {
    {
        GT_FRAME(0x10u);
        (void)mNode_clear_and_detach_object(game, self);
    }
    return func_089B8BA0(game, address_of(self->f78));
}

// mCompositeActor_copy_from(this, source): after mActor_copy_from, a non-null source's children (+0x84, next +0x54) are
// re-added (insert_child_before on +0x78 with its count +0x84, each as mActor_holder_from_2's wrapper of clone_object's
// value) and its +0x94 / +0x98 copied.
GT_FUNCTION(0x089FF574u, mCompositeActor_copy_from, Void, (Game &game, Ptr<mActor> self, Ptr<Object_089F633C_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08969500_3, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)mActor_copy_from(game, self, pointer_cast<Object_08835168_1>(source));
    if (source == 0u) return;
    (void)func_089B8BA0(game, self + 120u);
    const Ptr<Object_08808D54> count = word(game, self + 132u);
    for (Ptr<Object_089F633C_f1> child = source->first_child; child != 0u; child = child->next_child) {
        (void)clone_object(game, pointer_cast<Object_08A77444>(&local_0), pointer_cast<Object_08A77444_1>(child));
        (void)mActor_holder_from_2(game, address_of(local_4), &local_0);
        (void)gt_core_holder_destroy(game, &local_0.holder);
        (void)insert_child_before(game, self + 120u, local_4, count);
        gt_core_holder_destroy(game, &local_4);
    }
    put8(game, self + 152u, static_cast<u8>(source->f98));
    put(game, self + 148u, source->f94);
}

GT_FUNCTION(0x089FF644u, func_089FF644, Word, (Game &game, u32 target)) {
    return func_08A0FD20(game, target, &g_empty_holder);
}

GT_FUNCTION(0x089FF650u, func_089FF650, Word, (Game &game, u32 target)) {
    return func_08A0FD20(game, target, &g_empty_holder);
}

GT_FUNCTION(0x089FF65Cu, mCompositeActor_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A0FD20(game, out, &g_empty_holder);  // a holder that holds nothing
    mCompositeActor_take_or_empty(game, out, source);
}

// 0x089FF7F4 (a0 = out-pointer, a1, a2 = mode, a3): fills a word pair at sp+0 by 0x089FF65C, then for mode 2 calls
// 0x089AB370 and 0x08A0FD80 and dispatches the object at sp+0 through its vtable (+0x1C8); for mode 1 calls 0x08A0FD80 and
// the vtable dispatch with a1 = 0. Both finish by releasing sp+8 (and sp+4 for mode 2) through 0x08A5B9EC, then sp+0.
GT_FUNCTION(0x089FF7F4u, MCompositeActor_removeChild, Word, (Game &game, u32, u32 second, u32 mode, Ptr<Object_08969500_3> parameter)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 0u);
    GT_LOCAL(u32, first_text, 4u);
    GT_LOCAL(u32, second_text, 8u);
    mCompositeActor_holder_from(game, address_of(holder), second);
    const auto target_object = [&]() {
        const u32 object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    if (mode == 2u) {
        mRenderContext_holder_from(game, &first_text, pointer_cast<Object_089AB2C4_1>(parameter));
        mActor_holder_from_2(game, address_of(second_text), parameter + 4u);
        const Ptr<Object_089FF7F4_object_v2> object = target_object();
        const Ptr<Object_089FF7F4_vtable> vtable = object->f0;
        const u32 name = first_text;
        const u32 value = second_text;
        call_pointer(game, vtable->f1C8, {object, name, value});
        gt_core_holder_destroy(game, &second_text);
        gt_core_holder_destroy(game, &first_text);
    } else if (mode == 1u) {
        mActor_holder_from_2(game, address_of(second_text), parameter);
        const Ptr<Object_089FF7F4_object_v3> object = target_object();
        const Ptr<Object_089FF7F4_vtable_v2> vtable = object->f0;
        const u32 value = second_text;
        call_pointer(game, vtable->f1C8, {object, 0u, value});
        gt_core_holder_destroy(game, &second_text);
    }
    return gt_core_holder_destroy(game, &holder);
}

// 0x089FFC3C: call 0x08A0FD20(a0, 0x08CF6ED8); tail 0x089FF4A0(a0, a1).
GT_FUNCTION(0x089FFC3Cu, mCompositeActor_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        func_08A0FD20(game, self, &g_empty_holder);
    }
    return mCompositeActor_take_or_empty(game, self, other);
}

GT_FUNCTION(0x089FFC7Cu, func_089FFC7C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD30(game, target, source);
}

GT_FUNCTION(0x089FFC84u, func_089FFC84, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD30(game, target, source);
}

GT_FUNCTION(0x089FFC8Cu, func_089FFC8C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD20(game, target, source);
}

GT_FUNCTION(0x089FFC94u, func_089FFC94, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD20(game, target, source);
}

GT_FUNCTION(0x089FFC9Cu, mParallelActor_new_into_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mParallelActor_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// mCompositeActor_destroy_2(this): destructor — vtables at +0x0 / +0x38, Class_08CCEF10_destroy(this + 0x78), then
// mActor_destroy_2(this).
GT_FUNCTION(0x089FFD5Cu, mCompositeActor_destroy_2, Word, (Game &game, Ptr<mCompositeActor> self)) {
    self->method_table = methods_of_mCompositeActor;
    self->f38 = methods_08CC7588;
    {
        GT_FRAME(0x10u);
        Class_08CCEF10_destroy(game, address_of(self->child_list));
    }
    return mActor_destroy_2(game, pointer_cast<mActor>(self));
}

GT_FUNCTION(0x089FFDE4u, mCompositeActor_destroy_and_free, Void, (Game &game, Ptr<mCompositeActor> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mCompositeActor;
        self->f38 = methods_08CC7588;
        Class_08CCEF10_destroy(game, address_of(self->child_list));
        mActor_destroy_2(game, pointer_cast<mActor>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089FFF5Cu, func_089FFF5C, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_composite_actor_map_root;
    StringTree_erase_subtree(game, &g_composite_actor_property_map, argument_value);
}

GT_FUNCTION(0x089FFFACu, func_089FFFAC, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_composite_actor_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089FFFF0u, walk_static_property_names, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_composite_actor_property_map(game);
    }
    walk_name_list_2(game, object);
}

} // namespace gt::game
