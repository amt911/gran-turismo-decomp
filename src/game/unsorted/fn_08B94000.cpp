// Functions from 08B94000 on, in address order.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// copy_construct_string(this, source, 0) (29 instructions): chars = *source (a string's characters pointer), rep = chars - 0xC. A negative length (rep[2] < 0, the string cannot be shared)
// is copied: *this = assign_string_at_offset(rep, &frame, 0); else the shared representation is referenced: unless rep is the empty one (0x08D75298) func_08B6085C(chars - 4, 1) runs and
// *this = chars. v0 = the stored word.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the negative length (the `bltz` lands on `jal assign_string_at_offset`, with a0 = rep from its
// delay slot, a1 = sp and a2 = 0 set before; the word it returns is stored) and a representation other than the empty one (the `beq` falls into `jal func_08B6085C`, a0 = chars - 4
// set before the `beq` and a1 = 1 in its delay slot; the `j` after it stores chars, loaded into v0 in its delay slot): the routes only copy the empty string.
GT_FUNCTION(0x08B9432Cu, copy_construct_string, Void, (Game &game, Ptr<Object_088B0AA0> self, Ptr<Object_088B0AA0> source)) {
    constexpr u32 kStringEmpty = data_shared_empty_cell;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08838DA8_1> chars = source->f0;
    const Ptr<Object_08B854DC> rep = chars - 0xCu;
    Ptr<Object_08838DA8_1> stored = chars;
    if (static_cast<s32>(rep->reference_count) < 0) {
        stored = assign_string_at_offset(game, rep, address_of(local_0), 0u);
    } else if (rep != kStringEmpty) {
        (void)func_08B6085C(game, chars - 4u, 1u);
    }
    self->f0 = stored;
}

// 0x08B94D30: allocates an 0x18-byte block (0x08B35DA0) and, unless the block is -0x10, stores the key of `entry` in its +0x10 and fills the
// +0x14 part through 0x08B9432C (from entry + 4). Then 0x08B5F2B8 (the insert-left flag, the block, the parent, self + 4) takes it, self's counter at
// +0x14 goes up by one, and the block is returned.
GT_FUNCTION(0x08B94D30u, func_08B94D30, Word, (Game &game, Ptr<Object_08B93AB0> self, Ptr<Object_08B5F174> child, Ptr<Object_08B5F174> parent, Ptr<Object_08B94D30_3> entry)) {
    GT_FRAME(0x20u);
    // insert_left: a child slot was given, the parent is the header, or the key is below the parent's (signed).
    const u32 insert_left = (child != 0u || parent == self + 4u || static_cast<s32>(entry->key) < static_cast<s32>(parent->entry.f0)) ? 1u : 0u;
    const Ptr<Object_08B5F174> node = static_cast<u32>(gt_libc_malloc(game, 0x18u));
    if (node + 0x10u != 0u) {
        node->entry.f0 = entry->key;
        copy_construct_string(game, node + 0x14u, address_of(entry->string));
    }
    tree_insert_and_rebalance(game, insert_left, pointer_cast<Object_08B5F2B8_1>(node), pointer_cast<Object_08B5F2B8_1>(parent), address_of(self->tree));
    const u32 count = self->tree.entry.f0 + 1u;
    self->tree.entry.f0 = count;
    return node;
}

// Ordered-map insert with a hint: (tree, hint node, pointer to the signed key), node key at +0x10. Returns the node placed
// by 0x08B94D30 or 0x08B94DF8 (search from the top), or the hint itself when its key is equal.
GT_FUNCTION(0x08B94ED0u, insert_by_key_with_hint, Word, (Game &game, Ptr<Object_08B93AB0> tree, Ptr<Object_08B5F174> hint, Ptr<s32> key)) {
    GT_FRAME(0x40u);
    // The key is read again after every neighbour call.
    const auto node_key = [&](Ptr<Object_08B5F174> node) { return signed_of(node->entry.f0); };
    const auto place = [&](Ptr<Object_08B5F174> child, Ptr<Object_08B5F174> parent) { return func_08B94D30(game, tree, child, parent, pointer_cast<Object_08B94D30_3>(key)); };
    const auto insert = [&] { return static_cast<u32>(find_or_insert_by_key(game, tree, key)); };

    if (hint == tree + 4u) {  // the hint is the header: try to append after the rightmost node
        if (tree->tree.entry.f0 != 0u) {
            const Ptr<Object_08B5F174> rightmost = tree->tree.rightmost.f0;
            if (node_key(rightmost) < *key) return place(0u, rightmost);
        }
        return insert();
    }
    const s32 new_key = *key;
    const s32 hint_key = node_key(hint);
    if (new_key < hint_key) {
        if (hint == tree->tree.leftmost.leftmost) return place(hint, hint);
        const Ptr<Object_08B5F174> previous = get_previous_tree_node(game, hint);
        if (node_key(previous) < *key) {
            if (previous->rightmost.f0 != 0u) return place(hint, hint);
            return place(0u, previous);
        }
        return insert();
    }
    if (hint_key < new_key) {
        if (tree->tree.rightmost.f0 == hint) return place(0u, hint);
        const Ptr<Object_08B5F174> next = tree_increment(game, pointer_cast<Object_08B5F100>(hint));
        if (*key < node_key(next)) {
            if (hint->rightmost.f0 != 0u) return place(next, next);
            return place(0u, hint);
        }
        return insert();
    }
    return hint;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B95080 (a0 = the owner, a1 = a node): walk the chain at node + 8. For each node: recurse into the subtree at
// node + 0xC (same owner), then release the holder node + 0x14: unless its cell (data - 0xC) is the shared empty
// 0x08D75298, 0x08B60804(data - 4, -1) drops the count and 0x08B93554(cell, sp) frees it when the count is not
// positive; finally 0x08B35254(node). A null node returns at once. v0 = the last 0x08B35254 result (or the caller's
// when the list is empty). Branches: the null node, the empty cell, the count test.
GT_FUNCTION(0x08B95080u, release_holder_tree, Void, (Game &game, u32 owner, Ptr<Object_08B95080_1> node)) {
    if (node == 0u) return;
    GT_FRAME(0x30u);
    while (node != 0u) {
        release_holder_tree(game, owner, node->child);
        const u32 holder = node->f14;
        const Ptr<Object_08B95080_1> next = node->next;
        const u32 cell = holder - 0xCu;
        if (cell != data_shared_empty_cell) {
            if (signed_of(exchange_and_add(game, holder - 4u, 0xFFFFFFFFu)) <= 0) {
                free_memory_3(game, cell);
            }
        }
        gt_libc_free(game, node);
        node = next;
    }
}

// 0x08B95120 (a0 = the owner, a1 = a tree node): releases the tree below a1 (the right child first, by recursion, then the node's two
// copy-on-write strings at +0x14 and +0x10 unless they are the shared empty rep 0x08D75298, which 0x08B93554 frees when their count
// was not positive, then the node 0x08B35254), going on with the left child (+8).
GT_FUNCTION(0x08B95120u, release_string_tree, Void, (Game &game, Ptr<Object_08B95120> owner, Ptr<Object_08B95120_1> node)) {
    constexpr u32 kEmptyRep = data_shared_empty_cell;
    GT_FRAME(0x30u);
    while (node != 0u) {
        release_string_tree(game, owner, node->right);
        const Ptr<Object_08B95120_1> left = node->left;
        u32 text = node->f14;
        u32 rep = text - 0xCu;
        if (rep != kEmptyRep) {
            if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) free_memory_3(game, rep);
        }
        text = node->f10;
        rep = text - 0xCu;
        if (rep != kEmptyRep) {
            if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) free_memory_3(game, rep);
        }
        gt_libc_free(game, node);
        node = left;
    }
}

