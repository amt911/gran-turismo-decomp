// Functions from 0886C000 on, in address order.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x0886C0C4 (a0 = object): when the word at +0x6C of the object at +4 is set, 0x088B0754 runs on it; then the chain from the
// object's +4 is walked: each node's object gets its slot 0x10 method called, the next node is the word at +8. v0 = the last answer.
GT_FUNCTION(0x0886C0C4u, call_method_on_all_nodes_2, Void, (Game &game, Ptr<Object_0886C0C4> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0886C0C4_holder> holder = self->holder;
    const Ptr<Object_088B0754> owner = holder->owner;
    if (owner != 0u) clear_tree_under_lock(game, owner);
    Ptr<Object_0886C0C4_node> node = self->holder->f4;
    while (node != 0u) {
        const Ptr<Object_0886C0C4_object> object = node->f0;
        call_pointer(game, object->method_table->f10, {object});
        node = node->next;
    }
}

// set_child_and_notify_listeners(this, index, object): with d = this[4]: d[0x10 + 4 * index] = object; an old child d[0x1C + 4 * index] gets its virtual slot 0x2C called and is cleared. A non-null object with index 0 or 1 becomes the child d[0x1C] / d[0x20] (the answer of its virtual slot 0x18), which is then set up: slot 8 of the child
// with get_offset_table_value(2 or 1), slot 0x14 (child, this), slot 0x18 (child, D_08B93AA0 / D_08B93AA8) and slot 0x28 (child). Then every listener of the list d[4] (each node {listener, ., next}) gets its virtual slot 8 called with (listener, index, object) - not for a null object or an index above 1, whose list is walked
// from d[4] straight away. v0 = the last call's answer, or d + 4 * index / 1 where no call ran after those loads.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (child != 0u)`; `} else`; `} else if (index == 1u)`
GT_FUNCTION(0x0886C12Cu, set_child_and_notify_listeners, Void, (Game &game, Ptr<Object_0886B344> self, u32 index, Ptr<Object_08869CCC_1> object)) {
    GT_FRAME(0x20u);
    self->f4->f10[index] = object;
    Ptr<Object_0886B344_object> holder = self->f4;
    const u32 old = holder->f1C[index];
    if (old != 0u) {
        call_slot(game, old, 0x2Cu, {old});
        low_word_before(game, self->f4 + (index << 2));
        const u32 answer = self->f4 + (index << 2);
        put(game, answer + 0x1Cu, 0u);
        holder = self->f4;
    }
    Ptr<Object_0886C12C_head> head = 0u;  // s0 when the listener loop starts
    const auto bind = [&](u32 field, u32 kind, u32 constant) {
        const u32 made = call_pointer(game, object->method_table->f18, {object}).v0;
        put(game, holder + field, made);
        const Ptr<Object_0886B344_object> current = self->f4;
        const Ptr<Object_0886C12C_child> child = word(game, current + field);
        if (child != 0u) {
            const u32 method = child->method_table->f8;  // s0, the delay slot of the jal
            const u32 code = get_offset_table_value(game, kind);
            call_address(game, method, {child, code});
            const Ptr<Object_0886C12C_second> second = word(game, self->f4 + field);
            call_pointer(game, second->method_table->f14, {second, self});
            const Ptr<Object_0886C12C_third> third = word(game, self->f4 + field);
            call_pointer(game, third->method_table->f18, {third, constant});
            const Ptr<Object_0886C12C_fourth> fourth = word(game, self->f4 + field);
            call_pointer(game, fourth->method_table->f28, {fourth});
            head = self->f4->head;
        } else {
            head = current->head;
        }
    };
    if (object == 0u) {
        head = holder->head;
    } else if (index == 0u) {
        bind(0x1Cu, 2u, 0x08B93AA0u);
    } else if (index == 1u) {
        bind(0x20u, 1u, 0x08B93AA8u);
    } else {
        head = holder->head;
    }
    while (head != 0u) {
        const Ptr<Object_0886C12C_listener> listener = head->listener;
        call_address(game, listener->method_table->f8, {listener, index, object});
        head = head->next;
    }
}

// 0x0886C31C (self = a holder, a1 = a key): looks the key up in the tree at *(self + 4) + 0x1DC (0x08B93AE8); when it is absent
// or the key is below the found entry's key (word +0x10), 0x08B940D8 inserts it; v0 = the byte at +0x14 of the entry.
GT_FUNCTION(0x0886C31Cu, get_or_insert_value_by_key, Word, (Game &game, Ptr<Object_0886AF24> self, u32 key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_10, 0x10u);
    local_10 = key;
    const Ptr<Object_0886AF24_inner> owner = self->inner;
    const Ptr<Object_089BA6E8_2> tree = owner + 0x1DCu;
    Ptr<Object_08B93AE8_result> entry = find_lower_bound_node_2(game, tree, &local_10);
    const bool insert = owner + 0x1E0u == entry || static_cast<s32>(local_10) < static_cast<s32>(entry->key);
    if (insert) {
        put(game, frame.at(0), local_10);
        put8(game, frame.at(4), 0u);
        entry = insert_u32_with_hint(game, tree, pointer_cast<Object_08B5F174>(entry), frame.at(0));
    }
    return u8_at(game, entry + 0x14u);
}

// Makes a string from `name`, looks it up in the object's block and releases the string. Returns the word at +0x14 of
// what was found, or 0 when that is the object at +0x1F8 of the block.
GT_FUNCTION(0x0886C3A4u, lookup_named_entry_value, Word, (Game &game, Ptr<Object_0886C3A4> self, u32 name)) {
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);
    Ptr<Object_0886C3A4_s0> block = self->block;
    String_construct_characters(game, sp + 4u, name, sp + 1u);
    ++block;
    const Ptr<Object_08B93D94_result> found = find_node_by_string(game, address_of(block->node[0u]), sp + 4u);
    const u32 text = word(game, sp + 4u);
    const u32 header = text - 0xCu;
    if (header != data_shared_empty_cell) {
        const u32 references = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) free_memory_3(game, header);
    }
    const u32 end = self->block + 0x1F8u;
    u32 value = 0u;
    if (end != found) value = found->f14;
    return value;
}

