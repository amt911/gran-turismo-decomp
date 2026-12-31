// Functions from 089B8000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x089B80AC (a0 = this, a1 = a handle, flag_word = flag byte): takes a frame string (0x08A36C3C; null reports 0x08A5BB7C) and hands it to
// 0x08A34DA8(string, 0x08CA5918); the object 0x089BD4DC(this) is updated by the flag: set copies this + 0x138 from word +0x15C
// (0x08B207A4), clear runs 0x089AA910(a1) and, when the object has bit 0x80 at +0x138, 0x089A3130 / 0x089B5CD4 / 0x08B207A4, then
// 0x089B7A08 and 0x089B6E88 with a1; both end with 0x089A301C(object, this) and 0x089AB114(a1, 0). The bytes +0x158 / +0x159 are
// cleared and, with an object at +0x130, a frame string made of a1 is passed to its virtual slot 0xCC (object, string, 1, string).
// v0 = the last call's result (0 without the object).
GT_FUNCTION(0x089B80ACu, close_popup_list, Void, (Game &game, Ptr<Object_0896F9DC> self, Ptr<Object_08809BB0_1> handle, u32 flag_word)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(Object_08A5BAD8, local_10, 0x10u);
    const u32 flag = flag_word & 0xFFu;
    get_shared_instance(game, address_of(local_8));
    Ptr<Object_08A34DA8> string = local_8;
    if (string == 0u) gt_core_null_object_check(game);
    func_08A34DA8(game, string, text_08CA5918);
    gt_core_holder_destroy(game, &local_8);
    const Ptr<Object_08968668> object = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
    if (flag != 0u) {
        func_08B207A4(game, self + 0x138u, word(game, self + 0x15Cu));
    } else {
        if (mRenderContext_get_cursor_visible(game, handle) != 0u && (word(game, object + 0x138u) & 0x80u) != 0u) {
            const u32 index = get_focused_widget(game, object);
            const s32 slot = static_cast<s32>(get_unflagged_child_index(game, self, index));
            if (slot >= 0) func_08B207A4(game, self + 0x138u, static_cast<u32>(slot));
        }
        build_labelled_option_item(game, self, handle);
        call_handler_with_value_and_index(game, self, handle);
    }
    set_focused_widget(game, object, pointer_cast<Object_08808D54>(self));
    set_selected_object(game, handle, 0u);
    const u32 answer = self->answer;
    put8(game, self + 0x158u, 0u);
    put8(game, self + 0x159u, 0u);
    if (answer == 0u) return;
    Holder_make_empty(game, address_of(local_C));
    Holder_make_empty(game, address_of(local_10));
    local_0 = handle;
    Holder_copy_2(game, address_of(local_4), address_of(local_0));
    if (address_of(local_10) != address_of(local_4)) gt_core_holder_reset(game, &local_10, local_4);
    gt_core_holder_destroy(game, &local_4);
    const u32 target = self->answer;
    if (target == 0u) gt_core_null_object_check(game);
    call_virtual(game, target, 0xCCu, {target, address_of(local_C), 1u, address_of(local_10)});
    gt_core_holder_destroy(game, &local_10.core);
    gt_core_holder_destroy(game, &local_C);
}

// Constructs the object at a0: base constructor 0x089FF16C, then the vtables at +0 and +0x38 (v0 and v1 keep them); the word at +0x9C is zeroed.
// 0x089B8260: with a0's +0x124 empty or its +0x158 byte zero, 0x0896FE3C runs as a tail call (a0-value passed through);
// otherwise 0x089B80AC(a0, handle, 1) runs and the function returns 2 itself.
GT_FUNCTION(0x089B8260u, mOptionMenu_close_popup_list_or_forward, Word, (Game &game, Ptr<Object_0896F9DC> object, Ptr<Object_08809BB0_1> handle, u32 value)) {
    GT_FRAME(0x10u);
    if (object->child_list == 0u || u8_at(game, object + 0x158u) == 0u)
        { frame.close();
          return func_0896FE3C(game, object, handle, value);  }
    close_popup_list(game, object, handle, 1u);
    return 2u;
}

// mOptionMenu_reset_item_range(this, x): the hovered object (+0x120) loses bit 14 of +0xE0; with a list (+0x124) the
// cursor +0x138 is reset to its count (count_unflagged_children, set_position_and_end) and build_labelled_option_item(this, x) runs for a
// non-empty one; +0x158 cleared.
GT_FUNCTION(0x089B82F4u, mOptionMenu_reset_item_range, Void, (Game &game, Ptr<Object_0896F9DC> self, u32 x)) {
    if (const Ptr<Object_08808D54> hovered = self->fader; hovered != 0u) hovered->state_flags &= ~0x4000u;
    if (const Ptr<Object_08808D54> list = self->child_list; list != 0u) {
        GT_FRAME(0x10u);
        const u32 count = count_unflagged_children(game, list);
        (void)set_position_and_end(game, self + 312u, 0u, count);
        if (static_cast<s32>(count) > 0) (void)build_labelled_option_item(game, self, x);
    }
    put8(game, self + 344u, 0u);
}

// Registers the script methods of the option menu class on `object`: names it through its virtual method at +0x108,
// replaces the class handle at +0x38 (weak counts), then binds each attribute and method name to its handler.
GT_FUNCTION(0x089B837Cu, mOptionMenu_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BFE2E8_2, local_8, 8u);
    GT_LOCAL(Object_08BFE438_2, local_10, 0x10u);
    const u32 name = frame.at(4u);
    const Ptr<Object_0880FA20_table> table = object->method_table;
    const u32 set_name = table->registration_method;
    String_from_text(game, name, text_08CA5920, frame.at(1u));
    call_address(game, set_name, {object, name});

    const u32 data = word(game, name);
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {  // the shared empty string is not counted
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }

    const Ptr<Object_08808D54> handle = mSBox_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    register_method_by_symbol(game, object, &g_method_symbol, 0x089B6B2Cu);
    register_attribute_with_one_handler(game, object, text_08CA59F4, 0x089B6B6Cu, 0u);
    register_attribute(game, object, text_08CA58D0, 0x089B6BECu, 0x089B6BECu);

    const u32 second_high = g_08C8C9CC;
    const u32 second_low = method_08C8C9C8[0u];
    local_10.f4 = second_high;
    local_10.f0 = second_low;
    func_08BFE438(game, object, text_08CA59FC, &local_10, 0u);

    register_native_method(game, object, text_08CA5A08, 0x089B7FD8u);
    register_native_method(game, object, text_08CA5A14, 0x089B6CE8u);
    register_native_method(game, object, text_08CA5A1C, 0x089B6E00u);
    register_native_method(game, object, text_08CA5A24, 0x089B62BCu);
    register_native_method(game, object, text_08CA5A30, 0x089B7E40u);

    const u32 source_high = g_08C8C9C4;
    const u32 source_low = method_08C8C9C0[0u];
    local_8.f0 = source_low;
    local_8.f4 = source_high;
    func_08BFE2E8(game, object, text_08CA5A40, &local_8);

    return register_native_method(game, object, text_08CA5A4C, 0x089B7988u);
}

GT_FUNCTION(0x089B86A4u, func_089B86A4, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_option_menu_property_map(game);
    }
    func_089B8580(game, object);
}