GT_FUNCTION(0x08B95514u, func_08B95514, Word, (Game &)) {
    return text_08C9F784;
}

GT_FUNCTION(0x08B95520u, func_08B95520, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF7C0;
    return methods_08CBF7C0;
}

GT_FUNCTION(0x08B95530u, func_08B95530, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF7C0;
    operator_delete(game, self);
}

// Deleting destructor of a1 (null is ignored).
GT_FUNCTION(0x08B95540u, Class_08CBF7A8_destroy_and_free, Void, (Game &game, Ptr<Object_08B95540>, Ptr<Object_08871338> object)) {
    {
        GT_FRAME(0x10u);
        if (object == 0u) return;
        Class_08CBFA98_destroy(game, address_of(object->f28));
        Class_08CBF868_destroy(game, object + 0x14u);
        Class_08CBF9A0_destroy(game, object);
    }
    operator_delete(game, object);
}

// 0x08B95594
GT_FUNCTION(0x08B95594u, func_08B95594, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D752E0 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D752E0)) != 0u) {
        g_08D752E8 = methods_08CBF7A8;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D752E0));
    }
    return &g_08D752E8;
}

GT_FUNCTION(0x08B9560Cu, func_08B9560C, Word, (Game &game, Ptr<Object_08B95540> self)) {
    self->method_table = methods_08CBF7C0;
    return methods_08CBF7C0;
}

GT_FUNCTION(0x08B9561Cu, func_08B9561C, Void, (Game &game, Ptr<Object_08B95540> self)) {
    self->method_table = methods_08CBF7C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9562Cu, func_08B9562C, Word, (Game &)) {
    return text_08C9F78C;
}

GT_FUNCTION(0x08B95638u, func_08B95638, Void, (Game &game, Ptr<Object_0886F1B4> self)) {
    refresh_camera_matrices(game, self);
}

GT_FUNCTION(0x08B95640u, func_08B95640, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF828;
    return methods_08CBF828;
}

GT_FUNCTION(0x08B95650u, func_08B95650, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF828;
    operator_delete(game, self);
}

