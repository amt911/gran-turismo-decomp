// Functions from 08B18000 on, in address order.
#include "gt/globals/08C92.hpp"
#include "gt/globals/08C93.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B18010u, Class_08CD9270_destroy, Word, (Game &game, Ptr<Object_08B17F30> self)) {
    self->method_table = methods_08CD9270;
    {
        GT_FRAME(0x10u);
        func_08B28BE0(game);
    }
    return func_08B24DA4(game, pointer_cast<Object_08B24DA4>(self));
}

GT_FUNCTION(0x08B18048u, Class_08CD9270_destroy_and_free, Void, (Game &game, Ptr<Object_08B17F30> self)) {
    self->method_table = methods_08CD9270;
    {
        GT_FRAME(0x10u);
        func_08B28BE0(game);
        func_08B24DA4(game, pointer_cast<Object_08B24DA4>(self));
    }
    operator_delete(game, self);
}

// 0x08ABB2E4: the list at 0x08D77184 (next at +0, object at +4): virtual slot 0x68 on every object, call_virtual_on_all_nodes, then slot 0x6C on every object.
// 0x08ACEB40: slot a1 (240 bytes each) of the table at a0: when its flag byte (+0x4F5) is clear, set it, store a2 at +0x4C8,
// call reset_fields_and_flags(a2), start_element_tagged_worker(a0, slot + 0x420) and tail-call start_audio_output_thread with the same pair.
// 0x08AEFF5C: stop_all_channels_2(0), then release the handles at 0x08D41AD0 + 0x538 / 0x53C when they are not negative (set to -1),
// and the object at +0x540 (call_hook_if_non_null, +0x540 and +0x544 cleared).
// 0x08B09824: under the lock 0x08D473E8: func_08B09394(*a0), update_matching_session(*a0 + 0x120), the virtual at slot 0x20 of the object at (*a0)+0x110
// when set, call_method_on_all_objects_2(a0) when the byte at (*a0)+0x11C is set; then the unlock tail call.
// 0x08B1815C: with the lock at a0 + 0x182C: when query_exit_game_flag() is zero, count a use at +0x1858; the first use skips the unlock-and-recheck;
// v0 = !query_exit_game_flag() after it (0 otherwise).
GT_FUNCTION(0x08B1815Cu, wait_unless_first_user, Word, (Game &game, Ptr<Object_08B1815C> self)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->f182C);
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, lock);
    u32 result = 0u;
    if (query_exit_game_flag(game) == 0u) {
        const u32 uses = self->f182C.node.f0 + 1u;
        self->f182C.node.f0 = uses;
        if (uses != 1u) wait_releasing_lock(game, lock);
        result = (query_exit_game_flag(game) ^ 1u) & 0xFFu;
    }
    RecursiveLock_release(game, lock);
    return result;
}

// func_0892C880 with other constants:
GT_FUNCTION(0x08B188B0u, func_08B188B0, Word, (Game &game, u32 key)) {
    return find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_name_table_12), key);
}

GT_FUNCTION(0x08B188C0u, func_08B188C0, Word, (Game &game, Ptr<u8> name)) {
    return get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_name_table_12), name, 0xFFFFFFFFu);
}

// Static initialiser: registers six name tables.
GT_FUNCTION(0x08B188D4u, register_name_tables, Void, (Game &game, u32 construct, u32 priority)) {
    GT_FRAME(0x10u);
    if (construct != 1u) {
        return;
    }
    if (priority != 0xFFFFu) {
        return;
    }
    func_08B2095C(game, &g_name_table_7, data_name_table_7_names, 7u);
    func_08B2095C(game, &g_name_table_8, data_name_table_8_names, 8u);
    func_08B2095C(game, &g_name_table_4, data_name_table_4_names, 4u);
    func_08B2095C(game, &g_name_table_43, data_name_table_43_names, 0x2Bu);
    func_08B2095C(game, &g_name_table_75, data_name_table_75_names, 0x4Bu);
    frame.close();
    func_08B2095C(game, pointer_cast<Object_08B2095C>(&g_name_table_12), data_name_table_12_names, 0xCu);
}

GT_FUNCTION(0x08B189A4u, func_08B189A4, Word, (Game &game, Ptr<u8> name)) {
    return get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_name_table_7), name, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08B189B8u, func_08B189B8, Word, (Game &game, Ptr<u8> name)) {
    return get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_name_table_8), name, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08B189CCu, func_08B189CC, Word, (Game &game, Ptr<u8> name)) {
    return get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_name_table_4), name, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08B189E0u, func_08B189E0, Word, (Game &game, Ptr<u8> name)) {
    return get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_name_table_43), name, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08B189F4u, func_08B189F4, Word, (Game &game, Ptr<u8> name)) {
    return get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_name_table_75), name, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08B18A08u, func_08B18A08, Word, (Game &game, u32 key)) {
    return find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_name_table_7), key);
}

GT_FUNCTION(0x08B18A18u, func_08B18A18, Word, (Game &game, u32 key)) {
    return find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_name_table_8), key);
}

GT_FUNCTION(0x08B18A28u, func_08B18A28, Word, (Game &game, u32 key)) {
    constexpr u32 kContext88A0 = &g_name_table_4; return find_value_by_numeric_key(game, kContext88A0, key); }

GT_FUNCTION(0x08B18A38u, func_08B18A38, Word, (Game &game, u32 key)) {
    return find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_name_table_43), key);
}

GT_FUNCTION(0x08B18A48u, func_08B18A48, Word, (Game &game, u32 key)) {
    return find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_name_table_75), key);
}

// release_active_handle(this): when active (+0x8), the virtual +0x1C of *this with (+0x0's object, +0x4);
// then clears all three.
GT_FUNCTION(0x08B18A98u, release_active_handle, Word, (Game &game, Ptr<Object_08B18A58> self)) {
    const u32 answer = self->f8;
    u32 result = answer;
    if (answer != 0u) {
        const Ptr<Object_08B18A58_object> object = self->target_object;
        GT_FRAME(0x10u);
        low_word_before(game, object);
        result = call_address(game, object->method_table->f1C, {object, self->f4}).v0;
    }
    self->f8 = 0u;
    self->f4 = 0u;
    self->target_object = 0u;
    return result;
}

// ---- 0x08B18B18: 0x08B18A98(this); 0x08B18A58(this, a1); v0 = this. ----
GT_FUNCTION(0x08B18B18u, assign_handle_2, Void, (Game &game, Ptr<Object_08B18A58> self, Ptr<Object_08B18A58> arg)) {
    GT_FRAME(0x10u);
    release_active_handle(game, self);
    copy_handle_and_notify(game, self, arg);
}

// 0x08B18BF0: compares the word a0 points at with the word a1 points at; equal, the first object's vtable entry at
// +0x20 is called (a0 = that word, a1 = a0's +4, a2 = a1's +4) and the function returns 1, otherwise 0.
GT_FUNCTION(0x08B18BF0u, invoke_if_same_object, Void, (Game &game, Ptr<Object_08B18BF0> left, Ptr<Object_08B18BF0_1> right)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B18BF0_left_value> left_value = left->left_value;
    const u32 right_value = right->right_value;
    if (left_value != right_value) {
        return;
    }
    call_pointer(game, left_value->f0->f20, {left_value, left->f4, right->f4});
}

// invoke_held_object(holder, a) -> 1 after the virtual +0x10 of *holder (object, a, holder[1]), 0 for null.
GT_FUNCTION(0x08B18C3Cu, invoke_held_object, Void, (Game &game, Ptr<Object_08B18C3C> holder, u32 a1)) {
    const Ptr<Object_08B18C3C_object> object = holder->held_object;
    if (object != 0u) {
        GT_FRAME(0x10u);
        call_pointer(game, object->method_table->f10, {object, a1, holder->f4});
    }
}

GT_FUNCTION(0x08B18CA4u, func_08B18CA4, Word, (Game &game, Ptr<Object_08B18CA4> self)) {
    return skip_past_colon(game, self->f8);
}

// Whether the object is owned by the current thread and holds a lock count.
GT_FUNCTION(0x08B18CACu, is_locked_by_current_thread, Word, (Game &game, Ptr<Object_08B18CAC> self)) {
    GT_FRAME(0x10u);
    const u32 owner = self->f0;
    const u32 current = static_cast<u32>(get_current_thread_record(game));
    u32 count = 0u;
    if (owner == current) count = self->count;
    return count != 0u ? 1u : 0u;
}

