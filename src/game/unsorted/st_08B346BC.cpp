// Structured rewrites of functions from 08B346BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/memory.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B346BC {

using namespace gt::game::structured;

namespace {

// The handle at `target` takes the object held by the handle at `source` (+4): the old one drops a use (virtual +4 at zero), the new one gains one.
static void take_value_125(Runtime &rt, AllegrexContext &ctx, u32 target, u32 source) {
    if (target == source) return;
    const u32 old = word(rt, target + 4u);
    if (old != 0u) {
        const u32 uses = word(rt, old + 4u) - 1u;
        put(rt, old + 4u, uses);
        if (uses == 0u) call_virtual(rt, ctx, old, 4u, {old});
    }
    const u32 value = word(rt, source + 4u);
    put(rt, target + 4u, value);
    if (value != 0u) put(rt, value + 4u, word(rt, value + 4u) + 1u);
}

} // namespace

} // namespace st_08B346BC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B346BC;

// With interrupts masked, detaches the object's pending list (+8 head, +0xC tail) and appends it to the list at +0x14 when +0x20 is set.
// Otherwise every detached node is passed on (its word +4) to platform::wakeup_thread after unmasking.
GT_FUNCTION(0x08B346BCu, wake_pending_waiters, Void, (Game &game, Ptr<Object_08B346BC> object)) {
    GT_FRAME(0x10u);
    const u32 mask = platform::cpu_suspend_intr(game);
    const u32 state = object->state;
    Ptr<Object_08B346BC_head> head = object->head;
    const Ptr<Object_08B346BC_queue_tail> tail = object->tail;
    object->head = 0u;
    object->tail = 0u;
    const Ptr<Object_08B346BC_queue_tail> queue_tail = object->queue_tail;
    if (state != 0u && head != 0u) {
        if (queue_tail == 0u) object->queue_head = head;
        else queue_tail->next = head;
        object->queue_tail = tail;
        head = 0u;
    }
    platform::cpu_resume_intr(game, mask);
    for (Ptr<Object_08B346BC_head> node = head; node != 0u;) {
        const u32 value = node->f4;
        const Ptr<Object_08B346BC_head> next = node->f0;
        platform::wakeup_thread(game, value);
        node = next;
    }
}

// Takes the recursive lock (argument 0): +0x18 owner thread, +0x20 depth, +0/+4 queue of waiters; a waiter sleeps and retries.
// With the flag (argument 1) set, a negative +0x24 takes the earlier depth and +0x1C the id from 0x08B2E0B0.
GT_FUNCTION(0x08B34748u, acquire_recursive_lock_with_flag, Void, (Game &game, Ptr<Object_08ACD404_1> lock, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x40u);
    const Ptr<Object_08B34748_answer> thread = get_current_thread_id_2(game);
    bool queued;
    do {
        u32 id = 0xFFFFFFFFu;
        if (flag != 0u) id = raise_thread_priority(game);
        const Ptr<Object_08B34748_answer> mask = platform::cpu_suspend_intr(game);
        const Ptr<Object_08B34748_answer> depth = lock->depth;
        u32 answer;
        queued = false;
        if (depth == 0u) {
            answer = mask;
            lock->owner_thread = thread;
            lock->depth = 1u;
        } else {
            answer = lock->owner_thread;
            if (thread == answer) {
                answer = depth + 1u;
                lock->depth = answer;
            } else {
                answer = lock->f4;
                const u32 waiter = frame.at(0u);
                put(game, waiter, 0u);
                put(game, waiter + 4u, thread);
                put(game, waiter + 8u, 0xFFFFFFFFu);
                put(game, waiter + 0xCu, 0u);
                put(game, waiter + 0x10u, 0xFFFFFFFFu);
                if (answer != 0u) Ptr<Object_08B34748_answer>(answer)->next = waiter;
                else lock->waiters = waiter;
                lock->f4 = waiter;
                queued = true;
            }
        }
        if (flag != 0u && !queued) {
            answer = lock->handover_count;
            if (signed_of(answer) < 0) {
                lock->handover_count = depth;
                lock->id = id;
            }
        }
        platform::cpu_resume_intr(game, mask);
        if (queued) {
            if (flag != 0u) func_08B2E0A4(game, id);
            platform::sleep_thread(game);
        }
    } while (queued);
}

