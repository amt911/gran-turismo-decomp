// Functions from 08A78000 on, in address order.
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CF7.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A7805Cu, destroy_tree, Void, (Game &game, Ptr<Object_08969B48> self)) {
    const Ptr<Object_08A7805C_block> block = self->block;
    if (block == 0u) return;
    self->block = 0u;
    {
        GT_FRAME(0x10u);
        (void)destroy_symbol_keyed_subtree(game, block, block->f8);
    }
    free_memory(game, block);
}

// SlotObject_destroy(this): destructor — the vtable, the 576-byte block at +0x10 released (destroy_symbol_keyed_subtree,
// then freed), then func_08A5BB5C(this); destroy_tree(this): the same release, clearing +0x10.
GT_FUNCTION(0x08A780B0u, SlotObject_destroy, Word, (Game &game, Ptr<Object_0881C378> self)) {
    const Ptr<Object_089BA6E8_2> block = self->f10;
    self->method_table = methods_of_hObject;
    if (block != 0u) {
        GT_FRAME(0x10u);
        (void)destroy_symbol_keyed_subtree(game, block, block->member_list.f4);
        free_memory(game, block);
    }
    return func_08A5BB5C(game, address_of(self->method_table));
}

// hObject_destroy_and_free(this): deleting destructor of SlotObject_destroy's object (20 bytes).
GT_FUNCTION(0x08A78168u, hObject_destroy_and_free, Void, (Game &game, Ptr<Object_0881C378> self)) {
    const Ptr<Object_089BA6E8_2> block = self->f10;
    self->method_table = methods_of_hObject;
    {
        GT_FRAME(0x10u);
        if (block != 0u) {
            (void)destroy_symbol_keyed_subtree(game, block, block->member_list.f4);
            (void)free_memory(game, block);
        }
        func_08A5BB5C(game, address_of(self->method_table));
    }
    free_memory(game, self);
}

// 0x08A783B4 (a0 = self, a1 = source): clones the source's list head and its chain into a new 0x240-byte node stored at
// self+0x10; result is the source's +0xC when the head is empty, the node when the chain has no next, else the head's +0x14.
GT_FUNCTION(0x08A783B4u, hObject_construct_3, Word, (Game &game, Ptr<Object_0881C378> self, Ptr<Object_08A783B4_1> src)) {
    GT_FRAME(0x10u);
    Class_08CD2318_construct_3(game, self);
    self->f10 = 0u;
    const Ptr<Object_089BA6E8_2> srcC = src->fC;
    const Ptr<Object_08A783B4_first> first = src->f10;
    self->method_table = methods_of_hObject;
    self->class_object = srcC;
    Ptr<Object_089BA6E8_2> result = srcC;
    if (first != 0u) {
        const Ptr<Object_089BA6E8_2> node = allocate_memory(game, 0x240u, 4u);
        const Ptr<Object_08A783B4_first> head = src->f10;  // read again: the allocation can change it
        node->member_list.f4 = 0u;
        const u32 link = head->link;
        node->member_list.key = 0u;
        node->member_list.f0 = 0u;
        node->member_list.f8 = address_of(node->member_list);
        node->member_list.fC = address_of(node->member_list);
        result = node;
        if (link != 0u) {
            const Ptr<Object_08B5F174> ret = clone_subtree(game, node, link, node + 4u);
            node->member_list.f4 = ret;
            Ptr<Object_08B5F174> v = ret;
            while (v->leftmost.leftmost != 0u) v = v->leftmost.leftmost;
            node->member_list.f8 = pointer_cast<Object_08B93AE8_result>(v);
            Ptr<Object_08B5F174> w = node->member_list.f4;
            while (w->rightmost.f0 != 0u) w = w->rightmost.f0;
            node->member_list.fC = pointer_cast<Object_08B93AE8_result>(w);
            node->member_list.key = head->f14;
            result = head->f14;
        }
        self->f10 = node;
    }
    return result;
}

GT_FUNCTION(0x08A78964u, create_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08A76B04> object = allocate_memory(game, 20u, 4u);
    (void)hObject_construct(game, object);
    local_0 = object;
    (void)Holder_copy_2(game, address_of(local_4), address_of(local_0));
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    gt_core_holder_destroy(game, &local_4);
}

// 0x08A78A4C (a0 = object, object = pointer to a source): the source's virtual +0x10 goes through 0x08B85EB8 at sp+4,
// 0x08A6D2D4 builds the result at sp+8 from it, the result is assigned to a0 when a0 is not sp+8, and the temporary at
// sp+4 drops its count.
GT_FUNCTION(0x08A78A4Cu, hObject_rc_class, Void, (Game &game, u32 self, Ptr<Object_08A78A4C_1> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_08A78A4C_source> source = object->source;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, source->method_table->f10, {source}).v0;
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), value, frame.at(1u));
    StringObject_make(game, &local_8, &local_4);
    if (self != address_of(local_8)) gt_core_holder_reset(game, self, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 temporary = local_4;
    const u32 head = temporary - 0xCu;
      // the shared static head's address also lands in v0 here
    if (head != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, temporary - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, head);
    }
}