// get_node_at_index_2 with other constants:
GT_FUNCTION(0x089B8778u, get_node_at_index, Word, (Game &game, Ptr<Object_089B8778> self, u32 target_index)) {
    Ptr<Object_089B8778_result> node = self->node;
    if (node == 0u) {
        return 0u;
    }
    if (target_index == 0u) {
        return node;
    }
    u32 index = 0u;
    for (;;) {
        node = node->next;
        if (node == 0u) {
            return 0u;
        }
        ++index;
        if (target_index == index) {
            return node;
        }
    }
}

// leave_nested_lock(): leave — releases it on the outermost exit (depth 1 -> 0).
GT_FUNCTION(0x089B87B8u, leave_nested_lock, Word, (Game &game)) {
    constexpr u32 kNestedLockCount = &g_nested_lock_count;
    constexpr u32 kNestedLockMutex = &g_nested_lock_mutex;
    const u32 depth = word(game, kNestedLockCount);
    put(game, kNestedLockCount, depth - 1u);
    if (depth == 1u) return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kNestedLockMutex));
    return 1u;
}

GT_FUNCTION(0x089B87ECu, func_089B87EC, Word, (Game &game)) {
    return lock_recursive_mutex(game, &g_nested_lock_mutex);
}

GT_FUNCTION(0x089B87F8u, func_089B87F8, Word, (Game &game)) {
    return unlock_mutex_2(game, pointer_cast<Object_08B34584>(&g_nested_lock_mutex));
}

// Class_08CCEF10_construct_2 with other constants:
GT_FUNCTION(0x089B8804u, Class_08CCEF10_construct, Word, (Game &game, Ptr<Object_089B8804> self, Ptr<Object_08808D54> owner)) {
    constexpr u32 kVtableEF10 = methods_08CCEF10;
    self->method_table = kVtableEF10;
    self->owner = owner;
    for (u32 offset = 0x8u; offset <= 0x18u; offset += 4u) put(game, self + offset, 0u);
    return push_node_to_front(game, owner, self);
}

// Class_08CCEF10_construct_2(this, owner): constructor (vtable, owner at +0x4, five cleared words), then
// push_node_to_front(owner, this).
GT_FUNCTION(0x089B883Cu, Class_08CCEF10_construct_2, Word, (Game &game, Ptr<Object_089B8804> self, Ptr<Object_08808D54> owner)) {
    constexpr u32 kVtableEF10 = methods_08CCEF10;
    self->method_table = kVtableEF10;
    self->owner = owner;
    for (u32 offset = 0x8u; offset <= 0x18u; offset += 4u) put(game, self + offset, 0u);
    return push_node_to_front(game, owner, self);
}

GT_FUNCTION(0x089B8874u, func_089B8874, Word, (Game &game, Ptr<Object_089B8804> self)) {
    self->method_table = methods_08CCEF10;
    return methods_08CCEF10;
}

GT_FUNCTION(0x089B8884u, Class_08CCEF10_destroy, Word, (Game &game, Ptr<Object_089B8804> self)) {
    constexpr u32 kVtableEF10 = methods_08CCEF10;
    self->method_table = kVtableEF10;
    return kVtableEF10;
}

GT_FUNCTION(0x089B8894u, Class_08CCEF10_destroy_and_free, Void, (Game &game, Ptr<Object_089B8804> self)) {
    self->method_table = methods_08CCEF10;
    operator_delete(game, self);
}

GT_FUNCTION(0x089B8900u, get_child_at_index, Word, (Game &game, Ptr<Object_089B8900> self, u32 target_index)) {
    Ptr<Object_089B8900_result> node = self->node;
    if (node == 0u) {
        return 0u;
    }
    if (target_index == 0u) {
        return node;
    }
    u32 index = 0u;
    for (;;) {
        node = node->next;
        if (node == 0u) {
            return 0u;
        }
        ++index;
        if (target_index == index) {
            return node;
        }
    }
}

// Position of a node in the list at +0xC, or -1.
GT_FUNCTION(0x089B8940u, get_node_position, Word, (Game &game, Ptr<Object_089B8940> self, u32 wanted)) {
    Ptr<Object_089B8940_node> node = self->node;
    if (node == 0u) {
        return 0xFFFFFFFFu;
    }
    u32 position = 0u;
    while (node != wanted) {
        node = node->next;
        ++position;
        if (node == 0u) {
            position = 0xFFFFFFFFu;
            break;
        }
    }
    return position;
}

// enter_nested_lock(): enter — takes the lock at 0x08CF4C2C on the outermost entry (depth 0 -> 1).
GT_FUNCTION(0x089B8980u, enter_nested_lock, Void, (Game &game)) {
    constexpr u32 kNestedLockCount = &g_nested_lock_count;
    constexpr u32 kNestedLockMutex = &g_nested_lock_mutex;
    const u32 depth = word(game, kNestedLockCount);
    put(game, kNestedLockCount, depth + 1u);
      // the store-conditional's success flag
    if (depth == 0u) gt_libc_page_heap_heap_lock(game, kNestedLockMutex);
}

GT_FUNCTION(0x089B89B4u, find_node_by_key, Word, (Game &game, Ptr<Object_089B89B4> self, Ptr<u32> wanted)) {
    GT_FRAME(0x10u);
    Ptr<Object_08808D54> node = self->fC;
    while (node != 0u) {
        const Ptr<u32> answer = func_08A7BCC0(game, node);
        if (*answer == *wanted) {
            return node;
        }
        node = node->next_sibling;
    }
    return 0u;
}

GT_FUNCTION(0x089B8A10u, find_child_by_key, Word, (Game &game, Ptr<Object_089B8A10> self, Ptr<u32> wanted)) {
    GT_FRAME(0x10u);
    Ptr<Object_08808D54> node = self->node;
    while (node != 0u) {
        const Ptr<u32> answer = func_08A7BCC0(game, node);
        if (*answer == *wanted) {
            return node;
        }
        node = node->next_sibling;
    }
    return 0u;
}

// func_089B8BA0(this) -> remove_node_range(this, the words at +0xC and +0x10).
GT_FUNCTION(0x089B8BA0u, func_089B8BA0, Word, (Game &game, Ptr<Object_089B8804> list)) {
    return remove_node_range(game, list, list->head, list->tail);
}

// Tail calls with an argument derived from another.
GT_FUNCTION(0x089B8BACu, func_089B8BAC, Void, (Game &game, Ptr<Object_089B8804> list, Ptr<Object_08808D54> node)) {
    remove_node_range(game, list, node, node);
}

// retain_handle_object_and_grandparent(a, b, c): c retained (gt_core_object_retain) for func_089B8BAC(a, c) and handle_object_and_grandparent(c, b)
// (when b), then released (gt_core_object_release).
GT_FUNCTION(0x089B8BB4u, retain_handle_object_and_grandparent, Word, (Game &game, Ptr<Object_089B8804> a, Ptr<Object_08809BB0_1> b, Ptr<Object_08808D54> c)) {
    {
        GT_FRAME(0x10u);
        (void)gt_core_object_retain(game, c);
        func_089B8BAC(game, a, c);
        if (b != 0u) handle_object_and_grandparent(game, c, b);
    }
    return gt_core_object_release(game, pointer_cast<Object_08A5B970>(c));
}

