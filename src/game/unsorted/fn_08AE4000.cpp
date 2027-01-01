// Functions from 08AE4000 on, in address order.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08AE4778: builds a three-word record on the frame (0xF, first, second) and either hands it to 0x08AE4568(object, record)
// when `to_object` is set, or to 0x08AE85E8(sign-extended half at object+0x1A, record) when it is not.
GT_FUNCTION(0x08AE4778u, send_two_value_message, Void, (Game &game, Ptr<Object_08AE3678> object, u32 first, u32 second, u32 to_object)) {
    GT_FRAME(0x50u);
    put(game, frame.at(0x0u), 0xFu);
    put(game, frame.at(0x4u), first);
    put(game, frame.at(0x8u), second);
    if (to_object != 0u) {
        send_to_same_id_voices(game, object, frame.at(0x0u));
        return;
    }
    dispatch_record_message(game, static_cast<u32>(static_cast<s32>(static_cast<s16>(u16(object->message_id)))), frame.at(0x0u));
}

GT_FUNCTION(0x08AE4A7Cu, func_08AE4A7C, Word, (Game &game, Ptr<Object_08AE3158>, Ptr<Object_08AE3678> object, u32 low_bits)) {
    const u32 value = (object->fB + 1u) << 24;
    return low_bits | value;
}

// Runs a task's step callback while it asks to continue (at most 0x4000 steps).
GT_FUNCTION(0x08AE55D0u, run_task_steps, Word, (Game &game, Ptr<Object_08AE3158> owner, Ptr<Object_08AE3678> task, u32 ticks, u32 argument_3, u32 argument_4, u32 argument_5, u32 argument_6, u32 argument_7)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    s32 steps = 0;
    for (;;) {
        if (task->stop_flag != 0u) break;
        if (static_cast<s32>(task->clock) > 0) break;
        if (static_cast<s32>(call_pointer(game, task->f38, {task, task, ticks, argument_3, argument_4, argument_5, argument_6, argument_7}).v0) <= 0) break;
        if (!(steps < 0x4000)) break;
        ++steps;
        if ((result = execute_sequence_command(game, owner, task, 1u)) == 0u) return result;
    }
    if (steps < 0x4000) {
        if (static_cast<s32>(call_pointer(game, task->f38, {task}).v0) > 0) {
            const u32 remaining = task->clock - ticks;
            task->clock = remaining;
            return remaining;
        }
    } else if ((g_log_flags->flags & 1u) != 0u) {
        log_formatted_message(game, g_logger->log_handle, text_08C9145C, 0x818u, text_08C916D8);
    }
    task->stop_flag = 1u;
    return 1u;
}

GT_FUNCTION(0x08AE56D8u, run_buffered_commands, Void, (Game &game, Ptr<Object_08AE3158> owner, Ptr<Object_08AE3678> object, u32 elapsed, u32, u32, u32, u32, u32)) {
    // Steps the object in a1 until its done flag or delay stops the loop.
    GT_FRAME(0x10u);
    for (;;) {
        if (s8(object->stop_flag) != 0 || static_cast<s32>(object->clock) > 0) break;
        const u32 available = get_filled_size(game, static_cast<u32>(object->buffer_id));
        if (static_cast<s32>(available) <= 0) break;
        if (execute_sequence_command(game, owner, object, 0u) == 0u) return;
    }
    const u32 remaining = is_flagged_entry_empty(game, static_cast<u32>(object->buffer_id));
    if (remaining != 0u) {
        object->stop_flag = 1u;
    } else {
        const u32 delay = object->clock;
        if (static_cast<s32>(delay) > 0) object->clock = delay - elapsed;
    }
}

GT_FUNCTION(0x08AE5BDCu, call_handler, Void, (Game &game, Ptr<Object_08AE3678> self, u32 operand)) {
    GT_FRAME(0x10u);
    low_word_before(game, self->handler);
    const u32 answer = self->handler;
    {
        u32 target = answer;
        call_address(game, target, {self, operand});
    }
}

