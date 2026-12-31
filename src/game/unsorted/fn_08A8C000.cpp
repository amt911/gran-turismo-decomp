// Functions from 08A8C000 on, in address order.
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Sets the byte at +8 of the object at +0x70.
GT_FUNCTION(0x08A8C004u, func_08A8C004, Void, (Game &game, Ptr<Object_08A8C004> self, u32 value)) {
    const Ptr<Object_08A8C004_object> object = self->f70;
    object->f8 = static_cast<u8>(value);
}

GT_FUNCTION(0x08A8C010u, hCompiler_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_compiler, text_08CB1C68, 0x7Cu, 0x08A8BF98u, 0x08A8E634u, 0x08A8BFBCu);
    }
    return 0xFFFFu;
}

// Releases the member at +0x70, then frees its 12 bytes.
GT_FUNCTION(0x08A8C06Cu, free_member_object, Void, (Game &game, Ptr<Object_08A8C06C> self)) {
    u32 member = 0u;
    {
        GT_FRAME(0x10u);
        member = self->member;
        func_08B5C094(game, member);
    }
    free_memory(game, member);
}

// Decrements a counter of the shared object.
GT_FUNCTION(0x08A8C0A0u, func_08A8C0A0, Word, (Game &game, Ptr<Object_08A8C0A0> self)) {
    const Ptr<Object_08A8C0A0_shared> shared = self->shared;
    const u32 count = shared->f8 - 1u;
    shared->f8 = count;
    return count;
}

// Allocates a 0xC-byte block (allocate_memory), stores the flag byte at +8 when the block is non-null, then tail-calls
// ListNode_hook with (block, this + 0x6C).
GT_FUNCTION(0x08A8C0B4u, append_flag_node, Word, (Game &game, Ptr<Object_08A8C0B4> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    u32 block;
    {
        GT_FRAME(0x10u);
        block = allocate_memory(game, 0x0Cu, 4u);
    }
    const Ptr<u8> at8 = address_of(Ptr<Object_08A8C0B4_block>(block)->f8);
    if (at8 != 0u) *at8 = static_cast<u8>(flag);
    return ListNode_hook(game, pointer_cast<Object_089613A8>(Ptr<Object_08A8C0B4_block>(block)), address_of(self->list_node));
}

// Increments the word at *(self+0x60)+8 and returns it.
GT_FUNCTION(0x08A8C160u, func_08A8C160, Word, (Game &game, Ptr<Object_08A8C160> self)) {
    const Ptr<Object_08A8C160_object> object = self->f60;
    const u32 next = object->next + 1u;
    object->next = next;
    return next;
}

GT_FUNCTION(0x08A8C1BCu, func_08A8C1BC, Void, (Game &game, Ptr<Object_08A192D4_1> self)) {
    pop_back_2(game, self);
}

GT_FUNCTION(0x08A8C1C4u, func_08A8C1C4, Void, (Game &game, Ptr<Object_08A192D4_1> self)) {
    pop_back_2(game, self);
}

GT_FUNCTION(0x08A8C1CCu, func_08A8C1CC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A8C1D4u, func_08A8C1D4, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A8C1DCu, func_08A8C1DC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A8C1E4u, func_08A8C1E4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

// 0x08A8C298: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A8C1EC(a0, a1).
GT_FUNCTION(0x08A8C298u, hCompiler_holder_from, Word, (Game &game, Ptr<u32> self, u32 other)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return hCompiler_take_or_empty(game, self, other);
}

GT_FUNCTION(0x08A8C2D8u, hCompiler_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, kTableArgument);
    }
    return hCompiler_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A8C318u, hCompiler_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A8C318_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->record;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = hCompiler_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->record);
            result = 1u;
        }
    }
    return result;
}

// 0x08A8C4F8 (a0 = self, a1 = delta): adds the delta to the counter of the self's member at +0x18, and when the first
// node's key is below it, stores the counter in the node; sets a byte flag when the delta is positive. v0 ends as 1.
GT_FUNCTION(0x08A8C4F8u, add_to_counter_and_peak, Word, (Game &game, Ptr<Object_08A8C4F8> self, u32 delta)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A8C4F8_obj> obj = self->f50;
    obj->counter += delta;
    const u32 counter = obj->counter;
    Ptr<Object_08A8C4F8_s0> node = self->node;
    if (node == 0u) (void)gt_core_null_object_check(game);
    node = node->next;
    if (node == 0u) (void)gt_core_null_object_check(game);
    if (signed_of(node->peak) < signed_of(counter)) {
        Ptr<Object_08A8C4F8_s0> t = self->node;
        if (t == 0u) (void)gt_core_null_object_check(game);
        t = t->next;
        if (t == 0u) (void)gt_core_null_object_check(game);
        t->peak = counter;
    }
    if (signed_of(delta) > 0) self->f50->f20 = 1u;
    return 1u;
}

