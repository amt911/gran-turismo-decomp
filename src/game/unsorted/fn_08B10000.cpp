// Functions from 08B10000 on, in address order.
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/globals/08D4F.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/modules.hpp"

namespace gt::game {

using namespace structured;

// Calls 0x08B10048 with two zeroed words on the stack and the low byte of `flags`.
GT_FUNCTION(0x08B100A4u, create_record_with_zero_pair, Word, (Game &game, u32 value0, u32 value1, u32 flags)) {
    GT_FRAME(0x20u);
    const u32 zeroed = frame.at(0u);
    const u32 flags_byte = flags & 0xFFu;
    put(game, zeroed, 0u);
    put(game, zeroed + 4u, 0u);
    return create_record_with_zero_block(game, value0, value1, zeroed, flags_byte);
}

// Builds a 0x3C-byte object on the stack with 0x08B0F4E0, from an empty four-word header, and copies it to `destination`.
GT_FUNCTION(0x08B100D0u, request_file_with_empty_ranges_2, Void, (Game &game, u32 destination, u32 key, u32 pair, u32 flag)) {
    const u32 flag_byte = flag & 0xFFu;
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08B0F264_4, header, 0u);
    const u32 built = frame.at(0x10u);
    header.first_start = 0u;
    header.first_end = 0u;
    header.second_start = 0u;
    header.second_end = 0u;
    request_file_without_config(game, built, key, pair, &header, flag_byte);
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) {
        put(game, destination + offset, word(game, built + offset));
    }
}

// 0x08B10204(target, attribute, byte): like 0x08B10170 but request_file_with_empty_ranges_2 gets (frame + 0x10, attribute,
// &{0, 0}, byte & 0xFF) and copies 0x3C bytes of the record to target; v0 = target.
GT_FUNCTION(0x08B10204u, request_file_with_zero_pair_2, Void, (Game &game, u32 target, u32 attribute, u32 value_word)) {
    const u32 value = value_word & 0xFFu;
    GT_FRAME(0x60u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    request_file_with_empty_ranges_2(game, frame.at(0x10u), attribute, frame.at(0u), value);
    for (u32 offset = 0u; offset != 0x3Cu; offset += 4u) put(game, target + offset, word(game, frame.at(0x10u + offset)));
}

// Registers the callback 0x08B106F0 and keeps the id.
GT_FUNCTION(0x08B10300u, start_callback_thread, Void, (Game &game)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0x0u), 0x08B106F0u);
    g_callback_thread_active = 1u;
    put(game, frame.at(0x4u), 0u);
    const u32 id = create_thread_record_with_empty_callback(game, frame.at(0x0u), 0u, 0u);
    g_callback_thread_id = id;
}

// ---- 0x08B10348 ----
// Release the global pointer at 0x08D4749C (both accesses are `lui $s0, 0x7` relative in the original), clear it, and
// return the word at 0x08D47498.
GT_FUNCTION(0x08B10348u, release_global_and_get_value, Word, (Game &game)) {
    GT_FRAME(0x10u);
    destroy_and_delete_global_thread(game, g_callback_thread_id);
    g_callback_thread_id = 0u;
    return g_kept_answer;
}

// func_0895DC6C with other constants:
GT_FUNCTION(0x08B10380u, func_08B10380, DoubleWord, (Game &game)) {
    return pair(g_callback_thread_active, ((data_08D4F495) & 0xFFFF0000u));
}

GT_FUNCTION(0x08B1038Cu, func_08B1038C, Void, (Game &)) {
}

GT_FUNCTION(0x08B10394u, func_08B10394, Void, (Game &)) {
}

// apply_ranged_priority(): func_08B2E134(get_ranged_priority(4, 0)) (tail call).
GT_FUNCTION(0x08B10424u, apply_ranged_priority, Void, (Game &game)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        value = get_ranged_priority(game, 4u, 0u);
    }
    func_08B2E134(game, value);
}

// Sets the state at +0xA8 of the second argument to 2.
GT_FUNCTION(0x08B104B0u, func_08B104B0, Word, (Game &game, u32, Ptr<Object_08B104B0_1> object)) {
    object->fA8 = 0x2u;
    return 0x2u;
}

GT_FUNCTION(0x08B104BCu, func_08B104BC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B104E0u, func_08B104E0, Word, (Game &)) {
    return 0u;
}

// func_08B1093C with other constants:
GT_FUNCTION(0x08B104E8u, func_08B104E8, Word, (Game &game, u32, Ptr<Object_08B104E8_1> object)) {
    object->f4 = 2u;
    return 0u;
}

GT_FUNCTION(0x08B10548u, func_08B10548, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08B10554u, func_08B10554, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08B10560u, func_08B10560, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B10568u, func_08B10568, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B10570u, func_08B10570, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B10578u, func_08B10578, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x08B10588u, func_08B10588, Void, (Game &)) {
}

GT_FUNCTION(0x08B10590u, func_08B10590, Void, (Game &)) {
}

// Writes 2 at object+4 and returns -1.
GT_FUNCTION(0x08B10608u, func_08B10608, Word, (Game &game, u32, Ptr<Object_08B10608_1> object)) {
    object->f4 = 2u;
    return 0xFFFFFFFFu;
}

// func_08B10608 with other constants:
GT_FUNCTION(0x08B10618u, func_08B10618, Word, (Game &game, u32, Ptr<Object_08B10618_1> object)) {
    object->f4 = 2u;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B10628u, func_08B10628, Word, (Game &game, u32, Ptr<Object_08B10628_1> object)) {
    object->f4 = 2u;
    return 0xFFFFFFFFu;
}

// Writes 2 at object+4 and returns -1 (both words).
GT_FUNCTION(0x08B10638u, func_08B10638, DoubleWord, (Game &game, u32, Ptr<Object_08B10638_1> object)) {
    object->f4 = 2u;
    return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08B1064Cu, func_08B1064C, Word, (Game &game, u32, Ptr<Object_08B1064C_1> object)) {
    object->f4 = 2u;
    return 0xFFFFFFFFu;
}

// set_singleton_if_flagged(_, x): clears x's +0xC; when bit 0 of +0xB0 of x's +0x8 object and x's byte +0x14 are
// set, x's +0xC = get_singleton_if_ready() and its byte +0x15 = 0.
GT_FUNCTION(0x08B1065Cu, set_singleton_if_flagged, Void, (Game &game, u32, Ptr<Object_08B1065C_1> x)) {
    const Ptr<Object_08B1065C_object> object = x->f8;
    x->fC = 0u;
    u32 tested = object->args[2u] & 1u;
    if (tested != 0u) tested = x->f14;
    if (tested == 0u) {
        return;
    }
    {
        GT_FRAME(0x10u);
        tested = get_singleton_if_ready(game);
    }
    x->fC = tested;
    x->f15 = 0u;
}

// --- the 180-byte group ------------------------------------------------------------------------------------
// 0x08B10754: the weighted mean of a list. RecursiveLock_acquire(0x08D47468) takes the lock, every node of the list at
// 0x08D47460 weighs 1.0 (added in the virtual call's delay slot, so a node counts before its own call) and adds
// its virtual +0x38 float result to the sum, RecursiveLock_release(0x08D47468) releases the lock, and $f0 = sum / weight
// — 1.0 when the list was empty (the division sits in a branch-likely delay slot and is skipped then).
GT_FUNCTION(0x08B10754u, get_list_mean_value, Float, (Game &game)) {
    GT_FRAME(0x20u);
    RecursiveLock_acquire(game, &g_list_lock);
    float weight = 0.0f;
    float sum = 0.0f;
    for (Ptr<Object_08B10754_node> node = g_second_global_list; node != 0u; node = node->f8) {
        const Ptr<Object_08B10754_object> object = node->f0;
        weight = weight + 1.0f;
        const float measured = call_pointer(game, object->method_table->f38, {object}).f0;
        sum = sum + measured;
    }
    RecursiveLock_release(game, &g_list_lock);
    return weight == 0.0f ? 1.0f : sum / weight;
}