// run_buffered_commands with other constants:
GT_FUNCTION(0x08AE61C4u, step_stream_until_delay, Void, (Game &game, u32 owner, Ptr<Object_08AE3678> object, u32 elapsed, u32, u32, u32, u32, u32)) {
    // Steps the object in a1 until its done flag or delay stops the loop.
    GT_FRAME(0x10u);
    for (;;) {
        if (s8(object->stop_flag) != 0 || static_cast<s32>(object->clock) > 0) break;
        const u32 available = get_filled_size(game, static_cast<u32>(object->buffer_id));
        if (static_cast<s32>(available) <= 0) break;
        if (process_next_stream_event(game, owner, object, 0u) == 0u) return;
    }
    const u32 remaining = is_flagged_entry_empty(game, static_cast<u32>(object->buffer_id));
    if (remaining != 0u) {
        object->stop_flag = 1u;
    } else {
        const u32 delay = object->clock;
        if (static_cast<s32>(delay) > 0) object->clock = delay - elapsed;
    }
}

// 0x08AE6268 (a0 = this, a1 = an argument): the node at this + 0x18 (when its word +8 is not negative) walks its chain through
// word +4: for each node, this + 0x10's float +0xFC scaled by 0x08CB6130 is truncated and taken off the node's word +0x4C,
// the node's bytes +0x84..+0x89 take the state's bytes +0xE4..+0xE7 split into their high and low nibbles, 0x08D40974 is
// set to 1 while the node's function at +0x28 (this, node, argument) runs, then 0x08AE8658(node's halfword +0x1A)'s bit 6 sets
// this's word +0xC bit 6, and when the node's byte +0x55 is set with bit 1 clear 0x08AE34A8(node) runs. v0 = the byte / that
// call's answer, or 1 when the first node's word +8 is negative.
GT_FUNCTION(0x08AE6268u, update_voice_list, Void, (Game &game, Ptr<Object_08AE6268> self, u32 argument_value)) {
    const Ptr<Object_08AE34A8> first = self->first_voice;
    const Ptr<Object_08AE6268_live> state = self->state;  // s2: loaded once, the first pass reads it, later passes reload this + 0x10
    const bool negative = static_cast<s32>(first->f8) < 0;
    // movz: the node is kept only when its +8 word is not negative.
    Ptr<Object_08AE34A8> node = negative ? nullptr : first;
    if (node == 0u) {
        return;
    }
    Ptr<Object_08AE6268_live> live = state;  // a2: the state the next float is loaded from
    while (node != 0u) {
        const float scaled = hot::psp_mul(live->volume, g_voice_list_scale);
        const u32 old_count = node->count;
        const Ptr<Object_08AE34A8> candidate = node->link;
        const Ptr<Object_08AE34A8> next = static_cast<s32>(candidate->f8) < 0 ? nullptr : candidate;  // s4
        node->count = old_count - truncated_word(scaled);
        node->f84 = state->fE4 & 0xF0u;
        node->f85 = state->fE5 & 0xF0u;
        node->f86 = state->fE4 & 0x0Fu;
        node->f87 = state->fE5 & 0x0Fu;
        node->f88 = state->fE6;
        node->f89 = state->fE7;
        g_voice_list_update_flag = 1u;
        call_pointer(game, node->callback, {self, node, argument_value});
        g_voice_list_update_flag = 0u;
        const u32 flags = get_active_record_word(game, static_cast<u32>(node->record_id));
        if ((flags & 0x40u) != 0u) self->flags |= 0x40u;
        const s32 busy = static_cast<s32>(static_cast<s8>(node->busy_flag));  // lb
        if (busy != 0 && (flags & 2u) == 0u) free_voice(game, node);
        node = next;
        if (node == 0u) break;
        live = self->state;  // the delay slot of the jump back
    }
}

GT_FUNCTION(0x08AE64CCu, func_08AE64CC, Word, (Game &game)) {
    return g_08D40958;
}

GT_FUNCTION(0x08AE64D8u, func_08AE64D8, Word, (Game &game)) {
    return g_08D40970;
}

GT_FUNCTION(0x08AE64E4u, func_08AE64E4, Word, (Game &game)) {
    GT_FRAME(0x10u);
    call_enter_hook(game);
    const u32 result = collect_node_values(game, pointer_cast<Object_08AD8C5C>(&g_active_record_head), 0u);
    call_leave_hook(game);
    return result;
}