// 0x0886CB54 (a0 = the object, a1 = the key, a2 = the value): an ordered-container insert. 0x08B93AE8 finds the node
// from the object's +0x1DC; the end node (+0x1E0) or a key below the node's +0x10 builds a new node with 0x08B940D8
// (its key at sp, a zero byte at sp + 4) and stores the value at +0x14; any other key stores the value in the node.
GT_FUNCTION(0x0886CB54u, set_value_for_key, Void, (Game &game, Ptr<Object_0886CB54> self, u32 key, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_10, 0x10u);
    const Ptr<Object_0886CB54_tree> tree = self->tree;
    const Ptr<Object_089BA6E8_2> owner = address_of(tree->owner);
    const u32 end = tree + 0x1E0u;
    local_10 = key;
    const Ptr<Object_08B93AE8_result> found = find_lower_bound_node_2(game, owner, &local_10);
    if (end == found || static_cast<s32>(key) < static_cast<s32>(found->key)) {  // `slt`: the keys are signed
        put(game, frame.at(0u), key);
        put8(game, frame.at(4u), 0u);
        const Ptr<Object_0886CB54_node> node = insert_u32_with_hint(game, owner, pointer_cast<Object_08B5F174>(found), frame.at(0u));
        node->f14 = value;
        return;
    }
    put8(game, found + 0x14u, value);
      // the comparison that sent it here
}