// 0x08A78BE8 (a0 = the caller's holder, holder = a holder whose word 0 is an object): calls the object's vtable slot 0x24,
// stores the answer at sp, builds 0x08A924F0(sp + 4, sp), then resets a0 from it and destroys it.
GT_FUNCTION(0x08A78BE8u, hObject_class_id, Word, (Game &game, u32 out, Ptr<Object_08A78BE8_1> holder)) {
    GT_FRAME(0x20u);
    const u32 temp = frame.at(0u) + 4u;
    const Ptr<Object_08A78BE8_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A78BE8_table> table = object->f0;
    const u32 value = call_pointer(game, table->f24, {object}).v0;
    put(game, frame.at(0u), value);
    func_08A924F0(game, temp, frame.at(0u));
    if (out != temp) gt_core_holder_reset(game, out, word(game, temp));
    return gt_core_holder_destroy(game, temp);
}

GT_FUNCTION(0x08A78E6Cu, Object_toShort, Word, (Game &game, u32 self, Ptr<Object_08A78E6C_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A78E6C_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f38, {object}).v0;
    make_short_object_2(game, &local_0, value);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A78FCCu, Object_toUByte, Word, (Game &game, u32 self, Ptr<Object_08A78FCC_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A78FCC_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f44, {object}).v0;
    construct_byte_value_holder(game, &local_0, value);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A79040u, Object_toUShort, Word, (Game &game, u32 self, Ptr<Object_08A79040_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A79040_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f48, {object}).v0;
    assign_ushort_from_low_halfword(game, &local_0, value);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A790B4u, Object_toUInt, Word, (Game &game, u32 self, Ptr<Object_08A790B4_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A790B4_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->f0->f4C, {object}).v0;
    hUInt_new_object_for_2(game, &local_0, value);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08A79420 (a0 = the destination, holder = the holder of the object, a2 = second, a3 = third): the virtual slot 0xB0 of
// *holder is called as (sp, object, a2, a3) and fills the string at sp, which is assigned to a0 and destroyed. A null *holder
// trips the assert at 0x08CB0E38.
GT_FUNCTION(0x08A79420u, Object_generator, Word, (Game &game, u32 target, Ptr<Object_08A79420_1> holder, u32 second, u32 third)) {
    const Ptr<Object_08A79420_object> object = holder->f0;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = object->f0;
    const u32 slot = word(game, value + 0xB0u);
    call_pointer(game, slot, {address_of(local_0), object, second, third});
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// hObject_iterator(out, holder, mode): in mode 0, out = the held object's virtual +0xB8 value.
GT_FUNCTION(0x08A794ACu, hObject_iterator, Void, (Game &game, u32 out, Ptr<Object_08A794AC_1> holder, u32 mode)) {
    if (mode != 0u) return;
    const Ptr<Object_08A794AC_object> object = holder->f0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, object->method_table->fB8, {address_of(local_0), object});
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A7972Cu, Object_getByteDataCount, Word, (Game &game, u32 self, Ptr<Object_08A7972C_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A7972C_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->f0->fD8, {object}).v0;
    adhoc_new_integer_object(game, address_of(local_0), value);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// make_equality_result(holder *out, const word *a, const word *b): out = a bool value of *a == *b.
GT_FUNCTION(0x08A79A0Cu, make_equality_result, Void, (Game &game, u32 out, Ptr<u32> left, Ptr<u32> right)) {
    const u32 equal = *left == *right ? 1u : 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)adhoc_new_bool_object(game, address_of(local_0), equal);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// make_inequality_result(target, left, right): adhoc_new_bool_object(temp, left->+0 != right->+0) builds a value object that goes to target.
GT_FUNCTION(0x08A79A5Cu, make_inequality_result, Word, (Game &game, u32 target, Ptr<u32> left, Ptr<u32> right)) {
    const u32 differ = *left != *right ? 1u : 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    adhoc_new_bool_object(game, address_of(temporary), differ);
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        return gt_core_holder_destroy(game, &temporary);
    }
}

GT_FUNCTION(0x08A79AACu, assign_element_variable, Word, (Game &game, u32 out, u32 a1, u32 a2)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    make_element_variable(game, address_of(made), a1, a2);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// hObject_store_object_in_holder(x, out): out = a value Holder_copy_2 builds from &x; stStructure_get_value(this, _, x) -> this
// = a value func_08A577FC builds from &x.
GT_FUNCTION(0x08A79D80u, hObject_store_object_in_holder, Void, (Game &game, u32 x, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    local_0 = x;
    (void)Holder_copy_2(game, address_of(local_4), address_of(local_0));
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    gt_core_holder_destroy(game, &local_4);
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08A7A3D4: the copy of a map tree
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// dest (a0), source (a1): copies the map `source` (its tree object at source[0x10]: a header whose end node is header + 4 and whose
// first node is header[0xC]; a node: key at +0x10, value cell at +0x14) into a new tree object 0x08A5BC20(0x240, 4) = dest[0x10]
// ({[4], [8] = 0, [0xC] = [0x10] = header + 4, [0x14] = 0}). Nothing happens (v0 as it was) when source is null or
// source[0x10] is 0.
// For each source node n in order (0x08B5F100 steps): k = n + 0x10; h = 0x08C25AF4(dest tree, k) is the insertion hint; the node is
// inserted with 0x08C25E64(tree, h, key holder) when h is the end node or n[0x10] < h[0x10] (unsigned), the key holder being
// sp + 0x18 (0x08A6972C(sp + 0x18, k), a pair 0x08A76AA0(sp + 4) / 0x08A76ABC(sp + 0x1C, sp + 4) around it) when k[4] is non-zero
// and sp + 0x10 (pair sp + 0 / sp + 0x14) when it is zero; the value cell of the node found or inserted (+0x14) is assigned
// n[0x14] (a copy 0x08A77444(sp + 0xC, n[0x14]); null reports 0x08CB0E38 first) in the first case and an empty holder
// (0x08A76AA0(sp + 8)) in the second, with 0x08A5BAD8 unless it is the source itself. v0 = source header + 4 (the loop test's) when
// it ends.
GT_FUNCTION(0x08A7A3D4u, hObject_copy_from, Void, (Game &game, Ptr<Object_08A7A3D4> dest, Ptr<Object_0896E9F4_1> source)) {
    GT_FRAME(0x50u);
    if (source == 0u) return;
    const Ptr<Object_08A7A3D4_answer> answer = source->f10;
    if (answer == 0u) return;
    const Ptr<Object_089BA6E8_2> tree = allocate_memory(game, 0x240u, 4u);
    tree->member_list.f8 = address_of(tree->member_list);
    tree->member_list.fC = address_of(tree->member_list);
    tree->member_list.key = 0u;
    tree->member_list.f0 = 0u;
    tree->member_list.f4 = 0u;
    dest->tree = tree;
    const Ptr<Object_08A7A3D4_answer> header = source->f10;
    Ptr<Object_08A7A3D4_node> node = header->node;
    if (node == header + 4u) return;
    for (;;) {
        const Ptr<Object_08A7A3D4_key> key = address_of(node->key);
        const Ptr<Object_089BA6E8_2> destination_tree = dest->tree;
        const bool has_value = key->f4 != 0u;
        const Ptr<Object_08B5F174> hint = find_tree_lower_bound(game, destination_tree, key);
        u32 found = hint;  // s0
        // The frame rows of the two halves: the default holder, the key copy, the pair_value, then the value tail.
        const Ptr<u32> plain = has_value ? frame.at(4u) : frame.at(0u);
        const Ptr<u32> copy = has_value ? frame.at(0x18u) : frame.at(0x10u);
        const Ptr<u32> pair_value = has_value ? frame.at(0x1Cu) : frame.at(0x14u);
        if (hint == destination_tree + 4u || node->key.symbol < hint->entry.f0) {
            Holder_make_empty(game, plain);
            Symbol_copy(game, copy, address_of(key->symbol));
            Holder_copy_3(game, pair_value, plain);
            found = insert_hinted_tree_value(game, destination_tree, hint, copy);
            gt_core_holder_destroy(game, pair_value);
            Symbol_release(game, copy);
            gt_core_holder_destroy(game, plain);
        }
        found += 0x14u;
        if (has_value) {
            const u32 value = node->key.f4;
            if (value == 0u) (void)gt_core_null_object_check(game);
            GT_LOCAL(u32, temporary, 0xCu);
            clone_object(game, pointer_cast<Object_08A77444>(&temporary), value);
            if (found != address_of(temporary)) (void)gt_core_holder_reset(game, found, temporary);
            gt_core_holder_destroy(game, &temporary);
        } else {
            GT_LOCAL(u32, empty, 8u);
            Holder_make_empty(game, address_of(empty));
            if (found != address_of(empty)) (void)gt_core_holder_reset(game, found, empty);
            gt_core_holder_destroy(game, &empty);
        }
        node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
        const u32 answer_2 = source->f10 + 4u;
        if (node == answer_2) break;
    }
}

// 0x08A7A614 (a0 = the object being filled): a0 first gets the name table at 0x08CF6FD4, then the member at
// +0x38 is released, then ~100 registrations follow, each (a0, name string, function) — some through a pair of
// words copied from .data to the stack and passed by address — and the frame's tail call ends the function.
GT_FUNCTION(0x08A7A614u, hObject_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0xC0u);
    // 0x08B87108 (a0, name, function).
    const auto register_three = [&](u32 string, u32 function) {
        register_native_method(game, self, string, function);
    };
    // 0x08B8D51C (a0, name, function, 0).
    const auto register_four = [&](u32 string, u32 function) {
        register_attribute_with_one_handler(game, self, string, function, 0u);
    };
    // A pair of words read from `address`, copied to `slot` and passed by address (a3 keeps the first word).
    const auto register_pair = [&](u32 target, u32 string, Ptr<Object_08A7A614_address_register_pair> address, u32 slot) {
        put(game, frame.at(slot), address->f0);
        put(game, frame.at(slot + 4u), address->f4);
        call_address(game, target, {self, string, frame.at(slot), address->f0});
    };

    func_08A7BCC8(game, self, &g_hobject_symbol);
    const Ptr<Object_08808D54> member = word(game, self + 0x38u);
    if (member != 0u) gt_core_object_release_weak(game, member);
    put(game, self + 0x38u, 0u);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A78964u);

    register_four(text_08CB0F40, 0x08A789D8u);
    register_four(text_08CB0F48, 0x08A78A4Cu);
    register_four(text_08CB0F54, 0x08A78B20u);
    register_four(text_08CB0F60, 0x08A78B84u);
    register_four(text_08CB0F6C, 0x08A78BE8u);

    register_three(text_08CB0F78, 0x08A78C6Cu);
    register_three(text_08CB0F88, 0x08A78D20u);
    register_three(text_08CB0F94, 0x08A76B48u);
    register_three(text_08CB0F9C, 0x08A7758Cu);
    register_three(text_08CB0FB0, 0x08A7788Cu);

    register_pair(0x08C27114u, text_08CB0FC4, &g_08C8F15C, 0xA8u);

    register_three(text_08CB0FDC, 0x08A78D84u);
    register_three(text_08CB0FE4, 0x08A78DF8u);
    register_three(text_08CB0FEC, 0x08A78E6Cu);
    register_three(text_08CB0FF4, 0x08A78EE0u);
    register_three(text_08CB0FFC, 0x08A78F54u);
    register_three(text_08CB1004, 0x08A78FCCu);
    register_three(text_08CB100C, 0x08A79040u);
    register_three(text_08CB1018, 0x08A790B4u);
    register_three(text_08CB1020, 0x08A79128u);
    register_three(text_08CB1028, 0x08A791A0u);
    register_three(text_08CB1030, 0x08A79214u);
    register_three(text_08CB103C, 0x08A7928Cu);
    register_three(text_08CB1048, 0x08A79354u);

    register_pair(0x08C27114u, text_08CB1054, &g_08C8F154, 0xA0u);
    register_pair(0x08C27920u, text_08CB1068, &g_08C8F14C, 0x98u);
    register_pair(0x08C265FCu, text_08CB1078, &g_08C8F144, 0x90u);
    register_pair(0x08C27C58u, text_08CB1088, &g_08C8F13C, 0x88u);
    register_pair(0x08C27ABCu, text_08CB1098, &g_08C8F134, 0x80u);
    register_pair(0x08C27114u, text_08CB10A8, &g_08C8F12C, 0x78u);
    register_pair(0x08C27920u, text_08CB10B8, &g_08C8F124, 0x70u);
    register_pair(0x08C27784u, text_08CB10C4, &g_08C8F11C, 0x68u);
    register_pair(0x08C275E8u, text_08CB10D4, &g_08C8F114, 0x60u);
    register_pair(0x08C2744Cu, text_08CB10E4, &g_08C8F10C, 0x58u);
    register_pair(0x08C272B0u, text_08CB10F4, &g_08C8F104, 0x50u);
    register_pair(0x08C27114u, text_08CB1104, &g_08C8F0FC, 0x48u);

    register_three(text_08CB111C, 0x08A79420u);

    register_pair(0x08C27114u, text_08CB1128, &g_08C8F0F4, 0x40u);
    register_four(text_08CB1140, 0x08A794ACu);
    register_pair(0x08C27114u, text_08CB114C, &g_08C8F0EC, 0x38u);
    register_pair(0x08C27114u, text_08CB1164, &g_08C8F0E4, 0x30u);
    register_three(text_08CB117C, 0x08A7951Cu);
    register_pair(0x08C27114u, text_08CB1184, &g_08C8F0DC, 0x28u);
    register_three(text_08CB119C, 0x08A7972Cu);
    register_three(text_08CB11B0, 0x08A797A0u);
    register_three(text_08CB11BC, 0x08A77940u);
    register_pair(0x08C27114u, text_08CB11C8, &g_08C8F0D4, 0x20u);

    register_fixed_function_member(game, self, text_08CB11E4, 0u, 0x08A77BE4u);

    register_pair(0x08C26F78u, text_08CB11EC, &g_08C8F0CC, 0x18u);
    register_pair(0x08C26DDCu, text_08CB11FC, &g_08C8F0C4, 0x10u);
    register_pair(0x08C26F78u, text_08CB120C, pointer_cast<Object_08A7A614_address_register_pair>(method_08C8F0BC), 0x08u);
    register_pair(0x08C26DDCu, text_08CB1218, pointer_cast<Object_08A7A614_address_register_pair>(method_08C8F0B4), 0x00u);

    register_three(text_08CB1224, 0x08A79980u);
    register_member_with_extra_callback(game, self, table_08CF6FC0, 0x08A79A0Cu);
    register_member_with_extra_callback(game, self, table_08CF6F9C, 0x08A79A5Cu);
    frame.close();
    return register_member_with_extra_callback(game, self, table_08CF6FC4, 0x08A79AACu);
}

GT_FUNCTION(0x08A7AD8Cu, hModuleVariable_the_class, Word, (Game &game)) {
    constexpr u32 kGlobalF428 = &g_hmodulevariable_class;
    return word(game, kGlobalF428);
}

GT_FUNCTION(0x08A7AD98u, hModuleVariable_holder_class, Word, (Game &game)) {
    return hModuleVariable_the_class(game);
}

GT_FUNCTION(0x08A7ADA0u, hModuleVariable_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_hmodulevariable_class = result;
    return result;
}

GT_FUNCTION(0x08A7ADC4u, hModuleVariable_forget_class, Word, (Game &game)) {
    g_hmodulevariable_class = 0u;
    return ((data_h_module_variable_class) & 0xFFFF0000u);
}

// hModuleVariable_is_target_alive(this) -> is_held_object_alive(this + 0x1C).
GT_FUNCTION(0x08A7ADD0u, hModuleVariable_is_target_alive, Word, (Game &game, Ptr<hModuleVariable> self)) {
    const Ptr<u32> target = self + 0x1Cu;
    GT_FRAME(0x10u);
    return is_held_object_alive(game, target);
}

GT_FUNCTION(0x08A7ADECu, hModuleVariable_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_module_variable, text_08CB122C, 0x20u, 0x08A7ADA0u, 0x08A7B420u, 0x08A7ADC4u);
    }
    return 0xFFFFu;
}