// Advances the ring of nodes at a0 (their next pointers at +0x30): moves the current index to the next node, and when that node is
// the last one, unlinks the node after it, relinks the head, and returns 1 for a relinked ring or 0 for an emptied one. v0 = flag.
GT_FUNCTION(0x08B18CECu, advance_node_cursor, Word, (Game &game, Ptr<Object_08B18CEC> self)) {
    Ptr<Object_08B18CEC_following> cursor = self->cursor;
    const Ptr<Object_08B18CEC_slot> slot = cursor == 0u ? nullptr : address_of(cursor->slot);
    self->f10 = cursor;
    const u32 limit = self->limit;
    const Ptr<Object_08B18CEC_following> item = slot->item;
    self->cursor = item;
    u32 flag = 1u;
    if (item == limit) {
        const Ptr<Object_08B18CEC_following> head = self->head;
        cursor = head;
        const Ptr<Object_08B18CEC_following> tail = self->tail;
        if (head == tail) {
            flag = 0u;
            self->tail = 0u;
        } else {
            Ptr<Object_08B18CEC_following> node = head;
            Ptr<Object_08B18CEC_following> next = node->next;
            while (next != tail) {
                node = next;
                next = node->next;
            }
            self->tail = node;
            flag = 1u;
            const Ptr<Object_08B18CEC_following> following = node->following;
            self->f10 = 0u;
            self->cursor = following;
            cursor = node->cursor;
            self->limit = 0u;
            self->f18 = cursor;
        }
    }
    return flag;
}

// append_to_global_list(node): appends node to the list at 0x08D688FC (head, tail +0x4, count +0x8; next +0x4).
GT_FUNCTION(0x08B18DFCu, append_to_global_list, Word, (Game &game, u32 node)) {
    constexpr u32 kList = &g_table_b_list;
    const Ptr<Object_08B18DFC_tail> tail = word(game, kList + 4u);
    put(game, kList + 4u, node);
    if (tail != 0u) tail->f4 = node;
    else put(game, kList, node);
    put(game, node != 0u ? node + 4u : 0u, 0u);
    put(game, kList + 8u, word(game, kList + 8u) + 1u);
    return node != 0u ? node + 4u : 0u;
}

// Appends a node to the list at +0x1C and counts it.
GT_FUNCTION(0x08B18E78u, append_node_to_embedded_list, Word, (Game &game, Ptr<Object_08B18E78> self, Ptr<Object_08B18E78_1> node)) {
    const Ptr<Object_08B18E78_list> list = address_of(self->embedded_list);
    const Ptr<Object_08B18E78_1> tail = list->tail;
    list->tail = node;
    if (tail != 0u) tail->next = node;
    else self->embedded_list.f0 = node;
    node->next = 0u;
    const u32 count = list->f8 + 1u;
    list->f8 = count;
    return count;
}

// 0x08B18EA8: walks the list from word(a0+0x1C): r = 0x08B35FD8(word(node+4), a1). r == 0 answers word(node+8)
// (0 if node is null); otherwise continue with the next node; v0 = 0 at the end.
GT_FUNCTION(0x08B18EA8u, find_value_by_strcmp_in_list, Word, (Game &game, Ptr<Object_08B18EA8> self, Ptr<u8> arg)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B18EA8_node> node = self->head;
    if (node == 0u) {
        return 0u;
    }
    do {
        const u32 r = gt_libc_strcmp(game, node->key, arg);
        if (r == 0u) {
            return node != 0u ? u32(node->f8) : 0u;
        }
        node = node->next;
    } while (node != 0u);
    return 0u;
}

// func_08B19154 with other constants:
GT_FUNCTION(0x08B1913Cu, func_08B1913C, Word, (Game &game, Ptr<Object_08B18D64> self, Ptr<Object_08B1913C_1> value)) {
    self->head = value;
    self->f18 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    return total_sizes_and_set_cursor(game, self);
}

GT_FUNCTION(0x08B19154u, func_08B19154, Void, (Game &game, Ptr<Object_08B18D64> self, Ptr<Object_08B1913C_1> value)) {
    self->head = value;
    self->f18 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    total_sizes_and_set_cursor(game, self);
}

// 0x08B1916C (self = object, a1 = a begin, a2 = an end or 0): 0x08B19154 seeds a walk at sp; every node's string at +8
// is compared byte for byte with [a1, a2) (or, with a2 == 0, checked by 0x08B35FD8), the node answers the address when
// it matches and 0x08B18CEC moves to the next node. v0 = the node or 0.
GT_FUNCTION(0x08B1916Cu, find_node_by_name_2, Word, (Game &game, Ptr<Object_08B18A58> self, Ptr<u8> begin, Ptr<Object_08B1916C_2> end)) {
    GT_FRAME(0x30u);
    func_08B19154(game, frame.at(0u), pointer_cast<Object_08B1913C_1>(self->target_object));
    if (word(game, frame.at(8u)) == 0u) {
        return 0u;
    }
    for (;;) {
        const Ptr<Object_08B1916C_result> node = word(game, frame.at(0xCu));
        const Ptr<u8> text = node->name;
        // The registers the original sets before the mismatch jump to 0x08B18CEC: a1 = the right-hand cursor, a2 = begin - end.
        bool compared = false;
        if (end != 0u) {
            if (end == begin) {
                return node;
            }
            u32 left = begin;
            u32 right = text;
            bool equal = true;
            compared = true;
            do {
                if (*Ptr<u8>{left} != *Ptr<u8>{right}) {
                    equal = false;
                    break;
                }
                ++left;
                ++right;
            } while (left != end);
            if (equal) {
                return node;
            }
        } else if (gt_libc_strcmp(game, begin, text) == 0u) {
            return node;
        }
        if (compared) advance_node_cursor(game, frame.at(0u));
        else advance_node_cursor(game, frame.at(0u));
        if (word(game, frame.at(8u)) == 0u) {
            return 0u;
        }
    }
}

// Copies the reply object into the frame slot through its virtual at +0xC, then builds self from the slot and releases
// it; returns self.
GT_FUNCTION(0x08B19244u, assign_from_reply, Void, (Game &game, Ptr<Object_08B18A58> self, Ptr<Object_08B19244_1> reply, Ptr<Object_089005B0_1> target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B18A58, slot, 0u);
    const Ptr<Object_08B19244_object> object = reply->f0;
    call_address(game, object->handler, {address_of(slot), reply, target});
    copy_handle_and_notify(game, self, &slot);
    release_active_handle(game, &slot);
}

GT_FUNCTION(0x08B19354u, func_08B19354, Word, (Game &game, Ptr<Object_08B1928C> scope, Ptr<u8> name)) {
    return find_scope_entry_by_name(game, scope, name, 1u);
}

GT_FUNCTION(0x08B19390u, find_and_invoke_by_name, Void, (Game &game, Ptr<Object_08B18BCC> self, Ptr<u8> name, u32 third)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = find_in_held_scope(game, pointer_cast<Object_08B1935C>(self), name);
    }
    invoke_with_stored_value(game, self, result, third);
}

// 0x08B193CC (a0 = object): name = 0x08B1935C(a0); tail 0x08B18C78(a0, name).
GT_FUNCTION(0x08B193CCu, find_and_pass_value, Word, (Game &game, Ptr<Object_08B18C78> object, Ptr<u8> name)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        value = find_in_held_scope(game, pointer_cast<Object_08B1935C>(object), name);
    }
    return pass_value_to_other(game, object, value);
}

// Constructs a string joining the pieces two other objects hold.
GT_FUNCTION(0x08B193F8u, construct_qualified_name, Word, (Game &game, Ptr<u32> self, Ptr<Object_08B193F8_1> other)) {
    GT_FRAME(0x10u);
    *self = table_shared_text;
    const Ptr<Object_08B193F8_source> source = other->f2C;
    if (source != 0u) {
        const u32 base = source->f8;
        if (base != 0u) {
            append_qualified_name(game, base, self);
            if (word(game, *self - 0xCu) != 0u) append_chars(game, pointer_cast<Object_08B952A8>(self), text_08CB5288, 2u);
            const Ptr<u8> piece = source->f4;
            const u32 length = gt_libc_strlen(game, piece);
            append_chars(game, pointer_cast<Object_08B952A8>(self), piece, length);
        }
    }
    if (word(game, *self - 0xCu) != 0u) append_chars(game, pointer_cast<Object_08B952A8>(self), text_08CB5288, 2u);
    const Ptr<u8> tail = other->tail;
    const u32 tail_length = gt_libc_strlen(game, tail);
    append_chars(game, pointer_cast<Object_08B952A8>(self), tail, tail_length);
    return self;
}