// Waits on the object while the calling thread holds its lock: saves the lock state in a stack node linked at +8/+0xC,
// releases the lock, sleeps if 0x08B349C4 says so, takes the lock again and restores the state.
GT_FUNCTION(0x08B34B2Cu, wait_releasing_lock, Void, (Game &game, Ptr<Object_08ACD404_1> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    const u32 thread = get_current_thread_id_2(game);
    const u32 mask = platform::cpu_suspend_intr(game);
    const Ptr<Object_08B34748_answer> depth = object->depth;
    bool released = false;
    if (depth != 0u) {
        const Ptr<Object_08B34748_answer> owner = object->owner_thread;
        if (thread == owner) {
            const u32 field_1C = object->id;
            const Ptr<Object_08B34748_answer> field_24 = object->handover_count;
            const Ptr<Object_08B34748_answer> tail = object->tail;
            const u32 waiter = frame.at(0u);
            put(game, waiter + 4u, thread);
            put(game, waiter + 8u, field_1C);
            put(game, waiter + 0xCu, depth);
            put(game, waiter + 0x10u, field_24);
            put(game, waiter, 0u);
            if (tail != 0u) tail->next = waiter;
            else object->head = waiter;
            object->depth = 1u;
            object->tail = waiter;
            object->handover_count = 0xFFFFFFFFu;
            object->id = 0xFFFFFFFFu;
            released = true;
        }
    }
    platform::cpu_resume_intr(game, mask);
    if (!released) return;
    if (static_cast<u32>(release_recursive_lock_with_handover(game, object, 0u)) != 0u) platform::sleep_thread(game);
    acquire_recursive_lock_with_flag(game, object, 0u);
    const Ptr<Object_08B34748_answer> saved_depth = local_C;
    const Ptr<Object_08B34748_answer> saved_24 = local_10;
    const u32 saved_1C = local_8;
    object->depth = saved_depth;
    object->id = saved_1C;
    object->handover_count = saved_24;
}

// Opens with platform::alloc_memory_block on the object's four words; if the handle lies across the region described at 0x08D694C0/C4, it is
// opened again (recursively) and the first one is closed with platform::free_memory_block. Returns the handle.
GT_FUNCTION(0x08B35598u, alloc_block_outside_region, Word, (Game &game, Ptr<Object_08B35598> object)) {
    GT_FRAME(0x20u);
    const u32 size_argument = object->size;
    const u32 last_argument = object->address;
    const u32 second_argument = object->type;
    u32 handle = platform::alloc_memory_block(game, object->name, second_argument, size_argument, last_argument);
    if (signed_of(handle) > 0) {
        put(game, frame.at(0u), 0u);
        platform::get_memory_block_address(game, handle, frame.at(0u));
        const u32 size = object->size;
        const u32 region_size = g_reserved_region_size;
        const u32 address = word(game, frame.at(0u));
        const u32 region = g_reserved_region_base;
        const u32 end = address + ((size + 0xFFu) & 0xFFFFFF00u);
        const u32 region_end = region + ((region_size + 0xFFu) & 0xFFFFFF00u);
        if (region < end && address < region_end) {
            const u32 replacement = alloc_block_outside_region(game, object);
            platform::free_memory_block(game, handle);
            handle = replacement;
        }
    }
    return handle;
}

// Searches the 8-byte entries of argument 0 with 0x08B3772C for the reader (argument 1) and writes the match to the reader's
// output (+0xC) as two offsets from its base (+0), or -1/-1. Returns whether there was a match.
GT_FUNCTION(0x08B37954u, find_match_offsets, Word, (Game &game, Ptr<Object_08B3772C> table, Ptr<Object_08B3772C_2> reader)) {
    GT_FRAME(0x10u);
    const u32 count = table->count;
    const Ptr<Object_08B3772C_1> entries = table->entries;
    const u32 position = reader->position;
    const u32 match = evaluate_tree_node_distances(game, table, entries + count * 8u, reader);
    reader->output->position_offset = 0xFFFFFFFFu;
    reader->output->match_offset = 0xFFFFFFFFu;
    u32 found = 0u;
    if (match != 0u) {
        const u32 base = reader->base;
        const Ptr<Object_08B37954_output> output = reader->output;
        found = 1u;
        output->position_offset = position - base;
        const u32 base_again = reader->base;
        const Ptr<Object_08B37954_output> output_again = reader->output;
        output_again->match_offset = match - base_again;
    }
    return found;
}

// Size of a list of 0x1C-byte nodes (argument 0 + 4; kind at +8, child list at +0x14): each node adds its child's size
// plus 0 (kind 2), 2 (kinds 3 and 4) or 1 (kind 1); any other kind ends the list.
GT_FUNCTION(0x08B37B44u, get_node_list_size, Word, (Game &game, Ptr<Object_08B37B44> cursor)) {
    GT_FRAME(0x20u);
    u32 total = 0u;
    while (true) {
        const Ptr<Object_08B37B44_node> node = cursor->node;
        if (node == 0u) break;
        const u32 kind = node->kind;
        u32 extra;
        if (kind == 2u) extra = 0u;
        else if (kind == 3u || kind == 4u) extra = 2u;
        else if (kind == 1u) extra = 1u;
        else break;
        total += get_node_list_size(game, address_of(node->child_list)) + extra;
        cursor = address_of(cursor->node->f1C);
    }
    return total;
}

// Pushes a new 16-byte node onto bucket `argument 1` of the table at argument 0 + 4: it holds the handle's (argument 3)
// object, with a use added, the value (argument 2) and the old head.
GT_FUNCTION(0x08B380C4u, push_bucket_node, Void, (Game &game, Ptr<Object_08B37B34> map, u32 bucket, u32 value, Ptr<Object_08B380C4_3> handle)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C5060C> node = static_cast<u32>(operator_new(game, 0x10u));
    const Ptr<Object_08B37C24_table> buckets = map->entries;
    const Ptr<Object_08B380C4_object> object = handle->f4;
    const Ptr<Object_08B37C24_table> slot = buckets + bucket * 4u;
    const Ptr<Object_08C5060C> head = slot->head;
    node->method_table = methods_08CDA8F8;
    node->f4 = object;
    if (object != 0u) object->reference_count += 1u;
    node->method_table = methods_08CDA8E8;
    node->bit_set.f0 = value;
    node->bit_set.length = head;
    slot->head = node;
}

// Builds the result handle (argument 0) with 0x08B3A1C4; while the token kind at argument 2 is 1, parses the rest
// recursively and joins both values into a new node of kind 2. Returns the result handle.
GT_FUNCTION(0x08B396D4u, parse_alternation, Void, (Game &game, Ptr<Object_08B395AC_2> result, Ptr<Object_08B388FC> context, Ptr<Object_08B396D4_2> token)) {
    GT_FRAME(0x30u);
    parse_concatenation(game, result, context, token);
    if (result->held != 0u && token->code == 1u) {
        const u32 next_token = dispatch_token(game, context);
        const u32 rest = frame.at(8u);
        token->code = next_token;
        parse_alternation(game, rest, context, token);
        if (word(game, rest + 4u) != 0u) {
            const Ptr<Object_08B38C00> value = static_cast<u32>(operator_new(game, 0x24u));
            func_08B38C78(game, value, 2u, pointer_cast<Object_08B38C78_2>(result), rest);
            const u32 joined = frame.at(0u);
            put(game, joined, methods_08CDA8F8);
            put(game, joined + 4u, value);
            if (value != 0u) value->reference_count += 1u;
            put(game, joined, methods_08CDA908);
            take_value_125(game.rt, game.ctx, result, joined);
            Class_08CDA908_destroy(game, joined);
        }
        Class_08CDA908_destroy(game, rest);
    }
}

// Builds the value of the result handle (argument 0) for the node (argument 2) in the context (argument 1): after
// 0x08B39B80, an empty result gets a new node of kind 5 (none for kind 14), a filled one is combined with a recursive parse.
GT_FUNCTION(0x08B3A1C4u, parse_concatenation, Void, (Game &game, Ptr<Object_08B395AC_2> result, Ptr<Object_08B388FC> context, Ptr<Object_08B396D4_2> node)) {
    GT_FRAME(0x50u);
    parse_repetition_operator(game, result, context, node);
    if (result->held != 0u) {
        GT_LOCAL(Object_08B395AC_2, inner, 0u);
        GT_LOCAL(Object_08B395AC, combined, 8u);
        parse_concatenation(game, &inner, context, node);
        concatenate_terms(game, &combined, context, result, pointer_cast<Object_08B395AC_3>(&inner));
        take_value_125(game.rt, game.ctx, result, address_of(combined));
        Class_08CDA908_destroy(game, pointer_cast<Object_08B39804>(&combined));
        Class_08CDA908_destroy(game, pointer_cast<Object_08B39804>(&inner));
    } else if (node->code != 0xEu) {
        const u32 first = frame.at(0x18u);
        const u32 second = frame.at(0x10u);
        put(game, first + 4u, 0u);
        put(game, first, methods_08CDA908);
        put(game, second + 4u, 0u);
        put(game, second, methods_08CDA908);
        const Ptr<Object_08B38C00> value = static_cast<u32>(operator_new(game, 0x24u));
        func_08B38C78(game, value, 5u, first, second);
        const u32 wrapper = frame.at(0x20u);
        put(game, wrapper, methods_08CDA8F8);
        put(game, wrapper + 4u, value);
        if (value != 0u) value->reference_count += 1u;
        put(game, wrapper, methods_08CDA908);
        take_value_125(game.rt, game.ctx, result, wrapper);
        Class_08CDA908_destroy(game, wrapper);
        Class_08CDA908_destroy(game, second);
        Class_08CDA908_destroy(game, first);
    }
}

// Passes the entries of the record (argument 1; size at +2, data at +4) to 0x08B215B8 for the destination (argument 0),
// with a count derived from the size: size - 8 below 16, (size - 16) / 7 below 72, else 0.
GT_FUNCTION(0x08B3A480u, build_packet_from_record_2, Void, (Game &game, u32 destination, Ptr<Object_08B3A480_1> record)) {
    GT_FRAME(0x50u);
    const u32 size = record->f2;
    const u32 in_range = size - 0x10u < 0x38u ? 1u : 0u;
    u32 count = size - 8u;
    if (count >= 8u) count = in_range != 0u ? (size - 0x10u) / 7u : 0u;
    const u32 handle = func_08B21894(game, pointer_cast<Object_08B21894>(record));
    GT_LOCAL(Object_08B215B8_3, scratch, 0u);
    func_08B217A0(game, &scratch.f0);
    const u32 limit = in_range != 0u ? 0x96u : 0u;
    scratch.bit_count = 0x4Bu;
    if (count != 0u) copy_bit_range(game, pointer_cast<Object_08B217AC>(&scratch), handle, 0x4Bu, limit, 0u);
    build_packet(game, destination, count, address_of(record->f4), &scratch, 0u);
}

} // namespace gt::game