// 0x08B95784 (a0 = output object, begin/end = first/last, a3 = allocator): 0x08B956D8(begin, end, a3) builds the range and its
// answer is stored at *a0. v0 = that answer.
GT_FUNCTION(0x08B95784u, construct_string_from_iterators, Word, (Game &game, Ptr<Object_08B95784> self, Ptr<u8> begin, u32 end, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0880D054_2> result = make_counted_string_range(game, begin, end);
    self->f0 = result;
    return result;
}

GT_FUNCTION(0x08B957B8u, func_08B957B8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF828;
    return methods_08CBF828;
}

GT_FUNCTION(0x08B957C8u, func_08B957C8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF828;
    operator_delete(game, self);
}

// swap_string_data(p, q): swaps the words *p and *q (two string data pointers) after resetting a negative count (word +8 of data - 12) to 0 in each; v0
// = the old *p (the same as swap_strings).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a negative count in *p or in *q (reset to 0).
GT_FUNCTION(0x08B958A8u, swap_string_data, Void, (Game &game, Ptr<Object_08B958A8> p, Ptr<Object_089F09EC_1> q)) {
    const Ptr<Object_08B958A8_first_rep> first_rep = p->f0 - 12u;
    if (static_cast<s32>(first_rep->f8) < 0) first_rep->f8 = 0u;
    Ptr<Object_0880D054_2> second = q->string_data;
    const Ptr<Object_08B958A8_second_rep> second_rep = second - 12u;
    if (static_cast<s32>(second_rep->f8) < 0) {
        second_rep->f8 = 0u;
        second = q->string_data;
    }
    const Ptr<Object_0880D054_2> first = p->f0;
    p->f0 = second;
    q->string_data = first;
}

GT_FUNCTION(0x08B959D0u, func_08B959D0, Word, (Game &, Ptr<Object_0887E1B0> first)) {
    return first;
}

GT_FUNCTION(0x08B959D8u, func_08B959D8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B959E0u, func_08B959E0, Void, (Game &)) {
}

GT_FUNCTION(0x08B959E8u, func_08B959E8, Void, (Game &)) {
}

GT_FUNCTION(0x08B959F0u, func_08B959F0, Word, (Game &, Ptr<Object_0886FDB0> first)) {
    return first;
}

GT_FUNCTION(0x08B959F8u, func_08B959F8, Word, (Game &)) {
    return 6u;
}

GT_FUNCTION(0x08B95A00u, func_08B95A00, Word, (Game &, Ptr<Object_0886F824> first)) {
    return first;
}

GT_FUNCTION(0x08B95A08u, func_08B95A08, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B95A10u, func_08B95A10, Word, (Game &, Ptr<Object_0886F85C> first)) {
    return first;
}

GT_FUNCTION(0x08B95A18u, func_08B95A18, Word, (Game &)) {
    return 5u;
}

GT_FUNCTION(0x08B95A20u, func_08B95A20, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B95A28u, func_08B95A28, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B95A30u, func_08B95A30, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B95A38u, func_08B95A38, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B95A40u, func_08B95A40, Word, (Game &game, Ptr<Object_0887E1B0> self)) {
    self->f0.method_table = pointer_cast<Object_0886AAA4_table>(methods_08CBF428);
    return methods_08CBF428;
}

GT_FUNCTION(0x08B95A50u, func_08B95A50, Void, (Game &game, Ptr<Object_0887E1B0> self)) {
    self->f0.method_table = pointer_cast<Object_0886AAA4_table>(methods_08CBF428);
    operator_delete(game, self);
}

// 08B95C50: lazily built static pair of list nodes; returns the address of the second slot.
GT_FUNCTION(0x08B95C50u, build_static_list_node_pair, Word, (Game &game)) {
    GT_FRAME(0x10u);
    constexpr u32 kFirst = &g_08D75088;
    constexpr u32 kSecond = &g_static_type_info_is_ready;
    constexpr u32 kSlotA = &g_static_type_info_record;
    constexpr u32 kSlotB = &g_static_list_node_b;
    constexpr u32 kThird = &g_08D75080;
    constexpr u32 kSlotC = &g_08D75324;
    if (u8_at(game, kFirst) == 0u && static_cast<u32>(cxa_guard_acquire(game, kFirst)) != 0u) {
        if (u8_at(game, kSecond) == 0u && static_cast<u32>(cxa_guard_acquire(game, kSecond)) != 0u) {
            put(game, kSlotA + 8u, data_static_type_info_table);
            put(game, kSlotA + 4u, data_shared_type_name);
            put(game, kSlotA, 0u);
            cxa_guard_release(game, kSecond);
        }
        put(game, kSlotB, kSlotA);
        cxa_guard_release(game, kFirst);
    }
    if (u8_at(game, kThird) == 0u && static_cast<u32>(cxa_guard_acquire(game, kThird)) != 0u) {
        put(game, kSlotC + 4u, kSlotB);
        put(game, kSlotC + 8u, data_08CBF930);
        put(game, kSlotC, 0u);
        cxa_guard_release(game, kThird);
    }
    return kSlotC;
}

GT_FUNCTION(0x08B95EB4u, func_08B95EB4, Word, (Game &game)) {
    return initialise_shared_type_info(game);
}

// Builds two type-information style static objects once, the first one's base before it.
GT_FUNCTION(0x08B95EBCu, func_08B95EBC, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_guard_13_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_13_is_ready))) != 0u) {
        if (g_static_type_info_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_static_type_info_is_ready))) != 0u) {
            g_08D752B0 = data_static_type_info_table;
            g_08D752AC = data_shared_type_name;
            g_static_type_info_record->f0 = 0u;
            cxa_guard_release(game, &g_static_type_info_is_ready);
        }
        g_static_list_node_value = &g_static_type_info_record;
        cxa_guard_release(game, &g_guard_13_is_ready);
    }
    if (g_guard_12_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_12_is_ready))) != 0u) {
        g_08D75354 = data_08CBF938;
        g_08D75350 = &g_static_list_node_value;
        g_08D7534C = 0u;
        cxa_guard_release(game, &g_guard_12_is_ready);
    }
    return &g_08D7534C;
}

GT_FUNCTION(0x08B960ACu, func_08B960AC, Word, (Game &game)) {
    return func_08B95FB4(game);
}

// Builds two type-information style static objects once, the first one's base before it.
GT_FUNCTION(0x08B960B4u, func_08B960B4, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75098->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75098))) != 0u) {
        if (g_static_type_info_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_static_type_info_is_ready))) != 0u) {
            g_08D752B0 = data_static_type_info_table;
            g_08D752AC = data_shared_type_name;
            g_static_type_info_record->f0 = 0u;
            cxa_guard_release(game, &g_static_type_info_is_ready);
        }
        g_static_chain_node = &g_static_type_info_record;
        cxa_guard_release(game, &g_08D75098);
    }
    if (g_08D75090->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75090))) != 0u) {
        g_static_chain_family = data_static_chain_family;
        g_static_chain_node_link = &g_static_chain_node;
        g_static_chain_zero_node = 0u;
        cxa_guard_release(game, &g_08D75090);
    }
    return &g_static_chain_zero_node;
}

GT_FUNCTION(0x08B961ACu, func_08B961AC, Word, (Game &game)) {
    return func_08B960B4(game);
}

// Builds two type-information style static objects once, the first one's base before it.
GT_FUNCTION(0x08B961B4u, func_08B961B4, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D750C8->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D750C8))) != 0u) {
        if (g_static_type_info_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_static_type_info_is_ready))) != 0u) {
            g_08D752B0 = data_static_type_info_table;
            g_08D752AC = data_shared_type_name;
            g_static_type_info_record->f0 = 0u;
            cxa_guard_release(game, &g_static_type_info_is_ready);
        }
        g_08D7531C = &g_static_type_info_record;
        cxa_guard_release(game, &g_08D750C8);
    }
    if (g_08D750C0->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D750C0))) != 0u) {
        g_static_family_table = data_static_family_table;
        g_08D75314 = &g_08D7531C;
        g_08D75310 = 0u;
        cxa_guard_release(game, &g_08D750C0);
    }
    return &g_08D75310;
}