// 0x0886D0CC (self = this): tears down self and its sub-object, deleting the sub-object if present, then tail-calls the
// deleter 0x08B64654 for self itself.
GT_FUNCTION(0x0886D0CCu, Class_08CBF748_destroy_and_free, Void, (Game &game, Ptr<Object_0886AF24> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CBF748;
    remove_objects_by_name(game, self, 0u);
    for (u32 round = 0u; round != 4u; ++round) flush_next_deferred_queue(game);
    const Ptr<Object_08B93A2C> inner = pointer_cast<Object_08B93A2C>(self->inner);
    if (inner != 0u) {
        for (u32 slot = 0u; slot != 3u; ++slot) {
            const u32 member = inner->f1C[slot];
            if (member == 0u) continue;
            call_virtual(game, member, 0x2Cu, {member});
            inner->f1C[slot] = 0u;
        }
        const Ptr<Object_08961468> part = address_of(inner->fF8);
        release_string_tree(game, inner + 0x1F4u, inner->list_c.f8);
        free_tree_nodes_recursively(game, inner + 0x1DCu, inner->list_a.f8);
        release_holder_tree(game, inner + 0x1C4u, inner->list_b.f8);
        const u32 first_block = inner->fF8.f44;
        inner->fF8.method_table = methods_08CC6850;
        if (first_block != 0u) release_block(game, first_block);
        part->method_table = methods_08CC6838;
        LightMutex_delete_mutex(game, part + 0x18u);
        const u32 second_block = part->second_block;
        if (second_block != 0u) release_block(game, second_block);
        const u32 third_block = part->third_block;
        if (third_block != 0u) release_block(game, third_block);
        const u32 fourth_block = inner->fF4;
        if (fourth_block != 0u) release_block(game, fourth_block);
        func_0887D4EC(game, address_of(inner->f88));
        release_holder_via_vtable(game, address_of(inner->f60));
        inner->f38.method_table = methods_08CBFF08;
        func_0887C8E8(game, address_of(inner->f38.block));
        inner->f38.method_table = methods_08CD7118;
        inner->method_table = methods_08CBF758;
        func_08B1FD74(game, pointer_cast<Object_08B1F928>(inner));
        operator_delete(game, inner);
    }
    frame.close();
    operator_delete(game, self);
}

// Adds `value` (a string) under `key` in the tree of `writer` (at word(writer+4)+0x1C4), inserting the entry when it is not there.
// A zero key also converts the value and reports it, or the failure codes, through 0x0886C44C.
GT_FUNCTION(0x0886D3ACu, set_string_entry_by_key, Void, (Game &game, Ptr<Object_0886C44C> writer, u32 key, Ptr<Object_08838DA8_1> value)) {
    GT_FRAME(0x150u);
    GT_LOCAL(Object_0883B6D4_2, local_8, 8u);
    GT_LOCAL(Object_0883B6D4_3, local_C, 0xCu);
    GT_LOCAL(u8, local_18, 0x18u);
    GT_LOCAL(Object_08B93AB0_1, local_120, 0x120u);
    const Ptr<Object_0886C44C_owner> base = writer->owner;
    local_120.key = key;
    const Ptr<Object_08B93AB0> tree = address_of(base->string_tree);
    const Ptr<Object_08B5F174> candidate = find_lower_bound_node(game, tree, &local_120);
    Ptr<Object_08B5F174> element = candidate;
    if (base + 0x1C8u == candidate || s32_at(game, address_of(local_120)) < signed_of(candidate->entry.f0)) {
        const u32 new_key = local_120.key;
        const u32 empty = data_shared_empty_cell;  // the shared empty cell
        put(game, frame.at(0x4u), empty + 0xCu);
        put(game, frame.at(0x10u), new_key);
        copy_construct_string(game, frame.at(0x14u), frame.at(0x4u));
        element = insert_by_key_with_hint(game, tree, candidate, frame.at(0x10u));
        const u32 first_cell = word(game, frame.at(0x14u));
        if (first_cell - 0xCu != empty) {
            if (static_cast<s32>(exchange_and_add(game, first_cell - 4u, 0xFFFFFFFFu)) <= 0) free_memory_3(game, first_cell - 0xCu);
        }
        const u32 second_cell = word(game, frame.at(0x4u));
        if (second_cell - 0xCu != empty) {
            if (static_cast<s32>(exchange_and_add(game, second_cell - 4u, 0xFFFFFFFFu)) <= 0) free_memory_3(game, second_cell - 0xCu);
        }
    }
    const u32 count = gt_libc_strlen(game, value);
    assign_chars_2(game, element + 0x14u, pointer_cast<u8>(value), count);
    if (local_120.key != 0u) return;
    const u64 made = find_value_with_fallback(game, value);
    const u32 made_low = static_cast<u32>(made);
    const u32 made_high = static_cast<u32>(made >> 32);
    get_car_record_byte_pair(game, made_low, made_high, &local_8, &local_C);
    if (s32_at(game, address_of(local_C)) < 0) {
        const u32 second_code = local_8.f0;
        if (static_cast<s32>(second_code) < 0) {
            set_string_map_value(game, writer, text_08C9F764, table_string_map);
        } else {
            const u32 answer = func_0892C880(game, second_code);
            set_string_map_value(game, writer, text_08C9F764, answer);
        }
    } else {
        const u32 answer = func_0892C8B8(game, local_C.f0);
        set_string_map_value(game, writer, text_08C9F764, answer);
    }
    copy_car_name(game, made_low, made_high, &local_18, 0x100u);
    set_string_map_value(game, writer, text_08C9F774, &local_18);
}

// Class_08CBF770_update_three_members(o, x): func_0887C5A4(o + 100) and func_0886F86C(inner + 20) with x, then func_08873E94(inner + 40) with x (tail call).
GT_FUNCTION(0x0886DEB8u, Class_08CBF770_update_three_members, Word, (Game &game, Ptr<Object_0886DE00> o, float x)) {
    {
        GT_FRAME(0x20u);
        (void)func_0887C5A4(game, address_of(o->f64));
        func_0886F86C(game);  // v0 holds this call's result at the tail call
    }
    return func_08873E94(game, address_of(o->child->f28), x);
}

// 0x0886E648 (a0 = object): the destructor. Store the vtable 0x08CBF770, run set_value_and_notify_children(+0, index 0..2, 0),
// remove_child for 2, 5 and 6, then release the member at +0x70 through the virtual at its vtable +0 (a1 = the
// word at +0x70) when +0x74 holds one; continue in the tail call func_0886A858(a0).
GT_FUNCTION(0x0886E648u, Class_08CBF770_destroy, Word, (Game &game, Ptr<Object_0886DE00> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CBF770;
    for (u32 index = 0u; index != 3u; ++index) set_value_and_notify_children(game, pointer_cast<Object_0886A8B8>(self), index, 0u);
    remove_child(game, pointer_cast<Object_0886AA0C>(self), 2u);
    remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
    remove_child(game, pointer_cast<Object_0886AA0C>(self), 6u);
    const Ptr<Object_08B95540> member = self->owner;
    if (member != 0u) {
        call_pointer(game, *member->method_table, {member, self->child});
        self->owner = 0u;
        self->child = 0u;
    }
    frame.close();
    return func_0886A858(game, pointer_cast<Object_08854CAC>(self));
}

// 0x0886E6F8 (176 B): stores the vtable, three calls with a1 = 0..2 and a2 = 0, three calls with a1 = 2, 5, 6, then a release of
// the member at +0x74 and a tail call with a0 = this.
GT_FUNCTION(0x0886E6F8u, destroy_and_reset_children, Word, (Game &game, Ptr<Object_0886DE00> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CBF770;
        for (u32 i = 0; i < 3u; ++i) set_value_and_notify_children(game, pointer_cast<Object_0886A8B8>(self), i, 0u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 2u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 6u);
        const Ptr<Object_08B95540> obj = self->owner;
        if (obj != 0u) {
            call_pointer(game, *obj->method_table, {obj, self->child});
            self->owner = 0u;
            self->child = 0u;
        }
    }
    return func_0886A858(game, pointer_cast<Object_08854CAC>(self));
}

// 0x0886E888 (a0 = self): base constructor 0x0886AD04, the vtable 0x08CBF770 at +0, a 0x3C-byte block built by
// 0x08871908(block), 0x0886FC04(block+0x14), 0x088744FC(block+0x28) and 0x0886F8B4(block+0x14, 1); the block is stored
// at +0x70 with the guarded global 0x08D752E8 (vtable 0x08CBF7A8) at +0x74 and the tail 0x0886AAA4(self, block) runs.
GT_FUNCTION(0x0886E888u, construct_base_from_index, Void, (Game &game, Ptr<Object_0886DE00> self, Ptr<u8> name, u32 index)) {
    GT_FRAME(0x20u);
    Class_08CBF710_construct_2(game, pointer_cast<Object_08854CAC>(self), name, index);
    self->method_table = methods_08CBF770;
    const Ptr<Object_08871338> block = static_cast<u32>(operator_new(game, 0x3Cu));
    func_08871908(game, block);
    Class_08CBF868_construct_2(game, block + 0x14u);
    func_088744FC(game, address_of(block->f28));
    func_0886F8B4(game);
    self->child = block;
    if (g_08D752E0 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D752E0)) != 0u) {
            g_08D752E8 = methods_08CBF7A8;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D752E0));
        }
    }
    self->owner = pointer_cast<Object_08B95540>(&g_08D752E8);
    frame.close();
    attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), pointer_cast<Object_0886AAA4_1>(self->child));
}