// 08A8C72C: walks the list at +0x34 and, per element, calls two helpers; then frees the tail node's block.
GT_FUNCTION(0x08A8C72Cu, apply_entries_and_free_list, Void, (Game &game, Ptr<Object_08A8C5D0> self, u32 arg)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A8C72C_s5> list_member = address_of(self->list);
    const Ptr<Object_08A8C72C_list> list = list_member->f4 + 0xCu;
    u32 i = 0u;
    // v0/v1 are kept as the original leaves them before each call: some callees pass them through untouched.
    for (;;) {
        const Ptr<Object_08A8C72C_begin> begin = list->begin;
        const u32 end = list->end;
        const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        const Ptr<Object_08A8C72C_begin> slot = begin + (i << 2);
        if (!(i < count)) break;
        const u32 element = slot->f0;
        const Ptr<Object_08A6167C> made = func_08A65A54(game, arg);
        replace_table_entry_2(game, self, element, made);
        ++i;
    }
    const Ptr<Object_08A8C72C_obj> obj = list_member->f4;
    func_08B5C094(game, pointer_cast<Object_08B5C094>(obj));
    const Ptr<Object_08A8C72C_list> vec = obj + 0xCu;
    func_08C2AA40(game, obj->fC, vec->end);
    const u32 data = obj->fC;
    if (data != 0u) free_memory(game, data);
    Symbol_release(game, address_of(obj->symbol));
    free_memory(game, obj);
}

// 0x08A8CE2C: container assign/insert driven by a key (`key` is the key container, `source` the source, `self` the destination
// result object). The two globals are the empty-node sentinels of the key container's maps; the frame slots are the
// iterator temporaries the library calls fill.
GT_FUNCTION(0x08A8CE2Cu, resolve_symbol_path, Void, (Game &game, Ptr<Object_08A8CE2C> self, Ptr<Object_08A192D4_1> source, Ptr<Object_08A8CE2C_2> key)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A5BAB8, empty_holder, 0u);
    GT_LOCAL(Object_08C2B010_1, indexed_part, 4u);
    GT_LOCAL(u32, next_element, 8u);
    GT_LOCAL(Object_08C2B010_1, leading_part, 0xCu);
    GT_LOCAL(u32, second_probe, 0x10u);
    GT_LOCAL(u32, first_probe, 0x14u);
    GT_LOCAL(Object_08A5BAD8, cursor, 0x18u);
    gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(self), &g_empty_holder);
    copy_symbol_at_index(game, &first_probe, pointer_cast<Object_08A759E0_1>(key), 0u);
    const u32 first_empty = g_first_symbol_tag;
    const u32 first = first_probe;
    Symbol_release(game, &first_probe);
    u32 state;
    if (first == first_empty) {
        if (self == source + 0x24u) {
            state = self->f0;
        } else {
            gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self), source->f24.f0);
            state = self->f0;
        }
    } else {
        copy_symbol_at_index(game, &second_probe, pointer_cast<Object_08A759E0_1>(key), 0u);
        const u32 second_empty = g_second_symbol_tag;
        const u32 second = second_probe;
        Symbol_release(game, &second_probe);
        if (second == second_empty) {
            if (self == source + 0x20u) {
                state = self->f0;
            } else {
                gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self), source->path.f0);
                state = self->f0;
            }
        } else {
            func_08AAE3A8(game, &cursor.core, address_of(source->path));
            Ptr<Object_08A8CE2C_element> element = cursor.core;
            while (element != 0u) {
                copy_symbol_at_index(game, &leading_part.key, pointer_cast<Object_08A759E0_1>(key), 0u);
                const Ptr<Object_08A8CE2C_found> found = func_08C2B010(game, address_of(element->f24), &leading_part);
                Symbol_release(game, &leading_part.key);
                element = cursor.core;
                if (element == 0u) gt_core_null_object_check(game);
                if (found == element + 0x28u) {
                    const s32 part_count = static_cast<s32>(key->f4 - key->begin) >> 2;
                    if (static_cast<u32>(part_count) >= 2u) {
                        element = cursor.core;
                        if (element == 0u) gt_core_null_object_check(game);
                        set_from_source_object(game, &next_element, pointer_cast<Object_08AAE358_1>(element));
                        gt_core_holder_reset(game, &cursor, next_element);
                        gt_core_holder_destroy(game, &next_element);
                        element = cursor.core;
                        if (element != 0u) continue;
                    }
                } else if (self != found + 0x14u) {
                    gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self), found->f14);
                }
                break;
            }
            gt_core_holder_destroy(game, &cursor.core);
            state = self->f0;
        }
    }
    if (state != 0u) {
        for (u32 index = 1u; index < get_item_count_minus_one(game, pointer_cast<Object_08A759BC>(key)); ++index) {
            Ptr<Object_08A8CE2C_current> current = self->f0;
            if (current == 0u) gt_core_null_object_check(game);
            if (current->f14 == 8u) break;
            current = self->f0;
            if (current == 0u) gt_core_null_object_check(game);
            const u32 method = current->method_table->f18;
            call_pointer(game, method, {address_of(cursor), current});
            const Ptr<Object_08A8CE2C_output> output = cursor.core;
            if (output != 0u) {
                copy_symbol_at_index(game, &indexed_part.key, pointer_cast<Object_08A759E0_1>(key), index);
                const Ptr<Object_08A8CE2C_found_v2> found = func_08C2B010(game, address_of(output->f24), &indexed_part);
                Symbol_release(game, &indexed_part.key);
                const u32 holder = cursor.core;
                if (holder == 0u) gt_core_null_object_check(game);
                if (found != holder + 0x28u) {
                    if (self != found + 0x14u) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self), found->f14);
                } else {
                    gt_core_holder_copy_2(game, &empty_holder, &g_empty_holder);
                    if (self != address_of(empty_holder)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self), empty_holder.core_holder);
                    gt_core_holder_destroy(game, &empty_holder.core_holder);
                    gt_core_holder_destroy(game, &cursor.core);
                    break;
                }
            }
            gt_core_holder_destroy(game, &cursor.core);
        }
    }
}