GT_FUNCTION(0x08B962ACu, func_08B962AC, Word, (Game &game)) {
    return func_08B961B4(game);
}

// Builds two type-information style static objects once, the first one's base before it.
GT_FUNCTION(0x08B962B4u, func_08B962B4, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75088->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75088))) != 0u) {
        if (g_static_type_info_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_static_type_info_is_ready))) != 0u) {
            g_08D752B0 = data_static_type_info_table;
            g_08D752AC = data_shared_type_name;
            g_static_type_info_record->f0 = 0u;
            cxa_guard_release(game, &g_static_type_info_is_ready);
        }
        g_static_list_node_b = &g_static_type_info_record;
        cxa_guard_release(game, &g_08D75088);
    }
    if (g_08D75080->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75080))) != 0u) {
        g_static_list_data = data_08CBF930;
        g_static_list_node_b_link = &g_static_list_node_b;
        g_08D75324 = 0u;
        cxa_guard_release(game, &g_08D75080);
    }
    return &g_08D75324;
}

GT_FUNCTION(0x08B963ACu, func_08B963AC, Word, (Game &game)) {
    return func_08B962B4(game);
}

// Builds two type-information style static objects once, the first one's base before it.
GT_FUNCTION(0x08B963B4u, func_08B963B4, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_guard_13_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_13_is_ready))) != 0u) {
        if (g_static_type_info_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_static_type_info_is_ready))) != 0u) {
            g_08D752B0 = data_static_type_info_table;
            g_08D752AC = data_shared_type_name;
            g_static_type_info_record->f0 = 0u;
            cxa_guard_release(game, &g_static_type_info_is_ready);
        }
        g_static_list_node_value = &g_static_type_info_record;
        cxa_guard_release(game, &g_guard_13_is_ready);
    }
    if (g_guard_12_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_12_is_ready))) != 0u) {
        g_08D75354 = data_08CBF938;
        g_08D75350 = &g_static_list_node_value;
        g_08D7534C = 0u;
        cxa_guard_release(game, &g_guard_12_is_ready);
    }
    return &g_08D7534C;
}

GT_FUNCTION(0x08B964ACu, func_08B964AC, Word, (Game &game)) {
    return func_08B963B4(game);
}

GT_FUNCTION(0x08B964B4u, func_08B964B4, Word, (Game &, Ptr<Object_08870210> first)) {
    return first;
}

GT_FUNCTION(0x08B964BCu, func_08B964BC, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B964C4u, func_08B964C4, Word, (Game &game, Ptr<Object_088705D4> self, Ptr<Object_088705D4_1> object)) {
    return update_pending_values_and_rotation(game, self, object);
}

GT_FUNCTION(0x08B964CCu, func_08B964CC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF988;
    return methods_08CBF988;
}

GT_FUNCTION(0x08B964DCu, func_08B964DC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF988;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B96564u, func_08B96564, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF988;
    return methods_08CBF988;
}

GT_FUNCTION(0x08B96574u, func_08B96574, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF988;
    operator_delete(game, self);
}

// Destructor of an object with three strings at +0x98 and one at +0x88; a1 is the object.
GT_FUNCTION(0x08B96584u, Class_08CBF970_destroy, Void, (Game &game, Ptr<u32>, Ptr<Object_08B96584_1> self)) {
    GT_FRAME(0x30u);
    if (self == 0u) return;
    const u32 first = self + 0x98u;
    u32 element = self + 0xBCu;
    if (first != 0u && first != element) {
        element -= 0xCu;
        bool more = true;
        do {
            const u32 text = Ptr<Object_08B96584_element>(element)->f8;
            const u32 header = text - 0xCu;
            if (header != data_shared_empty_cell) {
                const u32 references = exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu);
                if (static_cast<s32>(references) <= 0) free_memory_3(game, header);
            }
            more = first != element;
            element -= 0xCu;
        } while (more);
    }
    const u32 name = self->name;
    const u32 nameHeader = name - 0xCu;
    if (nameHeader != data_shared_empty_cell) {
        const u32 references = exchange_and_add(game, name - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) free_memory_3(game, nameHeader);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B96750u, func_08B96750, Word, (Game &game)) {
    return func_08B96658(game);
}

GT_FUNCTION(0x08B96758u, func_08B96758, Word, (Game &, Ptr<Object_08871338> first)) {
    return first;
}

GT_FUNCTION(0x08B96760u, func_08B96760, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B96768u, func_08B96768, Word, (Game &)) {
    return &g_08D75378;
}

GT_FUNCTION(0x08B96774u, func_08B96774, Void, (Game &game, Ptr<Object_08871A7C> self, u32 clock)) {
    update_camera_rig(game, self, clock);
}

GT_FUNCTION(0x08B9677Cu, func_08B9677C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF9E0;
    return methods_08CBF9E0;
}

GT_FUNCTION(0x08B9678Cu, func_08B9678C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF9E0;
    operator_delete(game, self);
}

// Releases the object held by *a1 through its virtual destructor and frees the holder.
GT_FUNCTION(0x08B9679Cu, Class_08CBF9C8_destroy_holder_and_object, Void, (Game &game, Ptr<u32>, Ptr<Object_08B9679C_1> holder)) {
    {
        GT_FRAME(0x10u);
        if (holder == 0u) return;
        const Ptr<Object_08B9679C_object> object = holder->f0;
        if (object != 0u) {
            const Ptr<Object_08B9679C_table> table = object->f0;
            const u32 target = table->target;
            call_address(game, target, {object});
            holder->f0 = 0u;
        }
    }
    operator_delete(game, holder);
}

// 0x08B967F4
GT_FUNCTION(0x08B967F4u, func_08B967F4, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_shared_object_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_shared_object_is_ready)) != 0u) {
        g_shared_object_methods = methods_08CBF9C8;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_shared_object_is_ready));
    }
    return &g_shared_object_methods;
}