GT_FUNCTION(0x0886E968u, func_0886E968, Void, (Game &)) {
}

GT_FUNCTION(0x0886E970u, func_0886E970, Void, (Game &)) {
}

GT_FUNCTION(0x0886E978u, func_0886E978, Void, (Game &game, Ptr<Object_0886E978> self)) {
    self->f140 = 0u;
}

// Class_08CBF7D8_update_two_members(o, x): func_0887C5A4(o + 100) with x, then func_0886F86C(the object at o + 0x70, + 100) with x (tail call).
GT_FUNCTION(0x0886EB08u, Class_08CBF7D8_update_two_members, Void, (Game &game, Ptr<Object_0886E980> o, float x)) {
    { GT_FRAME(0x20u); func_0887C5A4(game, address_of(o->f64)); }
    func_0886F86C(game);
}

// set_child_five_pair(self, first, second) -> 1, or 0 when func_0886F874(self->+0x70 + 0x64, first, second) is 0: the object at
// +0x70 is set up first (get_child(self, 5) == 0 runs attach_child_by_kind(self, that + 0x64)) and released by remove_child.
GT_FUNCTION(0x0886EB48u, set_child_five_pair, Void, (Game &game, Ptr<Object_0886E980> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    if (get_child(game, pointer_cast<Object_0886A9A0>(self), 5u) == 0u) {
        attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), address_of(self->child->f64));
    }
    if (func_0886F874(game) == 0u) {
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
    }
}