// 08A8D14C: a call fills a pointer in the frame; when it is set, the pointer is passed to 2AA358 and, if the second word is set,
// 2AA5F0 runs with the record at +0x10; then 2579EC on the frame words. Ends with 2579EC on the frame's first word.
GT_FUNCTION(0x08A8D14Cu, remove_entry_by_path, Word, (Game &game, Ptr<Object_08A192D4_1> self, u32 arg)) {
    {
        GT_FRAME(0x20u);
        GT_LOCAL(u32, local_0, 0u);
        GT_LOCAL(u32, local_4, 4u);
        resolve_symbol_path(game, pointer_cast<Object_08A8CE2C>(&local_0), self, arg);
        const u32 pointer = local_0;
        u32 object = pointer;
        if (pointer != 0u) {
            set_from_source_object(game, &local_4, object);
            const Ptr<Object_08AAE5F0> second = local_4;
            if (second != 0u) {
                const u32 record = local_0;
                if (record == 0u) gt_core_null_object_check(game);
                object = record + 0x10u;
                remove_child_entry_from_map(game, second, object);
            }
            gt_core_holder_destroy(game, &local_4);
        }
        return gt_core_holder_destroy(game, &local_0);
    }
}

// 0x08A8D1E0 (a0 = this, a1 = a value, a2 = a second value): four stack holders. 0x08A9DD14(&first) answers an object,
// 0x08A9BC30(object) a property that 0x08A7C0F0(&second, property) holds; 0x08A7B544(&third, 0x08CF6F04, &second) builds
// the third, whose +0x28 virtual receives (this); 0x08A8CE2C(&fourth, this, a2) answers a holder whose +0x1C virtual
// receives a1, and all three are released.
GT_FUNCTION(0x08A8D1E0u, assign_value_to_path, Void, (Game &game, Ptr<Object_08A192D4_1> self, u32 value, u32 other)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first, 0u);
    GT_LOCAL(u32, second, 4u);
    GT_LOCAL(u32, third, 8u);
    GT_LOCAL(u32, fourth, 0xCu);
    acquire_initialized_instance(game, address_of(first));
    const u32 object = first;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 property = get_first_member_after_lock_2(game, object);
    func_08A7C0F0(game, &second, property);
    gt_core_holder_destroy(game, &first);
    build_named_value_wrapper(game, address_of(third), &g_first_symbol_tag, address_of(second));
    const u32 wrapper = third;
    if (wrapper == 0u) gt_core_null_object_check(game);
    call_virtual(game, wrapper, 0x28u, {wrapper, self});
    resolve_symbol_path(game, pointer_cast<Object_08A8CE2C>(&fourth), self, other);
    const u32 result = fourth;
    if (result != 0u) call_virtual(game, result, 0x1Cu, {result, value});
    gt_core_holder_destroy(game, &fourth);
    gt_core_holder_destroy(game, &third);
    gt_core_holder_destroy(game, &second);
}

// func_08876B74 with other constants:
GT_FUNCTION(0x08A8DAACu, func_08A8DAAC, Word, (Game &game, Ptr<Object_08A192D4_1> owner, u32 vector)) {
    return resolve_or_create_path(game, owner, vector, 0x5u);
}