// find_and_fill_record(a, b, c, d) -> a, after fill_record_from_source(a, b, find_in_held_scope(b, c), d).
GT_FUNCTION(0x08B19590u, find_and_fill_record, Void, (Game &game, Ptr<Object_08B194E0> a, u32 b, Ptr<u8> c, u32 d)) {
    GT_FRAME(0x10u);
    const u32 found = find_in_held_scope(game, b, c);
    (void)fill_record_from_source(game, a, b, found, d);
}

GT_FUNCTION(0x08B1965Cu, find_and_assign_record, Word, (Game &game, Ptr<Object_08B18A58> self, Ptr<Object_08B195EC_1> source, Ptr<u8> key, u32 option)) {
    GT_FRAME(0x10u);
    const u32 found = find_in_held_scope(game, pointer_cast<Object_08B1935C>(source), key);
    assign_record_or_clear(game, self, source, found, option);
    return self;
}

// Parses the dot-separated / bracketed `string` against `source`, building up the result in `self`; `fallback` is the separator
// argument for a part without brackets. A null string, or its end, copies `source` into `self`; a failed parse clears `self`.
GT_FUNCTION(0x08B196B8u, resolve_dotted_path, Void, (Game &game, Ptr<Object_08B18A58> self, Ptr<Object_08B18A58> source, Ptr<s8> string, u32 fallback)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B18A58, local_0, 0u);
    if (string == 0u) {
        copy_handle_and_notify(game, self, source);
        return;
    }
    const auto clear = [&]() {
        self->target_object = 0u;
        self->f4 = 0u;
        self->f8 = 0u;
    };
    Ptr<s8> cursor = string;
    while (*cursor != 0) {
        Ptr<Object_08B18B98_1> closing = 0u;
        u32 tail = 0u;
        const Ptr<Object_08B1916C_2> token = find_dot_or_bracket_2(game, cursor);
        if (token != 0u && token->first_char == 0x5B) {
            const Ptr<s8> inside = address_of(token->inside);
            closing = find_char_in_string(game, inside, 0x5Du);
            if (closing == 0u) {
                clear();
                return;
            }
            tail = parse_decimal_digits(game, inside, closing);
        }
        const Ptr<Object_08B1916C_result> value = find_node_by_name_2(game, source, pointer_cast<u8>(cursor), token);
        const u32 selected = (closing | token) != 0u ? tail : fallback;
        cursor = address_of(token->inside);
        if (value == 0u) {
            clear();
            return;
        }
        fill_record_from_source(game, pointer_cast<Object_08B194E0>(&local_0), pointer_cast<Object_08B19538_1>(source), value, selected);
        assign_handle_2(game, source, &local_0);
        release_active_handle(game, &local_0);
        if (token == 0u) break;
        if (closing != 0u) {
            const s32 after = closing->character;
            cursor = after == 0x2E ? address_of(closing->f2) : address_of(closing->character);
        }
    }
    copy_handle_and_notify(game, self, source);
}

// resolve_dotted_path of a copy of `source` with (`string`, `fallback`), copied into `out`; the two temporaries are destroyed
GT_FUNCTION(0x08B19814u, resolve_dotted_path_from_copy, Void, (Game &game, Ptr<Object_08B18A58> out, Ptr<Object_08B18A58> source, Ptr<s8> string, u32 fallback)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08B18A58, source_copy, 0u);
    GT_LOCAL(Object_08B18A58, result, 0xCu);
    (void)copy_handle_and_notify(game, &source_copy, source);
    (void)resolve_dotted_path(game, &result, &source_copy, string, fallback);
    (void)copy_handle_and_notify(game, out, &result);
    (void)release_active_handle(game, &result);
    (void)release_active_handle(game, &source_copy);
}

GT_FUNCTION(0x08B19894u, func_08B19894, Word, (Game &game)) {
    g_static_instance = methods_08CBFF88;
    return methods_08CBFF88;
}

// 0x08B198A8: a one-time static initialiser. When the guard byte at 0x08D68928 is clear and 0x08B6441C answers
// non-zero, the block at 0x08D68930 gets its vtable (+0 and +8) and cleared fields, 0x08B64494 runs on the guard and
// 0x08B77B1C registers 0x08B19894. v0 = the block.
GT_FUNCTION(0x08B198A8u, initialize_static_instance_once, Word, (Game &game)) {
    constexpr u32 kGuard = &g_08D68928;
    constexpr u32 kBlock = &g_static_instance;
    GT_FRAME(0x10u);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, kGuard)))) == 0u) {
        if (static_cast<u32>(cxa_guard_acquire(game, kGuard)) != 0u) {
            put(game, kBlock + 0x8u, text_08CB528C);
            put(game, kBlock + 0x30u, 0u);
            put(game, kBlock + 0x4u, 0u);
            put(game, kBlock + 0xCu, 0u);
            put(game, kBlock + 0x10u, 0u);
            put(game, kBlock + 0x14u, 0u);
            put(game, kBlock + 0x1Cu, 0u);
            put(game, kBlock + 0x20u, 0u);
            put(game, kBlock + 0x24u, 0u);
            put(game, kBlock + 0x2Cu, 0u);
            put(game, kBlock, methods_08CD92E0);
            cxa_guard_release(game, kGuard);
            libc_atexit(game, 0x08B19894u);
        }
    }
    return kBlock;
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08B19948: tests the word at a0 against ten type probes; the first that matches with a non-zero word at +4 wins
// (returns 1), the last probe also answers 0 when it matches with +4 zero.
GT_FUNCTION(0x08B19948u, is_nonnull_of_known_type, Word, (Game &game, Ptr<Object_08B19948> self)) {
    GT_FRAME(0x10u);
    auto matches = [&](u32 probe) -> bool {
        if (self->type_id != call_address(game, probe, {self}).v0) return false;
        return self->f4 != 0u;
    };
    if (matches(0x08BC473Cu) || matches(0x08BC48B4u) || matches(0x08BC45C4u) || matches(0x08BC444Cu) ||
        matches(0x08BC42D4u) || matches(0x08B9E8D4u) || matches(0x08BC415Cu) || matches(0x08BC3FE4u) ||
        matches(0x08BC4A2Cu)) {
        return 1u;
    }
    const u32 object_type = self->type_id;
    const u32 last = static_cast<u32>(get_current_thread_record(game));
    return (object_type == last && self->f4 != 0u) ? 1u : 0u;
}