// Virtual call (slot +0x44) with the word the pointer at +0x50 refers to.
GT_FUNCTION(0x08B10808u, func_08B10808, Word, (Game &game, Ptr<Object_08B10808> self)) {
    const Ptr<u32> holder = self->value_holder;
    const Ptr<Object_08B10808_table> table = self->f0;
    const u32 method = table->method_pointer;
    return call_address(game, method, {self, *holder, table}).v0;
}

GT_FUNCTION(0x08B1081Cu, process_queues_until_stopped, Void, (Game &game, Ptr<Object_08B1081C> self)) {
    // Pumps the two queues at +0x4C and +0x58 until the stop flag at +0x9C is set.
    GT_FRAME(0x10u);
    const Ptr<Object_08B1081C_second> second = address_of(self->second_queue);
    const Ptr<Object_08B1081C_first> first = address_of(self->first_queue);
    for (;;) {
        u32 stop = u8_at(game, self + 0x9Cu);
        if (stop != 0u) break;
        wait_for_signal_locked(game, address_of(self->recursive_lock));
        while (first->is_running != 0u) {
            stop = u8_at(game, self + 0x9Cu);
            if (stop != 0u) break;
            call_pointer(game, self->method_table->f40, {self});
        }
        if (stop != 0u) break;
        while (second->is_running != 0u) {
            stop = u8_at(game, self + 0x9Cu);
            if (stop != 0u) break;
            call_pointer(game, self->method_table->f68, {self});
        }
        if (stop != 0u) break;
    }
}

// func_08B104B0 with other constants:
GT_FUNCTION(0x08B108E8u, func_08B108E8, Word, (Game &game, u32, Ptr<Object_08B108E8_1> object)) {
    object->fA8 = 0x2u;
    return 0x2u;
}

GT_FUNCTION(0x08B108F4u, func_08B108F4, Word, (Game &game, u32, Ptr<Object_08B108F4_1> object)) {
    object->fA8 = 0x2u;
    return 0x2u;
}

GT_FUNCTION(0x08B10900u, func_08B10900, Word, (Game &game, u32, Ptr<Object_08B10900_1> object)) {
    object->fA8 = 0x2u;
    return 0x2u;
}

GT_FUNCTION(0x08B1090Cu, func_08B1090C, Word, (Game &game, u32, Ptr<Object_08B1090C_1> object)) {
    object->fA8 = 0x2u;
    return 0x2u;
}

GT_FUNCTION(0x08B10918u, func_08B10918, Word, (Game &game, u32, Ptr<Object_08B10918_1> object)) {
    object->fA8 = 0x2u;
    return 0x2u;
}

GT_FUNCTION(0x08B10924u, func_08B10924, Word, (Game &game, u32, Ptr<Object_08B10924_1> object)) {
    object->fA8 = 0x2u;
    return 0x2u;
}

GT_FUNCTION(0x08B10930u, func_08B10930, Word, (Game &game, u32, Ptr<Object_08B10930_1> object)) {
    object->fA8 = 0x2u;
    return 0x2u;
}

GT_FUNCTION(0x08B1093Cu, func_08B1093C, Word, (Game &game, Ptr<Object_08B0CE24>, Ptr<Object_08B1093C_1> request)) {
    request->error = 2u;
    return 0u;
}

// Virtual dispatch: to the object at a1+0xC when the flag is set and it exists, else to a0.
GT_FUNCTION(0x08B109F0u, dispatch_to_child_or_self, Word, (Game &game, Ptr<Object_08B109F0> self, Ptr<Object_08B109F0_1> other, u32 extra, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_08B109F0_child> child = flag != 0u ? Ptr<Object_08B109F0_child>(other->child) : nullptr;
    if (child != 0u) {
        const Ptr<Object_08B109F0_table> table = child->method_table;
        const u32 target = table->f10;
        low_word_before(game, target);
        return call_pointer(game, target, {child, other, extra, flag}).v0;
    }
    const Ptr<Object_08B109F0_table_v2> table = self->method_table;
    const u32 target = table->f80;
    low_word_before(game, target);
    return call_pointer(game, target, {self, other, extra, flag}).v0;
}

// 0x08B10A40: when self->[0xA8] is set, 0x08B106AC(self) runs first; then self's vtable slot at +0x20 is tail-called with a0 = self.
GT_FUNCTION(0x08B10A40u, process_pending_and_call_virtual, Void, (Game &game, Ptr<Object_08AC0248_1> self)) {
    {
        GT_FRAME(0x10u);
        if (word(game, self + 0xA8u) != 0u) process_child_pending_pointer(game, self);
    }
    const Ptr<Object_08B0E358_table> object = self->method_table;
    call_address(game, object->callback, {self});
}

// enqueue_request(this, request *r): under this's lock (+0x14) and r's (+0x4), r's state +0xA4 is cleared and
// append_node_to_doubly_linked_list(+0x40, r + 0x3C).
GT_FUNCTION(0x08B10BB4u, enqueue_request, Void, (Game &game, Ptr<Object_08B0CE24> self, Ptr<Object_08B10BB4_1> request)) {
    {
        GT_FRAME(0x20u);
        (void)RecursiveLock_acquire(game, address_of(self->lock));
        (void)RecursiveLock_acquire(game, address_of(request->request));
        put(game, request + 164u, 0u);
        (void)append_node_to_doubly_linked_list(game, self + 64u, request + 60u);
        (void)RecursiveLock_release(game, address_of(request->request));
    }
    RecursiveLock_release(game, address_of(self->lock));
}

// 0x08B10C24 (a0 = object, a1): 0x08B34888(object + 0x14); 0x08B10A7C(object, a1); tail call 0x08B34B24(object + 0x14).
GT_FUNCTION(0x08B10C24u, insert_by_key_locked, Word, (Game &game, Ptr<Object_08B10A7C> self, Ptr<Object_08AC0248_1> value)) {
    const Ptr<Object_08ACD404_1> member = address_of(self->f14);
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, member);
        insert_by_key_and_signal(game, self, value);
    }
    return static_cast<u32>(RecursiveLock_release(game, member));
}

// 0x08B10C74 (a0 = object, a1 = another object): under 0x08B34888 / 0x08B34B24 on the lock at +0x14, the words at
// +0x40 of a0 and +0x3C of a1 go through 0x08B1FCD4.
GT_FUNCTION(0x08B10C74u, remove_node_locked_2, Void, (Game &game, Ptr<Object_08B10C74> self, Ptr<Object_08AC0248_1> other)) {
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, address_of(self->lock));
    remove_node_if_present(game, self + 0x40u, other + 0x3Cu);
    frame.close();
    RecursiveLock_release(game, address_of(self->lock));
}

// 0x08B10DC4(self, other): runs the lock at self + 0x14, refills the two lists at self + 0x40 and self + 0x4C from
// other's list at +0x3C, flags other->+0xA4 = 1, unlocks other + 4, releases self + 0x64, then a tail jump to the
// unlock of self + 0x14.
GT_FUNCTION(0x08B10DC4u, move_to_second_list, Void, (Game &game, Ptr<Object_08B10DC4> self, Ptr<Object_08B0E190> other)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_0886B5A4> list = other + 0x3Cu;
        RecursiveLock_acquire(game, address_of(self->f14));
        remove_node_if_present(game, self + 0x40u, list);
        RecursiveLock_acquire(game, address_of(other->lock));
        put(game, other + 0xA4u, 1u);
        append_node_to_doubly_linked_list(game, self + 0x4Cu, list);
        RecursiveLock_release(game, address_of(other->lock));
        signal_waiter_locked(game, self + 0x64u);
    }
    RecursiveLock_release(game, address_of(self->f14));
}