// 0x08A8DAB4(first, second, third): the vector at first + 0x14 gets one more element: when its end (+4) differs from its
// limit (+8) the slot is built by func_08AAE3A8(end, first + 0x20) and the end steps by 4, otherwise insert_path_vector_element
// grows it; then a tail jump to resolve_or_create_path(first, second, third).
GT_FUNCTION(0x08A8DAB4u, append_and_resolve_path, Void, (Game &game, Ptr<Object_08A192D4_1> first, u32 second, u32 third)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08AAE4E4_1> vector = address_of(first->f14);
        const Ptr<u32> current = vector->end;
        if (current == vector->capacity) {
            insert_path_vector_element(game, vector, current, address_of(first->path));  // a2 = a3 = first + 0x20, set before the branch
        } else {
            if (current != 0u) func_08AAE3A8(game, current, address_of(first->path));
            vector->end = vector->end + 4u;
        }
    }
    resolve_or_create_path(game, first, second, third);
}

// 0x088A3710: j 0x088A5E5C; addiu destination, destination, 0x8
// 0x089F0AF4: j 0x08B0B8CC; addiu destination, destination, 0xC
// 0x08A8DB8C: j 0x08A8DAB4; addiu a2, zero, 0x5
GT_FUNCTION(0x08A8DB8Cu, func_08A8DB8C, Void, (Game &game, Ptr<Object_08A192D4_1> destination, u32 name_vector)) {
    append_and_resolve_path(game, destination, name_vector, 0x5u);
}

// 0x08A8DBC8: builds a local object with 0x08A8DB94(out, base, a1, 8), then returns 0x08A5B9EC(out).
GT_FUNCTION(0x08A8DBC8u, ensure_child_with_mode_eight, Word, (Game &game, Ptr<Object_08A192D4_1> base, u32 a1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, out, 0u);
    find_or_create_own_child(game, &out, base, a1, 8u);
    return gt_core_holder_destroy(game, &out);
}

GT_FUNCTION(0x08A8DBF8u, ensure_child_with_mode_two, Word, (Game &game, Ptr<Object_08A192D4_1> base, u32 answer)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    find_or_create_own_child(game, &local_0, base, answer, 0x2u);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A8DC28u, ensure_child_with_mode_four, Word, (Game &game, Ptr<Object_08A192D4_1> base, u32 answer)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    find_or_create_own_child(game, &local_0, base, answer, 0x4u);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A8DC58u, ensure_child_with_mode_six, Word, (Game &game, Ptr<Object_08A192D4_1> base, u32 answer)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    find_or_create_own_child(game, &local_0, base, answer, 0x6u);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A8DC88u, ensure_child_with_mode_zero, Word, (Game &game, Ptr<Object_08A192D4_1> base, u32 answer)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    find_or_create_own_child(game, &local_0, base, answer, 0x0u);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08A8DE58 (a0 = out, a1 = object): releases the members at +0x68, +0x60, +0x58 and the list at +0x28..+0x50; v0 = out.
GT_FUNCTION(0x08A8DE58u, release_members_and_list, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A8DE58_1> obj)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, sp, 0u);
    const u32 a = obj->f68;
    func_08B5C094(game, a);
    free_memory(game, a);
    const u32 b = obj->f60;
    func_08B5C094(game, b);
    free_memory(game, b);
    obj->size -= 4u;
    const Ptr<Object_08A8DE58_c> c = obj->symbol_subtree;
    if (c != 0u) {
        destroy_string_symbol_subtree(game, c, c->f8);
        operator_delete(game, c);
    }
    const u32 cur = obj->f44;
    const u32 n = obj->size;
    if (cur == n) obj->symbol_subtree = 0u;
    else obj->symbol_subtree = word(game, n - 4u);
    const u32 d = obj->f58;
    const u32 holder_slot = obj + 0x30u;
    const Ptr<Object_08A8DE58_s2> list = address_of(obj->list);
    func_08B5C094(game, d);
    free_memory(game, d);
    func_08A90480(game, out, holder_slot);
    const Ptr<Object_08A8DE58_e> e = list->f4;
    func_08B5C094(game, pointer_cast<Object_08B5C094>(e));
    gt_core_holder_destroy(game, address_of(e->holder));
    free_memory(game, e);
    if (obj->list.f0 != list) {
        const Ptr<Object_08A8DE58_e> head = list->f4;
        if (head + 8u != holder_slot) gt_core_holder_reset(game, holder_slot, head->holder);
    } else {
        func_08A90470(game, &sp, &g_empty_holder);
        if (holder_slot != address_of(sp)) gt_core_holder_reset(game, holder_slot, sp);
        gt_core_holder_destroy(game, &sp);
    }
    return out;
}