// 0x089B8C18 (a0 = object, a1 = an argument): the list at +0xC of the object; every node goes to 0x089B8BB4(object, a1)
// and the next node is its word at +0x54 (read before the call).
GT_FUNCTION(0x089B8C18u, process_list_nodes, Void, (Game &game, Ptr<Object_089B8804> self, Ptr<Object_08809BB0_1> argument_value)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08808D54> node = self->head; node != 0u;) {
        const Ptr<Object_08808D54> next = node->next_sibling;
        retain_handle_object_and_grandparent(game, self, argument_value, node);
        node = next;
    }
}

// 0x089B8DA0 (a0 = self, a1 = a flag, a2 = an object, a3 = an extra value): 0x08A5BA28(object); the object's +0x48 member
// through 0x089B8BB4(member, flag, object) when set; with the flag, 0x089BA6CC(object, self), 0x089BAA60(object, flag) and
// 0x089BA6CC(object, 0); 0x089B8C6C(self, object, extra); the virtual +0x190 of the object at self's +4 with (it, object); then
// the tail call 0x08A5B970(object).
GT_FUNCTION(0x089B8DA0u, attach_child_before, Word, (Game &game, Ptr<Object_089B8804> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object, Ptr<Object_08808D54> extra)) {
    GT_FRAME(0x20u);
    gt_core_object_retain(game, object);
    const Ptr<Object_089B8F38> member = object->parent_container;
    if (member != 0u) retain_handle_object_and_grandparent(game, pointer_cast<Object_089B8804>(member), flag, object);
    if (flag != 0u) {
        set_reference_and_cached_word(game, object, pointer_cast<Object_089B8F38>(self));
        notify_attached_listener(game, object, flag);
        set_reference_and_cached_word(game, object, 0u);
    }
    insert_child_before(game, self, object, extra);
    const Ptr<Object_08808D54> owner = self->owner;
    call_virtual(game, owner, 0x190u, {owner, object});
    frame.close();
    return gt_core_object_release(game, pointer_cast<Object_08A5B970>(object));
}

// replace_child(a0, a1, object, other): gt_core_object_retain(object); retain_handle_object_and_grandparent(a0, a1, other); attach_child_before(a0, a1, object,
// other->+0x54 read before); then a tail jump to gt_core_object_release(object).
GT_FUNCTION(0x089B8E5Cu, replace_child, Word, (Game &game, Ptr<Object_089B8804> first, Ptr<Object_08809BB0_1> second, Ptr<Object_08808D54> object, Ptr<Object_08808D54> other)) {
    GT_FRAME(0x20u);
    gt_core_object_retain(game, object);
    const Ptr<Object_08808D54> field = other->next_sibling;
    retain_handle_object_and_grandparent(game, first, second, other);
    attach_child_before(game, first, second, object, field);
    frame.close();
    return gt_core_object_release(game, pointer_cast<Object_08A5B970>(object));
}

// func_089B8F30(a, b): insert_child_before(a, b, 0) (tail call).
GT_FUNCTION(0x089B8F30u, func_089B8F30, Void, (Game &game, Ptr<Object_089B8804> list, Ptr<Object_08808D54> node)) {
    insert_child_before(game, list, node, 0u);
}

GT_FUNCTION(0x089B92A4u, mNodeGroup_the_class, Word, (Game &game)) {
    return g_node_group_class;
}

GT_FUNCTION(0x089B92B0u, mNodeGroup_holder_class, Word, (Game &game)) {
    return mNodeGroup_the_class(game);
}

GT_FUNCTION(0x089B92B8u, mNodeGroup_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_node_group_class = result;
    return result;
}

