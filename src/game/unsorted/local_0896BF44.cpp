// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_cell(Game &game, u32 data, u32 flag, u32 empty_cell = &g_empty_string_sentinel, u32 dispose = 0x08B8542Cu) {
      // the delay slot of the beq
    if (data - 0xCu == empty_cell) return;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
      // the delay slot of the bgtz
    if (signed_of(references) <= 0) (void)call_address(game, dispose, {data - 0xCu, flag});
}

// The tail of the "register every name of a list" constructors (a base constructor, then each node of a singly linked list that `first_function(0)` starts, next pointer at +0xC): the node's name word is copied into a string (String_from_text), copied again into the first member of a (name, node) pair at sp + 0x10 (String_copy) whose second member is the node, the pair is inserted into this object's map (find_or_insert_string_key_3), and both strings are released (the first with the flag sp + 1, the second with sp). `base` runs first with this. v0 is whatever the last operation left (the answer of the first function, 0, when the list is empty).
// Branches the routes do not take (checked against the asm by hand): an empty list (the answer of the first function is 0: only the base constructor ran).
void register_names(Game &game, u32 self, u32 base, u32 first_function) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_4, 4u);
    call_address(game, base, {self});
    u32 node = call_address(game, first_function, {0u}).v0;
    if (node == 0u) return;
    for (;;) {
        String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), word(game, node), frame.at(2u));
        String_copy(game, frame.at(0x10u), &local_4);
        put(game, frame.at(0x14u), node);
        find_or_insert_string_key_3(game, self, frame.at(0x10u));
        release_cell(game, word(game, frame.at(0x10u)), frame.at(1u));
        release_cell(game, local_4, frame.at(0u));
        node = word(game, node + 0xCu);
        if (node == 0u) break;
    }
}

// The "insert with a hint" of a sorted unique-key tree (the standard library's _Rb_tree::insert_unique(hint, value)): tree = a0 (header at +4, leftmost +0xC, rightmost +0x10, size +0x14), hint = a1 (a node, key at +0x10), value = a2 (key = its first word). The three members differ in the key comparison (`signed_keys`) and in the two callees `insert_unique` (value) -> {iterator in v0} and `insert_at` (x, y, value) -> iterator:
//  - hint == the header: an empty tree, or a key that is not above the rightmost one, goes through insert_unique; otherwise insert_at(0, rightmost);
//  - key < hint key: hint == leftmost -> insert_at(hint, hint); else with the predecessor p (get_previous_tree_node): p key < key -> (p's right child (+0xC) set ? insert_at(hint, hint) : insert_at(0, p)), otherwise insert_unique;
//  - hint key < key: hint == rightmost -> insert_at(0, hint); else with the successor s (tree_increment): key < s key -> (hint's right child set ? insert_at(s, s) : insert_at(0, hint)), otherwise insert_unique;
//  - equal keys: v0 = hint.
// v0 is the result on every path; v1 = the same iterator after insert_unique (the original copies the answer pair), the hint key on the equal-key return.
// Branches the routes do not take (checked against the asm by hand): every compared case has the hint at the header (the first arm) or a key below the hint's with a predecessor whose key is below the new key; the arms where the hint key is below the key (rightmost / successor), the equal-key return and a predecessor key not below the key (insert_unique after the predecessor) never ran.
u32 tree_insert_hint_n_u32(Game &game, u32 tree, u32 hint, u32 value, u32 insert_unique, u32 insert_at, bool signed_keys) {
    GT_FRAME(0x40u);
    const auto less = [signed_keys](u32 a, u32 b) { return signed_keys ? signed_of(a) < signed_of(b) : a < b; };
    const auto unique = [&]() {
        const u32 answer = call_address(game, insert_unique, {tree, value}).v0;
        return answer;
    };
    const auto at = [&](u32 x, u32 y) { return call_address(game, insert_at, {tree, x, y, value}).v0; };
    u32 result;
    if (tree + 4u == hint) {
        result = 0u;
        bool above_rightmost = false;
        u32 rightmost = 0u;
        if (word(game, tree + 0x14u) != 0u) {
            rightmost = word(game, tree + 0x10u);
            above_rightmost = less(word(game, rightmost + 0x10u), word(game, value));
        }
        result = above_rightmost ? at(0u, rightmost) : unique();
    } else {
        const u32 key = word(game, value);
        const u32 hint_key = word(game, hint + 0x10u);
        if (less(key, hint_key)) {
            if (hint == word(game, tree + 0xCu)) {
                result = at(hint, hint);
            } else {
                const u32 predecessor = get_previous_tree_node(game, hint);
                if (less(word(game, predecessor + 0x10u), word(game, value))) {
                    result = word(game, predecessor + 0xCu) != 0u ? at(hint, hint) : at(0u, predecessor);
                } else {
                    result = unique();
                }
            }
        } else if (less(hint_key, key)) {
            if (word(game, tree + 0x10u) == hint) {
                result = at(0u, hint);
            } else {
                const u32 successor = tree_increment(game, hint);
                if (less(word(game, value), word(game, successor + 0x10u))) {
                    result = word(game, hint + 0xCu) != 0u ? at(successor, successor) : at(0u, hint);
                } else {
                    result = unique();
                }
            }
        } else {
            result = hint;
        }
    }
    return result;
}

} // namespace