GT_FUNCTION(0x08AE6520u, func_08AE6520, Word, (Game &game)) {
    GT_FRAME(0x10u);
    call_enter_hook(game);
    const u32 result = collect_node_values(game, &g_voice_node_free_list, 0u);
    call_leave_hook(game);
    return result;
}

GT_FUNCTION(0x08AE65FCu, init_default_bytes, Word, (Game &game, Ptr<Object_08AE65FC> self)) {
    self->f5 = 0x40u;
    self->f3 = 0x80u;
    self->f0 = 0u;
    self->f1 = 0u;
    self->f2 = 0x80u;
    self->f4 = 0x40u;
    return 0xFFFFFF80u;
}

// Initialises the pool table at 0x08D40978 from `config`: reads four named entries, registers sixteen 6-byte records, then allocates
// three pools and links each to its list head. Answers 1; when an allocation fails, frees the pools and answers 0.
GT_FUNCTION(0x08AE6620u, initialize_pool_table, Word, (Game &game, Ptr<s8> config)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE6620_table> table = &g_pool_table;
    gt_libc_memset(game, pointer_cast<u8>(table), 0u, 0xC0u);
    get_string_or_default_3(game, config, text_08C91930, address_of(table->first_string), 0x20u);
    get_string_or_default_3(game, config, text_08C91940, address_of(table->second_string), 0x40u);
    get_string_or_default_3(game, config, text_08C91950, address_of(table->third_string), 0x40u);
    get_string_or_default_3(game, config, text_08C91960, address_of(table->fourth_string), 0u);
    if (table->fourth_string.count != 0u && (g_log_flags->flags & 4u) != 0u) print_formatted_message(game, text_08C91970);
    Ptr<Object_08AE65FC> record = &g_pool_table_record;
    for (s32 left = 0xF; left >= 0; --left, ++record) init_default_bytes(game, record);

    const auto fail = [&]() -> u32 {
        for (const u32 slot : {0x54u, 0x3Cu, 0x24u}) {
            const u32 pool = word(game, table + slot);
            if (pool != 0u) call_hook_if_non_null(game, pool);
        }
        return 0u;
    };
    const u32 minus_one = 0xFFFFFFFFu;

    u32 count = table->first_string.count;
    u32 pool = allocate_aligned_block_2(game, ((count << 2) + count) << 5, 1u);
    table->first_pool = pool;
    if (pool == 0u) return fail();
    const Ptr<Object_08AE6620_first_head> first_head = address_of(table->first_head);
    const Ptr<Object_08AD8C18> second_head = address_of(table->f14);
    put(game, table + 4u, first_head);
    first_head->fC = 0u;
    first_head->next = first_head;
    first_head->f8 = minus_one;
    table->f14.f0 = second_head;
    second_head->tail = second_head;
    second_head->f8 = minus_one;
    second_head->fC = 0u;
    append_nodes_to_list(game, second_head, pool, table->first_string.count, 0xA0u);

    count = table->second_string.count;
    pool = allocate_aligned_block_2(game, count * 0xB8u, 1u);
    table->second_pool = pool;
    if (pool == 0u) return fail();
    const Ptr<Object_08AD8C18> third_head = address_of(table->f2C);
    table->f2C.f0 = third_head;
    third_head->tail = third_head;
    third_head->f8 = minus_one;
    third_head->fC = 0u;
    append_nodes_to_list(game, third_head, pool, table->second_string.count, 0xB8u);

    count = table->third_string.count;
    pool = allocate_aligned_block_2(game, ((count << 2) + count) << 3, 1u);
    table->third_pool = pool;
    if (pool == 0u) return fail();
    const Ptr<Object_08AD8C18> fourth_head = address_of(table->fourth_head);
    table->fourth_head.f0 = fourth_head;
    fourth_head->f8 = minus_one;
    fourth_head->tail = fourth_head;
    fourth_head->fC = 0u;
    append_nodes_to_list(game, fourth_head, pool, table->third_string.count, 0x28u);
    table->f0 = 1u;
    return 1u;
}