// 0x0886EC54 (a0 = object, a1 = target, a2 = source): with a2 null or 0x08B7B8C4(a2, 0x08C9F790) non-zero, builds a value
// from the virtual at +0xC of the header at word(a0+0x70) with 0x08B4E734(target, sp) and 0x08B507B8(target); v0 = 1 then,
// 0 when the source was rejected.
GT_FUNCTION(0x0886EC54u, Class_08CBF7D8_get_matrix_unless_rejected, Word, (Game &game, Ptr<Object_0886E980> owner, Ptr<Object_0886CBE8_1> target, Ptr<u8> source)) {
    GT_FRAME(0x50u);
    const Ptr<Object_08872548_1> header = address_of(owner->child->vectors);
    bool build = true;
    if (source != 0u && static_cast<u32>(libc_strcasecmp(game, source, text_08C9F790)) == 0u) build = false;
    u32 result = 0u;
    if (build) {
        call_pointer(game, header->method_table->fC, {frame.at(0), header});
        copy_matrix4_vfpu(game, target, frame.at(0));
        func_08B507B8(game, target);
        result = 1u;
    }
    return result;
}

// refresh_camera_matrices(this): object = this[0x70 / 4]; list = object[0x130 / 4]; when list[-3] (the word at list - 0xC) is not 0, func_0886B9A4(this[7], 0, list);
// then a tail call of rebuild_camera_matrices(object, 0) (a0 = this[0x70 / 4] re-read after the call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): list[-3] != 0 (the routes only see 0: the call func_0886B9A4(this[7], 0, list) and the object re-read before the tail call are checked against the asm only).
GT_FUNCTION(0x0886F1B4u, refresh_camera_matrices, Void, (Game &game, Ptr<Object_0886F1B4> self)) {
    const Ptr<Object_0886F0E0> object = self->f70;
    const Ptr<u8> list = object->f130;
    const u32 count = word(game, list - 0xCu);
    if (count != 0u) {
        GT_FRAME(0x10u);
        func_0886B9A4(game, self->f1C, 0u, list);
    }
    rebuild_camera_matrices(game, self->f70);
}