GT_FUNCTION(0x089B92DCu, mNodeGroup_forget_class, Word, (Game &game)) {
    g_node_group_class = 0u;
    return ((data_node_group_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089B9370u, mNodeGroup_call_member, Word, (Game &game, Ptr<mNodeGroup> self, Ptr<Object_089B9370_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089B9370_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_089B9370_slot> slot = object->slot_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089B94ACu, mNodeGroup_copy_from, Void, (Game &game, Ptr<mNodeGroup> self, Ptr<Object_0896E9F4_1> owner)) {
    // Registers the name of every child of a1's list into the set at +0x64.
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A77444, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    mNode_copy_from(game, pointer_cast<mNode>(self), owner);
    if (owner == 0u) return;
    Ptr<Object_0896E9F4_b> child = word(game, owner + 0x70u);
    while (child != 0u) {
        clone_object(game, &local_0, pointer_cast<Object_08A77444_1>(child));
        mNode_holder_from(game, address_of(local_4), address_of(local_0));
        gt_core_holder_destroy(game, pointer_cast<u32>(&local_0));
        func_089B8F30(game, address_of(self->child_list), local_4);
        gt_core_holder_destroy(game, &local_4);
        child = child->next;
    }
}

GT_FUNCTION(0x089B95B4u, mNodeGroup_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089B95B4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mNodeGroup_holder_class(game);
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

GT_FUNCTION(0x089B9660u, mNodeGroup_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089BAC44(game, out, &g_empty_holder);  // a holder that holds nothing
    mNodeGroup_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089B96A0u, mNodeGroup_holder_from_2, Word, (Game &game, u32 self, u32 name)) {
    {
        GT_FRAME(0x10u);
        func_089BAC44(game, self, &g_empty_holder);
    }
    return mNodeGroup_take_or_empty(game, self, name);
}

GT_FUNCTION(0x089B96E0u, func_089B96E0, Word, (Game &game, u32 target, u32 source)) {
    return func_089BAC34(game, target, source);
}

GT_FUNCTION(0x089B96E8u, func_089B96E8, Word, (Game &game, u32 target, u32 source)) {
    return func_089BAC34(game, target, source);
}

GT_FUNCTION(0x089B96F0u, func_089B96F0, Word, (Game &game, u32 target, u32 source)) {
    return func_089BAC44(game, target, source);
}

GT_FUNCTION(0x089B96F8u, func_089B96F8, Word, (Game &game, u32 target, u32 source)) {
    return func_089BAC44(game, target, source);
}

// get_first_group_field with other constants:
GT_FUNCTION(0x089B9700u, get_second_group_field, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 8u);
    GT_LOCAL(u32, slot, 4u);
    mNodeGroup_holder_from(game, address_of(temporary), source);
    const Ptr<Object_089B9700_object> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    local_0 = object->second_group_field;
    Holder_copy_2(game, address_of(slot), address_of(local_0));
    if (destination != address_of(slot)) gt_core_holder_reset(game, destination, slot);
    gt_core_holder_destroy(game, &slot);
    return gt_core_holder_destroy(game, &temporary);
}

// 0x089B9794 / 0x08A024C8: the temporary at frame+8, the word it holds at +0x70 / +0xF8 in frame+0, the value at
// frame+4.
GT_FUNCTION(0x089B9794u, get_first_group_field, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 8u);
    GT_LOCAL(u32, slot, 4u);
    mNodeGroup_holder_from(game, address_of(temporary), source);
    const Ptr<Object_089B9794_object> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    local_0 = object->first_group_field;
    Holder_copy_2(game, address_of(slot), address_of(local_0));
    if (destination != address_of(slot)) gt_core_holder_reset(game, destination, slot);
    gt_core_holder_destroy(game, &slot);
    return gt_core_holder_destroy(game, &temporary);
}

// 0x089B9828 (size 0x80): mNodeGroup_construct, then func_089BAC44(this, &block).
GT_FUNCTION(0x089B9828u, mNodeGroup_new_object, Word, (Game &game, u32 container)) {
    GT_FRAME(0x20u);
    const Ptr<mNodeGroup> object = allocate_memory(game, 0x80u, 4u);
    mNodeGroup_construct(game, object);
    put(game, frame.at(0u), object);
    return func_089BAC44(game, container, frame.at(0u));
}

GT_FUNCTION(0x089B9878u, mNodeGroup_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mNodeGroup> object = allocate_memory(game, 0x80u, 0x4u);
    mNodeGroup_construct(game, object);
    put(game, frame.at(0u), object);
    func_089BAC44(game, out, frame.at(0u));
}

GT_FUNCTION(0x089B98C8u, mNodeGroup_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mNodeGroup_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089B9990u, mNodeGroup_destroy_and_free, Void, (Game &game, Ptr<mNodeGroup> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mNodeGroup;
        self->secondary_method_table = methods_08CCA978;
        Class_08CCEF10_destroy(game, address_of(self->child_list));
        mNode_destroy_2(game, pointer_cast<mNode>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089B9C6Cu, func_089B9C6C, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_node_group_map_root;
    StringTree_erase_subtree(game, &g_node_group_property_map, argument_value);
}

GT_FUNCTION(0x089B9CBCu, func_089B9CBC, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_node_group_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089B9D00u, func_089B9D00, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_node_group_property_map(game);
    }
    walk_list_with_callbacks(game, object);
}

GT_FUNCTION(0x089B9E60u, mNodeEvent_the_class, Word, (Game &game)) {
    return g_node_event_class;
}

GT_FUNCTION(0x089B9E6Cu, mNodeEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_node_event_class = result;
    return result;
}

GT_FUNCTION(0x089B9E90u, mNodeEvent_forget_class, Word, (Game &game)) {
    g_node_event_class = 0u;
    return ((data_node_event_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089B9E9Cu, mNodeEvent_holder_class, Word, (Game &game)) {
    return mNodeEvent_the_class(game);
}

GT_FUNCTION(0x089B9EA4u, mNodeEvent_construct, Void, (Game &game, Ptr<Object_089B9EA4> self, u32 x)) {
    constexpr u32 kVtableC990 = methods_of_mNodeEvent;
    {
        GT_FRAME(0x10u);
        (void)mEvent_construct(game, pointer_cast<Object_089FD978>(self));
    }
    self->f1C = x;
    self->method_table = kVtableC990;
}

// 0x089B9EE4 (a0 = this, a1 = name): 0x089FD978(this, name), then a1 is stored at +0x1C and the vtable at +0
// (v0 = that vtable); v1 stays the callee's.
GT_FUNCTION(0x089B9EE4u, mNodeEvent_construct_2, Word, (Game &game, Ptr<mNodeEvent> self, u32 name)) {
    GT_FRAME(0x10u);
    mEvent_construct(game, pointer_cast<Object_089FD978>(self));
    self->name = name;
    self->method_table = methods_of_mNodeEvent;
    return methods_of_mNodeEvent;
}

GT_FUNCTION(0x089B9F24u, mNodeEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_node_event_class_record, text_08CA5BAC, 0x20u, 0x089B9E6Cu, 0x089BA0A0u, 0x089B9E90u);
    }
    return 0xFFFFu;
}

// Builds a named object, lets the virtual at +0x108 fill it, swaps the held child and registers three handlers.
GT_FUNCTION(0x089B9F80u, mNodeEvent_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x30u);
    const u32 method = self->method_table->registration_method;
    const u32 name = frame.at(4u);
    String_from_text(game, name, text_08CA5C04, frame.at(1u));
    call_address(game, method, {self, name});
    const u32 data = word(game, name);
    const u32 rep = data - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const s32 refs = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (refs <= 0) String_free_block(game, rep);
    }
    const Ptr<Object_08808D54> created = mEvent_the_class(game);
    if (created != 0u) gt_core_object_retain_weak(game, created);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, created);
    register_attribute_with_one_handler(game, self, text_08CA5C10, 0x089BA2F8u, 0u);
    register_attribute_with_one_handler(game, self, text_08CA5C18, 0x089BA264u, 0u);
    return register_attribute_with_one_handler(game, self, text_08CA5C20, 0x089BA264u, 0u);
}

GT_FUNCTION(0x089BA0ACu, mNodeEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089BA0AC_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mNodeEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089BA118u, func_089BA118, Word, (Game &game, u32 target, u32 source)) {
    return func_089FDAC0(game, target, source);
}

GT_FUNCTION(0x089BA120u, func_089BA120, Word, (Game &game, u32 target, u32 source)) {
    return func_089FDAC0(game, target, source);
}

GT_FUNCTION(0x089BA128u, func_089BA128, Word, (Game &game, u32 target, u32 source)) {
    return func_089FDAB0(game, target, source);
}

GT_FUNCTION(0x089BA130u, func_089BA130, Word, (Game &game, u32 target, u32 source)) {
    return func_089FDAB0(game, target, source);
}

GT_FUNCTION(0x089BA1E4u, mNodeEvent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089FDAB0(game, out, &g_empty_holder);  // a holder that holds nothing
    mNodeEvent_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089BA224u, mNodeEvent_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_089FDAB0(game, self, &g_empty_holder);
    }
    return mNodeEvent_take_or_empty(game, self, argument_value);
}

// 0x089BA264: the temporary at frame+0, the object's virtual slot 0x114 at frame+4, the slot at frame+8.
GT_FUNCTION(0x089BA264u, get_event_value, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    GT_LOCAL(u32, argument_value, 4u);
    GT_LOCAL(u32, slot, 8u);
    mNodeEvent_holder_from(game, address_of(temporary), source);
    const u32 object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    argument_value = call_virtual(game, object, 0x114u, {object}).v0;
    Holder_copy_2(game, address_of(slot), address_of(argument_value));
    if (destination != address_of(slot)) gt_core_holder_reset(game, destination, slot);
    gt_core_holder_destroy(game, &slot);
    return gt_core_holder_destroy(game, &temporary);
}

GT_FUNCTION(0x089BA380u, func_089BA380, Word, (Game &game, Ptr<mNodeEvent> self)) {
    self->method_table = methods_of_mNodeEvent;
    return func_089FDE00(game, pointer_cast<mEvent>(self));
}

GT_FUNCTION(0x089BA390u, mNodeEvent_destroy, Word, (Game &game, Ptr<mNodeEvent> self)) {
    self->method_table = methods_of_mNodeEvent;
    return func_089FDE00(game, pointer_cast<mEvent>(self));
}

GT_FUNCTION(0x089BA3A0u, mNodeEvent_destroy_and_free, Void, (Game &game, Ptr<mNodeEvent> self)) {
    self->method_table = methods_of_mNodeEvent;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x089FDE00u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089BA3DCu, mNode_the_class, Word, (Game &game)) {
    return g_node_class;
}

GT_FUNCTION(0x089BA3E8u, mNode_holder_class, Word, (Game &game)) {
    return mNode_the_class(game);
}

GT_FUNCTION(0x089BA3F0u, mNode_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_node_class = result;
    return result;
}