// Clears the header at self (two halfwords) and the 24 halfwords from +0x1A, then fills four 0xC-byte entries from
// self with (0x1000, 0x3E8) at +0x22/+0x24.
GT_FUNCTION(0x08AE68D8u, reset_header_and_entries, Void, (Game &game, Ptr<Object_08AE68D8> self)) {
    self->f0 = 0u;
    self->f2 = 0u;
    Ptr<u16> slot = address_of(self->f1A);
    for (s32 left = 0x17; left >= 0; --left) {
        *slot = 0u;
        ++slot;
    }
    u32 entry = self;
    for (s32 left = 3; left >= 0; --left) {
        put16(game, entry + 0x22u, 0x1000u);
        put16(game, entry + 0x24u, 0x3E8u);
        entry += 0xCu;
    }
}

// acquire_free_slot(flag = a0, value = a1): takes the next free 0x98-byte slot of the pool at 0x08D4098C (the slot is pool[4] when its word +8 is not negative; none: v0 = -1, reported through log_formatted_message([0x08CDFB44], 0x08C91908, 0x260, 0x08C91980) when bit 1 of [0x08CDFB3C] is set), initialises two embedded list heads at slot + 0x18 / 0x28
// (next/prev self, word +8 = -1, +0xC = 0), slot[0x10] = value, slot[0xC] = 1, slot[0x14] = flag; flag == 1 copies the 0x60 bytes at 0x08D409D4 to slot + 0x38. The slot is unlinked from its current list when it is linked (slot[0] != slot) and put at the head of the list whose sentinel is at 0x08D4097C; v0 = slot[8].
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `const u32 slot = signed_of(word(rt, candidate + 8u)) < 0 ? 0u : candidate;`; `if (slot == 0u) {`; `if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u) {`; `if (flag == 1u) {`; `} while (from != kPool + 0xA8u);`; `if (previous != slot) {`.
GT_FUNCTION(0x08AE69F4u, acquire_free_slot, Word, (Game &game, u32 flag, u32 value)) {
    GT_FRAME(0x10u);
    constexpr u32 kPool = &g_slot_pool;
    constexpr u32 kSentinel = &g_free_slot_sentinel;
    const Ptr<Object_08AE69F4_again> candidate = word(game, kPool + 4u);
    const Ptr<Object_08AE69F4_again> slot = signed_of(candidate->f8) < 0 ? nullptr : candidate;
    if (slot == 0u) {
        if ((g_log_flags->flags & 2u) != 0u) {
            log_formatted_message(game, g_log_target, text_08C91908, 0x260u, text_08C91980);
        }
        return 0xFFFFFFFFu;
    }
    const Ptr<Object_08AE69F4_head_a> head_a = address_of(slot->f18);
    const Ptr<Object_08AE69F4_head_b> head_b = address_of(slot->head_b);
    head_a->fC = 0u;
    head_a->f4 = head_a;
    head_b->fC = 0u;
    head_a->f8 = 0xFFFFFFFFu;
    head_b->f4 = head_b;
    head_b->f8 = 0xFFFFFFFFu;
    slot->f18.f0 = head_a;
    slot->f10 = value;
    slot->head_b.f0 = head_b;
    slot->is_used = 1u;
    slot->f14 = flag;
    if (flag == 1u) {
        Ptr<Object_08AE69F4_from> from = kPool + 0x48u;
        Ptr<Object_08AE69F4_to> to = address_of(slot->to);
        do {
            const u32 w0 = from->f0;
            const u32 w1 = from->f4;
            const u32 w2 = from->f8;
            const u32 w3 = from->fC;
            to->f0 = w0;
            ++from;
            ++to;
            put(game, to - 0xCu, w1);
            put(game, to - 8u, w2);
            put(game, to - 4u, w3);
        } while (from != kPool + 0xA8u);
    }
    const Ptr<Object_08AE69F4_again> previous = slot->f0;
    if (previous != slot) {
        const Ptr<Object_08AE69F4_again> next = slot->next;
        previous->next = next;
        const Ptr<Object_08AE69F4_again> again = slot->next;
        slot->next = slot;
        again->f0 = previous;
        slot->f0 = slot;
    }
    const Ptr<Object_08AE69F4_again> first = word(game, kSentinel);
    slot->next = kSentinel;
    first->next = slot;
    const Ptr<Object_08AE69F4_again> second = slot->next;
    slot->f0 = first;
    second->f0 = slot;
    return slot->f8;
}