// Takes the reference at +0x1C and forwards to its virtual +0x20 (record at +0x18, argument).
GT_FUNCTION(0x08A7AE48u, hModuleVariable_forward_record_and_argument, Word, (Game &game, Ptr<hModuleVariable> self, u32 argument_value)) {
    u32 member;
    u32 table;
    u32 method;
    {
        GT_FRAME(0x10u);
        is_held_object_alive(game, self + 0x1Cu);
        member = self->f1C;
        if (member == 0u) gt_core_null_object_check(game);
        table = Ptr<Object_08A7AE48_member>(member)->f0;
        method = Ptr<Object_08A7AE48_table>(table)->f20;
    }
    low_word_before(game, table);
    return call_address(game, method, {member, self + 0x18u, argument_value}).v0;
}

// Takes the reference at +0x1C and forwards to its virtual +0x1C (argument, record at +0x18).
GT_FUNCTION(0x08A7AEB0u, hModuleVariable_forward_argument_and_record, Word, (Game &game, Ptr<hModuleVariable> self, u32 argument_value)) {
    u32 member;
    u32 table;
    u32 method;
    {
        GT_FRAME(0x10u);
        is_held_object_alive(game, self + 0x1Cu);
        member = self->f1C;
        if (member == 0u) gt_core_null_object_check(game);
        table = Ptr<Object_08A7AE48_member>(member)->f0;
        method = Ptr<Object_08A7AE48_table>(table)->f1C;
    }
    low_word_before(game, table);
    return call_address(game, method, {member, argument_value, self + 0x18u}).v0;
}