GT_FUNCTION(0x089BA414u, mNode_forget_class, Word, (Game &game)) {
    g_node_class = 0u;
    return ((data_node_class_id) & 0xFFFF0000u);
}

// 0x089BA420 (a0 = object, a1 = a second object read through its vtable): when the object's virtual +0x178 answers
// non-zero, the second object's word +0x17C is called with (a1 = the second object's vtable word, the virtual's
// second answer); then the object's virtual +0x16C, likewise, ends in a tail call of the second object's +0x170
// slot. The second `+0x178` / `+0x16C` call is reached with a1 = `lw a1, 0x0(s2)` (the vtable word), not the object;
// and the `jalr $s0` handler call runs with v0 and a1 both the virtual's answer, not v0 = the target.
GT_FUNCTION(0x089BA420u, pass_values_to_other, Void, (Game &game, Ptr<Object_089BA420> self, Ptr<Object_089BA420_1> other)) {
    GT_FRAME(0x10u);
    if (call_pointer(game, self->method_table->f178, {self, other}).v0 != 0u) {
        const Ptr<Object_089BA420_other_vtable> other_vtable = other->f0;
        const u32 handler = other_vtable->f17C;
        const u32 argument_value = call_pointer(game, self->method_table->f178, {self, other_vtable}).v0;
        call_address(game, handler, {other, argument_value});
    }
    if (call_pointer(game, self->method_table->f16C, {self}).v0 != 0u) {
        const Ptr<Object_089BA420_other_vtable> other_vtable = other->f0;
        const u32 handler = other_vtable->f170;
        const u32 argument_value = call_pointer(game, self->method_table->f16C, {self, other_vtable}).v0;
        frame.close();
        call_address(game, handler, {other, argument_value});
    }
}

// handle_object_and_grandparent(this, x): for a non-null x, virtual +0x164(x), then virtual +0x154(the object of x's +0x14's
// +0x14) when there is one.
GT_FUNCTION(0x089BA4D8u, handle_object_and_grandparent, Void, (Game &game, u32 self, Ptr<Object_08809BB0_1> x)) {
    if (x == 0u) return;
    {
        GT_FRAME(0x10u);
        call_slot(game, self, 0x164u, {self, x});
    }
    const Ptr<Object_089771F4> link = x->event_listener;
    if (link == 0u) return;
    const u32 object = link->f14;
      // v0 on the empty exit
    if (object == 0u) return;
      // v0: the vtable, at the jump
    call_slot(game, self, 0x154u, {self, object});
}

GT_FUNCTION(0x089BA54Cu, mNode_call_member, Word, (Game &game, Ptr<mNode> self, Ptr<Object_089BA54C_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089BA54C_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089BA54C_slot> slot = object->f0 + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Sets flag bit 8 and clears bit 9 at +0x60.
GT_FUNCTION(0x089BA588u, func_089BA588, Word, (Game &game, Ptr<mNode> self)) {
    const u32 flags = (self->flags | 0x100u) & ~0x200u;
    self->flags = flags;
    return flags;
}

// mNode_set_low_flags_to_one(this): when func_08A76E88(this) is 0, sets the low two bits of +0x60 to 1.
GT_FUNCTION(0x089BA59Cu, mNode_set_low_flags_to_one, Word, (Game &game, Ptr<mNode> self)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = func_08A76E88(game, pointer_cast<Object_08A76E88>(self));
    }
    if (result == 0u) {
        result = (self->flags & ~3u) | 1u;
        self->flags = result;
    }
    return result;
}

GT_FUNCTION(0x089BA5D4u, mNode_destroy_tree_if_mode_one, Void, (Game &game, Ptr<Object_08969B48> self)) {
    const u32 answer = self->f38.f28 & 3u;
    if (answer == 1u) destroy_tree(game, self);
}

GT_FUNCTION(0x089BA5F8u, mNode_set_low_flags_to_two, Word, (Game &game, Ptr<Object_08969B48> self)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = func_08A76E88(game, pointer_cast<Object_08A76E88>(self));
    }
    if (result == 0u) {
        result = (self->f38.f28 & ~3u) | 2u;
        self->f38.f28 = result;
    }
    return result;
}

GT_FUNCTION(0x089BA630u, mNode_destroy_tree_if_mode_two, Void, (Game &game, Ptr<Object_08969B48> self)) {
    const u32 answer = self->f38.f28 & 3u;
    if (answer == 2u) destroy_tree(game, self);
}

GT_FUNCTION(0x089BA654u, mNode_set_low_flags_to_three, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = func_08A76E88(game, pointer_cast<Object_08A76E88>(self));
    }
    if (result == 0u) {
        result = (self->flags & ~3u) | 3u;
        self->flags = result;
    }
    return result;
}

GT_FUNCTION(0x089BA68Cu, mNode_destroy_tree_if_mode_three, Void, (Game &game, Ptr<Object_08969B48> self)) {
    const u32 answer = self->f38.f28 & 3u;
    if (answer == 3u) destroy_tree(game, self);
}

// set_reference_and_cached_word(this, x): +0x48 = x, +0x4C = x's word at +0x4 (0 for a null x).
GT_FUNCTION(0x089BA6CCu, set_reference_and_cached_word, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_089B8F38> x)) {
    self->parent_container = x;
    if (x == 0u) {
        self->parent = 0u;
        return;
    }
    const Ptr<Object_08808D54> answer = x->manager;
    self->parent = answer;
}

GT_FUNCTION(0x089BA6E8u, func_089BA6E8, Void, (Game &game, Ptr<Object_08808D54> self, u32 value, Ptr<Object_089BA6E8_2> second, u32 node)) {
    hModule_insert_entries_from_head_node(game, self, value, second, node);
}

GT_FUNCTION(0x089BA6F0u, func_089BA6F0, Void, (Game &)) {
}

GT_FUNCTION(0x089BA6F8u, func_089BA6F8, Void, (Game &)) {
}

GT_FUNCTION(0x089BA700u, func_089BA700, Void, (Game &)) {
}

GT_FUNCTION(0x089BA708u, set_weak_reference, Void, (Game &game, Ptr<Object_089BA708> self, u32 replacement)) {
    GT_FRAME(0x10u);
    if (replacement != 0u) gt_core_object_retain_weak(game, replacement);
    const u32 previous = self->weak_reference;
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    self->weak_reference = replacement;
}

GT_FUNCTION(0x089BA928u, mNode_notify_listener_and_children, Word, (Game &game, Ptr<Object_089BA928> self, Ptr<Object_089BA928_1> listener)) {
    // Notifies the listener, then calls every child of every group of this object with it.
    GT_FRAME(0x10u);
    const Ptr<Object_089BA928_vtable> vtable = listener->f0;
    low_word_before(game, vtable);    const u32 notify = vtable->notify;
    low_word_before(game, vtable);
    u32 result = call_address(game, notify, {listener, self}).v0;
    Ptr<Object_089BA928_group> group = self->group;
    while (group != 0u) {
        Ptr<Object_089BA928_child> child = group->child;
        while (child != 0u) {
            result = call_pointer(game, child->method_table->f134, {child, listener}).v0;
            child = child->next;
        }
        group = group->next;
    }
    return result;
}