// 0x0886F51C: an empty text or an empty first byte tail-calls 0x0886F450(self) unchanged; otherwise the object at
// self+0x70 gets its +0x90 setup, +0x138 = flag and +0x13C = value, then 0x08B945C4(self+0x70 + 0x130, text,
// 0x08B35F60(text)), and finally the same pair on the +0x134 member with the tag (0 stands for 0x08C89158).
GT_FUNCTION(0x0886F51Cu, set_texts_and_parameters, Void, (Game &game, Ptr<Object_0886F450> self, u32 flag_word, Ptr<u8> text, Ptr<u8> tag_in, float a, float b, float c, float d, float value)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x30u);
    if (text == 0u || s8(*text) == 0) {
        frame.close();
        clear_two_strings(game, self);
        return;
    }
    set_signed_unit_bounds(game, address_of(self->owner->f90), a, b, c, d);
    put8(game, self->owner + 0x138u, flag);
    self->owner->f13C = value;
    const u32 text_length = gt_libc_strlen(game, text);
    assign_chars_2(game, address_of(self->owner->f130), text, text_length);
    const Ptr<u8> tag = tag_in != 0u ? tag_in : table_default_tag;
    const Ptr<Object_089F09EC_1> member = self->owner + 0x134u;
    const u32 tag_length = gt_libc_strlen(game, tag);
    frame.close();
    assign_chars_2(game, member, tag, tag_length);
}

// Constructor: runs 0886AD04, sets the vtable, then builds a new object of 0x1D0 bytes and keeps it at +0x70. The static
// object at 0x08D752F8, set up the first time through, goes to +0x74. Ends by giving the new object to 0886AAA4.
GT_FUNCTION(0x0886F710u, construct_indexed_member, Void, (Game &game, Ptr<Object_0886E980> self, Ptr<u8> name, u32 index)) {
    Ptr<Object_08872150> item = 0u;
    {
        GT_FRAME(0x20u);
        Class_08CBF710_construct_2(game, pointer_cast<Object_08854CAC>(self), name, index);
        self->method_table = methods_08CBF7D8;
        const Ptr<Object_08872150> object = static_cast<u32>(operator_new(game, 0x1D0u));
        func_0887347C(game, object);
        Class_08CBF868_construct_2(game, object + 0x64u);
        object->method_table = methods_08CD71E8;
        object->f84 = 1.0f;
        object->first_string = table_shared_text;
        object->second_string = table_shared_text;
        object->f78 = 0u;
        object->f7C = 0u;
        object->f80 = 0.0f;
        object->f138 = 0u;
        object->f13C = 0u;
        object->f140 = 0u;
        self->child = object;
        if (g_08D752F0->f0 == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D752F0))) != 0u) {
            g_08D752F8 = methods_08CBF810;
            cxa_guard_release(game, &g_08D752F0);
        }
        item = self->child;  // read again after the calls, before the store that follows
        self->shared = &g_08D752F8;
    }
    attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), pointer_cast<Object_0886AAA4_1>(item));
}