GT_FUNCTION(0x08A7AF18u, hModuleVariable_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A7AF18_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hModuleVariable_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

// The member-init then tail shape: the base is initialized on `self`, the vtable word stored in it, the member at +0x18 built from `first`,
// then a tail call with self + 0x1C and `second`.
GT_FUNCTION(0x08A7B030u, hModuleVariable_construct_2, Word, (Game &game, Ptr<hModuleVariable> self, u32 base_argument, Ptr<u32> first, u32 second)) {
    {
        GT_FRAME(0x10u);
        hVariable_construct(game, pointer_cast<hVariable>(self), base_argument);
        self->method_table = methods_of_hModuleVariable;
        Holder_copy_3(game, self + 0x18u, first);
    }
    return func_08A5D424(game, self + 0x1Cu, second);
}

// New objects (x, y, z) handed to a wrapper: create_module_variable (32 bytes, hModuleVariable_construct, func_08A5D190),
// func_08A84910 (32, hLocalVariable_construct, func_08A5D190), create_and_add_object (28, Class_08CD3AE8_construct_2, func_08A982BC).
GT_FUNCTION(0x08A7B0E8u, create_module_variable, Void, (Game &game, u32 self, u32 x, Ptr<Object_08A7B0E8_2> y, u32 z)) {
    GT_FRAME(0x30u);
    const Ptr<hModuleVariable> object = allocate_memory(game, 32u, 4u);
    (void)hModuleVariable_construct(game, object, x, pointer_cast<u32>(y), z);
    put(game, frame.at(0u), object);
    func_08A5D190(game, self, frame.at(0u));
}

// 0x089F5D9C: call 0x089FF120; tail 0x089F5BC8.
// 0x089F7E9C: call 0x089D8A60; tail 0x089F7DB0.
// 0x089FDC4C: call 0x08A76AB4; tail 0x089FDAD0.
// 0x089FE938: call 0x08A0D868; tail 0x089FE788.
// 0x089FF088: call 0x08965854; tail 0x089FEFDC.
// 0x089FFC3C: call 0x08A0FD20; tail 0x089FF4A0.
// 0x08A08268: call 0x08969190; tail 0x08A0817C.
// 0x08A0BD2C: call 0x08965854; tail 0x08A0BB58.
// 0x08A1B5B0: call 0x08A76AB4; tail 0x08A1B4C4.
// 0x08A58B78: call 0x08A52AB0; tail 0x08A58A8C.
// 0x08A59318: call 0x08A52AB0; tail 0x08A5926C.
// 0x08A59828: call 0x08A52AB0; tail 0x08A5973C.
// 0x08A5A174: call 0x08A52AB0; tail 0x08A5A0C8.
// 0x08A5A724: call 0x08A52AB0; tail 0x08A5A638.
// 0x08A5F980: call 0x08A76AB4; tail 0x08A5F800.
// 0x08A70378: call 0x08A76AB4; tail 0x08A7028C.
// 0x08A7B168: call 0x08A5D190; tail 0x08A7AF84.
GT_FUNCTION(0x08A7B168u, hModuleVariable_holder_from, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A5D190(game, object, &g_empty_holder);
    }
    return hModuleVariable_take_or_empty(game, object, argument_value);
}