GT_FUNCTION(0x08B9686Cu, func_08B9686C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF9E0;
    return methods_08CBF9E0;
}

GT_FUNCTION(0x08B9687Cu, func_08B9687C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF9E0;
    operator_delete(game, self);
}

// 0x08B96974 (a0 = vector of strings (begin, end, capacity-end words), a1 = position, a2 = pointer to the value): the single-element insert.
// With room left the last element is constructed one slot further (0x08B9432C(end, end - 4)), the value is copied to a frame
// string, the elements after the position are shifted back one by one (0x08B957D8(dest, source)), the value is assigned to the position
// and the frame string released (0x08B60804 / 0x08B93554 unless it is the shared empty string 0x08D75298). Without room a new block of
// twice the size (0x08B35DA0; a size of 0x3FFFFFFF reports 0x08B5ADDC) receives the elements before the position (0x08B96910), the value
// (0x08B9432C) and the elements after it, the old range is destroyed (0x08B9688C) and freed (0x08B35254).
// v0 = 0x08D75298 / the last call's result in the first case, new begin + new byte size in the second.
GT_FUNCTION(0x08B96974u, insert_string_element, Void, (Game &game, Ptr<Object_08871614_1> self, Ptr<Object_088B0AA0> position, Ptr<Object_088B0AA0> value)) {
    constexpr u32 kEmptyString = data_shared_empty_cell;
    GT_FRAME(0x30u);
    u32 end = self->end;
    if (end != self->capacity) {
        if (end != 0u) {
            copy_construct_string(game, end, end - 4u);
            end = self->end;
        }
        end += 4u;
        const u32 temporary = frame.at(4u);
        self->end = end;
        copy_construct_string(game, temporary, value);
        const Ptr<Object_088B0AA0> new_end = self->end;
        const s32 shifts = static_cast<s32>((new_end - 8u - position)) >> 2;
        if (shifts > 0) {
            u32 destination = new_end - 4u;
            u32 source = new_end - 8u;
            for (s32 done = 0; done != shifts; ++done) {
                destination -= 4u;
                source -= 4u;
                assign_shared_string(game, destination, source);
            }
        }
        assign_shared_string(game, position, temporary);
        const u32 text = word(game, temporary);
        if (text - 0xCu != kEmptyString) {
            const s32 count = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
            if (count <= 0) free_memory_3(game, text - 0xCu);
        }
        return;
    }
    Ptr<Object_088B0AA0> begin = self->begin;
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (size == 0x3FFFFFFFu) throw_length_error(game, text_08C9F840);
    u32 capacity = 1u;
    u32 bytes;
    Ptr<Object_088B0AA0> block = 0u;
    bool allocate = true;
    if (size != 0u) {
        capacity = size << 1;
        if (capacity < size) {
            bytes = 0xFFFFFFFCu;
        } else {
            bytes = capacity << 2;
            allocate = capacity != 0u;
        }
    } else {
        bytes = capacity << 2;
    }
    if (allocate) {
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
        begin = self->begin;
    }
    const Ptr<Object_088B0AA0> head = copy_four_byte_string_range(game, begin, position, block);
    if (head != 0u) copy_construct_string(game, head, value);
    const Ptr<Object_088B0AA0> tail = copy_four_byte_string_range(game, position, self->end, head + 4u);
    release_string_range(game, pointer_cast<u32>(self->begin), self->end);
    const Ptr<Object_088B0AA0> old = self->begin;
    if (old != 0u) gt_libc_free(game, old);
    self->capacity = block + bytes;
    self->end = tail;
    self->begin = block;
}

GT_FUNCTION(0x08B96E34u, func_08B96E34, Word, (Game &game)) {
    return func_08B96D3C(game);
}

GT_FUNCTION(0x08B96E3Cu, func_08B96E3C, Word, (Game &, Ptr<Object_08872150> first)) {
    return first;
}

GT_FUNCTION(0x08B96E44u, func_08B96E44, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B96E4Cu, Class_08CBFA00_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    Class_08CBFA00_destroy_and_free(game, self + 0xFFFFFFF4u);
}

GT_FUNCTION(0x08B96E54u, func_08B96E54, Void, (Game &game, Ptr<Object_08872E18> self, u32 source)) {
    update_member_look_at_view(game, self, source);
}

GT_FUNCTION(0x08B96E5Cu, func_08B96E5C, Void, (Game &game, Ptr<Object_08872470> self)) {
    func_08872470(game, self);
}

GT_FUNCTION(0x08B96E64u, func_08B96E64, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFA78;
    return methods_08CBFA78;
}

GT_FUNCTION(0x08B96E74u, func_08B96E74, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFA78;
    operator_delete(game, self);
}

// Passes on with the second argument moved back 12 bytes.
GT_FUNCTION(0x08B96E84u, func_08B96E84, Word, (Game &game, u32 out, u32 interior_pointer)) {
    const Ptr<Object_0886F0E0> base_object = interior_pointer - 0xCu;
    return Class_08CBFA00_build_view_matrix(game, out, base_object);
}

// Function-local static: cleared on first use.
GT_FUNCTION(0x08B96E8Cu, get_zeroed_static_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_zeroed_static_triple_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_zeroed_static_triple_is_ready))) != 0u) {
        g_static_triple_field_b = 0u;
        g_static_triple_field_a = 0u;
        g_08D753A0 = 0u;
        cxa_guard_release(game, &g_zeroed_static_triple_is_ready);
    }
    return &g_08D753A0;
}

// 0x08B96EF0
GT_FUNCTION(0x08B96EF0u, func_08B96EF0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_table_flag_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_table_flag_is_ready)) != 0u) {
        g_shared_methods_table = methods_08CBFA60;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_table_flag_is_ready));
    }
    return &g_shared_methods_table;
}