// 0x08A8DFC8 (a0 = a stack-like object: top pointer at +0x48 (end at +0x44), current item at +0x50): pops the top slot (-4),
// finishes the item that was current (0x08C2BA70(item, item->+8), 0x08B64654(item)), makes the new top current (or clears it
// when the stack is empty) and ends in a tail call: 0x08A8C688(this) when empty or when the old item's flag byte (+0x20) was
// clear, else 0x08A8C628(this, 0x08A67DE4(this->0x60->+8, 0x08A8BFE8(this))).
GT_FUNCTION(0x08A8DFC8u, pop_stack_item, Void, (Game &game, Ptr<Object_08A8BFE8> self)) {
    const Ptr<Object_08A8DFC8_stack> stack = address_of(self->stack);
    u32 tail = 0u;
    Ptr<Object_08A618AC> argument_value = 0u;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08A8BFE8_kept_v1> old_item = self->kept_item;
        u32 top = stack->top - 4u;
        const u32 flag = old_item->f20;
        stack->top = top;
        const Ptr<Object_08A8BFE8_kept_v1> item = self->kept_item;
        if (item != 0u) {
            destroy_string_symbol_subtree(game, item, item->symbol_subtree);
            operator_delete(game, item);
            top = stack->top;
        }
        if (self->stack.begin == top) {
            self->kept_item = 0u;
            tail = 0x08A8C688u;
        } else {
            self->kept_item = word(game, top - 4u);
            if (flag == 0u) {
                tail = 0x08A8C688u;
            } else {
                const Ptr<Object_08A8DFC8_owner> owner = self->owner;
                const u32 base = owner->stack_top;
                const u32 first = func_08A8BFE8(game, self);
                argument_value = func_08A67DE4(game, base, first);
                tail = 0x08A8C628u;
            }
        }
    }
    if (tail == 0x08A8C628u) call_address(game, tail, {self, argument_value});
    else call_address(game, tail, {self});
}

// 0x08A8E090 (a0 = object): 0x08A8DFC8, unlink the node at +0x58 with 0x08B5C094, free it with 0x08A5BC54(node, 0xC, 4),
// then decrement the counter at word(+0x60) + 8. v0 = the new counter, v1 = the counter block.
GT_FUNCTION(0x08A8E090u, pop_and_free_top_node, Word, (Game &game, Ptr<Object_08A8BFE8> self)) {
    GT_FRAME(0x10u);
    pop_stack_item(game, self);
    const u32 node = self->top_node;
    func_08B5C094(game, node);
    free_memory(game, node);
    const Ptr<Object_08A8DFC8_owner> counter = self->owner;
    const u32 value = counter->stack_top - 1u;
    counter->stack_top = value;
    return value;
}