GT_FUNCTION(0x08A7B1A8u, hModuleVariable_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    GT_FRAME(0x10u);
    func_08A5D190(game, self, &g_empty_holder);
    frame.close();
    return hModuleVariable_take_or_empty(game, self, other);
}

GT_FUNCTION(0x08A7B1E8u, func_08A7B1E8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D1A0(game, target, source);
}

GT_FUNCTION(0x08A7B1F0u, func_08A7B1F0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D1A0(game, target, source);
}

GT_FUNCTION(0x08A7B1F8u, func_08A7B1F8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D190(game, target, source);
}

GT_FUNCTION(0x08A7B200u, func_08A7B200, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D190(game, target, source);
}

// call_with_constructed_local with other constants:
GT_FUNCTION(0x08A7B208u, create_module_variable_2, Word, (Game &game, u32 self, u32 base_argument, u32 first, u32 second)) {
    GT_FRAME(0x30u);
    const Ptr<hModuleVariable> block = allocate_memory(game, 0x20u, 4u);
    hModuleVariable_construct(game, block, base_argument, first, second);
    put(game, frame.at(0u), block);
    return func_08A5D190(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A7B288u, hModuleVariable_destroy_2, Word, (Game &game, Ptr<hModuleVariable> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_hModuleVariable;
        gt_core_holder_destroy(game, self + 0x1Cu);
        gt_core_holder_destroy(game, address_of(self->value_holder));
    }
    return hVariable_destroy_2(game, pointer_cast<hVariable>(self));
}

GT_FUNCTION(0x08A7B2C8u, hModuleVariable_destroy, Word, (Game &game, Ptr<hModuleVariable> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_of_hModuleVariable;
            gt_core_holder_destroy(game, self + 0x1Cu);
            gt_core_holder_destroy(game, self + 0x1Cu - 4u);
        }
    }
    return hVariable_destroy_2(game, pointer_cast<hVariable>(self));
}