// Static registrations: for (first=1, second=0xFFFF) clears two global lists, registers thirteen factory objects
// and three further object pairs, then returns the final list-add; any other pair returns 1 or 0xFFFF at once.
GT_FUNCTION(0x08B19A8Cu, register_static_objects, Word, (Game &game, u32 first, u32 second)) {
    if (first != 1u) return 1u;
    if (second != 0xFFFFu) return 0xFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08B19A8C_table_a> table_a = pointer_cast<Object_08B19A8C_table_a>(&g_table_a_list);
    const Ptr<Object_08B19A8C_table_b> table_b = &g_table_b_list;
    table_a->f8 = 0u;
    table_a->f4 = 0u;
    table_b->f8 = 0u;
    table_b->f4 = 0u;
    table_a->f0 = 0u;
    table_b->f0 = 0u;
    const auto prepare_object = [&](Ptr<Object_08B19A8C_object> object, u32 vtable) {
        object->f8 = vtable;
        object->f30 = 0u;
        object->f2C = 0u;
    };
    {
        const Ptr<Object_08B19A8C_object> object = get_unsigned_char_type(game);
        prepare_object(object, text_08CB5294);
        append_to_global_list(game, get_unsigned_char_type(game));
    }
    {
        const Ptr<Object_08B19A8C_object> object = static_cast<u32>(get_current_thread_record(game));
        prepare_object(object, text_08CB52A4);
        append_to_global_list(game, static_cast<u32>(get_current_thread_record(game)));
    }
    {
        const Ptr<Object_08B19A8C_object> object = static_cast<u32>(get_holding_thread_record(game));
        prepare_object(object, text_08CB52AC);
        append_to_global_list(game, static_cast<u32>(get_holding_thread_record(game)));
    }
    {
        const Ptr<Object_08B19A8C_object> object = get_64_bit_value_type_tag(game);
        prepare_object(object, text_08CB52B4);
        append_to_global_list(game, get_64_bit_value_type_tag(game));
    }
    {
        const Ptr<Object_08B19A8C_object> object = func_08BC4A2C(game);
        prepare_object(object, text_08CB52BC);
        append_to_global_list(game, func_08BC4A2C(game));
    }
    {
        const Ptr<Object_08B19A8C_object> object = get_signed_char_type(game);
        prepare_object(object, text_08CB52C4);
        append_to_global_list(game, get_signed_char_type(game));
    }
    {
        const Ptr<Object_08B19A8C_object> object = get_signed_short_type(game);
        prepare_object(object, text_08CB52CC);
        append_to_global_list(game, get_signed_short_type(game));
    }
    {
        const Ptr<Object_08B19A8C_object> object = get_signed_int_type(game);
        prepare_object(object, text_08CB52D4);
        append_to_global_list(game, get_signed_int_type(game));
    }
    {
        const Ptr<Object_08B19A8C_object> object = func_08BC415C(game);
        prepare_object(object, text_08CB52DC);
        append_to_global_list(game, func_08BC415C(game));
    }
    {
        const Ptr<Object_08B19A8C_object> object = get_unsigned_char_type(game);
        prepare_object(object, text_08CB52E4);
        append_to_global_list(game, get_unsigned_char_type(game));
    }
    {
        const Ptr<Object_08B19A8C_object> object = func_08BC444C(game);
        prepare_object(object, text_08CB52EC);
        append_to_global_list(game, func_08BC444C(game));
    }
    {
        const Ptr<Object_08B19A8C_object> object = static_cast<u32>(func_08B9E8D4(game));
        prepare_object(object, text_08CB52F8);
        append_to_global_list(game, static_cast<u32>(func_08B9E8D4(game)));
    }
    {
        const Ptr<Object_08B19A8C_object> object = func_08BC3FE4(game);
        prepare_object(object, text_08CB5304);
        append_to_global_list(game, func_08BC3FE4(game));
    }
    Ptr<Object_08BC415C_result> node = 0u;
    {
        const Ptr<Object_08B19A8C_object_v2> object = get_static_list_node(game);
        const u32 child = func_08B9BF48(game);
        object->f8 = child;
        object->f4 = text_08CB5310;
        node = func_08BC4BA4(game);
    }
    {
        const u32 creator = get_static_list_node(game);
        node->text = text_08CB5314;
        node->creator = creator;
        node->f30 = 0u;
        node = func_08BC4BA4(game);
        append_to_global_list(game, node);
    }
    {
        const Ptr<Object_08B19A8C_object_v3> object = get_static_list_node_2(game);
        const u32 child = func_08B9BF48(game);
        object->f8 = child;
        object->f4 = text_08CB531C;
        node = func_08BC4D2C(game);
    }
    {
        const u32 creator = get_static_list_node_2(game);
        node->text = text_08CB5324;
        node->creator = creator;
        node->f30 = 0u;
        node = func_08BC4D2C(game);
        append_to_global_list(game, node);
    }
    {
        const Ptr<Object_08BC415C_result> object = func_08BC4EB4(game);
        const u32 creator = get_static_list_node_2(game);
        object->text = text_08CB5340;
        object->creator = creator;
        object->f30 = 0u;
        node = func_08BC4EB4(game);
    }
    frame.close();
    return append_to_global_list(game, node);
}

// Whether the calling thread holds it.
GT_FUNCTION(0x08B19DC8u, is_held_by_current_thread, Word, (Game &game, Ptr<Object_08B19DC8> self)) {
    GT_FRAME(0x10u);
    const u32 owner = self->owner;
    u32 result = 0u;
    if (owner == static_cast<u32>(get_holding_thread_record(game)) && self->held_count != 0u) {
        result = 1u;
    } else {
        const u32 again = self->owner;
        if (again == get_64_bit_value_type_tag(game) && self->held_count != 0u) result = 1u;
    }
    return result;
}

// 0x08B19E30: 0x08C4D2E4(caller's self, a1 & 0xFF) — the delay slot masks the second argument to a byte.
GT_FUNCTION(0x08B19E30u, set_value_from_byte_2, Word, (Game &game, Ptr<Object_08B19E30> self, u32 a1)) {
    GT_FRAME(0x10u);
    return set_value_from_byte(game, self, a1 & 0xFFu);
}

// 0x08B19E68: 0x08C4D7D4 with all four argument registers the caller passed.
GT_FUNCTION(0x08B19E68u, store_double_value, Word, (Game &game, u32 cell, u32 second, u32 low, u32 high)) {
    GT_FRAME(0x10u);
    return store_double_by_type(game, cell, second, low, high);
}

GT_FUNCTION(0x08B19E84u, set_value_from_int_2, Void, (Game &game, u32 cell, u32 value)) {
    GT_FRAME(0x10u);
    set_value_from_int(game, cell, value);
}

// 0x08B19EA0: 0x08C4DC48(caller's object, out).
GT_FUNCTION(0x08B19EA0u, get_float_value_2, Word, (Game &game, Ptr<Object_08B19EA0> object, Ptr<float> out)) {
    GT_FRAME(0x10u);
    return get_as_float(game, object, out);
}

// 0x08B19EBC: 0x08C4DF20(caller's descriptor, out).
GT_FUNCTION(0x08B19EBCu, convert_to_double, Word, (Game &game, Ptr<Object_08B19EBC> descriptor, Ptr<Object_08B19EBC_1> out)) {
    GT_FRAME(0x10u);
    return convert_value_to_double(game, descriptor, out);
}

// 0x08B19ED8: 0x08C4E244(caller's cell, out).
GT_FUNCTION(0x08B19ED8u, get_value_as_int_2, Word, (Game &game, u32 cell, Ptr<Object_08B19ED8_1> out)) {
    GT_FRAME(0x10u);
    return get_value_as_int(game, cell, out);
}

// 0x08B19EF4: 0x08C4E448(caller's descriptor, out).
GT_FUNCTION(0x08B19EF4u, get_value_as_bool_2, Word, (Game &game, Ptr<Object_08B19EF4> descriptor, Ptr<u8> out)) {
    GT_FRAME(0x10u);
    return get_value_as_bool(game, descriptor, out);
}

// func_08B19FA4() -> 0x08D6896C.
GT_FUNCTION(0x08B19FA4u, func_08B19FA4, Word, (Game &)) {
    return &g_08D6896C;
}

// 0x08ACC6B4: j 0x08ACC640; lw self, 0x0(self)
// 0x08AD096C: j 0x08B2E9F8; nop
// 0x08B19FEC: j 0x08B19FB0; lw self, 0x0(self)
GT_FUNCTION(0x08B19FECu, func_08B19FEC, Void, (Game &game, Ptr<Object_08B19FEC> self)) {
    set_flag_and_wake_waiters(game, self->f0);
}

// ---- 0x08B1A02C: 0x08B34888(this); 0x08B34B24(this); v0 = the byte at +0x2C read between the calls. ----
GT_FUNCTION(0x08B1A02Cu, get_flag_locked, Word, (Game &game, Ptr<Object_08B1A02C> self)) {
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, address_of(self->recursive_lock));
    const u32 value = u8_at(game, self + 0x2Cu);
    RecursiveLock_release(game, address_of(self->recursive_lock));
    return value;
}

// 0x08B1A06C: self = the word at self; calls 0x08B1A02C.
GT_FUNCTION(0x08B1A06Cu, get_target_flag_locked, Word, (Game &game, Ptr<Object_08B1A06C> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B1A02C> argument_value = self->f0;
    return get_flag_locked(game, argument_value);
}

// 0x08A8DB8C: j 0x08A8DAB4; addiu a2, zero, 5
// 0x08ACC0EC: j 0x08ACBC10; lw self, 0(self)
// 0x08AD096C: j 0x08B2E9F8; nop
// 0x08B19FEC: j 0x08B19FB0; lw self, 0(self)
// 0x08B1A0B4: j 0x08B1A088; lw self, 0(self)
GT_FUNCTION(0x08B1A0B4u, func_08B1A0B4, Void, (Game &game, Ptr<Object_08B1A0B4> self)) {
    clear_flag_locked_2(game, self->f0);
}

// Waits under the lock until one of the two flags is set.
GT_FUNCTION(0x08B1A0BCu, wait_for_either_flag, Word, (Game &game, Ptr<Object_08B1A0BC> self)) {
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, address_of(self->recursive_lock));
        for (;;) {
            u32 ready = u8_at(game, self + 0x2Cu);
            if (ready == 0u) ready = u8_at(game, self + 0x2Du);
            if (ready != 0u) break;
            wait_releasing_lock(game, address_of(self->recursive_lock));
        }
    }
    return static_cast<u32>(RecursiveLock_release(game, address_of(self->recursive_lock)));
}