// 0x089BA9B4: first node of the list at self + 0x4C whose word at +0x60 has bit 3 set; 0 when the list ends.
GT_FUNCTION(0x089BA9B4u, find_flagged_ancestor, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Ptr<Object_08808D54> node = self->parent;
    while (node != 0u) {
        if ((node->flags & 8u) != 0u) break;
        node = node->parent;
    }
    return node;
}

// notify_attached_listener(this, x): for a non-null x, virtual +0x150(the object of x's +0x14's +0x14) when there is
// one, then virtual +0x160(x).
GT_FUNCTION(0x089BAA60u, notify_attached_listener, Void, (Game &game, u32 self, Ptr<Object_08809BB0_1> x)) {
    if (x == 0u) return;
    if (const Ptr<Object_089771F4> link = x->event_listener; link != 0u) {
        if (const u32 object = link->f14; object != 0u) {
            GT_FRAME(0x10u);
            (void)call_slot(game, self, 0x150u, {self, object});
        }
    }
    call_slot(game, self, 0x160u, {self, x});
}

// find_flagged_ancestor with other constants:
GT_FUNCTION(0x089BAADCu, find_flagged_ancestor_2, Word, (Game &game, Ptr<Object_089BAADC> self)) {
    Ptr<Object_089BAADC_result> node = self->parent;
    while (node != 0u) {
        if ((node->flags & 8u) != 0u) break;
        node = node->parent;
    }
    return node;
}

// get_linked_or_self(this) -> this->ptr3C when it and its +4 word are set, else this.
GT_FUNCTION(0x089BAB0Cu, get_linked_or_self, Word, (Game &game, Ptr<Object_089B3448> self)) {
    const Ptr<Object_089B3448> link = self->link;
    Ptr<Object_089B3448> result = self;
    if (link != 0u && link->f4 != 0u) result = link->f4 != 0u ? link : nullptr;
    return result;
}

// The child at +0x3C when it is populated (0 when it emptied), else the object itself.
GT_FUNCTION(0x089BAB48u, get_child_or_self, Word, (Game &game, Ptr<Object_089BAB48> self)) {
    Ptr<Object_089BAB48> result = self;
    const Ptr<Object_089BAB48> child = self->f3C;
    if (child != 0u && child->f4 != 0u) {
        const Ptr<Object_089BAB48> current = self->f3C;
        if (current != 0u) result = current->f4 != 0u ? current : nullptr;
    }
    return result;
}

GT_FUNCTION(0x089BAC14u, func_089BAC14, Void, (Game &game, u32 target)) {
    constexpr u32 kLookupTable = &g_empty_holder; Holder_copy_5(game, target, kLookupTable); }

GT_FUNCTION(0x089BAC20u, func_089BAC20, Word, (Game &game, u32 target)) {
    return Holder_copy_5(game, target, &g_empty_holder);
}

GT_FUNCTION(0x089BAC2Cu, func_089BAC2C, Void, (Game &game, u32 target, u32 source)) {
    func_08A7C0E8(game, target, source);
}

GT_FUNCTION(0x089BAC34u, func_089BAC34, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7C0E8(game, target, source);
}

GT_FUNCTION(0x089BAC3Cu, func_089BAC3C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy_5(game, target, source);
}

GT_FUNCTION(0x089BAC44u, func_089BAC44, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_5(game, target, source);
}

GT_FUNCTION(0x089BAC4Cu, get_shared_manager_object, Word, (Game &game)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        get_shared_manager_singleton(game, slot);
        const Ptr<Object_089C4DD8> first = word(game, slot);
        gt_core_holder_destroy(game, slot);
        return first;
    }
}

// 0x089BAC80: a0 = get_shared_manager_object(a0), tail call into func_089C4DD8.
GT_FUNCTION(0x089BAC80u, forward_shared_manager_object, Word, (Game &game)) {
    u32 first;
    {
        GT_FRAME(0x10u);
        first = get_shared_manager_object(game);
    }
    return func_089C4DD8(game, first);
}

GT_FUNCTION(0x089BACA0u, mNode_get_alias_name, Word, (Game &game, Ptr<Object_089BACA0> self)) {
    return self->alias_name + static_cast<std::uint32_t>(4);
}

// mNode_set_name(this, name): a lookup of `name` (a string cell: its length is the word at data - 0xC) in the registry s4 = this[0x4C]. With an empty name or a null registry: sp = set_interned_name(sp, name), func_08A7BCC8(this, sp), Symbol_release(sp) and done. Otherwise p = func_08A7BCC0(this, name), the pair of holders sp + 0x1C = Symbol_copy(_, p) and
// sp + 0x20 = set_interned_name(_, name), func_08A5D438(sp + 0x24) and find_value_through_cache(s4, sp + 0x24, sp + 0x1C) find the entry e = sp[0x24]. With an entry: Holder_make_empty(sp + 0x28), its virtual slot 0x1C (e, sp + 0x28, sp + 0x18 (Holder_make_empty first)) fills sp + 0x28 and sp + 0x18 is destroyed; when sp[0x28] is this itself and the two holders differ (sp[0x1C] != sp[0x20]) gt_core_object_retain(this), remove_registry_entry_by_key(s4, sp + 0x1C),
// make_unique_name(sp + 0x14, s4, sp + 0x20), func_08A7BCC8(this, sp + 0x14) (destroyed with Symbol_release), wrap_in_new_object(sp + 0x10, this), call_method_with_resolved_value(s4, sp + 0x10) (destroyed) and gt_core_object_release(this) run; when sp[0x28] is something else the same without gt_core_object_retain / remove_registry_entry_by_key (make_unique_name(sp + 0xC, s4, sp + 0x20), func_08A7BCC8(this, sp + 0xC), Symbol_release(sp + 0xC),
// wrap_in_new_object(sp + 8, this), call_method_with_resolved_value(s4, sp + 8), destroy); sp + 0x28 is destroyed. Without an entry: func_08A7BCC8(this, sp + 0x20) when the holders differ, then wrap_in_new_object(sp + 4, this), call_method_with_resolved_value(s4, sp + 4), destroy. At the end sp + 0x24 is destroyed and the holders sp + 0x20 / sp + 0x1C get Symbol_release. v0 = the last callee's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (word(rt, word(rt, name) - 0xCu) == 0u || registry == 0u) {`; `if (word(rt, found) != 0u) {`; `if (entry == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA5CA0u});`; `if (word(rt, result) != self) {`; `} else if (word(rt, first) != word(rt, second)) {`; `if (word(rt, first) != word(rt, second)) (void)call_set(rt, ctx, 0x08A7BCC8u, {self, second});`
GT_FUNCTION(0x089BACACu, mNode_set_name, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<u32> name)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08A69654, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    GT_LOCAL(Object_08A7C5C8_1, local_8, 8u);
    GT_LOCAL(Object_08A7C5C8_1, local_10, 0x10u);
    const Ptr<Object_08808D54> registry = self->parent;
    if (word(game, *name - 0xCu) == 0u || registry == 0u) {
        set_interned_name(game, &local_0, name);
        func_08A7BCC8(game, self, pointer_cast<Object_08A6A23C_1>(&local_0));
        Symbol_release(game, &local_0.name);
        return;
    }
    GT_LOCAL(u32, first, 0x1Cu);
    GT_LOCAL(Object_08A69654, second, 0x20u);
    GT_LOCAL(u32, found, 0x24u);
    const Ptr<u32> path = func_08A7BCC0(game, self);
    Symbol_copy(game, &first, path);
    set_interned_name(game, &second, name);
    func_08A5D438(game, &found);
    find_value_through_cache(game, registry, address_of(found), &first);
    if (found != 0u) {
        GT_LOCAL(u32, result, 0x28u);
        Holder_make_empty(game, address_of(result));
        const Ptr<Object_089BACAC_entry> entry = found;
        if (entry == 0u) (void)gt_core_null_object_check(game);
        const u32 slot = entry->method_table->f1C;  // read in the delay slot of the jal
        GT_LOCAL(u32, scratch, 0x18u);
        Holder_make_empty(game, address_of(scratch));
        call_address(game, slot, {entry, address_of(result), address_of(scratch)});
        gt_core_holder_destroy(game, &scratch);
        if (result != self) {
            GT_LOCAL(u32, local, 0xCu);
            make_unique_name(game, &local, registry, &second.name);
            func_08A7BCC8(game, self, pointer_cast<Object_08A6A23C_1>(&local));
            Symbol_release(game, &local);
            wrap_in_new_object(game, address_of(local_8), self);
            call_method_with_resolved_value(game, registry, &local_8);
            gt_core_holder_destroy(game, &local_8.value_holder);
        } else if (first != second.name) {
            gt_core_object_retain(game, self);
            GT_LOCAL(u32, local, 0x14u);
            remove_registry_entry_by_key(game, registry, address_of(first));
            make_unique_name(game, &local, registry, &second.name);
            func_08A7BCC8(game, self, pointer_cast<Object_08A6A23C_1>(&local));
            Symbol_release(game, &local);
            wrap_in_new_object(game, address_of(local_10), self);
            call_method_with_resolved_value(game, registry, &local_10);
            gt_core_holder_destroy(game, &local_10.value_holder);
            gt_core_object_release(game, pointer_cast<Object_08A5B970>(self));
        }
        gt_core_holder_destroy(game, &result);
    } else {
        if (first != second.name) (void)func_08A7BCC8(game, self, pointer_cast<Object_08A6A23C_1>(&second));
        wrap_in_new_object(game, address_of(local_4), self);
        call_method_with_resolved_value(game, registry, &local_4);
        gt_core_holder_destroy(game, &local_4.value_holder);
    }
    gt_core_holder_destroy(game, &found);
    Symbol_release(game, &second.name);
    Symbol_release(game, &first);
}