GT_FUNCTION(0x0886F824u, func_0886F824, Void, (Game &)) {
}

GT_FUNCTION(0x0886F82Cu, func_0886F82C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F834u, func_0886F834, Void, (Game &)) {
}

GT_FUNCTION(0x0886F83Cu, func_0886F83C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F844u, func_0886F844, Void, (Game &)) {
}

GT_FUNCTION(0x0886F84Cu, func_0886F84C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F854u, func_0886F854, Void, (Game &)) {
}

GT_FUNCTION(0x0886F85Cu, func_0886F85C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F864u, func_0886F864, Void, (Game &)) {
}

GT_FUNCTION(0x0886F86Cu, func_0886F86C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F874u, func_0886F874, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F87Cu, func_0886F87C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F884u, func_0886F884, Void, (Game &)) {
}

GT_FUNCTION(0x0886F88Cu, func_0886F88C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F894u, func_0886F894, Void, (Game &)) {
}

GT_FUNCTION(0x0886F89Cu, func_0886F89C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8A4u, func_0886F8A4, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8ACu, func_0886F8AC, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8B4u, func_0886F8B4, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8BCu, func_0886F8BC, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8C4u, func_0886F8C4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x0886F8CCu, func_0886F8CC, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8D4u, func_0886F8D4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F8DCu, func_0886F8DC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F8E4u, func_0886F8E4, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8ECu, func_0886F8EC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F8F4u, func_0886F8F4, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8FCu, func_0886F8FC, Void, (Game &)) {
}

GT_FUNCTION(0x0886F904u, func_0886F904, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F90Cu, func_0886F90C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F914u, func_0886F914, Void, (Game &)) {
}

GT_FUNCTION(0x0886F91Cu, func_0886F91C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F924u, func_0886F924, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F92Cu, func_0886F92C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F934u, func_0886F934, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F93Cu, func_0886F93C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F944u, func_0886F944, Void, (Game &)) {
}

GT_FUNCTION(0x0886F94Cu, func_0886F94C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F954u, func_0886F954, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F95Cu, func_0886F95C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F964u, func_0886F964, Void, (Game &)) {
}

GT_FUNCTION(0x0886F96Cu, func_0886F96C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F974u, func_0886F974, Void, (Game &)) {
}

GT_FUNCTION(0x0886F97Cu, func_0886F97C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F984u, func_0886F984, Void, (Game &)) {
}

GT_FUNCTION(0x0886F98Cu, func_0886F98C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F994u, func_0886F994, Void, (Game &)) {
}

GT_FUNCTION(0x0886F99Cu, func_0886F99C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F9A4u, func_0886F9A4, Void, (Game &)) {
}

GT_FUNCTION(0x0886F9ACu, func_0886F9AC, Void, (Game &)) {
}

GT_FUNCTION(0x0886FA58u, Class_08CBF840_construct_2, Void, (Game &game, Ptr<Object_0886F824> self)) {
    GT_FRAME(0x10u);
    {
        func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
        self->method_table = methods_08CBF840;
    }
    self->f10 = 0u;
    self->fC = 0u;
}

// Class_08CBF868_construct_2(this): func_0887E1E0(this), this[0] = 0x08CBF868, this[0x10] = 0, this[0xC] = 0. v0 = 0x08CBF868.
// Branches the routes do not take: none (a straight line).
GT_FUNCTION(0x0886FC04u, Class_08CBF868_construct_2, Void, (Game &game, Ptr<Object_0886F85C> self)) {
    GT_FRAME(0x10u);
    func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
    self->method_table = methods_08CBF868;
    self->holder = 0u;
    self->fC = 0u;
}

GT_FUNCTION(0x0886FDB0u, Class_08CBF890_construct_2, Void, (Game &game, Ptr<Object_0886FDB0> self)) {
    GT_FRAME(0x10u);
    {
        func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
        self->method_table = methods_08CBF890;
    }
    self->f10 = 0u;
    self->fC = 0u;
}

} // namespace gt::game