GT_FUNCTION(0x08B1A128u, func_08B1A128, Word, (Game &game, Ptr<Object_08B1A128> self)) {
    return wait_for_either_flag(game, self->waiter);
}

// Lock/unlock pair around a flag byte: 0x08B34888(a0), byte +0x2D = 1, 0x08B34CA0(a0), then tail call 0x08B34B24(a0).
GT_FUNCTION(0x08B1A130u, set_second_flag_and_wake_waiters, Void, (Game &game, Ptr<Object_08B19FB0> self)) {
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, address_of(self->lock));
    put8(game, self + 0x2Du, 1u);
    move_pending_nodes_to_list(game, address_of(self->lock));
    RecursiveLock_release(game, address_of(self->lock));
}

GT_FUNCTION(0x08B1A16Cu, func_08B1A16C, Void, (Game &game, Ptr<Object_08B19FEC> self)) {
    set_second_flag_and_wake_waiters(game, self->f0);
}

// Tail call to 0x08B1A16C with this + 0x10 (the delay slot's addiu runs before the jump).
GT_FUNCTION(0x08B1A174u, func_08B1A174, Void, (Game &game, Ptr<Object_08B19FF4> node)) {
    func_08B1A16C(game, address_of(node->f10));
}

// Releases the queued references while the queue is marked active.
GT_FUNCTION(0x08B1A17Cu, drain_reference_queue, Word, (Game &game, Ptr<Object_08B1A17C> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B1F1C4> queue = address_of(self->f0.node);
    u32 answer = u8_at(game, self + 0x60u);
    u32 result = answer;
    while (answer != 0u) {
        if (check_pair_zero_until_equal(game, self + 0x3Cu) != 0u) {
            wait_for_signal_locked(game, address_of(self->f0));
            const u32 answer_2 = u8_at(game, self + 0x60u);
            result = answer_2;
            if (answer_2 == 0u) return result;
        }
        const Ptr<Object_08B19FF4> node = pop_node_lock_free(game, queue);
        if (node != 0u) {
            release_queued_reference(game, node);
            const Ptr<Object_08C4E810> shared = node->shared_ref;
            if (shared != 0u) {
                const u32 uses = shared->use_count;
                shared->use_count = uses - 1u;
                if (uses == 1u) {
                    const Ptr<Object_08B1A17C_table> table = shared->method_table;
                    call_pointer(game, table->callback, {shared});
                    const u32 weak = shared->weak_count;
                    shared->weak_count = weak - 1u;
                    if (weak == 1u) {
                        const Ptr<Object_08B1A17C_table> weakTable = shared->method_table;
                        call_pointer(game, weakTable->weak_callback, {shared});
                    }
                }
            }
            func_08B34DA0(game);
            operator_delete(game, node);
        }
        answer = u8_at(game, self + 0x60u); result = answer;
    }
    return result;
}

// 0x08B1A284 (a0 = this): 0x08B2E924(this), then the tail call 0x08B1A17C(this); its v0 is the answer.
GT_FUNCTION(0x08B1A284u, drain_reference_queue_with_prestep, Word, (Game &game, Ptr<Object_08B1A17C> self)) {
    GT_FRAME(0x10u);
    func_08B2E924(game);
    return drain_reference_queue(game, self);
}

// 0x08B1A338 (a0 = a source, a1 = a target, a2 = a pair): 0x08B1A2AC(source, target) and 0x08B1A0B4(source); a 0x20-byte block
// (two zeroed head words, 0x08B34DA8 on its tail) takes the source's {+0, +4} at +0x10/+0x14 - the word at +4 with its count at
// +4 bumped when set - and the pair at +0x18/+0x1C; 0x08B1F1C4(target+0x2C, block), 0x08B28C74(target), v0 = source.
GT_FUNCTION(0x08B1A338u, enqueue_shared_value_with_pair, Word, (Game &game, Ptr<Object_08B1A0B4> source, Ptr<Object_08ACD404_1> target, Ptr<Object_08B1A338_2> pair_value)) {
    GT_FRAME(0x20u);
    Class_08CD9310_construct(game, source);
    func_08B1A0B4(game, source);
    const Ptr<Object_08B19FF4> block = static_cast<u32>(operator_new(game, 0x20u));
    block->f0 = 0u;
    block->f4 = 0u;
    func_08B34DA8(game, address_of(block->member));
    block->f10.f0 = pointer_cast<Object_08B19FB0>(source->f0);
    const Ptr<Object_08C4E810> shared = source->shared;
    block->shared_ref = shared;
    if (shared != 0u) shared->use_count += 1u;
    const u32 first = pair_value->callback;
    const u32 second = pair_value->f4;
    block->slot.handler = first;
    block->slot.f4 = second;
    enqueue_node_lock_free(game, address_of(target->node), block);
    signal_waiter_locked(game, target);
    return source;
}

// 0x08B1A4F4 (a0 = self): a 0x30-byte block is allocated and 0x08B28D34 builds in it (its answer is dropped), the block's
// bytes +0x2C / +0x2D are set and *self takes the block; a 0x10-byte block is then filled (vtable 0x08CD9310, two 1s and the
// first block) into *(self+4); the tail 0x08B8E380 gets (self+4, block, block).
GT_FUNCTION(0x08B1A4F4u, Class_08CD9310_construct_2, Void, (Game &game, Ptr<Object_08B1A4F4> self)) {
    u32 block;
    {
        GT_FRAME(0x10u);
        block = static_cast<u32>(operator_new(game, 0x30u));
        RecursiveLock_reset(game, address_of(Ptr<Object_08B1A088>(block)->lock));
        put8(game, block + 0x2Cu, 1u);
        put8(game, block + 0x2Du, 0u);
        self->block = block;
        const Ptr<Object_08C4E810> second = static_cast<u32>(operator_new(game, 0x10u));
        second->method_table = pointer_cast<Object_08B1A17C_table>(methods_08CD9310);
        second->use_count = 1u;
        second->weak_count = 1u;
        second->owned_object = block;
        self->f4 = second;
    }
    ignore_variadic_arguments(game, self + 4u, block, block);
}

// 0x08B1A580: RecursiveLock_reset(this), construct_member_after_recursive_lock_reset(this + 0x2C), clears +0x5C and the byte at +0x60.
GT_FUNCTION(0x08B1A580u, func_08B1A580, Void, (Game &game, Ptr<Object_08B1A580> self)) {
    GT_FRAME(0x10u);
    RecursiveLock_reset(game, address_of(self->recursive_lock));
    construct_member_after_recursive_lock_reset(game, self + 0x2Cu);
    put8(game, self + 0x60u, 0u);
    put(game, self + 0x5Cu, 0u);
}

// func_08B1A5B4(this): RecursiveLock_reset(this), construct_member_after_recursive_lock_reset(this + 0x2C), byte +0x60 = 0, +0x5C = 0.
GT_FUNCTION(0x08B1A5B4u, func_08B1A5B4, Void, (Game &game, Ptr<Object_08B19F10> self)) {
    {
        GT_FRAME(0x10u);
        (void)RecursiveLock_reset(game, address_of(self->recursive_lock));
        (void)construct_member_after_recursive_lock_reset(game, self + 44u);
    }
    put8(game, self + 96u, 0u);
    put(game, self + 92u, 0u);
}

GT_FUNCTION(0x08B1A76Cu, func_08B1A76C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD9328;
    return methods_08CD9328;
}

GT_FUNCTION(0x08B1A77Cu, Class_08CD9328_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD9328;
    return methods_08CD9328;
}

GT_FUNCTION(0x08B1A78Cu, Class_08CD9328_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD9328;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B1A79Cu, func_08B1A79C, Word, (Game &)) {
    return 0u;
}

// are_all_objects_passing() -> 0 as soon as the virtual +0x8 of an object of the chain at 0x08D773D8 returns 0, else 1.
GT_FUNCTION(0x08B1A7A4u, are_all_objects_passing, Word, (Game &game)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08B1A7A4_node> node = g_passing_objects_list; node != 0u; node = node->next) {
        const Ptr<Object_08B1A7A4_object> object = node->f4;
        if (call_pointer(game, object->method_table->f8, {object}).v0 == 0u) {
            return 0u;
        }
    }
    return 1u;
}

// 0x08B1A824: calls 0x08C19BEC with a0 = 0x08D68A0C.
GT_FUNCTION(0x08B1A824u, get_global_object_value, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return get_system_config_member_value(game, pointer_cast<Object_08C19BEC>(&g_system_config));
}