GT_FUNCTION(0x08B10EF0u, initialize_threads_once, Void, (Game &game)) {
    constexpr u32 kOneShotFlag = &g_global_lists_is_ready;
    constexpr u32 kFirstList = &g_global_list_head;
    constexpr u32 kSecondList = &g_second_global_list;
    const u32 flag = u8_at(game, kOneShotFlag);
    if (flag != 0u) {
        delay_briefly(game);
        return;
    }
    GT_FRAME(0x10u);
    put8(game, kOneShotFlag, 1u);
    create_global_threads(game);
    for (Ptr<Object_08B10EF0_node> node = word(game, kFirstList); node != 0u; node = node->f0) {
        insert_into_global_sorted_list(game, node->f4);
    }
    for (Ptr<Object_08B10EF0_next> node = word(game, kSecondList); node != 0u;) {
        call_slots_8_and_14(game, node->f0);
        const Ptr<Object_08B10EF0_next> next = node->f8;
        node = next;
    }
}

// 0x08B10FE8: when the flag at 0x08D47494 is clear, a tail jump to delay_briefly answers. Otherwise it walks the list at
// 0x08D47460 (next at +8, word at +0) running call_slots_18_and_c, then the list at 0x08D77350 (next at +0, word at +4)
// running remove_from_global_list, then shutdown_global_waiters, and clears the flag.
GT_FUNCTION(0x08B10FE8u, shut_down_global_lists, Void, (Game &game)) {
    if (g_global_lists_is_ready == 0u) {
        delay_briefly(game);
        return;
    }
    GT_FRAME(0x10u);
    for (Ptr<Object_08B10FE8_node> node = g_second_global_list; node != 0u; node = node->f8) call_slots_18_and_c(game, node->f0);
    for (Ptr<Object_08B10FE8_node_v2> node = g_global_list_head; node != 0u; node = node->f0) remove_from_global_list(game, node->f4);
    shutdown_global_waiters(game);
    g_global_lists_is_ready = 0u;
}

// Walks the list at 0x08D47460 under the lock 0x08D47468 (0x08B34888 takes it, 0x08B34B24 releases it). Each entry's
// object gets its vtable slot 0x1C called with (obj, self); the first one that returns non-zero also has its slot 0x2C
// called with (obj, self, a1), and that result is returned. Returns 0 when no entry takes the call.
GT_FUNCTION(0x08B112FCu, dispatch_to_accepting_entry, Word, (Game &game, u32 self, u32 arg)) {
    GT_FRAME(0x20u);
    RecursiveLock_acquire(game, &g_list_lock);
    u32 result = 0u;
    Ptr<Object_08B112FC_entry> entry = g_second_global_list;
    while (entry != 0u) {
        const Ptr<Object_08B112FC_obj> obj = entry->f0;
        if (call_pointer(game, obj->method_table->f1C, {obj, self}).v0 != 0u) {
            result = call_pointer(game, obj->method_table->f2C, {obj, self, arg}).v0;
            break;
        }
        entry = entry->next;
    }
    RecursiveLock_release(game, &g_list_lock);
    return result;
}

// 0x08B114A4: relink_members_at_4c(a0) runs with s0 = a1, then process_pending_and_call_virtual(a1) takes over.
GT_FUNCTION(0x08B114A4u, relink_and_process_object, Void, (Game &game, Ptr<Object_08B10A7C> self, Ptr<Object_08AC0248_1> second)) {
    {
        GT_FRAME(0x10u);
        relink_members_at_4c(game, self, second);
    }
    process_pending_and_call_virtual(game, second);
}

// Dispatches a request: once claimed, queues it or handles it by its type (+0x7C), runs the follow-up under the request's lock
// (+4) and, when the request is completed, ends in its method +0x24. Returns v0 of the last call made.
GT_FUNCTION(0x08B114CCu, dispatch_request, Word, (Game &game, Ptr<Object_08B10A7C> dispatcher, Ptr<Object_08AC0248_1> request)) {
    GT_FRAME(0x20u);
    const u32 claimed = test_and_set_flag(game, request);
    if (claimed == 0u) return claimed;

    const u32 type = word(game, request + 0x7Cu);
    bool queued = false;
    bool completed = true;
    if (type == 0u || type == 1u) {
        if (call_virtual(game, dispatcher, 0x48u, {dispatcher, request}).v0 != 0u) {
            move_node_to_keyed_queue(game, dispatcher, request);
            call_virtual(game, request, 0x1Cu, {request});
            queued = true;
            completed = false;
        } else {
            relink_and_process_object(game, dispatcher, request);
        }
    } else {
        u32 slot = 0u;
        switch (type) {
        case 2u:
        case 3u: slot = 0x4Cu; break;
        case 4u: slot = 0x50u; break;
        case 5u: slot = 0x64u; break;
        case 6u: slot = 0x54u; break;
        case 7u: slot = 0x58u; break;
        case 8u:
        case 9u: slot = 0x5Cu; break;
        case 10u:
        case 11u: slot = 0x60u; break;
        case 13u: slot = 0x70u; break;
        default: break;
        }
        if (slot == 0u) {
            put(game, request + 0xA8u, 2u);
        } else {
            // Here v0 holds the table and v1 the method, the other way round from call_virtual.
            const Ptr<Object_08B10D34_methods> table = dispatcher->method_table;
            const u32 method = word(game, table + slot);
            low_word_before(game, table);
            high_word_before(game, method);
            call_address(game, method, {dispatcher, request});
        }
        relink_and_process_object(game, dispatcher, request);
    }

    clear_flag_locked(game, request);
    const Ptr<Object_08ACD404_1> mutex = address_of(request->lock);
    RecursiveLock_acquire(game, mutex);
    const bool cancelled = u8_at(game, request + 0xE9u) != 0u;
    const bool follow_up = cancelled || word(game, request + 0xA8u) != 0u;
    if (follow_up && word(game, request + 0xA4u) != 3u) {
        if (queued) {
            relink_members_at_58(game, dispatcher, request);
        } else {
            relink_members_at_4c(game, dispatcher, request);
        }
        if (word(game, request + 0xA8u) == 0u) put(game, request + 0xA8u, 1u);
        if (!completed) process_pending_and_call_virtual(game, request);
        completed = true;
    }
    const u64 unlocked = RecursiveLock_release(game, mutex);
    if (!completed) return static_cast<u32>(unlocked);

    frame.close();
    const Ptr<Object_08B0E358_table> table = request->method_table;
    low_word_before(game, table);
    return call_address(game, table->method, {request}).v0;
}

// Hands a request over under both locks.
GT_FUNCTION(0x08B117B4u, queue_node_and_signal, Void, (Game &game, Ptr<Object_08B117B4> self, Ptr<Object_08B117B4_1> other)) {
    {
        GT_FRAME(0x20u);
        RecursiveLock_acquire(game, address_of(self->lock));
        RecursiveLock_acquire(game, address_of(other->lock));
        put(game, other + 0xA4u, 1u);
        append_node_to_doubly_linked_list(game, self + 0x4Cu, other + 0x3Cu);
        RecursiveLock_release(game, address_of(other->lock));
        signal_waiter_locked(game, self + 0x64u);
    }
    RecursiveLock_release(game, address_of(self->lock));
}