// func_08B96E84 with other constants:
GT_FUNCTION(0x08B96F68u, func_08B96F68, Word, (Game &game, u32 output, u32 interior_pointer)) {
    const Ptr<Object_08872940_1> base_object = interior_pointer - 0xCu;
    return Class_08CBFA00_get_target_position(game, output, base_object);
}

GT_FUNCTION(0x08B96F70u, func_08B96F70, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFA78;
    return methods_08CBFA78;
}

GT_FUNCTION(0x08B96F80u, func_08B96F80, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFA78;
    operator_delete(game, self);
}

// Releases an object's two children and three strings, then frees it.
GT_FUNCTION(0x08B96F90u, Class_08CBFA60_destroy_children_and_free, Void, (Game &game, Ptr<u32>, Ptr<Object_08B96F90_1> self)) {
    if (self == 0u) return;
    GT_FRAME(0x20u);
    u32 child = self->child;
    if (child != 0u) {
        const Ptr<Object_08B96F90_table> table = Ptr<Object_08B96F90_child>(child)->f0;
        call_pointer(game, table->f2C, {child});
        self->child = 0u;
    }
    child = self->second_child;
    if (child != 0u) {
        const Ptr<Object_08B96F90_table_v2> table = Ptr<Object_08B96F90_child_v2>(child)->f0;
        call_pointer(game, table->f2C, {child});
        self->second_child = 0u;
    }
    u32 text = self->f10C;
    if (text - 0xCu != data_shared_empty_cell) {
        const u32 header = text - 0xCu;
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            free_memory_3(game, header);
    }
    text = self->f108;
    if (text - 0xCu != data_shared_empty_cell) {
        const u32 header = text - 0xCu;
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            free_memory_3(game, header);
    }
    text = self->f104;
    if (text - 0xCu != data_shared_empty_cell) {
        const u32 header = text - 0xCu;
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            free_memory_3(game, header);
    }
    release_holder_via_vtable(game, address_of(self->f8));
    operator_delete(game, self);
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08B970A4: the run-once initialiser for four guard-guarded global blocks; each block is registered
// (0x08B6441C/0x08B64494) and wired together, and v0 answers the last block's address.
GT_FUNCTION(0x08B970A4u, func_08B970A4, Word, (Game &game)) {
    GT_FRAME(0x20u);
    constexpr u32 kA = &g_08D750A8;
    constexpr u32 kF0 = &g_static_type_info_is_ready;
    constexpr u32 k008 = &g_zeroed_static_triple_is_ready;
    constexpr u32 k0A0 = &g_08D750A0;
    constexpr u32 k2A8 = &g_static_type_info_record;
    constexpr u32 k3A0 = &g_08D753A0;
    constexpr u32 k3B0 = &g_08D753B0;
    constexpr u32 k3BC = &g_08D753BC;

    if (s8_at(game, kA) == 0 && static_cast<u32>(cxa_guard_acquire(game, kA)) != 0u) {
        if (s8_at(game, kF0) == 0 && static_cast<u32>(cxa_guard_acquire(game, kF0)) != 0u) {
            put(game, k2A8 + 8u, data_static_type_info_table);
            put(game, k2A8 + 4u, data_shared_type_name);
            put(game, k2A8, 0u);
            cxa_guard_release(game, kF0);
        }
        put(game, k3BC, k2A8);
        if (s8_at(game, k008) == 0 && static_cast<u32>(cxa_guard_acquire(game, k008)) != 0u) {
            put(game, k3A0 + 8u, 0u);
            put(game, k3A0 + 4u, 0u);
            put(game, k3A0, 0u);
            cxa_guard_release(game, k008);
        }
        put(game, k3BC + 4u, k3A0);
        cxa_guard_release(game, kA);
    }
    if (s8_at(game, k0A0) == 0 && static_cast<u32>(cxa_guard_acquire(game, k0A0)) != 0u) {
        put(game, k3B0 + 8u, data_08CBFA88);
        put(game, k3B0 + 4u, k3BC);
        put(game, k3B0, 0u);
        cxa_guard_release(game, k0A0);
    }
    return &g_08D753B0;
}

GT_FUNCTION(0x08B971ECu, Class_08CBFA00_destroy_from_part, Word, (Game &game, u32 self)) {
    return Class_08CBFA00_destroy(game, self + 0xFFFFFFF4u);
}

// func_08B970A4 with other constants:
GT_FUNCTION(0x08B971F4u, func_08B971F4, Word, (Game &game)) {
    GT_FRAME(0x20u);
    constexpr u32 kA = &g_08D750A8;
    constexpr u32 kF0 = &g_static_type_info_is_ready;
    constexpr u32 k008 = &g_zeroed_static_triple_is_ready;
    constexpr u32 k0A0 = &g_08D750A0;
    constexpr u32 k2A8 = &g_static_type_info_record;
    constexpr u32 k3A0 = &g_08D753A0;
    constexpr u32 k3B0 = &g_08D753B0;
    constexpr u32 k3BC = &g_08D753BC;

    if (s8_at(game, kA) == 0 && static_cast<u32>(cxa_guard_acquire(game, kA)) != 0u) {
        if (s8_at(game, kF0) == 0 && static_cast<u32>(cxa_guard_acquire(game, kF0)) != 0u) {
            put(game, k2A8 + 8u, data_static_type_info_table);
            put(game, k2A8 + 4u, data_shared_type_name);
            put(game, k2A8, 0u);
            cxa_guard_release(game, kF0);
        }
        put(game, k3BC, k2A8);
        if (s8_at(game, k008) == 0 && static_cast<u32>(cxa_guard_acquire(game, k008)) != 0u) {
            put(game, k3A0 + 8u, 0u);
            put(game, k3A0 + 4u, 0u);
            put(game, k3A0, 0u);
            cxa_guard_release(game, k008);
        }
        put(game, k3BC + 4u, k3A0);
        cxa_guard_release(game, kA);
    }
    if (s8_at(game, k0A0) == 0 && static_cast<u32>(cxa_guard_acquire(game, k0A0)) != 0u) {
        put(game, k3B0 + 8u, data_08CBFA88);
        put(game, k3B0 + 4u, k3BC);
        put(game, k3B0, 0u);
        cxa_guard_release(game, k0A0);
    }
    return &g_08D753B0;
}

GT_FUNCTION(0x08B9733Cu, func_08B9733C, Word, (Game &game)) {
    return func_08B971F4(game);
}

GT_FUNCTION(0x08B97344u, Class_08CBFB70_destroy, Word, (Game &game, Ptr<Object_08B97344> self)) {
    self->method_table = methods_08CBFB70;
    return methods_08CBFB70;
}

GT_FUNCTION(0x08B97354u, Class_08CBFB70_destroy_and_free, Void, (Game &game, Ptr<Object_08B97344> self)) {
    self->method_table = methods_08CBFB70;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B97364u, func_08B97364, Word, (Game &, Ptr<Object_088738E8> first)) {
    return first;
}

GT_FUNCTION(0x08B9736Cu, func_08B9736C, Word, (Game &)) {
    return 6u;
}

GT_FUNCTION(0x08B97374u, func_08B97374, Word, (Game &)) {
    return 128u;
}

GT_FUNCTION(0x08B9737Cu, Class_08CBFC10_get_size_past_128, Word, (Game &game, Ptr<Object_08B97374> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B97374> self = value;
        const u32 size = call_pointer(game, self->method_table->f20, {self}).v0;
        u32 result = 0u;
        if (size >= 0x81u) result = call_pointer(game, self->method_table->f20, {self}).v0 - 0x80u;
        return result;
    }
}

GT_FUNCTION(0x08B973D0u, func_08B973D0, Word, (Game &)) {
    return 64u;
}

GT_FUNCTION(0x08B973D8u, func_08B973D8, Word, (Game &, Ptr<Object_08B973D0> self)) {
    return self + 40u;
}

GT_FUNCTION(0x08B97408u, Class_08CBFAF0_get_value_past_cached, Word, (Game &game, Ptr<Object_08B973D0> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B973D0> self = value;
        u32 result = 0u;
        const u32 answer = self->cached_value;
        if (answer != 0u) {
            const u32 reported = call_pointer(game, self->method_table->cached_method, {self}).v0;
            result = reported - self->cached_value;
        }
        return result;
    }
}

GT_FUNCTION(0x08B97450u, func_08B97450, Word, (Game &game, Ptr<Object_088738FC> self)) {
    return update_sprite_slices(game, self);
}

GT_FUNCTION(0x08B97458u, func_08B97458, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFAD8;
    return methods_08CBFAD8;
}

GT_FUNCTION(0x08B97468u, func_08B97468, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFAD8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B97478u, func_08B97478, Word, (Game &game, Ptr<Object_08B97478> self)) {
    return self->f8;
}

GT_FUNCTION(0x08B97480u, func_08B97480, Word, (Game &game, Ptr<Object_08B97480> self)) {
    return self->f24;
}

// Entry index of the array at +0xC.
GT_FUNCTION(0x08B97488u, func_08B97488, Word, (Game &game, Ptr<Object_08B97488> self, u32 index)) {
    return self->fC[index];
}

GT_FUNCTION(0x08B97498u, func_08B97498, Word, (Game &game, Ptr<Object_08B97498> self)) {
    return self->f4;
}

GT_FUNCTION(0x08B974A0u, func_08B974A0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B974A8u, func_08B974A8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B974B0u, func_08B974B0, Word, (Game &game, Ptr<Object_08B974A0> self)) {
    const Ptr<Object_08B974B0_vtable> vtable = self->method_table;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08B974C4u, func_08B974C4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B974CCu, func_08B974CC, Word, (Game &game, Ptr<Object_08B974CC> self)) {
    return self->f8;
}

GT_FUNCTION(0x08B974D4u, func_08B974D4, Word, (Game &game, Ptr<Object_08B974D4> self)) {
    return self->f24;
}

GT_FUNCTION(0x08B974DCu, func_08B974DC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B974E4u, func_08B974E4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B974ECu, func_08B974EC, Word, (Game &game, Ptr<Object_08B974EC> self)) {
    return self->f4;
}

GT_FUNCTION(0x08B974F4u, func_08B974F4, Word, (Game &game, Ptr<Object_08B974F4> self)) {
    const Ptr<Object_08B974F4_vtable> vtable = self->f0;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08B97508u, func_08B97508, Word, (Game &)) {
    return 0u;
}

// Writes value into the object of the other slot (by the byte at +0x25).
GT_FUNCTION(0x08B97510u, set_inactive_slot_word, Word, (Game &game, Ptr<Object_08B97510> self, u32 value)) {
    const u32 current = self->current_slot;
    const Ptr<Object_08B97510_result> object = self->slots[1u - current].f0;
    if (object != 0u) object->f4 = value;
    return object;
}

// Word +4 of the buffer that is not current (index byte at +0x25); 0 for none.
GT_FUNCTION(0x08B97538u, get_inactive_slot_word, Word, (Game &game, Ptr<Object_08B97538> self)) {
    const u32 current = self->current_slot;
    const Ptr<Object_08B97538_buffer> buffer = self->slots[1u - current].f0;
    u32 value = 0u;
    if (buffer != 0u) value = buffer->f4;
    return value;
}

// set_inactive_slot_word with other constants:
GT_FUNCTION(0x08B97564u, set_inactive_slot_word_2, Word, (Game &game, Ptr<Object_08B97564> self, u32 value)) {
    const u32 current = self->current_slot;
    const Ptr<Object_08B97564_result> object = self->slots[1u - current].f0;
    if (object != 0u) object->f4 = value;
    return object;
}

// get_inactive_slot_word with other constants:
GT_FUNCTION(0x08B9758Cu, get_inactive_slot_word_2, Word, (Game &game, Ptr<Object_08B9758C> self)) {
    const u32 current = self->current_slot;
    const Ptr<Object_08B9758C_buffer> buffer = self->slots[1u - current].f0;
    u32 value = 0u;
    if (buffer != 0u) value = buffer->f4;
    return value;
}

GT_FUNCTION(0x08B97610u, Class_08CBFCA8_swap_dxt1_block_words, Word, (Game &game, Ptr<Object_08B97610> self)) {
    // Swaps the word pairs of a "DXT1" texture (header starts D...DXT1) once, marking it 'd'; sets the done flag.
    const Ptr<Object_08B97610_header> header = self->header;
    const auto letter = [&](u32 offset) { return s32(header->letters[offset]); };
    if (header != 0u && letter(0u) == 0x44 && letter(0x54u) == 0x44 && letter(0x55u) == 0x58 && letter(0x56u) == 0x54 &&
        letter(0x57u) == 0x31) {
        const u32 height = header->height;
        const u32 width = header->fC;
        header->letters[0u] = 0x64u;
        s32 area = static_cast<s32>(width * height);
        if (area < 0) area = static_cast<s32>(static_cast<u32>(area) + 0xFu);
        const s32 blocks = area >> 4;
        Ptr<Object_08B97610_data> data = self->f10;
        for (s32 block = 0; block < blocks; ++block) {
            const u32 low = data->low;
            const u32 high = data->f4;
            data->f4 = low;
            data->low = high;
            ++data;
        }
    }
    self->f2C = 1u;
    return 1u;
}

// 0x08B976C4
GT_FUNCTION(0x08B976C4u, func_08B976C4, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_guarded_object_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_guarded_object_is_ready)) != 0u) {
        g_guarded_object_methods = methods_08CBFAC0;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_guarded_object_is_ready));
    }
    return &g_guarded_object_methods;
}