// 0x08AE6E94: walks the list from node = word(list + 4) along word(node + 4) while word(node + 8) is non-negative. The first node whose
// signed half at +0x14 equals a1 is handed to 0x08AE6DCC(node, a1), whose result is returned; otherwise v0 is the last link test.
GT_FUNCTION(0x08AE6E94u, release_fade_node_by_key, Void, (Game &game, Ptr<Object_08AE6BCC> list, u32 key)) {
    GT_FRAME(0x10u);
    Ptr<Object_08AE6DCC> node = list->f4;
    u32 linkTest = node->f8;
    if (static_cast<s32>(linkTest) < 0) node = 0u;
    while (node != 0u) {
        if (static_cast<u32>(static_cast<s32>(static_cast<s16>(u16(node->key)))) == key) {
            release_fade_node(game, node);
            return;
        }
        node = node->next;
        linkTest = static_cast<s32>(node->f8) < 0 ? 1u : 0u;
        if (linkTest != 0u) node = 0u;
    }
}

// Finds the id among two slots; stops it, releases it and marks the slot free.
GT_FUNCTION(0x08AE6EF4u, release_channel_slot_by_id, Word, (Game &game, u32 id, Ptr<s16> slot, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    for (s32 i = 0; i < 2; ++i, ++slot) {
        const u32 stored = static_cast<u32>(*slot);
        if (stored != id) continue;
        dispatch_channel_event(game, stored, 3u, 0u, 0u);
        clear_entry_flag(game, static_cast<u32>(*slot));
        *slot = 0xFFFFu;
        return 0xFFFFFFFFu;
    }
    return 0u;
}

// Frees the sound handles of this node (all but the kept one when not forced) and of its matching siblings and children.
GT_FUNCTION(0x08AE6F58u, release_group_channels, Word, (Game &game, u32 kept, Ptr<Object_08AE6F58_1> node, u32 force, u32, u32, u32, u32, u32)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    u32 size = node->slot.f6;
    if (static_cast<s8>(size) > 0) {
        u32 slot = node + 0x30u;
        s32 i = 0;
        do {
            const s32 handle = s16_at(game, slot + 0x8u);
            ++i;
            if (handle >= 0) {
                const u32 id = static_cast<u32>(handle);
                if (force != 0u || id != kept) dispatch_channel_event(game, id, 3u, 0u, 0u);
                clear_entry_flag(game, static_cast<u32>(s16_at(game, slot + 0x8u)));
                put16(game, slot + 0x8u, 0xFFFFu);
                size = node->slot.f6;
            }
            slot += 0x2u;
        } while (i < static_cast<s8>(size));
    }
    const Ptr<Object_08AE6F58_table> table = node->table;
    const Ptr<Object_08AE6F58_next> root = table->root;
    Ptr<Object_08AE6F58_next> other = static_cast<s32>(root->f8) < 0 ? nullptr : root;
    if (other == 0u) return table;
    do {
        if (other != node && other->f8 == node->group_id) {
            u32 other_size = other->f30.f6;
            if (static_cast<s8>(other_size) > 0) {
                u32 slot = other + 0x30u;
                s32 i = 0;
                do {
                    const s32 handle = s16_at(game, slot + 0x8u);
                    ++i;
                    if (handle >= 0) {
                        dispatch_channel_event(game, static_cast<u32>(handle), 3u, 0u, 0u);
                        clear_entry_flag(game, static_cast<u32>(s16_at(game, slot + 0x8u)));
                        put16(game, slot + 0x8u, 0xFFFFu);
                        other_size = other->f30.f6;
                    }
                    slot += 0x2u;
                } while (i < static_cast<s8>(other_size));
            }
        }
        Ptr<Object_08AE6F58_next> next = other->f4;
        const bool negative = static_cast<s32>(next->f8) < 0;
        result = negative ? 1u : 0u;
        if (negative) next = 0u;
        other = next;
    } while (other != 0u);
    return result;
}

GT_FUNCTION(0x08AE75C0u, release_chain_voice_groups, Void, (Game &game, u32, Ptr<Object_08AE740C> argument_value)) {
    GT_FRAME(0x10u);
    if (argument_value != 0u) {
        const Ptr<Object_08AE740C> group = argument_value->f4;
        const bool negative = static_cast<s32>(group->f8) < 0;
        Ptr<Object_08AE740C> node = negative ? nullptr : group;
        while (node != 0u) {
            Ptr<Object_08AE740C> next = node->f4;
            const bool next_negative = static_cast<s32>(next->f8) < 0;
            if (next_negative) next = 0u;
            release_voice_group(game, node);
            node = next;
        }
    }
}

// Creates an object for the request and records two values in it.
GT_FUNCTION(0x08AE7BD8u, start_voice_group_from_request, Word, (Game &game, Ptr<Object_08AE753C> self, Ptr<Object_08AE7BD8_1> request)) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    const u32 first = request->f4;
    const u32 key = request->key;
    const u32 v20 = request->f20;
    const u32 v0C = request->fC;
    const u32 v14 = request->f14;
    const u32 v18 = request->f18;
    const u32 v1C = request->f1C;
    const u32 v10 = request->f10;
    release_matching_voice_groups(game, self, first, 0u);
    if ((result = try_add_record_reference(game, key)) == 0u) return result;
    const Ptr<Object_08AE740C> object = create_voice_group_from_record(game, self, first, key, v0C, v14, v18, v1C, v20);
    if (object != 0u) {
        object->f40 = static_cast<u16>(v10);
        if (g_voice_group_request_flag != 0u) object->f50 = 1u;
    }
    return release_record_reference(game, key);
}