// Deleting destructors: hModuleVariable_destroy_and_free / hLocalVariable_destroy_and_free / hElementVariable_destroy_and_free (two members, hVariable_destroy_2, 32
// bytes); Class_08CD40C8_destroy_and_free / Class_08CD43D8_destroy_and_free (as Class_08CD0618_destroy_and_free); Class_08CD2930_destroy_and_free / Class_08CD3010_destroy_and_free (script
// values over Symbol_release, 12 bytes).
GT_FUNCTION(0x08A7B308u, hModuleVariable_destroy_and_free, Void, (Game &game, Ptr<hModuleVariable> self)) {
    self->method_table = methods_of_hModuleVariable;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, self + 0x1Cu);
        (void)gt_core_holder_destroy(game, address_of(self->value_holder));
        hVariable_destroy_2(game, pointer_cast<hVariable>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A7B44Cu, Class_08CD40C8_set_weak_and_attached_object, Word, (Game &game, Ptr<Object_08A7B42C> self, u32 x)) {
    GT_FRAME(0x10u);
    set_weak_object(game, pointer_cast<Object_08A5D4A0>(self), x);
    const Ptr<Object_08808D54> object = self->held_object;
    if (object == 0u) gt_core_null_object_check(game);
    frame.close();
    return set_attached_object(game, pointer_cast<Object_08A7BE18>(object), x);
}

