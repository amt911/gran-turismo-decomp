// Functions from 08C34000 on, in address order.
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C34008u, func_08C34008, Word, (Game &game, Ptr<Object_08C32FCC> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C34018u, func_08C34018, Void, (Game &game, Ptr<Object_08C32FCC> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C34028u, func_08C34028, Word, (Game &game, Ptr<Object_08C32D1C> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C34038u, func_08C34038, Void, (Game &game, Ptr<Object_08C32D1C> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C34048u, func_08C34048, Word, (Game &game, Ptr<Object_08C32AFC> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C34058u, func_08C34058, Void, (Game &game, Ptr<Object_08C32AFC> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C34068u, func_08C34068, Word, (Game &game, Ptr<Object_08C33268> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C34078u, func_08C34078, Void, (Game &game, Ptr<Object_08C33268> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C34088u, func_08C34088, Word, (Game &game, Ptr<Object_08C31FB4> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C34098u, func_08C34098, Void, (Game &game, Ptr<Object_08C31FB4> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C340A8u, func_08C340A8, Word, (Game &game, Ptr<Object_08C313BC> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C340B8u, func_08C340B8, Void, (Game &game, Ptr<Object_08C313BC> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C340C8u, func_08C340C8, Word, (Game &game, Ptr<Object_08C313EC> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C340D8u, func_08C340D8, Void, (Game &game, Ptr<Object_08C313EC> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C340E8u, func_08C340E8, Word, (Game &game, Ptr<Object_08C313C4> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C340F8u, func_08C340F8, Void, (Game &game, Ptr<Object_08C313C4> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C34108u, func_08C34108, Word, (Game &game, Ptr<Object_08C313CC> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C34118u, func_08C34118, Void, (Game &game, Ptr<Object_08C313CC> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C34128u, func_08C34128, Word, (Game &game, Ptr<Object_08C313D4> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C34138u, func_08C34138, Void, (Game &game, Ptr<Object_08C313D4> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C34148u, func_08C34148, Word, (Game &game, Ptr<Object_08C313DC> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C34158u, func_08C34158, Void, (Game &game, Ptr<Object_08C313DC> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C34168u, func_08C34168, Word, (Game &game, Ptr<Object_08C313F4> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C34178u, func_08C34178, Void, (Game &game, Ptr<Object_08C313F4> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C34188u, func_08C34188, Word, (Game &game, Ptr<Object_08C313FC> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C34198u, func_08C34198, Void, (Game &game, Ptr<Object_08C313FC> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C341A8u, func_08C341A8, Word, (Game &game, Ptr<Object_08C31404> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C341B8u, func_08C341B8, Void, (Game &game, Ptr<Object_08C31404> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C341C8u, func_08C341C8, Word, (Game &game, Ptr<Object_08C3140C> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C341D8u, func_08C341D8, Void, (Game &game, Ptr<Object_08C3140C> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C341E8u, func_08C341E8, Word, (Game &game, Ptr<Object_08C313E4> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C341F8u, func_08C341F8, Void, (Game &game, Ptr<Object_08C313E4> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C34208u, func_08C34208, Word, (Game &game, Ptr<Object_08C312CC> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C34218u, func_08C34218, Void, (Game &game, Ptr<Object_08C312CC> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C34228u, func_08C34228, Word, (Game &game, Ptr<Object_08C312D4> self)) {
    self->method_table = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C34238u, func_08C34238, Void, (Game &game, Ptr<Object_08C312D4> self)) {
    self->method_table = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C34248u, dispatch_to_type_handler_2, Void, (Game &game, Ptr<Object_08AA8F38> self, Ptr<u32> ref)) {
    GT_FRAME(0x10u);
    dispatch_to_type_handler(game, self, ref);
}

// Builds an iterator holder from args[0], appends the items it yields to out (each through the holder slot 0x84 and dispatch_to_type_handler_2),
// and destroys the temporary holders; out is a1, args is a2, a0 is unused.
GT_FUNCTION(0x08C34358u, Class_08CD5588_write_iterated_entries, Word, (Game &game, Ptr<Object_08C32D1C>, Ptr<Object_08AA8F38> out, Ptr<Object_08C34358_2> args)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder4, 4u);
    GT_LOCAL(u32, holder8, 8u);
    GT_LOCAL(u32, item_holder, 0xCu);
    GT_LOCAL(u32, holder0, 0u);
    Ptr<Object_08C34358_object> object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 kind = call_virtual(game, object, 0x94u, {object}).v0;
    forward_and_return_self(game, out, kind);
    object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xA8u, {address_of(holder8), object});
    const auto append_item = [&](Ptr<u32> target, u32 flag) {
        const u32 holder = item_holder;
        if (holder == 0u) gt_core_null_object_check(game);
        call_virtual(game, holder, 0x84u, {target, holder, flag});
        dispatch_to_type_handler_2(game, out, target);
        gt_core_holder_destroy(game, target);
    };
    for (;;) {
        object = holder8;
        if (object == 0u) gt_core_null_object_check(game);
        Ptr<Object_08C34358_cursor> cursor = object->cursor;
        const u32 more = call_virtual(game, cursor, 8u, {cursor}).v0;
        if (more == 0u) break;
        cursor = object->cursor;
        call_virtual(game, cursor, 0xCu, {cursor});
        object = holder8;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08C34358_cursor> item = object->cursor;
        Holder_copy_3(game, address_of(item_holder), address_of(item->f4));
        append_item(&holder4, 0u);
        append_item(&holder0, 1u);
        gt_core_holder_destroy(game, &item_holder);
    }
    return gt_core_holder_destroy(game, &holder8);
}

// The same list destruction as 0x08BE9B60, with 0x1C-byte nodes, recursing on itself (asm: jal 0x08C345A8).
GT_FUNCTION(0x08C345A8u, destroy_string_nodes, Void, (Game &game, Ptr<Object_08C345A8> owner, Ptr<Object_08B5F174> node)) {
    GT_FRAME(0x30u);
    if (node != 0u) {
        do {
            destroy_string_nodes(game, owner, node->rightmost.f0);
            const Ptr<Object_08838DA8_1> data = node->entry.f0;
            const Ptr<Object_08B5F174> next = node->leftmost.leftmost;
            const u32 representation = data - 0xCu;
            if (representation != &g_empty_string_sentinel) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
            free_memory(game, node);
            node = next;
        } while (node != 0u);
    }
}

// find_lower_bound_by_key(map, key): the lower bound of a key in a sorted tree (nodes: left +8, right +0xC, string +0x10, number +0x14; the header at map + 4, the root at map + 8; the key's number at key[1] and its
// string at key[0], the strings are 1-byte-character strings with their length at data - 0xC). Nodes with a smaller number go right, with a bigger one left (and become the answer); equal numbers compare the
// strings with gt_libc_memcmp (memcmp of the shorter length, a tie broken by the length difference): a negative answer goes right, else left. v0 = the last node that went left, or the header.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the key's string shorter than the node's (`movz` keeps the key length), a non-zero memcmp answer (it replaces the length difference) and a negative order (go right). The compared cases only see equal strings or a longer key.
GT_FUNCTION(0x08C34770u, find_lower_bound_by_key, Word, (Game &game, Ptr<Object_08C345A8> map, Ptr<Object_08C34770_1> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(map->header.parent.root);
    Ptr<Object_08B5F174> best = address_of(map->header);
    if (node != 0u) {
        const u32 number = key->number;
        do {
            const Ptr<Object_08A5D460> node_number = node->entry.key;
            u32 next;
            if (node_number < number) {
                next = node->rightmost.f0;
            } else if (number < node_number) {
                next = node->leftmost.leftmost;
                best = node;
            } else {
                const Ptr<Object_08838DA8_1> node_chars = node->entry.f0;
                const u32 node_length = word(game, node_chars - 0xCu);
                const Ptr<Object_08838DA8_1> key_chars = key->key_chars;
                local_0 = node_length;
                const u32 key_length = word(game, key_chars - 0xCu);
                local_4 = key_length;
                const u32 shorter = key_length < node_length ? key_length : node_length;
                s32 order = static_cast<s32>(node_length - key_length);
                const u32 compared = gt_libc_memcmp(game, node->entry.f0, key_chars, shorter);
                if (compared != 0u) order = static_cast<s32>(compared);
                if (order < 0) {
                    next = node->rightmost.f0;
                } else {
                    next = node->leftmost.leftmost;
                    best = node;
                }
            }
            node = next;
        } while (node != 0u);
    }
    return best;
}

// erase_entries_in_key_range(this, key): first = find_lower_bound_by_key(this, key), last = find_upper_bound_by_key(this, key); the number of steps tree_increment needs from first to reach last (0 when they are the same) is counted;
// erase_tree_range_3(this, first, last) is called with the two ends also stored in the frame. v0 = the count.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): first == last (the `beq` skips the loop, the count stays 0 from its delay slot) and a loop of more than one round (the `bne` back to the call).
GT_FUNCTION(0x08C34904u, erase_entries_in_key_range, Void, (Game &game, Ptr<Object_08C345A8> self, Ptr<Object_08C3483C_1> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08B5F174> first = find_lower_bound_by_key(game, self, pointer_cast<Object_08C34770_1>(key));
    const Ptr<Object_08B5F174> last = find_upper_bound_by_key(game, self, key);
    u32 count = 0u;
    if (first != last) {
        Ptr<Object_08B5F174> node = first;
        do {
            node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
            ++count;
        } while (node != last);
    }
    local_0 = first;
    local_4 = last;
    erase_tree_range_3(game, self, first, last);
}

GT_FUNCTION(0x08C3512Cu, func_08C3512C, Word, (Game &)) {
    return data_08C8FFB4;
}

GT_FUNCTION(0x08C35138u, func_08C35138, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C35140u, func_08C35140, Word, (Game &)) {
    return data_08C8FFB4;
}

GT_FUNCTION(0x08C3514Cu, func_08C3514C, Word, (Game &)) {
    return 72u;
}

// --- 0x08C35D44 ---
// a0 = position, a1 = limit, a2 = pivot element: walks `position` forward while its key (the word at +0x14 of the
// node the word at +4 points to) is below the pivot's, then walks `limit` backward, and swaps 0x0C-byte elements
// through the temporary at sp+4 (0x08AAE214 copies in, 0x08A5BAD8 copies the node pointer, 0x08A5B9EC destroys)
// until the two positions cross. Every node pointer is asserted non-null (0x08A5BB7C, message 0x08CB39CC).
// v0 = the position where they crossed.
GT_FUNCTION(0x08C35D44u, partition_records_by_pivot_2, Word, (Game &game, u32 forward, u32 backward, Ptr<Object_08C35D44_2> pivot)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 temp = frame.at(0x04u);
    for (;;) {
        // Forward: while this element's key is below the pivot node's.
        for (;;) {
            const Ptr<Object_08C35D44_node> node = word(game, forward + 4u);
            Ptr<Object_08C35D44_other> other = pivot->f4;
            if (node == 0u) {
                gt_core_null_object_check(game);
                other = pivot->f4;
            }
            if (other == 0u) gt_core_null_object_check(game);
            if (!(static_cast<s32>(node->f14) < static_cast<s32>(other->f14))) break;
            forward += 0xCu;
        }
        // One more look: the pivot's key below this element's skips straight to the backward walk, and otherwise
        // 0x08B35FD8 decides whether this element stays.
        const Ptr<Object_08C35D44_node_v2> node = word(game, forward + 4u);
        Ptr<Object_08C35D44_other> other = pivot->f4;
        if (node == 0u) {
            gt_core_null_object_check(game);
            other = pivot->f4;
        }
        if (other == 0u) gt_core_null_object_check(game);
        const u32 key = node->f14;
        if (!(static_cast<s32>(other->f14) < static_cast<s32>(key)) &&
            static_cast<s32>(gt_libc_strcmp(game, word(game, forward), pivot->text)) < 0) {
            forward += 0xCu;
            continue;
        }
        // Backward: while the pivot node's key is below this element's; then one look with 0x08B35FD8 deciding
        // whether to step back again.
        for (;;) {
            Ptr<Object_08C35D44_other> previous = pivot->f4;
            if (previous == 0u) {
                gt_core_null_object_check(game);
                previous = pivot->f4;
            }
            backward -= 0xCu;
            Ptr<Object_08C35D44_entry> entry = word(game, backward + 4u);
            if (entry == 0u) gt_core_null_object_check(game);
            if (static_cast<s32>(previous->f14) < static_cast<s32>(entry->rank)) continue;
            previous = pivot->f4;
            if (previous == 0u) {
                gt_core_null_object_check(game);
                previous = pivot->f4;
            }
            entry = word(game, backward + 4u);
            if (entry == 0u) gt_core_null_object_check(game);
            const u32 pivot_key = previous->f14;
            if (static_cast<s32>(entry->rank) < static_cast<s32>(pivot_key)) break;
            if (static_cast<s32>(gt_libc_strcmp(game, pivot->text, word(game, backward))) >= 0) break;
        }
        if (forward >= backward) {
            return forward;
        }
        // Swap the two 0x0C-byte elements through sp+4.
        const u32 saved_word = word(game, forward);
        func_08AAE214(game, temp, forward + 4u);
        local_0 = saved_word;
        const Ptr<u32> next = backward + 4u;
        put8(game, frame.at(0x08u), u8_at(game, forward + 8u));
        put(game, forward, word(game, backward));
        if (forward + 4u != next) gt_core_holder_reset(game, forward + 4u, word(game, backward + 4u));
        put8(game, forward + 8u, u8_at(game, backward + 8u));
        put(game, backward, local_0);
        if (next != temp) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(next), word(game, frame.at(0x04u)));
        put8(game, backward + 8u, u8_at(game, frame.at(0x08u)));
        gt_core_holder_destroy(game, temp);
        forward += 0xCu;
    }
}

// 0x08C36358: a loop over the 12-byte records from a0 to a1. Its count is (a1 - a0) / 12, taken with the asm's multiply by 0xAAAAAAAB;
// below two it returns at once with v0 = 0xAAAAAAAB and v1 = 1. Otherwise each pass moves the record at the back and the one at the
// front through frame+0x4 and frame+0x10 (func_08AAE214, gt_core_holder_reset, sift_down_heap_record, gt_core_holder_destroy), until the count is below two.
GT_FUNCTION(0x08C36358u, sort_record_heap, Void, (Game &game, Ptr<Object_08C35F34> first, Ptr<Object_08C356C8_1> last)) {
    const u32 span = last - first;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 count = static_cast<u32>(static_cast<s32>(span) >> 2) * 0xAAAAAAABu;
    if (static_cast<s32>(count) < 2) {
    } else {
        u32 back = last - 0xCu;
        u32 walk = back;
        u32 n = span - 0xCu;
        const Ptr<u32> end = address_of(first->string_holder);
        const u32 tempA = frame.at(4u);
        const u32 tempB = frame.at(0x10u);
        bool done = false;
        do {
            const u32 backWord = word(game, back);
            const Ptr<u32> walkPlus = walk + 4u;
            put(game, frame.at(0xCu), backWord);
            func_08AAE214(game, tempB, walkPlus);
            walk -= 0xCu;
            const u32 backByte = u8_at(game, back + 8u);
            const Ptr<u8> firstWord = first->f0;
            put8(game, frame.at(0x14u), backByte);
            put(game, back, firstWord);
            if (walkPlus != end) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(walkPlus), first->string_holder);
            const u32 q = static_cast<u32>(static_cast<s32>(n) >> 2) * 0xAAAAAAABu;
            const u32 firstByte = u8_at(game, first + 8u);
            const u32 cell = word(game, frame.at(0xCu));
            put8(game, back + 8u, firstByte);
            local_0 = cell;
            func_08AAE214(game, tempA, tempB);
            put8(game, frame.at(8u), u8_at(game, frame.at(0x14u)));
            sift_down_heap_record(game, first, 0u, q, address_of(local_0), q);
            gt_core_holder_destroy(game, tempA);
            done = static_cast<s32>(q) < 2;
            gt_core_holder_destroy(game, tempB);
            back -= 0xCu;
            n -= 0xCu;
        } while (!done);
    }
}

GT_FUNCTION(0x08C36B9Cu, hVoid_get_line, Word, (Game &game, Ptr<hVoid> self)) {
    return self->line;
}

GT_FUNCTION(0x08C36BA4u, hVoid_set_line, Void, (Game &game, Ptr<hVoid> self, u32 value)) {
    self->line = value;
}

GT_FUNCTION(0x08C36BACu, func_08C36BAC, Word, (Game &)) {
    return data_08C8FFB8;
}

GT_FUNCTION(0x08C36BB8u, func_08C36BB8, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C36BC0u, func_08C36BC0, Word, (Game &)) {
    return data_08C8FFB8;
}

GT_FUNCTION(0x08C36BCCu, func_08C36BCC, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C36C6Cu, hVoid_get_file, Word, (Game &game, u32 self, Ptr<Object_08C36C6C_1> object)) {
    GT_FRAME(0x10u);
    String_copy(game, self, address_of(object->string));
    return self;
}

GT_FUNCTION(0x08C36C98u, func_08C36C98, DoubleWord, (Game &game, Ptr<Object_08C36C98> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C36CE0u, hVoid_set_file, Word, (Game &game, Ptr<hVoid> self, Ptr<u32> a1)) {
    return String_assign(game, address_of(self->file_name), a1);
}

GT_FUNCTION(0x08C36FE0u, func_08C36FE0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C36FF0u, Class_08CD5648_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C3702Cu, func_08C3702C, Word, (Game &game, Ptr<Object_08C36BAC> self)) {
    self->method_table = methods_08CCE540;
    return func_08A982D4(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C3703Cu, Class_08CD5690_destroy_and_delete, Void, (Game &game, Ptr<Object_08C36BAC> self)) {
    self->method_table = methods_08CCE540;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C375E0u, func_08C375E0, Word, (Game &)) {
    return data_08C8FFFC;
}

GT_FUNCTION(0x08C375ECu, func_08C375EC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C376B8u, func_08C376B8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C376C8u, Class_08CD56D8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C377C8u, func_08C377C8, Void, (Game &game, Ptr<Object_08808D54> holder, u32 a1, Ptr<Object_08C377C8_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C90014;
    const u32 static_lo = method_08C90010[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C37704(game, holder, a1, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C37810u, func_08C37810, Word, (Game &)) {
    return data_08C90150;
}

GT_FUNCTION(0x08C3781Cu, func_08C3781C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C378E8u, func_08C378E8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C378F8u, Class_08CD5720_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

// func_XXXXXXXX (pair call A): the pair at STATIC and the pair a2 points to are copied to the stack and CALLEE gets pointers to both.
GT_FUNCTION(0x08C379F8u, func_08C379F8, Void, (Game &game, Ptr<Object_08808D54> out, u32 a1, Ptr<Object_08C379F8_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C90168;
    const u32 static_lo = method_08C90164[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    construct_record_object(game, out, a1, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C37A40u, func_08C37A40, Word, (Game &)) {
    return data_08C902E4;
}

GT_FUNCTION(0x08C37A4Cu, func_08C37A4C, Word, (Game &)) {
    return 60u;
}

GT_FUNCTION(0x08C37A54u, erase_cleared_element_range, Word, (Game &game, Ptr<Object_08C37A54> vec, Ptr<u8> first, Ptr<u8> last)) {
    const u32 bytes = (last - first) & ~3u;
    const u32 tail = vec->end - last;
    GT_FRAME(0x30u);
    (void)gt_libc_memmove(game, first, last, tail);
    (void)func_08C2BF60(game, tail + first, vec->end);
    vec->end -= bytes;
    return first;
}

GT_FUNCTION(0x08C37AD4u, write_byte_via_vtable_2, Word, (Game &game, Ptr<Object_08AB5500> self, u32 value)) {
    const Ptr<Object_08C37AD4_vtable> vtable = self->method_table;
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    put8(game, slot, value);
    return call_pointer(game, vtable->f108, {self, slot, 1u}).v0;
}

// 0x08C37BB4 (a0 = the object, a1 = ?, a2 = the low word, a3 = the high word): the eight bytes at sp hold the 64-bit pair (a3 << 32 | a2),
// least significant byte first when the object's word +0x1C is zero and most significant first when it is not; the bytes beyond 32 bits come
// from a3 alone, arithmetically shifted (the sign bits fill in), the others from a2 (a logical shift; the ORed `a3 << 1` term shifted up by the
// complement only sets bits the byte store drops). The object's virtual +0x108 is then called with (object, sp, 8).
GT_FUNCTION(0x08C37BB4u, write_int64, Word, (Game &game, Ptr<Object_08AB5520> object, u32, u32 low_word, u32 high_word)) {
    GT_FRAME(0x20u);
    const u32 reversed = object->is_reversed;
    const u32 bytes = frame.at(0u);
    const u32 doubled = high_word << 1;
    for (u32 index = 0; index < 8u; ++index) {
        const u32 bit = (reversed == 0u ? index : 7u - index) << 3;
        u32 packed = (doubled << (~bit & 31u)) | (low_word >> (bit & 31u));
        if ((bit & 0x20u) != 0u) packed = static_cast<u32>(static_cast<s32>(high_word) >> (bit & 31u));
        put8(game, bytes + index, packed);
    }
    const u32 handler = object->method_table->f108;
    return call_pointer(game, handler, {object, bytes, 0x8u}).v0;
}

GT_FUNCTION(0x08C37C38u, write_byte_via_vtable_3, Word, (Game &game, Ptr<Object_08AB5528> self, u32 value)) {
    const Ptr<Object_08C37C38_vtable> vtable = self->method_table;
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    put8(game, slot, value);
    return call_pointer(game, vtable->f108, {self, slot, 1u}).v0;
}

// 0x08C37CC0 (a0 = an object, a1 = a word, a2 unused): the word goes to a 4-byte block on the frame, most significant
// byte first when the word at +0x1C is zero and least significant first otherwise, then the object's vtable slot 0x108
// runs with (object, block, 4).
GT_FUNCTION(0x08C37CC0u, write_word_in_byte_order, Word, (Game &game, Ptr<Object_08AB5538> self, u32 value)) {
    const bool low_first = self->f1C == 0u;
    GT_FRAME(0x20u);
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 shift = (low_first ? index : 3u - index) * 8u;
        put8(game, frame.at(index), value >> shift);
    }
    return call_virtual(game, self, 0x108u, {self, frame.at(0), 4u}).v0;
}

// 0x08C37D18 (a0 = the object, a1 = ?, a2 = the low word, a3 = the high word): the eight bytes at sp hold the 64-bit pair (a3 << 32 | a2),
// least significant byte first when the object's word +0x1C is zero and most significant first when it is not; the bytes beyond 32 bits come
// from a3 alone, the others from a2 (a logical shift; the ORed `a3 << 1` term shifted up by the complement only sets bits the byte store drops).
// The object's virtual +0x108 is then called with (object, sp, 8).
GT_FUNCTION(0x08C37D18u, write_qword_in_byte_order, Word, (Game &game, Ptr<Object_08AB5540> object, u32, u32 low_word, u32 high_word)) {
    GT_FRAME(0x20u);
    const u32 reversed = object->is_reversed;
    const u32 bytes = frame.at(0u);
    const u32 doubled = high_word << 1;
    for (u32 index = 0; index < 8u; ++index) {
        const u32 bit = (reversed == 0u ? index : 7u - index) << 3;
        u32 packed = (doubled << (~bit & 31u)) | (low_word >> (bit & 31u));
        if ((bit & 0x20u) != 0u) packed = high_word >> (bit & 31u);
        put8(game, bytes + index, packed);
    }
    const u32 handler = object->method_table->f108;
    return call_pointer(game, handler, {object, bytes, 0x8u}).v0;
}

GT_FUNCTION(0x08C37D9Cu, func_08C37D9C, Word, (Game &)) {
    return data_08C902E8;
}

GT_FUNCTION(0x08C37DA8u, func_08C37DA8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C37DB0u, func_08C37DB0, Word, (Game &)) {
    return data_08C902E8;
}

GT_FUNCTION(0x08C37DBCu, func_08C37DBC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C37DC4u, func_08C37DC4, Word, (Game &)) {
    return data_08C902E8;
}

GT_FUNCTION(0x08C37DD0u, func_08C37DD0, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C37DD8u, func_08C37DD8, Word, (Game &)) {
    return data_08C902E8;
}

GT_FUNCTION(0x08C37DE4u, func_08C37DE4, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C37DECu, func_08C37DEC, Word, (Game &)) {
    return data_08C902E8;
}

GT_FUNCTION(0x08C37DF8u, func_08C37DF8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C37E00u, func_08C37E00, Word, (Game &)) {
    return data_08C902E8;
}

GT_FUNCTION(0x08C37E0Cu, func_08C37E0C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C37E14u, func_08C37E14, Word, (Game &)) {
    return data_08C902E8;
}

GT_FUNCTION(0x08C37E20u, func_08C37E20, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C37E28u, func_08C37E28, Word, (Game &)) {
    return data_08C902E8;
}

GT_FUNCTION(0x08C37E34u, func_08C37E34, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C37E3Cu, func_08C37E3C, Word, (Game &)) {
    return data_08C902E8;
}

GT_FUNCTION(0x08C37E48u, func_08C37E48, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C37E50u, func_08C37E50, Word, (Game &)) {
    return data_08C902E8;
}

GT_FUNCTION(0x08C37E5Cu, func_08C37E5C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C37E64u, func_08C37E64, Word, (Game &)) {
    return data_08C902E8;
}

GT_FUNCTION(0x08C37E70u, func_08C37E70, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C37E78u, func_08C37E78, Word, (Game &)) {
    return data_08C902E8;
}

GT_FUNCTION(0x08C37E84u, func_08C37E84, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C37F44u, func_08C37F44, DoubleWord, (Game &game, Ptr<Object_08C37F44> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

} // namespace gt::game