GT_FUNCTION(0x08AE7CD0u, func_08AE7CD0, Void, (Game &)) {
}

// Unpacks a descriptor into a stack request and submits it.
GT_FUNCTION(0x08AE7DBCu, start_voice_chain_from_descriptor, Word, (Game &game, Ptr<Object_08AE753C> self, Ptr<Object_08AE7DBC_1> descriptor)) {
    GT_FRAME(0x50u);
    const u32 packed = descriptor->f4;
    const Ptr<Object_08AE7DBC_bank> bank = self->bank;
    const u32 extra = descriptor->extra;
    const u32 kind = static_cast<u32>(static_cast<s32>(packed) >> 24);
    const u32 program = self->programs[(kind << 1) + kind].f0;
    const u32 channel = self->programs[(kind << 1) + kind].f1;
    const u32 value = descriptor->f8;
    const u32 volume = static_cast<u32>(static_cast<s16>(bank->fA8[program]));
    put(game, frame.at(0x4u), packed);
    put(game, frame.at(0x8u), volume);
    put(game, frame.at(0xCu), channel);
    put(game, frame.at(0x10u), value);
    put(game, frame.at(0x14u), extra);
    put(game, frame.at(0x0u), 0u);
    return create_voice_group_chain_for_level(game, self, frame.at(0x0u));
}

// Walks a list of nodes and releases (or only visits) every valid id each node holds.
GT_FUNCTION(0x08AE7F3Cu, stop_all_group_voices, Word, (Game &game, Ptr<Object_08AE7F3C> owner, Ptr<Object_08AE7F3C_1> options, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AE7F3C_head> head = owner->head;
    u32 flag = static_cast<s32>(head->f8) < 0 ? 1u : 0u;
    Ptr<Object_08AE7F3C_head> node = flag == 0u ? head : nullptr;
    const u32 release = options->release;
    while (node != 0u) {
        u32 count = node->f30.f6;
        if (static_cast<s8>(count) > 0) {
            s32 index = 0;
            u32 slot = node + 0x30u;
            do {
                const s32 id = s16_at(game, slot + 8u);
                if (id >= 0) {
                    dispatch_channel_event(game, static_cast<u32>(id), 2u, 0u, 0u);
                    if (release != 0u) {
                        clear_entry_flag(game, static_cast<u32>(s16_at(game, slot + 8u)));
                        count = node->f30.f6;
                        put16(game, slot + 8u, 0xFFFFu);
                    } else {
                        count = node->f30.f6;
                    }
                }
                ++index;
                slot += 2u;
            } while (index < static_cast<s8>(count));
        }
        const Ptr<Object_08AE7F3C_head> next = node->next;
        flag = static_cast<s32>(next->f8) < 0 ? 1u : 0u;
        node = flag != 0u ? nullptr : next;
    }
    return flag;
}

} // namespace gt::game