GT_FUNCTION(0x08A7B49Cu, func_08A7B49C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D40C(game, target, source);
}

GT_FUNCTION(0x08A7B4A4u, func_08A7B4A4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D40C(game, target, source);
}

GT_FUNCTION(0x08A7B4ACu, func_08A7B4AC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D41C(game, target, source);
}

GT_FUNCTION(0x08A7B4B4u, func_08A7B4B4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D41C(game, target, source);
}

GT_FUNCTION(0x08A7B500u, Class_08CD40C8_construct_2, Void, (Game &game, Ptr<Object_08A7B42C> self, u32 base_argument, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        {
            Class_08CD2578_construct(game, pointer_cast<Object_08A5D544>(self), base_argument);
            self->method_table = methods_08CD40C8;
        }
    }
    func_08A7C0F0(game, address_of(self->held_object), argument_value);
}

GT_FUNCTION(0x08A7B544u, build_named_value_wrapper, Void, (Game &game, u32 self, u32 x, u32 y)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A7B42C> object = allocate_memory(game, 24u, 4u);
    (void)Class_08CD40C8_construct_2(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A5D40C(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A7B5B4u, Class_08CD40C8_clear_and_reset_member, Void, (Game &game, Ptr<Object_08A7B42C> self)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)clear_weak_object(game, pointer_cast<Object_08A5D6D0>(self));
    (void)func_08A7C0E0(game, &local_0, kLookupTable);
    if (self + 0x14u != address_of(local_0)) (void)gt_core_holder_reset(game, self + 0x14u, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A7B604u, Class_08CD40C8_set_held_module, Word, (Game &game, Ptr<Object_08A7B42C> self, u32, u32 value)) {
    GT_FRAME(0x20u);
    {
        Ptr<u32> out = address_of(self->held_object);
        u32 slot = frame.at(0x0u);
        u32 key = value;
        hModule_holder_from(game, slot, key);
        if (out != slot) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

// 0x08A7B648 (a0 = self, a1, a2): allocate 0x18, constructor 0x08A7B500, consumer 0x08A5D40C.
GT_FUNCTION(0x08A7B648u, create_wrapped_object, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_08A7B42C> block = allocate_memory(game, 0x18u, 4u);
    Class_08CD40C8_construct_2(game, block, a1, a2);
    put(game, sp, block);
    return func_08A5D40C(game, self, sp);
}

GT_FUNCTION(0x08A7B6B8u, destroy_holder_and_base, Word, (Game &game, Ptr<Object_08A7B42C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD40C8;
        gt_core_holder_destroy(game, address_of(self->held_object));
    }
    return destroy_holder_and_weak_reference(game, self + 0x0u);
}

GT_FUNCTION(0x08A7B6F0u, Class_08CD40C8_destroy, Word, (Game &game, Ptr<Object_08A7B42C> self)) {
    self->method_table = methods_08CD40C8;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->held_object));
    }
    return destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
}

GT_FUNCTION(0x08A7B728u, Class_08CD40C8_destroy_and_free, Void, (Game &game, Ptr<Object_08A7B42C> self)) {
    self->method_table = methods_08CD40C8;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, address_of(self->held_object));
        destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
    }
    if (true) free_memory(game, self);
    else free_memory_2(game, self);
}

GT_FUNCTION(0x08A7BC7Cu, hModule_the_class, Word, (Game &game)) {
    return g_module_class_handle;
}

GT_FUNCTION(0x08A7BC88u, hModule_holder_class, Word, (Game &game)) {
    return hModule_the_class(game);
}

GT_FUNCTION(0x08A7BC90u, hModule_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_module_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A7BCB4u, hModule_forget_class, Word, (Game &game)) {
    g_module_class_handle = 0u;
    return ((data_h_module_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A7BCC0u, func_08A7BCC0, Word, (Game &, Ptr<Object_08808D54> self)) {
    return self + 24u;
}

// func_08A7BCC8(this, from): the counted-pointer assignment (assign_reference_2) of the member at +0x18.
GT_FUNCTION(0x08A7BCC8u, func_08A7BCC8, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08A6A23C_1> from)) {
    assign_reference_2(game, address_of(self->reference), from);
}

// Builds a temporary on the stack, assigns it to +0x18 and destroys it.
GT_FUNCTION(0x08A7BCD0u, hModule_set_interned_member_name, Void, (Game &game, Ptr<hModule> self, u32 key)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A6A23C_1, local_0, 0u);
    set_interned_name(game, pointer_cast<Object_08A69654>(&local_0), key);
    assign_reference_2(game, address_of(self->interned_member_name), &local_0);
    Symbol_release(game, pointer_cast<u32>(&local_0));
}