// func_08B97488 with other constants:
GT_FUNCTION(0x08B9773Cu, func_08B9773C, Word, (Game &game, Ptr<Object_08B9773C> self, u32 index)) {
    return self->fC[index];
}

GT_FUNCTION(0x08B9774Cu, Class_08CBFCC0_call_child_virtual, Word, (Game &game, Ptr<Object_08B9774C> self)) {
    const Ptr<Object_08B97610> object = self->child;
    if (object == 0u) return object;
    low_word_before(game, object->method_table);
    const Ptr<Object_08B9774C_answer> answer = object->method_table;
    const u32 method_address = answer->method_address;
    low_word_before(game, answer);
    return call_address(game, method_address, {object}).v0;
}

GT_FUNCTION(0x08B97770u, Class_08CBFBF8_call_child_virtual, Word, (Game &game, Ptr<Object_08B97770> self)) {
    const Ptr<Object_088B0418> object = self->child;
    if (object == 0u) return object;
    low_word_before(game, object->method_table);
    const Ptr<Object_08B97770_answer> answer = object->method_table;
    const u32 method_address = answer->method_address;
    low_word_before(game, answer);
    return call_address(game, method_address, {object}).v0;
}

GT_FUNCTION(0x08B97794u, Class_08CBFBE0_call_child_virtual, Word, (Game &game, Ptr<Object_08B97794> self)) {
    const Ptr<Object_08B975B8> object = self->child;
    if (object == 0u) return object;
    low_word_before(game, object->method_table);
    const Ptr<Object_08B97794_answer> answer = object->method_table;
    const u32 method_address = answer->method_address;
    low_word_before(game, answer);
    return call_address(game, method_address, {object}).v0;
}