// mNode_mark_and_lookup_in_scene(this): the flag word +96 loses bit 8 and gains bit 9; then, when mNode_has_alias_name(this) answers nonzero, mNode_set_alias_name(this, this[22] + 4)
// (tail call); else v0 = 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): mNode_has_alias_name answering 0 (v0 = 0, no tail call).
GT_FUNCTION(0x089BB1E8u, mNode_mark_and_lookup_in_scene, Void, (Game &game, Ptr<Object_08808D54> self)) {
    u32 answer = 0u;
    self->flags = (self->flags & ~0x100u) | 0x200u;
    {
        GT_FRAME(0x10u);
        answer = mNode_has_alias_name(game, self);
    }
    if (answer == 0u) return;
    mNode_set_alias_name(game, self, self->alias_name + 4u);
}

GT_FUNCTION(0x089BB23Cu, get_shared_manager_object_2, Word, (Game &game)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        get_shared_manager_singleton(game, slot);
        const u32 first = word(game, slot);
        gt_core_holder_destroy(game, slot);
        return first;
    }
}

// 0x089BB270: a0 = get_shared_manager_object_2(a0), then a tail call into func_089C4FD4 with it (sp popped in the j delay slot).
GT_FUNCTION(0x089BB270u, forward_shared_manager_object_alternate, Word, (Game &game)) {
    u32 first;
    {
        GT_FRAME(0x10u);
        first = get_shared_manager_object_2(game);
    }
    return func_089C4FD4(game, first);
}

GT_FUNCTION(0x089BB2FCu, mNode_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089BB2FC_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mNode_holder_class(game);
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

GT_FUNCTION(0x089BB3A8u, mNode_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_5(game, out, &g_empty_holder);  // a holder that holds nothing
    mNode_take_or_empty(game, out, source);
}

// clone_with_weak_references(this, x) -> this, after mNode_holder_from(this, &a value clone_object built) and
// set_weak_references_recursive(*this, x).
GT_FUNCTION(0x089BB3E8u, clone_with_weak_references, Void, (Game &game, Ptr<Object_089BB3E8> self, Ptr<Object_089BA9E4_1> x)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A77444, local_0, 0u);
    (void)clone_object(game, &local_0, pointer_cast<Object_08A77444_1>(x));
    (void)mNode_holder_from(game, self, address_of(local_0));
    (void)gt_core_holder_destroy(game, pointer_cast<u32>(&local_0));
    (void)set_weak_references_recursive(game, self->f0, x);
}

GT_FUNCTION(0x089BB4C4u, mNode_holder_from_2, Word, (Game &game, u32 self, u32 name)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_5(game, self, &g_empty_holder);
    }
    return mNode_take_or_empty(game, self, name);
}

GT_FUNCTION(0x089BB504u, query_and_store_flag, Word, (Game &game, u32, u32 selector, Ptr<Object_089BB504_2> holder)) {
    GT_FRAME(0x10u);
    u32 result = 1u;
    if (selector == 1u) {
        const Ptr<Object_089BB504_object> object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 flag = call_pointer(game, object->method_table->f3C, {object}).v0 != 0u ? 1u : 0u;
        result = flag;
        g_stored_flag = flag;
    }
    return result;
}

GT_FUNCTION(0x089BB55Cu, bind_node_tree_contexts, Void, (Game &game, Ptr<Object_089BA708> self, Ptr<Object_089BB55C_1> other)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    set_weak_reference(game, self, other);
    Ptr<Object_089BA9E4_list> list = self->list;
    Ptr<Object_089BB55C_other_list> other_list = other->other_list;  // the branch's delay slot: loaded even when `list` is null
    if (list != 0u) {
        do {
            Ptr<Object_089BA708> child = list->first_child;
            Ptr<Object_089BB55C_1> other_child = other_list->other_child;  // delay slot of the null test on child
            if (child != 0u) {
                do {
                    bind_node_tree_contexts(game, child, other_child);
                    child = child->next_child;
                    other_child = other_child->next;  // delay slot
                } while (child != 0u);
            }
            list = list->next;
            other_list = other_list->next;  // delay slot
        } while (list != 0u);
    }
    GT_LOCAL(u32, ref_a, 8u);
    GT_LOCAL(u32, ref_b, 0xCu);
    GT_LOCAL(u32, bound, 4u);
    Holder_make_empty(game, address_of(ref_a));
    func_08A5D438(game, &ref_b);
    {
        const Ptr<Object_089BB55C_table> table = other->table;
        const u32 method = table->method;
        call_address(game, method, {other, address_of(ref_b), data_08CF6F30});
    }
    const Ptr<Object_089BB55C_found> found = ref_b;
    if (found != 0u) {
        const u32 method = found->method_table->f1C;
        local_0 = self;
        func_089BAC3C(game, &bound, address_of(local_0));
        call_address(game, method, {found, address_of(ref_a), address_of(bound)});
        gt_core_holder_destroy(game, &bound);
    }
    if (ref_a != 0u) {
        GT_LOCAL(u32, ref_c, 0x10u);
        Holder_make_empty(game, address_of(ref_c));
        const Ptr<Object_089BB55C_target> target = ref_a;
        if (target == 0u) gt_core_null_object_check(game);
        const u32 method = target->method_table->fCC;
        call_address(game, method, {target, address_of(ref_c), 0u, 0u});
        gt_core_holder_destroy(game, &ref_c);
    }
    gt_core_holder_destroy(game, &ref_b);
    gt_core_holder_destroy(game, &ref_a);
}