// 0x08A8E1A4 (a0 = this): 0x08A8E0E8(this, 0); block = 0x08A5BC20(12, 4); when block+8 is nonzero, block+8 = word(this+0x50);
// then 0x08B5C078(block, this+0x54); holder = word(this+0x60); word(holder+8) += 1, and v0 = the new value.
GT_FUNCTION(0x08A8E1A4u, push_record_and_count, Word, (Game &game, Ptr<Object_08A8E0E8> self)) {
    GT_FRAME(0x10u);
    push_new_record(game, self, 0u);
    const Ptr<Object_08A8E1A4_block> block = allocate_memory(game, 0xCu, 4u);
    if (block + 8u != 0u) block->last = self->last;
    ListNode_hook(game, pointer_cast<Object_089613A8>(block), address_of(self->list_node));
    const Ptr<Object_08A8E1A4_holder> holder = self->list_node.fC;
    const u32 count = holder->count + 1u;
    holder->count = count;
    return count;
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08A8E20C (210 insns): the per-object reset: allocates the node blocks, unlinks the two intrusive lists at +0x2C and
// +0x30 (asserts when a head is null), then appends a new node to the vector at +0x44 and resets the three slots.
// Frame 0x50. Stack: 0x04 = new object, 0x08 = new record, 0x0C..0x14 = the callee's output, 0x18..0x20 = a small array.
GT_FUNCTION(0x08A8E20Cu, reset_per_object_nodes_and_lists, Word, (Game &game, Ptr<Object_08A8E20C> self)) {
    GT_FRAME(0x50u);
    const u32 stack_base = frame.at(0u);
    GT_LOCAL(u32, object_slot, 4u);
    GT_LOCAL(u32, record_slot, 8u);
    GT_LOCAL(u32, built_holder, 0xCu);
    GT_LOCAL(u32, result_text, 0x10u);
    GT_LOCAL(u32, object_holder, 0x14u);
    const u32 array_begin = frame.at(0x18u);
    const u32 array_end = frame.at(0x1Cu);
    const u32 array_limit = frame.at(0x20u);

    const Ptr<hCode> object = allocate_memory(game, 0x34u, 4u);
    hCode_construct_2(game, object, 0x0Cu);
    object_slot = object;
    Holder_copy(game, &object_holder, address_of(object_slot));

    const Ptr<Object_08A8E20C_q> object_node = allocate_memory(game, 0x0Cu, 4u);
    if (object_node + 8u != 0u) func_08A90480(game, address_of(object_node->f8), address_of(object_holder));
    ListNode_hook(game, pointer_cast<Object_089613A8>(object_node), address_of(self->object_node));

    const Ptr<Object_08A8E20C_t> linked = pointer_cast<Object_08A8E20C_t>(self->object_node.prev);
    if (self + 0x30u != linked + 8u) gt_core_holder_reset(game, self + 0x30u, linked->f8);
    Ptr<Object_08A8E20C_n> current = self->object_node.f8;

    // Null checks of the first list head: a null head asserts, then the node pointer is read from +0x30 of it.
    Ptr<Object_08C2B54C> head_list = current != 0u ? address_of(current->head_list) : Ptr<Object_08C2B54C>(0x24u);
    if (current == 0u) gt_core_null_object_check(game);
    put(game, array_begin, 0);
    put(game, array_end, 0);
    put(game, array_limit, 0);
    if (head_list != array_begin) copy_assign_element_vector(game, head_list, array_begin);

    destroy_elements_2(game, word(game, array_begin), word(game, array_end), stack_base + 1u);
    {
        const u32 storage = word(game, array_begin);
        if (storage != 0u) free_memory(game, storage);
    }

    // Three list steps, each: head = word(self+0x30); asserts when null; then the entry at +0x30 of it.
    {
        const Ptr<Object_08A8E20C_n> node = self->object_node.f8;
        if (node == 0u) gt_core_null_object_check(game);
        current = word(game, node + 0x30u);
    }
    if (current == 0u) gt_core_null_object_check(game);
    current->f14 = 0;
    {
        const Ptr<Object_08A8E20C_n> node = self->object_node.f8;
        if (node == 0u) gt_core_null_object_check(game);
        current = word(game, node + 0x30u);
        if (current == 0u) gt_core_null_object_check(game);
        current->f10 = 0;
    }

    const Ptr<Object_08A8E20C_n> current_head = self->object_node.f8;
    if (current_head == 0u) gt_core_null_object_check(game);
    acquire_initialized_instance(game, address_of(built_holder));

    const Ptr<Object_08A9BE00> built = built_holder;
    if (built == 0u) gt_core_null_object_check(game);
    build_relative_path(game, address_of(result_text), built, self + 0x74u);

    const Ptr<Object_08A8E20C_n> target = word(game, current_head + 0x30u);
    if (target == 0u) gt_core_null_object_check(game);
    String_assign(game, target + 0x28u, &result_text);

    // Drop one reference to the callee's result, unless it is the shared static block.
    const u32 text = result_text;
    const u32 text_block = text - 0x0Cu;
    if (text_block != &g_empty_string_sentinel) {
        const u32 references = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) String_free_block(game, text_block);
    }
    gt_core_holder_destroy(game, &built_holder);

    // New node: 0x24 bytes, appended to the vector at +0x44 (or grown when end == capacity).
    const Ptr<Object_08A8E0E8_record> record = static_cast<u32>(operator_new(game, 0x24u));
    record->f10 = record + 4u;
    record->f21 = 1;
    record->f14 = 0;
    record->f4 = 0;
    record->f8 = 0;
    record->fC = record + 4u;
    record->f18 = 0;
    record->f1C = 0;
    record->key = 0;

    const Ptr<Object_08C2ABE4> records = address_of(self->records);
    record_slot = record;
    const Ptr<Object_08C2C09C_1> end = records->end;
    if (end == records->capacity) {
        insert_into_word_vector(game, records, self->records.end, address_of(record_slot));
    } else {
        if (end != 0u) end->record = record;
        records->end = end + 4u;
    }

    const u32 new_end = self->records.end;
    put(game, self + 0x50u, word(game, new_end - 4u));
    const Ptr<Object_08A8E20C_q2> record_node = allocate_memory(game, 0x0Cu, 4u);
    if (record_node + 8u != 0u) record_node->f8 = word(game, self + 0x50u);
    ListNode_hook(game, pointer_cast<Object_089613A8>(record_node), address_of(self->record_node));

    const Ptr<Object_08A8E20C_q3> second_slot_node = allocate_memory(game, 0x0Cu, 4u);
    if (second_slot_node + 8u != 0u) second_slot_node->f8 = 0;
    ListNode_hook(game, pointer_cast<Object_089613A8>(second_slot_node), self + 0x5Cu);

    const Ptr<Object_08A8E20C_q4> third_slot_node = allocate_memory(game, 0x0Cu, 4u);
    if (third_slot_node + 8u != 0u) third_slot_node->f8 = 0;
    ListNode_hook(game, pointer_cast<Object_089613A8>(third_slot_node), self + 0x64u);

    return gt_core_holder_destroy(game, &object_holder);
}