GT_FUNCTION(0x08A7BDB0u, func_08A7BDB0, Word, (Game &game, Ptr<Object_08A7BDB0> self)) {
    const Ptr<Object_08A7BDB0_inner> inner = self->f18;
    return inner->f4;
}

// Live objects read under a mutex (as get_live_attached_object_2): get_live_attached_object (+0x1C, kLockF450), get_grabbed_widget_locked
// (+0x54, kLock4ACC).
GT_FUNCTION(0x08A7BDBCu, get_live_attached_object, Word, (Game &game, Ptr<Object_08A7BDBC> self)) {
    constexpr u32 kLockF450 = &g_attach_cache_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kLockF450);
    Ptr<Object_08A7BDBC_result> object = self->attached_object;
    if (object != 0u && object->is_alive == 0u) object = 0u;
    (void)gt_libc_page_heap_heap_unlock(game, kLockF450);
    return object;
}

// set_attached_object(this, object): this->+0x1C = object, retaining the new one and releasing the old,
// under the lock at 0x08CFF450.
GT_FUNCTION(0x08A7BE18u, set_attached_object, Word, (Game &game, Ptr<Object_08A7BE18> self, u32 object)) {
    constexpr u32 kAttachLock = &g_attach_cache_lock;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kAttachLock);
        if (object != 0u) (void)gt_core_object_retain_weak(game, object);
        const u32 old = self->attached_object;
        if (old != 0u) (void)gt_core_object_release_weak(game, old);
    }
    self->attached_object = object;
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kAttachLock));
}

// reset_cache_locked(): reset_cache_entries(the object at 0x08CF705C) under the lock at 0x08CFF450.
GT_FUNCTION(0x08A7BE84u, reset_cache_locked, Word, (Game &game)) {
    constexpr u32 kLockF450 = &g_attach_cache_lock;
    constexpr u32 kObject705C = &g_symbol_registry;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kLockF450);
        (void)reset_cache_entries(game, kObject705C);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kLockF450));
}

// store_cache_entry_locked(a, b, c): store_cache_entry(kObject705C, a, b, c) under kLockF450.
GT_FUNCTION(0x08A7BEBCu, store_cache_entry_locked, Word, (Game &game, Ptr<Object_08808D54> a, u32 b, u32 c)) {
    constexpr u32 kLockF450 = &g_attach_cache_lock;
    constexpr u32 kObject705C = &g_symbol_registry;
    {
        GT_FRAME(0x20u);
        (void)gt_libc_page_heap_heap_lock(game, kLockF450);
        store_cache_entry(game, kObject705C, a, b, c);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kLockF450));
}

// 0x08A7BF24 (a0 = key object, a1 = key holder): 0x08B344E0(table) locks, 0x08AAD700(table, a0, a1) does the lookup,
// then the tail call 0x08B3457C(table) unlocks.
GT_FUNCTION(0x08A7BF24u, evict_cache_entry_locked, Word, (Game &game, u32 key, u32 holder)) {
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, &g_attach_cache_lock);
        evict_cache_entry(game, &g_symbol_registry, key, holder);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_attach_cache_lock));
}

// get_key_count(this) -> the word at +0x34, read under the lock at 0x08CFF450.
GT_FUNCTION(0x08A7BF7Cu, get_key_count, Word, (Game &game, Ptr<Object_089B3448> self)) {
    constexpr u32 kAttachLock = &g_attach_cache_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kAttachLock);
    const u32 value = self->key_count;
    (void)gt_libc_page_heap_heap_unlock(game, kAttachLock);
    return value;
}

GT_FUNCTION(0x08A7BFC8u, hModule_key_count, Word, (Game &game, Ptr<Object_089B3448> self)) {
    return get_key_count(game, self);
}

// lookup_named_value_by_key(this, output, key): a scratch object tmp (func_08A5D438 builds it, gt_core_holder_destroy releases it); this->vtable[0x10C / 4](this, &tmp, key) and
// this->vtable[0x114 / 4](this, output, &tmp), then v0 = (tmp[0] != 0).
GT_FUNCTION(0x08A7BFD0u, lookup_named_value_by_key, Word, (Game &game, Ptr<Object_08A7BFD0> self, u32 output, u32 key)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_08A5D438(game, &local_0);
    call_pointer(game, self->method_table->f10C, {self, address_of(local_0), key});
    call_pointer(game, self->method_table->f114, {self, output, address_of(local_0)});
    const u32 first = local_0;
    (void)gt_core_holder_destroy(game, &local_0);
    return first != 0u ? 1u : 0u;
}

} // namespace gt::game