// Class_08CC5648_call_child_virtual with other constants:
GT_FUNCTION(0x08B977B8u, Class_08CBFC90_call_child_virtual, Word, (Game &game, Ptr<Object_08B977B8> self)) {
    const Ptr<Object_08B97374> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08B977B8_table> table = child->method_table;
        const u32 method = table->method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08B977DCu, Class_08CBFBB0_call_child_virtual, Word, (Game &game, Ptr<Object_08B977DC> self)) {
    const Ptr<Object_08B973D0> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08B973E0_table> table = child->method_table;
        const u32 method = table->virtual_method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08B97800u, func_08B97800, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFAD8;
    return methods_08CBFAD8;
}

GT_FUNCTION(0x08B97810u, func_08B97810, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFAD8;
    operator_delete(game, self);
}

// 0x08B97820: a0 = owner, a1 = slot, a2 = value: stores value at *slot, bumps the owner's count at +8, drops the old
// slot entry's count (calling its virtual +0xC when it reaches zero) and points the slot at the owner.
GT_FUNCTION(0x08B97820u, replace_refcounted_slot, Void, (Game &game, Ptr<Object_08B97820> holder, Ptr<Object_08B97820_1> slot, Ptr<Object_088B0418> value)) {
    GT_FRAME(0x10u);
    if (slot == 0u) return;
    slot->f0 = value;
    const Ptr<Object_08B97820_old> owner = holder->owner;
    const Ptr<Object_08B97820_next> next = address_of(slot->f4);
    if (owner != 0u) {
        owner->reference_count += 1u;
          // the `sc` result
    }
    const Ptr<Object_08B97820_old> old = next->old;
    if (old != 0u) {
        const u32 count = old->reference_count;
        old->reference_count = count - 1u;
        if (count == 1u) {
            const Ptr<Object_08B97820_vtable> vtable = old->method_table;
            call_pointer(game, vtable->method, {old, count});
        }
    }
    next->old = owner;
}

// Class_08CBFAC0_delete_shared_pointer_pair / Class_08CBFE28_delete_object(this, object): nothing when object is null; else release_two_shared_pointers / destroy_holder_and_records(object), then operator delete (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null object (returns with v0 untouched).
GT_FUNCTION(0x08B978ACu, Class_08CBFAC0_delete_shared_pointer_pair, Void, (Game &game, Ptr<u32>, Ptr<Object_08873EA0> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        release_two_shared_pointers(game, object);
    }
    operator_delete(game, object);
}

} // namespace gt::game