GT_FUNCTION(0x0896BF44u, func_0896BF44, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x089BCCDCu, 0x08BE8DE8u);
}

GT_FUNCTION(0x08984358u, func_08984358, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x0897D578u, 0x08BEF030u);
}

GT_FUNCTION(0x0898A958u, register_map_names_on_self, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x0896BF44u, 0x08BEFCDCu);
}

GT_FUNCTION(0x089908D8u, func_089908D8, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x089958A0u, 0x08BF087Cu);
}

GT_FUNCTION(0x089940BCu, func_089940BC, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x08A0DF1Cu, 0x08BF0960u);
}

GT_FUNCTION(0x089958A0u, register_container_name_table, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x08A02C2Cu, 0x08BF0A48u);
}

GT_FUNCTION(0x0899B04Cu, func_0899B04C, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x08A02C2Cu, 0x08BF346Cu);
}

GT_FUNCTION(0x0899E074u, func_0899E074, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x08A0DF1Cu, 0x08BF409Cu);
}

GT_FUNCTION(0x089A131Cu, register_map_names_3_table, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x089D8F3Cu, 0x08BF4688u);
}

GT_FUNCTION(0x089A1440u, register_map_names_2_table, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x089D7BE0u, 0x08BF46C8u);
}

GT_FUNCTION(0x089B4258u, func_089B4258, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x08A02C2Cu, 0x08BFD1E4u);
}

GT_FUNCTION(0x089D8F3Cu, register_named_node_names, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x08A10020u, 0x08C0457Cu);
}

GT_FUNCTION(0x089DBFC8u, func_089DBFC8, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x0896BF44u, 0x08C06438u);
}

GT_FUNCTION(0x089E2DB0u, register_global_list_node_names, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x08A093ECu, 0x08C07FE8u);
}

GT_FUNCTION(0x089EFD70u, func_089EFD70, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x089E2DB0u, 0x08C0AAA0u);
}

GT_FUNCTION(0x089F450Cu, func_089F450C, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x089E2DB0u, 0x08C0B428u);
}

GT_FUNCTION(0x089F6F74u, func_089F6F74, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x08A10020u, 0x08C0B560u);
}

GT_FUNCTION(0x089F877Cu, func_089F877C, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x089D8F3Cu, 0x08C0C30Cu);
}

GT_FUNCTION(0x089FD2C0u, func_089FD2C0, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x089BCCDCu, 0x08C0ECACu);
}

GT_FUNCTION(0x089FEAE4u, func_089FEAE4, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x08A0DF1Cu, 0x08C0EE58u);
}

GT_FUNCTION(0x08A05AB0u, func_08A05AB0, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x089D7BE0u, 0x08C109B4u);
}

GT_FUNCTION(0x08A19F68u, register_static_map_entry_names, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x0897D578u, 0x08C18E94u);
}

GT_FUNCTION(0x08B940D8u, insert_u32_with_hint, Word, (Game &game, Ptr<Object_089BA6E8_2> tree, Ptr<Object_08B5F174> hint, u32 value)) {
    return tree_insert_hint_n_u32(game, tree, hint, value, 0x08B94000u, 0x08B93F38u, true);
}

// insert_unsigned_key_with_hint: unsigned keys. insert_thread_object_entry / insert_u32_with_hint: signed keys.
GT_FUNCTION(0x08BFEBACu, insert_unsigned_key_with_hint, Word, (Game &game, Ptr<Object_089BA6E8_2> tree, Ptr<Object_08B5F174> hint, u32 value)) {
    return tree_insert_hint_n_u32(game, tree, hint, value, 0x08BFEAD4u, 0x08BFE808u, false);
}

GT_FUNCTION(0x08C1EEECu, insert_thread_object_entry, Word, (Game &game, Ptr<Object_089BA6E8_2> tree, Ptr<Object_08B5F174> hint, u32 value)) {
    return tree_insert_hint_n_u32(game, tree, hint, value, 0x08C1EE14u, 0x08C1ED4Cu, true);
}

} // namespace gt::game