// query_exit_game_flag(): func_08C19DFC(the static object at 0x08D689D0).
GT_FUNCTION(0x08B1A844u, query_exit_game_flag, Word, (Game &game)) {
    constexpr u32 kStaticObject = &g_exit_game_flag_object;
    GT_FRAME(0x10u);
    return func_08C19DFC(game, kStaticObject);
}

// Whether the first flag is set and the second is not.
GT_FUNCTION(0x08B1A864u, is_only_first_flag_set, Word, (Game &game)) {
    u32 result = 0u;
    if (g_first_flag != 0u && g_second_flag == 0u) result = 1u;
    return result;
}

// 0x08B1A890: loop: while (0x08B1A844() == 0) 0x08B2E064(); v0 = the last 0x08B1A844 answer.
GT_FUNCTION(0x08B1A890u, wait_until_ready_2, Word, (Game &game)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    while ((result = query_exit_game_flag(game)) == 0u) {
        delay_briefly(game);
    }
    return result;
}

// func_08B1A8BC(v): the global 0x08D68A28 = v.
GT_FUNCTION(0x08B1A8BCu, func_08B1A8BC, Void, (Game &game, u32 value)) {
    g_shutdown_finalizer = value;
}

GT_FUNCTION(0x08B1A8C8u, func_08B1A8C8, Word, (Game &game)) {
    return g_second_flag;
}

GT_FUNCTION(0x08B1A8D4u, func_08B1A8D4, Void, (Game &game)) {
    g_second_flag = 1u;
}

// 0x08B1AA98 (flag_word = flag): 0x08B344E0(0x08D689E4); gate = byte 0x08D68A2D; previous = byte 0x08D68A2E;
// byte 0x08D68A2E = flag & 0xFF; if gate != 0 and flag == 0: 0x08B1A9E4(). Then 0x08B3457C(0x08D689E4); v0 = previous.
GT_FUNCTION(0x08B1AA98u, set_shutdown_hold_flag, Word, (Game &game, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_shutdown_lock);
    const u32 gate = static_cast<u32>(g_shutdown_requested);
    const u32 previous = static_cast<u32>(g_shutdown_hold_flag);
    g_shutdown_hold_flag = static_cast<u8>(flag);
    if (gate != 0u && flag == 0u) {
        run_shutdown_callbacks(game);
    }
    gt_libc_page_heap_heap_unlock(game, &g_shutdown_lock);
    return previous;
}

// Raises a global flag and runs the common path.
GT_FUNCTION(0x08B1AB54u, func_08B1AB54, Word, (Game &game)) {
    g_first_flag = 1u;
    return request_shutdown(game);
}

// UTF-8 length of the UCS-2 range [begin, end).
GT_FUNCTION(0x08B1AB64u, get_utf8_length_of_range, Word, (Game &game, Ptr<u16> text, s32 begin, s32 end)) {
    u32 total = 0u;
    if (begin < end) {
        Ptr<u16> at = address_of(text[begin]);
        const u32 count = static_cast<u32>(end) - static_cast<u32>(begin);
        u32 done = 0u;
        do {
            const u32 unit = *at;
            ++done;
            ++at;
            total += 3u - (unit < 0x800u ? 1u : 0u) - (unit < 0x80u ? 1u : 0u);
        } while (done != count);
    }
    return total;
}

GT_FUNCTION(0x08B1ABB0u, count_utf8_characters, Word, (Game &game, Ptr<u8> cursor)) {
    u32 count = 0u;
    const u32 first = *cursor;
    if (first != 0u) {
        u32 step = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (table_utf8_character_lengths + first)))));
        while (step != 0u) {
            cursor += step;
            const u32 byte = *cursor;
            count += 1u;
            if (byte == 0u) break;
            step = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (table_utf8_character_lengths + byte)))));
        }
    }
    return count;
}

// read_utf8_code_point(const char **cursor) -> the UTF-8 code point at *cursor; *cursor moves past it.
// Continuation bytes are taken while the lead byte has more 1 bits (not checked to be 10xxxxxx);
// a stray continuation byte as lead gives its low 6 bits.
GT_FUNCTION(0x08B1AC1Cu, read_utf8_code_point, Word, (Game &game, Ptr<Object_08A4DF6C> cursor)) {
    u32 p = cursor->cursor;
    u32 code = *Ptr<u8>{p};
    ++p;
    if ((code & 0x80u) != 0u) {
        if ((code & 0x40u) == 0u) {
            code &= 0x3Fu;
        } else {
            u32 lead = code;
            u32 mask = 0xFFFFFFC0u;
            bool more;
            do {
                const u32 next = *Ptr<u8>{p};
                lead <<= 1;
                code = (code << 6) | (next & 0x3Fu);
                ++p;
                mask <<= 5;
                more = (lead & 0x40u) != 0u;
            } while (more);
            code &= ~mask;
        }
    }
    cursor->cursor = p;
    return code;
}

// 0x08B1AD24 (a0 = out, a1 = u16 source, a2 = count): 0x08B1AC90(out, *source, 1) `count` times, source stepping two
// bytes (the count down in the call's delay slot), then a zero byte at the end; v0 = a0.
GT_FUNCTION(0x08B1AD24u, convert_utf16_chars_to_utf8, Word, (Game &game, Ptr<Object_08B1AC90> self, Ptr<u16> source, s32 count)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B1AC90> out = self;
    for (s32 remaining = count; remaining > 0; --remaining) {
        const u32 unit = *source;
        out = write_utf8_character(game, out, unit, 1u);
        ++source;
    }
    out->f0 = 0u;
    return self;
}

// 0x08B1AD88: copies a 0-terminated u16 string from a1 to a0, one 0x08B1AC90(dst, char, 1) per char (its result is the next
// dst), then a zero byte at the end. Returns the original a0.
GT_FUNCTION(0x08B1AD88u, convert_utf16_to_utf8, Word, (Game &game, Ptr<Object_08B1AC90> start, Ptr<Object_08B1AD88_1> src)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B1AC90> dst = start;
    u32 c = static_cast<u32>(src->first_code_unit);
    if (c != 0u) {
        Ptr<u16> source_cursor = address_of(src->next_code_unit);
        do {
            dst = write_utf8_character(game, dst, c, 1u);
            c = static_cast<u32>(*source_cursor);
            ++source_cursor;
        } while (c != 0u);
    }
    dst->f0 = 0u;
    return start;
}

// UTF-8 length of a UTF-16 string.
GT_FUNCTION(0x08B1ADE4u, get_utf8_length, Word, (Game &game, Ptr<u16> text)) {
    u32 unit = *text;
    u32 length = 0u;
    while (unit != 0u) {
        ++text;
        const u32 bytes = 3u - (unit < 0x800u ? 1u : 0u) - (unit < 0x80u ? 1u : 0u);
        unit = *text;
        length += bytes;
    }
    return length;
}

// 0x08B1AF14 (a0 = out, a1 = text): the text pointer goes in the frame slot. For each byte of the text, 0x08B1AE1C(slot, 1)
// answers; its low half is stored at out (2 bytes further each time), and a zero answer returns 0 at once. At the end a zero
// half is stored and v0 = out.
GT_FUNCTION(0x08B1AF14u, convert_utf8_to_utf16, Word, (Game &game, Ptr<u16> out, u32 text)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0u);
    put(game, slot, text);
    Ptr<u16> cursor = out;
    for (;;) {
        const Ptr<u8> pointer = word(game, slot);
        if (*pointer == 0u) break;
        const u32 answer = decode_utf8_character(game, slot, 1u) & 0xFFFFu;
        *cursor = static_cast<u16>(answer);
        if (answer == 0u) return answer;
        ++cursor;
    }
    *cursor = static_cast<u16>(0u);
    return out;
}

// 0x08B1AF7C: func_324DCC(this); this+0x28..0x34 = 0 (8-byte pairs); v0 = v1 = 0.
GT_FUNCTION(0x08B1AF7Cu, func_08B1AF7C, Word, (Game &game, Ptr<Object_08B1AF7C> self)) {
    {
        GT_FRAME(0x10u);
        LightMutex_create(game, address_of(self->f0));
    }
    self->f0.channel.head = 0u;
    self->f0.channel.tail = 0u;
    self->f0.channel.waiters = 0u;
    self->f0.channel.f4 = 0u;
    return 0u;
}