// copy_node_3(holder *out, node, a, b) -> out: the node's context (clone_object, mNode_holder_from) with
// bind_node_tree_contexts; then the node's handler (its virtual +0x10C with 0x08CF6F24) builds a value
// (its virtual +0x1C) whose virtual +0xCC gets (a, b).
GT_FUNCTION(0x089BB6C0u, copy_node_3, Void, (Game &game, Ptr<Object_089BB6C0> out, Ptr<Object_089BB55C_1> node, u32 a, u32 b)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A77444, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    (void)clone_object(game, &local_0, pointer_cast<Object_08A77444_1>(node));
    (void)mNode_holder_from(game, out, address_of(local_0));
    (void)gt_core_holder_destroy(game, pointer_cast<u32>(&local_0));
    (void)bind_node_tree_contexts(game, out->f0, node);
    (void)Holder_make_empty(game, address_of(local_4));
    (void)func_08A5D438(game, &local_8);
    (void)call_slot(game, node, 268u, {node, address_of(local_8), table_member_registrations});
    if (const u32 handler = local_8; handler != 0u)
        (void)call_slot(game, handler, 28u, {handler, address_of(local_4), out});
    if (local_4 != 0u) {
        (void)Holder_make_empty(game, address_of(local_C));
        const u32 value = local_4;
        if (value == 0u) (void)gt_core_null_object_check(game);
        (void)call_slot(game, value, 204u, {value, address_of(local_C), a, b});
        (void)gt_core_holder_destroy(game, &local_C);
    }
    (void)gt_core_holder_destroy(game, &local_8);
    (void)gt_core_holder_destroy(game, &local_4);
}

// Base-class constructor / destructor pairs of the display tree: mNode_construct (constructor),
// mNode_destroy_2 (destructor), mNode_clear_and_detach_object (members released).
GT_FUNCTION(0x089BB804u, mNode_construct, Void, (Game &game, Ptr<mNode> self)) {
    GT_FRAME(0x10u);
    (void)hModule_construct_2(game, pointer_cast<hModule>(self), &g_empty_symbol);
    self->method_table = pointer_cast<Object_0896BA38_0>(methods_of_mNode);
    self->second_method_table = methods_08CB90F4;
    for (u32 offset = 0x3Cu; offset <= 0x54u; offset += 4u) put(game, self + offset, 0u);
    (void)get_global_reference(game, address_of(self->alias_name));
    self->f5C = 0u;
    const u32 answer = self->flags & ~0x3FFu;
    self->flags = answer;
}

// mNode_find_value_in_ancestors(this, holder *out, const key *k): after hObject_forward_to_class_method, searches this and its parents (+0x4C)
// for k — a node that answers (get_live_attached_object_2 false) with k as its key gives wrap_in_new_object's value, otherwise
// each node's virtual +0x10C(out, k) — until out is set.
GT_FUNCTION(0x089BB8F4u, mNode_find_value_in_ancestors, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<u32> out, Ptr<u32> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    (void)hObject_forward_to_class_method(game, pointer_cast<hObject>(self), out, key);
    if (*out != 0u) return;
    for (Ptr<Object_08808D54> node = self; node != 0u; node = node->parent) {
        if (get_live_attached_object_2(game, node) == 0u &&
            *Ptr<u32>{func_08A7BCC0(game, node)} == *key) {
            (void)wrap_in_new_object(game, address_of(local_0), node);
            if (out != address_of(local_0)) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), local_0);
            gt_core_holder_destroy(game, &local_0);
            return;
        }
        call_slot(game, node, 0x10Cu, {node, out, key});
        if (*out != 0u) return;
    }
}

// Makes the 0x240-byte list at self+0x5C on first use (words +0x10 and +0xC point to block+4; +0x14, +0x4, +0x8 cleared).
// Then func_08A7BCC0(*param), Symbol_copy(sp+8, that), func_089FCC10(sp+0xC, param), find_or_insert_element_copy(list, sp+8); the
// byte of its v1 result goes to a stack temporary; then gt_core_holder_destroy(sp+0xC) and Symbol_release(sp+8). Returns the last v0.
GT_FUNCTION(0x089BB9DCu, add_object_name_to_list, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_089BB9DC_1> param)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u8, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    Ptr<Object_08BFE9FC> list = self->object_name_list;
    if (list == 0u) {
        const Ptr<Object_08BFE9FC> block = allocate_memory(game, 0x240u, 4u);
        block->f10 = block + 4u;
        block->f14 = 0u;
        block->f4 = 0u;
        block->f8 = 0u;
        block->fC = block + 4u;
        self->object_name_list = block;
        list = block;
    }
    const Ptr<Object_08808D54> object = param->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<u32> first = func_08A7BCC0(game, object);
    Symbol_copy(game, &local_8, first);
    func_089FCC10(game, frame.at(0xCu), param);
    const u64 both = find_or_insert_element_copy(game, list, address_of(local_8));
    put(game, frame.at(0x14u), static_cast<u32>(both >> 32));
    const u32 low_byte = u8_at(game, frame.at(0x14u));
    const u32 result = static_cast<u32>(both);
    local_0 = result;
    local_4 = low_byte;
    put(game, frame.at(0x10u), result);
    gt_core_holder_destroy(game, frame.at(0xCu));
    Symbol_release(game, &local_8);
}

GT_FUNCTION(0x089BBAC8u, mNode_destroy_2, Word, (Game &game, Ptr<mNode> self)) {
    self->method_table = pointer_cast<Object_0896BA38_0>(methods_of_mNode);
    self->second_method_table = methods_08CB90F4;
    {
        GT_FRAME(0x10u);
        (void)Symbol_release(game, address_of(self->alias_name));
        for (const u32 member : {0x40u, 0x3Cu})
            if (const u32 object = word(game, self + member); object != 0u) (void)gt_core_object_release_weak(game, object);
        func_0897D548(game, address_of(self->second_method_table));
    }
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

// mNode_call_holder_or_return_empty(this, out, holder): with no object, out = a fresh Holder_make_empty value; otherwise the object's
// virtual +0x1C(out, &v) for v = Holder_copy_2(&this).
GT_FUNCTION(0x089BBED8u, mNode_call_holder_or_return_empty, Void, (Game &game, u32 self, u32 out, Ptr<Object_089BBED8_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (holder->f0 == 0u) {
        (void)Holder_make_empty(game, address_of(local_0));
        if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
        gt_core_holder_destroy(game, &local_0);
    } else {
        local_4 = self;
        (void)Holder_copy_2(game, address_of(local_8), address_of(local_4));
        const Ptr<Object_089BBED8_object> object = holder->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, object->f0->f1C, {object, out, address_of(local_8)});
        gt_core_holder_destroy(game, &local_8);
    }
}

} // namespace gt::game