// Class_08CD7CA8_construct(this): constructor — vtable 0x08CD7CA8, the list +0x4 (func_08C4C88C with this), the locks
// +0x14 / +0x64 (RecursiveLock_reset), three lists +0x40 / +0x4C / +0x58 (Class_08CD7C98_construct), the rest cleared.
GT_FUNCTION(0x08B11830u, Class_08CD7CA8_construct, Void, (Game &game, Ptr<Object_08B11830> self)) {
    self->method_table = methods_08CD7CA8;
    GT_FRAME(0x10u);
    (void)func_08C4C88C(game, address_of(self->f4), self);
    self->f4.key[0u] = 0u;
    (void)RecursiveLock_reset(game, self + 20u);
    for (const u32 at : {64u, 76u, 88u}) (void)Class_08CD7C98_construct(game, self + at);
    RecursiveLock_reset(game, address_of(self->recursive_lock));
    put8(game, self + 156u, 0u);
    for (const u32 at : {144u, 148u, 152u}) put(game, self + at, 0u);
}

GT_FUNCTION(0x08B11A70u, func_08B11A70, Word, (Game &game, Ptr<Object_08B0CE24> self)) {
    GT_FRAME(0x10u);
    const u32 result = clear_fields_and_records(game, self);
    put(game, self + 0x3Cu, 0u);
    return result;
}

// 0x08B11AC0 (self = a0, name = a1, arg2 = a2, arg3 = a3): 0x08B11830(self, name, arg2, arg3), then 0x08B0D800(self +
// 0xA0) and the two vtables 0x08CD7D60 / 0x08CD7E40; arg2 goes to +0x1AC, arg3 to +0x10, -1 to +0x1B4 / +0x238 / +0x25C /
// +0x260, the 0x1B0..0x27C block is cleared with 0x08B28DCC / 0x08B2BD24 on self+0x1B8, +0x1E0, +0x280, +0x2D0 and +0x4D4
// are cleared, 0x08B2EDD4(self+0x4D8, 0x08CB4B44), name is copied to +0xAC (0x80 bytes) by 0x08B7C830, +0x12C is zeroed
// (0x80 bytes) and the tail zeroes +0x2D4 (0x200 bytes).
GT_FUNCTION(0x08B11AC0u, func_08B11AC0, Word, (Game &game, Ptr<Object_08B0CE24> self, Ptr<u8> name, Ptr<u8> arg2, u32 arg3)) {
    GT_FRAME(0x20u);
    Class_08CD7CA8_construct(game, pointer_cast<Object_08B11830>(self));
    construct_and_register_2(game, self + 0xA0u);
    self->method_table = methods_08CD7D60;
    put(game, self + 0xA0u, methods_08CD7E40);
    self->base_path = arg2;
    self->file_handle = 0xFFFFFFFFu;
    self->f1B0 = 0u;
    LightMutex_create(game, address_of(self->mutex));
    LightMutex_create(game, self + 0x1E0u);
    put(game, self + 0x260u, 0xFFFFFFFFu);
    put(game, self + 0x238u, 0xFFFFFFFFu);
    put(game, self + 0x25Cu, 0xFFFFFFFFu);
    put(game, self + 0x230u, 0u);
    put(game, self + 0x234u, 0u);
    put(game, self + 0x23Cu, 0u);
    put(game, self + 0x240u, 0u);
    put(game, self + 0x244u, 0u);
    put(game, self + 0x248u, 0u);
    put(game, self + 0x24Cu, 0u);
    put(game, self + 0x250u, 0u);
    put(game, self + 0x254u, 0u);
    put8(game, self + 0x258u, 0u);
    put(game, self + 0x264u, 0u);
    put(game, self + 0x268u, 0u);
    put(game, self + 0x26Cu, 0u);
    put(game, self + 0x270u, 0u);
    put(game, self + 0x274u, 0u);
    put(game, self + 0x278u, 0u);
    put8(game, self + 0x27Cu, 0u);  // the delay slot of the jal
    construct_embedded_mutex_block(game, self + 0x280u);
    put(game, self + 0x2D0u, 0u);
    self->block_count = 0u;  // the delay slot of the jal
    init_module_from_path(game, address_of(self->module), text_08CB4B44);
    self->f10 = arg3;
    libc_strncpy(game, self + 0xACu, name, 0x80u);
    gt_libc_memset(game, address_of(self->path_buffer), 0u, 0x80u);
    frame.close();
    return gt_libc_memset(game, self + 0x2D4u, 0u, 0x200u);
}

// construct_base_named_object (a0 = self, a1, a2, a3 passed on): initialises the object at self. It runs Class_08CD7CA8_construct with the arguments as they came in and
// then construct_and_register_2(self + 0xA0), sets the two vtable words, the fields at 0x1AC, 0x1B0, 0x1B4, 0x230-0x27C, 0x2D0, 0x4D4, 0x10, then calls
// LightMutex_create for +0x1B8 and +0x1E0, construct_embedded_mutex_block for +0x280, init_module_from_path for +0x4D8, libc_strncpy for +0xAC (a2 = 0x80), gt_libc_memset
// for +0x12C (a2 = 0x80) and tail-calls gt_libc_memset(self + 0x2D4, 0, 0x200).
GT_FUNCTION(0x08B11BF0u, construct_base_named_object, Void, (Game &game, Ptr<Object_08B0CE24> self, Ptr<u8> arg1, Ptr<u8> arg2, u32 arg3)) {
    GT_FRAME(0x20u);
    const u32 minus_one = 0xFFFFFFFFu;
    {
        Class_08CD7CA8_construct(game, pointer_cast<Object_08B11830>(self));
    }
    construct_and_register_2(game, self + 0xA0u);
    self->method_table = methods_08CD7D60;
    put(game, self + 0xA0u, methods_08CD7E40);
    self->base_path = arg2;
    self->file_handle = minus_one;
    self->f1B0 = 0u;
    LightMutex_create(game, address_of(self->mutex));
    LightMutex_create(game, self + 0x1E0u);
    put(game, self + 0x260u, minus_one);
    put(game, self + 0x238u, minus_one);
    put(game, self + 0x25Cu, minus_one);
    for (const u32 offset : {0x230u, 0x234u, 0x23Cu, 0x240u, 0x244u, 0x248u, 0x24Cu, 0x250u, 0x254u}) put(game, self + offset, 0u);
    put8(game, self + 0x258u, 0u);
    for (const u32 offset : {0x264u, 0x268u, 0x26Cu, 0x270u, 0x274u, 0x278u}) put(game, self + offset, 0u);
    put8(game, self + 0x27Cu, 0u);
    construct_embedded_mutex_block(game, self + 0x280u);
    put(game, self + 0x2D0u, 0u);
    self->block_count = 0u;
    init_module_from_path(game, address_of(self->module), text_08CB4B44);
    self->f10 = arg3;
    libc_strncpy(game, self + 0xACu, arg1, 0x80u);
    gt_libc_memset(game, address_of(self->path_buffer), 0u, 0x80u);
    frame.close();
    gt_libc_memset(game, self + 0x2D4u, 0u, 0x200u);
}

// 0x08B11E3C: fills the block at self->[0x268] with zeros (size self->[0x264]), then tail-calls the same fill for self->[0x26C].
GT_FUNCTION(0x08B11E3Cu, clear_two_buffers, Word, (Game &game, Ptr<Object_08B0CE24> self)) {
    {
        GT_FRAME(0x10u);
        gt_libc_memset(game, word(game, self + 0x268u), 0u, word(game, self + 0x264u));
    }
    return gt_libc_memset(game, word(game, self + 0x26Cu), 0u, word(game, self + 0x264u));
}

GT_FUNCTION(0x08B11E78u, func_08B11E78, DoubleWord, (Game &game, Ptr<Object_08B0CE24> self)) {
    return pair(self->mutex.channel.node.f4, self->mutex.channel.node.f8.count);
}

GT_FUNCTION(0x08B11E84u, Class_08CD7D60_is_under_base_path, Word, (Game &game, Ptr<Object_08B0CE24> self, u32 path)) {
    const Ptr<u8> object = self->base_path;
    GT_FRAME(0x10u);
    return is_path_prefix(game, object, path);
}