// func_08B1AFB8(this): LightMutex_create(this), then +0x30, +0x34, +0x28, +0x2C = 0.
GT_FUNCTION(0x08B1AFB8u, func_08B1AFB8, Void, (Game &game, Ptr<Object_08ACD7F4_1> self)) {
    {
        GT_FRAME(0x10u);
        (void)LightMutex_create(game, self);
    }
    for (const u32 offset : {48u, 52u, 40u, 44u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08B1AFF4u, func_08B1AFF4, Void, (Game &game, Ptr<Object_08ACD7F4_1> object, u32, u32 first, u32 second)) {
    object->channel.head = first;
    object->channel.tail = second;
}

// get_last_interval(this) -> the 64-bit value at +0x30, read under the mutex at this.
GT_FUNCTION(0x08B1B198u, get_last_interval, DoubleWord, (Game &game, Ptr<Object_08ACD7F4_1> self)) {
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, self);
    const u32 low = self->channel.head;
    const u32 high = self->channel.tail;
    (void)gt_libc_page_heap_heap_unlock(game, self);
    return pair(low, high);
}

// record_interval(this): under the mutex at this, +0x30 = now - the previous stamp (+0x28, when positive),
// then the stamp = now (func_08B2E05C, 64-bit).
GT_FUNCTION(0x08B1B1E4u, record_interval, Void, (Game &game, Ptr<Object_08ACD7F4_1> self)) {
    {
        GT_FRAME(0x10u);
        const u64 now = func_08B2E05C(game);
        (void)gt_libc_page_heap_heap_lock(game, self);
        const u32 low = self->channel.waiters;
        const u32 high = self->channel.f4;
        const u64 delta = ((static_cast<u64>(static_cast<u32>(now >> 32)) << 32) | static_cast<u32>(now)) - ((static_cast<u64>(high) << 32) | low);
        if (static_cast<s32>(high) > 0 || (high == 0u && low != 0u)) {
            self->channel.head = static_cast<u32>(delta);
            self->channel.tail = static_cast<u32>(delta >> 32);
        }
        self->channel.waiters = static_cast<u32>(now);
        self->channel.f4 = static_cast<u32>(now >> 32);
    }
    gt_libc_page_heap_heap_unlock(game, self);
}

// Binary search of the signed key a0 over the halfwords at a1, with a2 as the end: lo = 0, hi = a2; while lo + 1 < hi, mid = (lo + hi) >> 1,
// and key < table[mid] moves hi to mid, otherwise lo to mid. Returns lo.
GT_FUNCTION(0x08B1B268u, search_sorted_halfword_table, Word, (Game &game, s32 key, Ptr<u16> table, u32 hi)) {
    u32 lo = 0u;
    do {
        const u32 mid = static_cast<u32>(static_cast<s32>((lo + hi)) >> 1u);
        const Ptr<u16> entry = address_of(table[mid]);
        if (key < static_cast<s32>(*entry)) hi = mid;
        else lo = mid;
    } while (static_cast<s32>(lo + 1u) < static_cast<s32>(hi));
    return lo;
}

// Leap-year test of a signed year.
GT_FUNCTION(0x08B1B2A8u, is_leap_year, Word, (Game &, s32 year)) {
    const s32 century = year / 100;
    const bool by_four = (year & 3) == 0;
    bool leap = (century & 3) == 0;
    if (year - century * 100 != 0) leap = by_four;
    return leap ? 1u : 0u;
}

// convert_date_to_day_number(year, month, day) -> the day number of the date (Gregorian, month 1..12, 1721425 for
// 0001-01-01's eve; cumulative month lengths at 0x08C9326C, leap rows 13 halves on).
GT_FUNCTION(0x08B1B2F4u, convert_date_to_day_number, Word, (Game &game, u32 value, u32 month_number, u32 day)) {
    const auto year = static_cast<s32>(value);
    const auto month = static_cast<s32>(month_number - 1u);
    s32 month_in_year = month - (month / 12) * 12;
    s32 full_year = month / 12 + year;
    if (month_in_year < 0) {
        full_year -= 1;
        month_in_year += 12;
    }
    const s32 before = full_year - 1;
    const s32 centuries = before / 100;
    u32 leap = (before & 3) == 3 ? 1u : 0u;
    if (before - centuries * 100 == 99) leap = (centuries & 3) == 3 ? 1u : 0u;
    const u32 days_before = static_cast<u32>(before) * 365u + static_cast<u32>(before / 4) - static_cast<u32>(centuries);
    const u32 month_start = u16_at(game, data_month_start_days + (leap * 13u + static_cast<u32>(month_in_year)) * 2u);
    return day + (static_cast<u32>(centuries / 4) + days_before + month_start) + 0x1A4451u;
}

// get_total_seconds(this): convert_day_time_to_seconds(func_08B1B40C(this), func_08B1B60C(this + 4)).
GT_FUNCTION(0x08B1B668u, get_total_seconds, DoubleWord, (Game &game, Ptr<Object_08B1B40C> self)) {
    u32 first = 0u;
    u32 second = 0u;
    {
        GT_FRAME(0x10u);
        first = func_08B1B40C(game, self);
        second = func_08B1B60C(game, address_of(self->time));
    }
    return convert_day_time_to_seconds(game, first, second);
}

// Seconds (seconds_low:seconds_high, 64-bit) to the date and time: t = seconds + 12 h; v0 = convert_days_to_date(t / 86400) and
// v1 = split_seconds_into_hms(t % 86400) (the 64-bit division routines divide_signed_int64 and modulo_signed_int64). The original packs them
// through stack bytes field by field; every bit lands where it was.
GT_FUNCTION(0x08B1B740u, convert_seconds_to_date_time, DoubleWord, (Game &game, u32 seconds_low, u32 seconds_high)) {
    const u32 low = seconds_low + 0xA8C0u;
    const u32 high = seconds_high + (low < seconds_low ? 1u : 0u);
    GT_FRAME(0x20u);
    const u32 days = divide_signed_int64(game, low, high, 0x15180u, 0u);
    const u32 date = convert_days_to_date(game, days);
    const u32 seconds = modulo_signed_int64(game, low, high, 0x15180u, 0u);
    const u32 time = split_seconds_into_hms(game, seconds);
    return pair(date, time);
}

// run_registered_callbacks(): runs every registered callback (list at 0x08D773E0: next +0x0, entry +0x4 = {function,
// argument}).
GT_FUNCTION(0x08B1B87Cu, run_registered_callbacks, Void, (Game &game)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08B1B87C_node> node = g_registered_callbacks; node != 0u; node = node->f0) {
        const Ptr<Object_08B1B87C_entry> entry = node->entry;
        if (const u32 function = entry->callback; function != 0u) (void)call_pointer(game, function, {entry->f4});
    }
}

GT_FUNCTION(0x08B1B8F0u, func_08B1B8F0, Void, (Game &game)) {
    func_08B2E20C(game);
}

GT_FUNCTION(0x08B1B8F8u, func_08B1B8F8, Void, (Game &game)) {
    func_08B2E20C(game);
}

// create_thread_record_without_info(a, b) -> create_thread_record(&{0, 0}, a, b).
GT_FUNCTION(0x08B1B900u, create_thread_record_without_info, Word, (Game &game, u32 params, u32 a1)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    return create_thread_record(game, frame.at(0u), params, a1);
}

// 0x08B2E7DC(info, params, third); the low byte of `tag` goes to +0xC of the object it gives, then 0x08B2E214 on the object, which is returned.
GT_FUNCTION(0x08B1B92Cu, create_tagged_thread_record, Word, (Game &game, u32 info, u32 params, u32 third, u32 tag)) {
    GT_FRAME(0x10u);
    const u32 tag_byte = tag & 0xFFu;
    const Ptr<Object_08B1BA0C> object = create_thread_record(game, info, params, third);
    object->tag = static_cast<u8>(tag_byte);
    func_08B2E214(game, address_of(object->thread));
    return object;
}