// hCompiler_construct with other constants:
GT_FUNCTION(0x08A8E640u, hCompiler_construct_2, Word, (Game &game, Ptr<Object_08A8BFFC> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A8D308_2, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->method_table = methods_of_hCompiler;
    object->holder_count = 0u;
    object->f1C = 0u;
    object->holder_array = 0u;
    func_08AAE204(game, address_of(object->first_holder), &g_empty_holder);
    func_08AAE204(game, object + 0x24u, &g_empty_holder);
    object->f28 = object + 0x28u;
    put(game, object + 0x2Cu, object + 0x28u);
    func_08A90470(game, address_of(object->second_holder), &g_empty_holder);
    object->f34 = object + 0x34u;
    object->f38 = object + 0x34u;
    put(game, object + 0x3Cu, object + 0x3Cu);
    put(game, object + 0x40u, object + 0x3Cu);
    put(game, object + 0x44u, 0u);
    put(game, object + 0x48u, 0u);
    put(game, object + 0x4Cu, 0u);
    put(game, object + 0x50u, 0u);
    object->f54.f0 = object + 0x54u;
    put(game, object + 0x58u, object + 0x54u);
    put(game, object + 0x5Cu, object + 0x5Cu);
    put(game, object + 0x60u, object + 0x5Cu);
    put(game, object + 0x64u, object + 0x64u);
    put(game, object + 0x68u, object + 0x64u);
    object->list.next = object + 0x6Cu;
    object->list.prev = address_of(object->list);
    object->list.f8 = &g_empty_string_table;
    object->list.fC = 1u;
    func_08AAE320(game, pointer_cast<u32>(&local_4), &g_empty_holder);
    const u32 kind = object->list.fC;  // read before the allocation
    const Ptr<Object_08AAE288> made = allocate_memory(game, 0x48u, 0x4u);
    construct_derived_handle_object(game, made, &local_4, &g_first_symbol_tag, 5u, address_of(object->list.f8), kind);
    made->method_table = methods_08CD5618;
    made->tree.f10 = made + 0x28u;
    made->tree.f14 = 0u;
    made->tree.f4 = 0u;
    made->tree.subtree = 0u;
    made->tree.fC = made + 0x28u;
    made->f44 = 0u;
    made->elements.f0 = 0u;
    made->elements.count = 0u;
    local_0 = made;
    func_08AAE204(game, &local_8, address_of(local_0));
    if (object + 0x20u != address_of(local_8)) gt_core_holder_reset(game, object + 0x20u, local_8);
    if (object + 0x24u != object + 0x20u) gt_core_holder_reset(game, object + 0x24u, object->first_holder);
    gt_core_holder_destroy(game, &local_8);
    gt_core_holder_destroy(game, pointer_cast<u32>(&local_4));
    const Ptr<Object_08A8E640_footer> footer = allocate_memory(game, 0xCu, 0x4u);
    if (footer + 0x8u != 0u) footer->f8 = 0u;
    return ListNode_hook(game, pointer_cast<Object_089613A8>(footer), address_of(object->list));
}

// 0x08A8E85C (a0 = the object; v0 = 0x08B5C078's): an object constructor. 0x08A76ACC(a0) runs first, then the vtable
// 0x08CCD480 is stored and the fields at +0x14 .. +0x1C are cleared. 0x08AAE204(+0x20, 0x08CF6ED8) and (+0x24, same) build two
// node objects, +0x28 and +0x34 and +0x3C become self-linked pairs, +0x44 .. +0x50 are zero, +0x54 / +0x5C / +0x64 / +0x6C become
// self-linked pairs, and +0x74 gets the empty string header 0x08D74FDC with count 1 at +0x78. 0x08AAE320(sp + 4, 0x08CF6ED8) is a
// local node; a 0x48-byte object is made (0x08A5BC20(0x48, 4)) and built by 0x08AAEBF0(it, sp + 4, 0x08CF6F04, 5, +0x74, 1), given
// vtable 0x08CD5618 and its +0x24 .. +0x3C fields cleared; it is stored at sp + 0 and 0x08AAE204(sp + 8, sp) registers it. When
// +0x20 is not the local node at sp + 8 it is released (0x08A5BAD8(+0x20, word(sp + 8))) and +0x24 is released as well
// (0x08A5BAD8(+0x24, word(+0x20))). Both locals are freed (0x08A5B9EC), a 0xC-byte object is made (0x08A5BC20(0xC, 4)) whose byte
// +8 is cleared, and 0x08B5C078(it, +0x6C) runs last.
GT_FUNCTION(0x08A8E85Cu, hCompiler_construct, Void, (Game &game, Ptr<Object_08A8BFFC> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A8D308_2, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->method_table = methods_of_hCompiler;
    object->holder_count = 0u;
    object->f1C = 0u;
    object->holder_array = 0u;
    func_08AAE204(game, address_of(object->first_holder), &g_empty_holder);
    func_08AAE204(game, object + 0x24u, &g_empty_holder);
    object->f28 = object + 0x28u;
    put(game, object + 0x2Cu, object + 0x28u);
    func_08A90470(game, address_of(object->second_holder), &g_empty_holder);
    object->f34 = object + 0x34u;
    object->f38 = object + 0x34u;
    put(game, object + 0x3Cu, object + 0x3Cu);
    put(game, object + 0x40u, object + 0x3Cu);
    put(game, object + 0x44u, 0u);
    put(game, object + 0x48u, 0u);
    put(game, object + 0x4Cu, 0u);
    put(game, object + 0x50u, 0u);
    object->f54.f0 = object + 0x54u;
    put(game, object + 0x58u, object + 0x54u);
    put(game, object + 0x5Cu, object + 0x5Cu);
    put(game, object + 0x60u, object + 0x5Cu);
    put(game, object + 0x64u, object + 0x64u);
    put(game, object + 0x68u, object + 0x64u);
    object->list.next = object + 0x6Cu;
    object->list.prev = address_of(object->list);
    object->list.f8 = &g_empty_string_table;
    object->list.fC = 1u;
    func_08AAE320(game, pointer_cast<u32>(&local_4), &g_empty_holder);
    const u32 count = object->list.fC;  // read before the allocation
    const Ptr<Object_08AAE288> made = allocate_memory(game, 0x48u, 0x4u);
    construct_derived_handle_object(game, made, &local_4, &g_first_symbol_tag, 5u, address_of(object->list.f8), count);
    made->method_table = methods_08CD5618;
    made->tree.f10 = made + 0x28u;
    made->tree.f14 = 0u;
    made->tree.f4 = 0u;
    made->tree.subtree = 0u;
    made->tree.fC = made + 0x28u;
    made->f44 = 0u;
    made->elements.f0 = 0u;
    made->elements.count = 0u;
    local_0 = made;
    func_08AAE204(game, &local_8, address_of(local_0));
    if (object + 0x20u != address_of(local_8)) gt_core_holder_reset(game, object + 0x20u, local_8);
    if (object + 0x24u != object + 0x20u) gt_core_holder_reset(game, object + 0x24u, object->first_holder);
    gt_core_holder_destroy(game, &local_8);
    gt_core_holder_destroy(game, pointer_cast<u32>(&local_4));
    const Ptr<Object_08A8E85C_footer> footer = allocate_memory(game, 0xCu, 0x4u);
    if (footer + 0x8u != 0u) footer->f8 = 0u;
    ListNode_hook(game, pointer_cast<Object_089613A8>(footer), address_of(object->list));
}

// Destructor of an object: sets its table, resets two holders, drops the shared node at +0x74 and tears down its lists and arrays.
GT_FUNCTION(0x08A8EC08u, hCompiler_destroy, Word, (Game &game, Ptr<Object_08A8BFFC> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, record_a, 8u);
    GT_LOCAL(u32, record_b, 4u);

    self->method_table = methods_of_hCompiler;
    func_08AAE204(game, &record_a, &g_empty_holder);
    if (self + 0x20u != address_of(record_a)) gt_core_holder_reset(game, self + 0x20u, record_a);
    gt_core_holder_destroy(game, &record_a);

    func_08AAE204(game, &record_b, &g_empty_holder);
    if (self + 0x24u != address_of(record_b)) gt_core_holder_reset(game, self + 0x24u, record_b);
    gt_core_holder_destroy(game, &record_b);

    const u32 list = self->list.f8;
    const u32 node = list - 0xCu;
    if (node != &g_empty_string_sentinel) {
        const u32 left = exchange_and_add(game, list - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(left) <= 0) String_free_block(game, node);
    }

    clear_circular_list_2(game, address_of(self->list));
    clear_circular_list_3(game, self + 0x64u);
    clear_circular_list_3(game, self + 0x5Cu);
    clear_circular_list_4(game, address_of(self->f54));

    func_08C2AA30(game, word(game, self + 0x44u), word(game, self + 0x48u));
    const u32 first = word(game, self + 0x44u);
    if (first != 0u) free_memory(game, first);
    clear_entry_list(game, self + 0x3Cu);
    clear_entry_list(game, self + 0x34u);
    gt_core_holder_destroy(game, address_of(self->second_holder));
    free_circular_holder_list(game, self + 0x28u);
    gt_core_holder_destroy(game, self + 0x24u);
    gt_core_holder_destroy(game, address_of(self->first_holder));

    destroy_holders_2(game, self->holder_array, self->holder_count, frame.at(0x0u));
    const Ptr<u32> head_first = self->holder_array;
    if (head_first != 0u) free_memory(game, head_first);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

} // namespace gt::game