// open_file_at_offset(_, a, b) -> the handle open_tracked_file(a, 1, 0) when seek_file_with_retry(it, ., b, 0, 0) says its second word isn't negative (else -1 after
// close_handle_with_retry(it)); -1 for a negative handle.
GT_FUNCTION(0x08B11F8Cu, open_file_at_offset, Word, (Game &game, Ptr<Object_08B0CE24>, Ptr<u8> a, u32 b)) {
    GT_FRAME(0x10u);
    const u32 handle = open_tracked_file(game, a, 1u, 0u);
    if (static_cast<s32>(handle) < 0) return 0xFFFFFFFFu;
    const u64 result = seek_file_with_retry(game, handle, 1u, b, 0u, 0u);
    if (static_cast<s32>(static_cast<u32>(result >> 32)) >= 0) {
        return handle;
    }
    (void)close_handle_with_retry(game, handle);
    return 0xFFFFFFFFu;
}

// The pair (id, state) of a request: (-1, -1) when it has data (marked state 2), else (its owner's id, 0).
GT_FUNCTION(0x08B11FF8u, Class_08CD7D60_get_request_id_and_state, DoubleWord, (Game &game, Ptr<Object_08B0CE24>, Ptr<Object_08B11FF8_1> request)) {
    u32 id = 0xFFFFFFFFu;
    u32 state = 0xFFFFFFFFu;
    if (request->fC != 0u) {
        request->f4 = 2u;
    } else {
        state = 0u;
        id = request->f10->f8;
    }
    return pair(id, state);
}

// 0x08B1202C (data, source): Class_08CD9648_construct_3(&buffer[0x1840], data, source, 0) fills the buffer, which Class_08CD9648_destroy(&buffer) then releases.
GT_FUNCTION(0x08B1202Cu, unpack_data_from_source, Void, (Game &game, Ptr<u8> data, u32 source)) {
    GT_FRAME(0x1840u);
    GT_LOCAL(Object_08B24DA4, local_0, 0u);
    Class_08CD9648_construct_3(game, &local_0, data, source, 0u);
    Class_08CD9648_destroy(game, &local_0);
}

GT_FUNCTION(0x08B1205Cu, get_power_of_two_bucket, Word, (Game &, s32 n)) {
    u32 result = 0x1000u;
    if (n < 0x20) result = 0x20u;
    else if (n < 0x40) result = 0x40u;
    else if (n < 0x80) result = 0x80u;
    else if (n < 0x100) result = 0x100u;
    else if (n < 0x200) result = 0x200u;
    else if (n < 0x400) result = 0x400u;
    else if (n < 0x800) result = 0x800u;
    return result;
}

// func_088C7834 with other constants:
GT_FUNCTION(0x08B12108u, func_08B12108, Void, (Game &game, Ptr<Object_08B0CE24> self)) {
    put8(game, self + 636u, 0u);
    put(game, self + 628u, 0u);
    put(game, self + 632u, 0u);
}

GT_FUNCTION(0x08B12118u, func_08B12118, Word, (Game &game, Ptr<Object_08B0CE24> self)) {
    put8(game, self + 0x27Cu, static_cast<u8>(1u));
    return 1u;
}

GT_FUNCTION(0x08B12124u, func_08B12124, Word, (Game &game, Ptr<Object_08B0CE24> self)) {
    return word(game, self + 632u);
}

GT_FUNCTION(0x08B1212Cu, func_08B1212C, DoubleWord, (Game &game, Ptr<Object_08B0CE24> self)) {
    return pair(word(game, self + 0x228u) << 16, 0u);
}

// 0x08B1213C: 0x08B343D0() answers a 64-bit value; a negative high word is replaced by the pair (0, 0).
GT_FUNCTION(0x08B1213Cu, Class_08CD7D60_get_storage_byte_count_clamped, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    const u64 result = get_storage_byte_count(game);
    if (static_cast<s32>(static_cast<u32>(result >> 32)) < 0) {
        return pair(0u, 0u);
    }
    return result;
}

GT_FUNCTION(0x08B12174u, func_08B12174, DoubleWord, (Game &game, Ptr<Object_08B0CE24> self)) {
    return pair(word(game, self + 0x274u), 0x0u);
}

// Class_08CD7D60_send_kind_nine_message(out, object, source) -> out: construct_kind_nine_message_output(out, object, source), kind 9, then object's
// virtual +0xA4 (object, out, func_08B17A98(source's +0x50)) inside func_08B17AA8.
GT_FUNCTION(0x08B121BCu, Class_08CD7D60_send_kind_nine_message, Word, (Game &game, Ptr<Object_08B0CE24> out, Ptr<Object_08B121BC_1> object, Ptr<Object_08B121BC_2> source)) {
    const u32 inner = source->f50;
    GT_FRAME(0x10u);
    (void)construct_kind_nine_message_output(game, out);
    out->method_table = 9u;
    const u32 value = func_08B17A98(game, inner);
    call_pointer(game, object->f0->fA4, {object, out, value});
    (void)func_08B17AA8(game, inner);
    return out;
}