// create_thread_record_with_empty_callback(a, b, flag) -> create_tagged_thread_record(a, &local pair (0, 0), b, flag).
GT_FUNCTION(0x08B1B96Cu, create_thread_record_with_empty_callback, Word, (Game &game, u32 a, u32 b, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    put(game, frame.at(0x0u), 0u);
    put(game, frame.at(0x4u), 0u);
    return create_tagged_thread_record(game, a, frame.at(0x0u), b, flag);
}

// 0x08B1B99C: func_08B2E224(this) then destroy_and_delete_thread(this), both with this in a0.
GT_FUNCTION(0x08B1B99Cu, destroy_and_delete_global_thread, Word, (Game &game, Ptr<u32> self)) {
    {
        GT_FRAME(0x10u);
        func_08B2E224(game, self);
    }
    return destroy_and_delete_thread(game, pointer_cast<Object_08B2E1AC>(self));
}

// 0x08B1B9C4 (72 B): calls 0x08B2E1F8(a0, flag_word), then stores the byte flag_word & 0xFF at +0xC and clears the rest of the record.
GT_FUNCTION(0x08B1B9C4u, func_08B1B9C4, Word, (Game &game, Ptr<Object_08B1B9C4> self, u32 flag_word)) {
    GT_FRAME(0x10u);
    const u32 flag = flag_word & 0xFFu;
    const u32 result = func_08B2E1F8(game, address_of(self->f0));
    self->fC = flag;
    self->f14 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fD = 0u;
    self->f10 = 0u;
    return result;
}

// initialize_thread_record(this, flag): base func_08B2E1F8, then the byte +0xC = flag and the rest cleared.
GT_FUNCTION(0x08B1BA0Cu, initialize_thread_record, Void, (Game &game, Ptr<Object_08B1BA0C> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        func_08B2E1F8(game, address_of(self->thread));
    }
    self->tag = static_cast<u8>(flag);
    self->high = 0u;
    self->entry_point = 0u;
    self->f8 = 0u;
    self->fD = 0u;
    self->low = 0u;
}

// create_thread_record_without_params(a, b) -> create_thread_record(a, &{0, 0}, b).
GT_FUNCTION(0x08B1BA54u, create_thread_record_without_params, Word, (Game &game, u32 info, u32 a1)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    return create_thread_record(game, info, frame.at(0u), a1);
}

// 0x08B1BA7C: a zeroed two-word block goes to the callee as a0; v0 is the callee's.
GT_FUNCTION(0x08B1BA7Cu, create_thread_record_without_callback, Word, (Game &game, u32 a0)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    return create_thread_record_without_params(game, frame.at(0u), a0);
}

GT_FUNCTION(0x08B1BAA4u, func_08B1BAA4, Word, (Game &game, Ptr<u32> flags, u32 bit_index)) {
    const u32 mask = 1u << (bit_index & 31u);
    return (*flags & mask) != 0u ? 1u : 0u;
}

// reset_ring_state_2 with other constants:
GT_FUNCTION(0x08B1BABCu, reset_ring_state, Word, (Game &game, Ptr<Object_08B1BABC> self)) {
    self->f48 = 0x411Au;
    self->f4C = 0u;
    self->f40 = 0u;
    self->f44 = 0u;
    self->f0 = 2u;
    self->fC = 1u;
    self->f4 = 1u;
    self->f8 = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    return 2u;
}

// Initialises the block's counters: a 0x411A limit at +0x48, mode 2 at +0, +4 and +0xC set to 1, the rest zeroed.
GT_FUNCTION(0x08B1BB00u, reset_ring_state_2, Void, (Game &game, Ptr<Object_08B1BB00> self)) {
    self->f48 = 0x411Au;
    self->f4C = 0u;
    self->f40 = 0u;
    self->f44 = 0u;
    self->f0 = 2u;
    self->fC = 1u;
    self->f4 = 1u;
    self->f8 = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
}

// Advances a five-slot ring cursor: the cursor (+0) moves into +0xC, the number it displaced (+0xC) into +0x10, then the
// cursor steps on and keeps stepping while it names one of the three remembered slots (+4, +8, the old +0xC). The bit of
// the slot it stops on is cleared in the +0x14 mask; v0 = the complement mask the original leaves behind.
GT_FUNCTION(0x08B1BB44u, advance_five_slot_cursor, Void, (Game &game, Ptr<Object_08B1BB44> self)) {
    const u32 cursor = self->f0;
    const u32 remembered = self->remembered_cursor;
    const u32 skip_a = self->skip_a;
    const u32 skip_b = self->skip_b;
    // The compiler's signed division by 5: `mult` by 0x66666667, `mfhi`, `sra 1`, minus the sign.
    const auto divided_by_five = [](u32 value) {
        const s32 signed_value = static_cast<s32>(value);
        const s64 product = static_cast<s64>(signed_value) * 0x66666667LL;
        const s32 high = static_cast<s32>(static_cast<u64>(product) >> 32);
        return static_cast<u32>((high >> 1) - (signed_value >> 31));
    };
    self->remembered_cursor = cursor;
    self->f10 = remembered;
    u32 index = (cursor + 1u) - 5u * divided_by_five(cursor + 1u);
    self->f0 = index;
    for (;;) {
        const u32 next = index + 1u;
        if (skip_a != index && skip_b != index && remembered != index) break;
        index = next - 5u * divided_by_five(next);
        self->f0 = index;
    }
    const u32 answer = ~(1u << (index & 31u));
    self->f14 &= answer;
}

GT_FUNCTION(0x08B1BBECu, func_08B1BBEC, Void, (Game &game, Ptr<Object_08B1BBEC> self)) {
    const u32 answer = self->fC;
    const u32 value = self->f10;
    self->f4 = answer;
    self->f8 = value;
}

GT_FUNCTION(0x08B1BC00u, func_08B1BC00, Void, (Game &game, Ptr<Object_08B1BC00> self)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
}

GT_FUNCTION(0x08B1BC10u, func_08B1BC10, Void, (Game &game, Ptr<Object_08B1BC10> self)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
}

GT_FUNCTION(0x08B1BC8Cu, func_08B1BC8C, Void, (Game &game, Ptr<Object_08B1BC8C> self)) {
    const u32 answer = self->f8;
    self->f4 = answer;
}

GT_FUNCTION(0x08B1BE28u, func_08B1BE28, Word, (Game &game, Ptr<Object_08B1BE28> self)) {
    return self->f28;
}

GT_FUNCTION(0x08B1BE38u, func_08B1BE38, Word, (Game &game, Ptr<Object_08B1BE38> self)) {
    return self->f2C;
}

GT_FUNCTION(0x08B1BE40u, func_08B1BE40, Word, (Game &game, Ptr<Object_08B1BE38> self)) {
    return self->f30;
}

GT_FUNCTION(0x08B1BE48u, func_08B1BE48, Word, (Game &game, Ptr<Object_08B1BE48> self)) {
    return self->f78;
}

GT_FUNCTION(0x08B1BE50u, func_08B1BE50, Word, (Game &game, Ptr<Object_08B1BE50>, Ptr<Object_08B1BE48> a1)) {
    return func_08B1BE48(game, a1);
}

GT_FUNCTION(0x08B1BE58u, func_08B1BE58, Word, (Game &game, Ptr<Object_08B1BE58> self)) {
    return self->f7C;
}

GT_FUNCTION(0x08B1BEACu, func_08B1BEAC, Float, (Game &game, Ptr<Object_08B1BEAC> self)) {
    return self->f88;
}

GT_FUNCTION(0x08B1BEB4u, func_08B1BEB4, Float, (Game &game, Ptr<Object_08B1BEB4> self)) {
    return self->f8C;
}

GT_FUNCTION(0x08B1BEBCu, update_second_word_if_given, Void, (Game &game, Ptr<Object_08B1BE30> list, Ptr<Object_08B1BE28> a1)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B1BE30> self = list;
        if (a1 != 0u) self->count = func_08B1BE30(game, self, a1);
    }
}

GT_FUNCTION(0x08B1BEECu, update_second_word_if_given_2, Void, (Game &game, Ptr<Object_08B1BE50> value, Ptr<Object_08B1BE48> a1)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B1BE50> self = value;
        if (a1 != 0u) self->f4 = func_08B1BE50(game, self, a1);
    }
}

// Fills whichever of two signed words is negative from the other; true when the result is not negative.
GT_FUNCTION(0x08B1BF4Cu, fill_negative_from_other, Word, (Game &game, Ptr<Object_08B1BF4C> left, Ptr<Object_08B1BF4C_1> right)) {
    u32 first = left->f0;
    if (static_cast<s32>(first) < 0) {
        first = right->f0;
        left->f0 = first;
    }
    if (static_cast<s32>(right->f0) < 0) {
        right->f0 = first;
        first = left->f0;
    }
    return (~first) >> 31;
}

// 0x08B1BF80: 0x08B28DC4(this + 0x98); then tail call 0x08B28DC4(this).
GT_FUNCTION(0x08B1BF80u, delete_both_mutexes, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    LightMutex_delete_mutex(game, self + 0x98u);
    frame.close();
    return LightMutex_delete_mutex(game, self);
}

} // namespace gt::game