GT_FUNCTION(0x08B122C4u, get_directory_size, DoubleWord, (Game &game, Ptr<u8> path)) {
    constexpr u32 kModeMask = 0xF000u;
    constexpr u32 kModeDirectory = 0x1000u;
    constexpr u32 kDot = table_dot_name;
    constexpr u32 kDotDot = text_08CB4B5C;
    constexpr u32 kModeFile = 0x2000u;
    GT_FRAME(0x1B0u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_08B1262C> text = sp;              // {buffer, capacity, length}
    const Ptr<Object_08B122C4_entry> entry = sp + 0x10u;     // SceIoDirent
    const Ptr<u8> name = sp + 0x68u;      // entry.d_name
    put(game, sp + 0x170u, path);
    const s32 fd = platform::dopen(game, path);
    if (fd < 0) {
        return pair(static_cast<u32>(fd), static_cast<u32>(fd >> 31));
    }
    u32 total_low = 0u;
    u32 total_high = 0u;
    s32 status = 0;
    while (true) {
        status = platform::dread(game, fd, entry);
        if (status <= 0) break;
        const u32 mode = entry->mode & kModeMask;
        if (mode == kModeDirectory) {
            if (gt_libc_strcmp(game, name, kDot) == 0u) continue;
            if (gt_libc_strcmp(game, name, kDotDot) == 0u) continue;
            const u32 path_length = gt_libc_strlen(game, word(game, sp + 0x170u));
            const u32 name_length = gt_libc_strlen(game, name);
            const u32 capacity = path_length + name_length + 4u;
            const Ptr<u8> buffer = allocate_with_retry(game, capacity);
            const Ptr<u8> parent = word(game, sp + 0x170u);
            text->capacity = capacity;
            text->buffer = buffer;
            text->length = 0u;
            *buffer = 0u;
            copy_normalized_path(game, text, parent);
            append_path_components(game, text, name);
            const u64 child = get_directory_size(game, text->buffer);
            gt_libc_free(game, buffer);
            if (static_cast<s32>(static_cast<u32>(child >> 32)) < 0) {
                status = static_cast<s32>(static_cast<u32>(child));
                break;
            }
            const u32 low = total_low + static_cast<u32>(child);
            total_high += static_cast<u32>(child >> 32) + (low < total_low ? 1u : 0u);
            total_low = low;
        } else if (mode == kModeFile) {
            const u32 rounded = (entry->size + 0x1FFu) & ~0x1FFu;
            const u32 low = total_low + rounded;
            total_high += low < total_low ? 1u : 0u;
            total_low = low;
        }
    }
    platform::dclose(game, fd);
    if (status < 0) {
        total_low = static_cast<u32>(status);
        total_high = static_cast<u32>(status >> 31);
    }
    return pair(total_low, total_high);
}

// Locks the member at +0x1E0 (0x08B344E0), sets +0x25C to -1, unlocks it (0x08B3457C) and returns 1.
GT_FUNCTION(0x08B125A8u, Class_08CD7D60_reset_index_locked, Word, (Game &game, Ptr<Object_08B0CE24> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ACD7F4_1> member = self + 0x1E0u;
    gt_libc_page_heap_heap_lock(game, member);
    put(game, self + 0x25Cu, 0xFFFFFFFFu);
    gt_libc_page_heap_heap_unlock(game, member);
    return 1u;
}

// base constructor, then the node at +0x4F0 goes to the head of the list g_global_list_head
GT_FUNCTION(0x08B125F0u, func_08B125F0, Word, (Game &game, Ptr<Object_08B0CE24> self, Ptr<u8> first, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    construct_base_named_object(game, self, first, second, third);
    const u32 old_head = g_global_list_head;
    const Ptr<Object_08B125F0_result> node = address_of(self->f4F0);
    node->owner = self;
    node->f0 = old_head;
    g_global_list_head = node;
    return node;
}

// 0x08B126BC (a0 = an object): a 64-bit saturating difference: (object's slot 0xD0 answer + 0x100000) minus the answer of
// 0x08B122C4 on a frame buffer (0 when that answer is negative), 0 when it would be negative. v0 / v1 = low / high.
GT_FUNCTION(0x08B126BCu, Class_08CD7D60_get_remaining_directory_space, DoubleWord, (Game &game, Ptr<Object_08B0CE24> self)) {
    GT_FRAME(0xA0u);
    const GuestResult now = call_virtual(game, self, 0xD0u, {self});
    const u32 low = now.v0 + 0x100000u;
    const u32 carry = low < now.v0 ? 1u : 0u;
    const u32 high = carry + now.v1;
    put(game, frame.at(0), frame.at(0xC));
    put(game, frame.at(4), 0x80u);
    put(game, frame.at(8), 0u);
    put8(game, frame.at(0xC), 0u);
    const Ptr<Object_08B1262C> buffer = build_default_path(game, frame.at(0));
    append_path_components(game, buffer, text_08CB4BD4);
    const u64 other = get_directory_size(game, word(game, frame.at(0)));
    u32 other_low = 0u;
    u32 other_high = 0u;
    if (static_cast<s32>(static_cast<u32>(other >> 32)) >= 0) {
        other_low = static_cast<u32>(other);
        other_high = static_cast<u32>(other >> 32);
    }
    const u32 difference_low = low - other_low;
    const u32 difference_high = high - other_high - (low < difference_low ? 1u : 0u);
    u32 result_low = 0u;
    u32 result_high = 0u;
    if (other_high < high || (other_high == high && other_low < low)) {
        result_low = difference_low;
        result_high = difference_high;
    }
    return pair(result_low, result_high);
}

// The word at +0x50 of the second argument.
GT_FUNCTION(0x08B1284Cu, func_08B1284C, Word, (Game &game, Ptr<Object_08B0CE24>, Ptr<Object_08B1284C_1> object)) {
    return object->f50;
}

// Class_08CD7D60_fetch_request_result(this, request *r) -> whether r got a result: func_08B1093C when r is pending (+0x7C);
// else the 64-byte status this's virtual +0xA0 returns — an error goes to +0xA8 (10 for an unexpected
// kind), kinds 1 and 2 copy 60 bytes to +0xA8 and the last word to +0xF4.
GT_FUNCTION(0x08B12854u, Class_08CD7D60_fetch_request_result, Word, (Game &game, Ptr<Object_08B0CE24> self, Ptr<Object_08B1093C_1> request)) {
    GT_FRAME(0x90u);
    if (request->f7C != 0u) {
        return func_08B1093C(game, self, request);
    }
    const u32 returned = frame.at(64u);
    const u32 status = frame.at(0u);
    (void)call_slot(game, self, 160u, {returned, self, request});
    for (u32 i = 0u; i < 64u; i += 4u) put(game, status + i, word(game, returned + i));
    if (const u32 error = word(game, status); error != 0u) {
        request->error = error;
        return 0u;
    }
    if (const u32 kind = word(game, status + 4u); kind != 1u && kind != 2u) {
        request->error = 10u;
        return 0u;
    }
    for (u32 i = 0u; i < 60u; i += 4u) put(game, request + 168u + i, word(game, status + i));
    request->fF4 = word(game, status + 60u);
    return 1u;
}

// Resets the object at a0: releases the sub-objects at +0x1B4 (08B33A24), +0x23C, +0x248, +0x24C, +0x270 (08B154C0),
// +0x268, +0x26C (08B35254) and 08B3377C, then clears the state fields (-1 or 0). v0 ends as -1.
GT_FUNCTION(0x08B12C14u, Class_08CD7D60_release_resources_and_reset, Word, (Game &game, Ptr<Object_08B0CE24> self)) {
    GT_FRAME(0x10u);
    close_handle_with_retry(game, self->file_handle);
    func_08B154C0(game, word(game, self + 0x23Cu));
    func_08B154C0(game, word(game, self + 0x248u));
    func_08B154C0(game, word(game, self + 0x24Cu));
    gt_libc_free(game, word(game, self + 0x268u));
    gt_libc_free(game, word(game, self + 0x26Cu));
    func_08B154C0(game, word(game, self + 0x270u));
    func_08B3377C(game);
    put(game, self + 0x260u, 0xFFFFFFFFu);
    self->block_count = 0u;
    self->file_handle = 0xFFFFFFFFu;
    put(game, self + 0x238u, 0xFFFFFFFFu);
    put(game, self + 0x248u, 0u);
    put(game, self + 0x24Cu, 0u);
    put8(game, self + 0x258u, 0u);
    put(game, self + 0x25Cu, 0xFFFFFFFFu);
    put(game, self + 0x264u, 0u);
    put(game, self + 0x268u, 0u);
    put(game, self + 0x26Cu, 0u);
    put(game, self + 0x2D0u, 0u);
    return 0xFFFFFFFFu;
}

// Two-byte lookups through the table at 0x08C92BC0. With index == 0 it reads the bytes at a0 and answers a0 plus a 12-bit-stride
// offset from the 11-bit field of the pair (a0 + ((12 * x) + 7) / 8). Otherwise it reads the pair at a0 + (12 * index) / 8 and
// answers a0 plus its 12-bit field, shifted by 4 when index is odd. v1 is the value the asm leaves there on each path.
GT_FUNCTION(0x08B13038u, get_entry_by_packed_offset, Word, (Game &game, Ptr<Object_08B1257C> base, u32 index)) {
    const u32 table = pointer_cast<Object_08B0E358_table>(table_08C92BC0);
    const auto byte_at = [&game](Ptr<u8> address) -> u32 { return static_cast<u32>(*address); };
    if (index == 0u) {
        const u32 high = byte_at(table + byte_at(address_of(base->offset_high))) << 8;
        const u32 low = byte_at(table + byte_at(address_of(base->offset_low)));
        const u32 value = low | high;
        const u32 x = (value >> 1) & 0x7FFu;
        return base + (((x << 4) - (x << 2) + 7u) >> 3);
    }
    const u32 shift = (index & 1u) << 2;
    const Ptr<Object_08B13038_pointer> pointer = base + ((((index << 4) - (index << 2)) >> 3));
    const u32 high = byte_at(table + byte_at(address_of(pointer->high_byte))) << 8;
    const u32 low = byte_at(table + byte_at(address_of(pointer->low_byte)));
    return base + (((low | high) >> shift) & 0xFFFu);
}

// 0x08B13358 (self = this): 0x08B2EEB8(this + 0x4D8), 0x08B1D7F0(0x08CB4B88, 0) and platform::preacc_86debd66(its result) finishes.
GT_FUNCTION(0x08B13358u, Class_08CD7D60_finish_module_load_preacc, Word, (Game &game, Ptr<Object_08B0CE24> self)) {
    GT_FRAME(0x10u);
    u32 selected;
    {
        step_module_load(game, address_of(self->module));
        selected = get_string_or_default(game, text_08CB4B88, 0u);
    }
    frame.close();
    return platform::preacc_86debd66(game, {selected});
}

GT_FUNCTION(0x08B13388u, Class_08CD7D60_open_volume_and_load_tables, Word, (Game &game, Ptr<Object_08B0CE24> self)) {
    constexpr u32 kMagicOld = 0x71D319F3u;
    constexpr u32 kMagicNew = 0x515111D3u;
    GT_FRAME(0xF0u);
    GT_LOCAL(Object_08B2B918_1, local_0, 0u);
    const Ptr<u8> handle = self + 0xACu;
    const u32 request = frame.at(8u);
    activate_umd_drive(game, handle);
    self->path_buffer = 0u;
    put(game, request, self + 0x12Cu);
    put(game, request + 4u, 0x80u);
    put(game, request + 8u, 0u);
    const Ptr<Object_08B1262C> path = build_default_path(game, request);
    append_path_components(game, path, text_08CB4BD4);
    for (;;) {
        if (platform::getstat(game, handle, request) == 0) {
            self->f1B0 = word(game, frame.at(0x48u));
            const u32 fd = open_tracked_file(game, handle, 1u, 0u);
            self->file_handle = fd;
            if (static_cast<s32>(fd) >= 0) break;
        }
        delay_briefly(game);
    }

    const u32 header = frame.at(0x9Fu) & ~63u;
    seek_and_read_file(game, self, 0u, header, 0x40u);
    const u32 file_magic = word(game, header);
    if (file_magic != kMagicOld && file_magic != kMagicNew) {
        return kMagicNew;
    }
    constexpr u32 kFields[7][2] = {{0x04u, 4u}, {0x08u, 8u}, {0x10u, 4u}, {0x14u, 4u},
                                   {0x18u, 4u}, {0x1Cu, 4u}, {0x20u, 4u}};
    for (const auto &field : kFields) {
        translate_bytes_by_table(game, header + field[0], header + field[0], field[1]);
    }
    for (u32 offset = 0u; offset < 0x20u + 8u; offset += 4u) put(game, self + 0x208u + offset, word(game, header + offset));

    put(game, self + 0x230u, 1u);
    put(game, self + 0x234u, 0x800u);
    put(game, self + 0x238u, 0xFFFFFFFFu);
    const u32 magic = word(game, self + 0x208u);
    const u32 sector = allocate_rounded_to_64(game, 0x800u, 1u);
    const u32 base = word(game, self + 0x230u) + self->mutex.channel.node.f8.interrupt_state;
    put(game, self + 0x23Cu, sector);
    put(game, self + 0x244u, base << 11);
    put(game, self + 0x240u, base);

    if (magic != kMagicNew) {
        const u32 bytes = (word(game, self + 0x220u) << 1) + 2u;
        const Ptr<Object_08B13388_loaded> table = allocate_rounded_to_64(game, bytes, 1u);
        const u32 offset = word(game, self + 0x244u);
        put(game, self + 0x248u, table);
        seek_and_read_file(game, self, offset, table, bytes);
        const Ptr<Object_08B13388_loaded> loaded = word(game, self + 0x248u);
        translate_bytes_by_table(game, pointer_cast<u8>(loaded), pointer_cast<u8>(loaded), bytes);
    } else {
        const u32 bytes = word(game, self + 0x224u);
        const Ptr<Object_08B13388_loaded> table = allocate_rounded_to_64(game, bytes, 1u);
        const u32 offset = word(game, self + 0x244u);
        put(game, self + 0x248u, table);
        seek_and_read_file(game, self, offset, table, bytes);
        const u32 count = word(game, self + 0x220u);
        put(game, self + 0x98u, 0x2800u);
        const u32 swap_bytes = (count << 2) + 4u;
        const Ptr<Object_08B13388_loaded> loaded = word(game, self + 0x248u);
        translate_bytes_by_table(game, pointer_cast<u8>(loaded), pointer_cast<u8>(loaded), swap_bytes);
    }

    const u32 work = allocate_rounded_to_64(game, 0xC000u, 1u);
    put(game, self + 0x24Cu, work);
    local_0.start = work;
    local_0.length = 0xC000u;
    init_range_state(game, self + 0x280u, &local_0);

    const u32 bits = word(game, self + 0x228u);
    const u32 end = word(game, self + 0x240u) + word(game, self + 0x21Cu);
    const u32 flag_bytes = (bits + 7u) >> 3;
    put(game, self + 0x260u, 0xFFFFFFFFu);
    put(game, self + 0x250u, end);
    put(game, self + 0x25Cu, 0xFFFFFFFFu);
    put(game, self + 0x264u, flag_bytes);
    put(game, self + 0x254u, end << 11);
    put(game, self + 0x2D0u, 0u);
    self->block_count = 0u;
    put8(game, self + 0x258u, 0u);
    const Ptr<u8> first_map = allocate_with_retry(game, flag_bytes);
    put(game, self + 0x268u, first_map);
    const Ptr<u8> second_map = allocate_with_retry(game, word(game, self + 0x264u));
    put(game, self + 0x26Cu, second_map);
    put(game, self + 0x270u, allocate_rounded_to_64(game, 0x800u, 1u));
    return clear_two_buffers(game, self);
}

GT_FUNCTION(0x08B137E0u, get_or_load_cached_block, Word, (Game &game, Ptr<Object_08B0CE24> self, u32 key, u32 priority_word)) {
    constexpr u32 kCount = 0x4D4u;
    constexpr u32 kEntries = 0x2D4u;
    const u32 priority = priority_word & 0xFFu;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    const Ptr<Object_08B2B918> heap = self + 0x280u;
    const u32 locked = word(game, self + 0x2D0u);
    if (locked != 0u) (void)release_entry_by_key(game, heap, locked);

    const s32 count = static_cast<s32>(self->block_count);
    bool hit = count < 0;
    u32 found = 0u;
    if (count > 0) {
        for (u32 i = 0u; i != static_cast<u32>(count); ++i) {
            if (u16_at(game, self + kEntries + 4u + 8u * i) == key) {
                hit = true;
                found = i;
                break;
            }
        }
    }

    if (hit) {
        // Move the entry towards the front while the one before it does not rank above it.
        u32 index = found;
        for (u32 steps = 1u; index > 0u; ++steps) {
            const Ptr<Object_08B137E0_current> previous = address_of(self->block_cache[index - 1u]);
            const Ptr<Object_08B137E0_current> current = address_of(self->block_cache[index]);
            const s32 before = static_cast<s32>(get_power_of_two_bucket(game, u8_at(game, previous + 6u)));
            local_10 = steps;
            const s32 after = static_cast<s32>(get_power_of_two_bucket(game, u8_at(game, current + 6u)));
            const bool stays = before == after ? u8_at(game, previous + 7u) < u8_at(game, current + 7u) : before < after;
            if (stays) break;
            const u32 current0 = current->current0;
            const u32 current1 = current->current1;
            local_0 = current0;
            local_4 = current1;
            const u32 previous0 = previous->current0;
            const u32 previous1 = previous->current1;
            current->current0 = previous0;
            current->current1 = previous1;
            previous->current1 = current1;
            previous->current0 = current0;
            --index;
        }
        const u32 buffer = self->block_cache[index].current0;
        const u32 result = acquire_entry_by_key(game, heap, buffer);
        put(game, self + 0x2D0u, buffer);
        return result;
    }

    const u32 range = word(game, self + 0x248u) + (key << 1);
    const u32 last = u16_at(game, range + 2u);
    const u32 first = u16_at(game, range);
    const u32 blocks = last - first;
    local_24 = first;
    local_20 = word(game, self + 0x244u) + (first << 6);
    const u32 bytes = blocks << 6;
    u32 buffer = 0u;
    for (;;) {
        buffer = allocate_block_with_id(game, heap, bytes);
        if (buffer != 0u) break;
        const u32 evicted = self->block_count - 1u;
        self->block_count = evicted;
        remove_cached_entry_by_key(game, heap, self->block_cache[evicted].current0);
    }
    s32 held = static_cast<s32>(self->block_count);
    key &= 0xFFFFu;
    local_14 = key;
    local_18 = blocks & 0xFFu;
    local_1C = priority;
    if (held == 0x40) {
        const u32 oldest = self->oldest_index;
        self->block_count = 0x3Fu;
        remove_cached_entry_by_key(game, heap, oldest);
        held = static_cast<s32>(self->block_count);
    }
    s32 position = 0;
    if (held > 0) {
        const s32 wanted = static_cast<s32>(get_power_of_two_bucket(game, local_18));
        Ptr<Object_08B137E0_current> entry = address_of(self->block_cache[0u]);
        do {
            const s32 other = static_cast<s32>(get_power_of_two_bucket(game, u8_at(game, entry + 6u)));
            const bool before = wanted == other ? local_1C < u8_at(game, entry + 7u) : wanted < other;
            if (before) break;
            ++entry;
            ++position;
        } while (position != held);
    }
    if (position < held) {
        s32 i = held;
        do {
            const u32 from = self + kEntries + 8u * static_cast<u32>(i - 1);
            const u32 low = word(game, from);
            const u32 high = word(game, from + 4u);
            --i;
            put(game, from + 8u, low);
            put(game, from + 12u, high);
        } while (position < i);
    }
    const Ptr<Object_08B137E0_current> entry = address_of(self->block_cache[position]);
    put8(game, entry + 7u, local_1C);
    put8(game, entry + 6u, local_18);
    const u32 stored_key = local_14;
    entry->current0 = buffer;
    put16(game, entry + 4u, stored_key);
    self->block_count += 1u;
    const Ptr<u8> data = acquire_entry_by_key(game, heap, buffer);
    const u32 kind = word(game, self + 0x208u);
    if (kind == 0x71D319F3u) {
        seek_and_read_file(game, self, local_20, data, bytes);
    } else if (kind == 0x515111D3u) {
        const u32 source = word(game, self + 0x248u) + local_24;
        unpack_data_from_source(game, data, source);
    } else {
        gt_libc_memset(game, data, 0u, bytes);
    }
    put(game, self + 0x2D0u, buffer);
    return data;
}

// Class_08CD7D60_find_entry_by_path(self, out, cursor): under the lock at self + 0x1B8 a table-driven scan (class bytes at 0x08C92BC0 indexed
// by the byte a node points to). node = get_or_load_cached_block(self, 0, 0); then repeatedly the next piece after `cursor`
// (find_component_end, skip_leading_slashes) is matched with binary_search_folded_name_table(self, node, cursor, length); a null node fails (0). A class
// with bit 0 set in the old node chains through skip_length_prefixed_entry and get_or_load_cached_block with a running index; otherwise the
// matched node's class bits decide: with a non-zero byte at the piece end, bit 0 clear fails, else the scan continues
// on the next piece; with a zero byte the result record `out` is filled (out+0 = 0, kind in +4, +8, +0x10, +0x14,
// +0x18, +0x1C, +0x3C, from read_mapped_varint on a frame word) and 1 is returned. The result is the unlock's caller value.
GT_FUNCTION(0x08B13B84u, Class_08CD7D60_find_entry_by_path, Word, (Game &game, Ptr<Object_08B0CE24> self, u32 out, Ptr<u8> cursor)) {
    GT_FRAME(0x50u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->mutex);
    constexpr u32 kClass = table_08C92BC0;
    const auto class_of = [&](Ptr<u8> node) { return u8_at(game, kClass + *node); };
    const auto done = [&](u32 value) {
        gt_libc_page_heap_heap_unlock(game, word(game, frame.at(0x10u)));
        return value;
    };
    put(game, frame.at(0x10u), lock);
    put(game, frame.at(0x14u), out);
    gt_libc_page_heap_heap_lock(game, lock);
    Ptr<Object_08B1257C> node = get_or_load_cached_block(game, self, 0u, 0u);
    u32 step = 0u;
    for (;;) {
        const Ptr<u8> piece = find_component_end(game, cursor);
        const Ptr<u8> end = skip_leading_slashes(game, piece);
        const u32 length = piece - cursor;
        u32 chain = step;
        bool next_piece = false;
        while (!next_piece) {
            const u32 old_class = class_of(address_of(node->offset_low));
            node = binary_search_folded_name_table(game, self, node, cursor, length);
            if (node == 0u) return done(0u);
            if ((old_class & 1u) != 0u) {
                const u32 node_class = class_of(address_of(node->offset_low));
                const Ptr<u8> chained = skip_length_prefixed_entry(game, node);
                node = get_or_load_cached_block(game, self, class_of(chained) | (node_class << 8), chain);
                ++chain;
                continue;
            }
            const Ptr<u8> chained = skip_length_prefixed_entry(game, node);
            put(game, frame.at(0u), chained);
            const u32 bits = class_of(address_of(node->offset_low));
            if (s8(*end) != 0) {
                if ((bits & 1u) == 0u) return done(0u);
                node = get_or_load_cached_block(game, self, class_of(chained) | ((bits >> 2) << 8), step);
                step += 4u;
                cursor = end;
                next_piece = true;
                continue;
            }
            put(game, word(game, frame.at(0x14u)), 0u);
            if ((bits & 1u) != 0u) {
                put(game, word(game, frame.at(0x14u)) + 4u, 3u);
                return done(1u);
            }
            const u32 first = read_mapped_varint(game, frame.at(0u));
            const u32 second = read_mapped_varint(game, frame.at(0u));
            if (((bits >> 1) & 1u) != 0u) {
                put(game, word(game, frame.at(0x14u)) + 4u, 2u);
                put(game, word(game, frame.at(0x14u)) + 8u, 1u);
                const u32 third = read_mapped_varint(game, frame.at(0u));
                put(game, word(game, frame.at(0x14u)) + 0x10u, third);
                put(game, word(game, frame.at(0x14u)) + 0x14u, 0u);
            } else {
                put(game, word(game, frame.at(0x14u)) + 4u, 1u);
                put(game, word(game, frame.at(0x14u)) + 0x10u, second);
                put(game, word(game, frame.at(0x14u)) + 0x14u, 0u);
            }
            put(game, word(game, frame.at(0x14u)) + 0x3Cu, first);
            put(game, word(game, frame.at(0x14u)) + 0x18u, second);
            put(game, word(game, frame.at(0x14u)) + 0x1Cu, 0u);
            return done(1u);
        }
    }
}

// xor_with_keystream(position = a0, buffer = a1, length = a2): XORs `length` bytes of the buffer with the 256-byte keystream table at 0x08C92BC0, starting at table index position & 0xFF and wrapping at 256. The original works in three stages (a head up to the next 64-byte table boundary, whole 64-byte blocks as word or lwr/lwl xors, a byte tail) and issues `cache 0x1E` hints (a no-op in the host); the effect on memory is the same as the byte loop below.
// A zero length is not handled by the original (its do-while loops run on), so it is not reproduced. No callee-saved register or return value is set (v0 / v1 are whatever the last stage leaves).
GT_FUNCTION(0x08B13DC8u, xor_with_keystream, Void, (Game &game, u32 position, u32 buffer, u32 length)) {
    constexpr u32 kTable = table_08C92BC0;
    for (u32 i = 0u; i != length; ++i) {
        put8(game, buffer + i, u8_at(game, buffer + i) ^ u8_at(game, kTable + ((position + i) & 0xFFu)));
    }
}

} // namespace gt::game
