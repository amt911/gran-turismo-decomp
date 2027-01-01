// Structured rewrites of functions from 089BA6B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Links `node` (a1) into the list headed by object+0x44 (a0): node->next = old head, old head->prev = node when non-null,
// head = node. v0 = the old head.
GT_FUNCTION(0x089BA6B0u, push_node_to_front, Word, (Game &game, Ptr<Object_08808D54> object, Ptr<Object_089B8804> node)) {
    const Ptr<Object_089B8804> head = object->tree_root;
    node->next_node = head;
    if (head != 0u) head->prev_node = node;
    object->tree_root = node;
    return head;
}

// Tail call 0x089BA75C(1, 0xFFFF).
GT_FUNCTION(0x089BA91Cu, mNode_enlist_at_start, Word, (Game &game)) {
    return mNode_enlist_class(game, 0x1u, 0xFFFFu);
}

// Whether object (a0) +0x58 differs from the word at 0x08CF6FDC.
GT_FUNCTION(0x089BAF28u, mNode_has_alias_name, Word, (Game &game, Ptr<Object_08808D54> object)) {
    const u32 stored = g_empty_symbol;
    const Ptr<Object_089BAF28_field> field = object->alias_name;
    return (field ^ stored) != 0u ? 1u : 0u;
}

// Maintains a map (a2) of nodes keyed by the text the model at self+0x3C names (a0 self, a1 context, a2 map, a3 list):
// with the list empty it inserts or replaces the model's entry; otherwise it compares the head's text against the literal
// and, when equal, calls the model's virtual +0x100 and appends a new node to the list.
GT_FUNCTION(0x089BC7E4u, mNode_dispatch_head_node_insert, Void, (Game &game, Ptr<Object_08808D54> self, u32 context, Ptr<Object_089BA6E8_2> map, Ptr<Object_089BC7E4_3> list)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    hModule_dispatch_head_node_insert(game, self, context, map, pointer_cast<Object_08A76E94_3>(list));
    const Ptr<Object_089BC7E4_first> first = list->f0;
    if (first == list) {
        Ptr<Object_089BC7E4_model> model = self->model;
        if (model == 0u) return;
        if (model->f4 == 0u) return;
        GT_LOCAL(u32, key, 0x20u);
        Symbol_copy(game, &key, &g_mnode_key);
        const Ptr<Object_089BC7E4_entry> found = find_symbol_table_lower_bound(game, map, &key);
        Ptr<Object_089BC7E4_entry> entry = found;
        bool insert = found == map + 4u;
        if (!insert) insert = key < found->key;
        if (insert) {
            GT_LOCAL(u32, blank, 0xCu);
            GT_LOCAL(u32, copy, 0x2Cu);
            GT_LOCAL(u32, pair_value, 0x30u);
            func_08A5D438(game, &blank);
            Symbol_copy(game, &copy, &key);
            func_08A5D424(game, &pair_value, address_of(blank));
            entry = insert_unsigned_key_with_hint(game, map, pointer_cast<Object_08B5F174>(found), address_of(copy));
            gt_core_holder_destroy(game, &pair_value);
            Symbol_release(game, &copy);
            gt_core_holder_destroy(game, &blank);
        }
        const u32 value_slot = entry + 0x14u;
        model = self->model;
        Ptr<Object_089BC7E4_model> valid = 0u;
        if (model != 0u && model->f4 != 0u) valid = model;
        local_14 = valid;
        func_08A7C0E0(game, &local_18, address_of(local_14));
        build_named_value_wrapper(game, address_of(local_1C), address_of(key), address_of(local_18));
        if (value_slot != address_of(local_1C)) gt_core_holder_reset(game, value_slot, local_1C);
        gt_core_holder_destroy(game, &local_1C);
        gt_core_holder_destroy(game, &local_18);
        Symbol_release(game, &key);
        return;
    }

    // The first string of the list against the literal.
    const u32 literal = frame.at(8u);
    String_from_text(game, literal, text_08CA5D44, frame.at(3u));
    const Ptr<Object_08838DA8_1> ours = word(game, literal);
    const Ptr<Object_08838DA8_1> theirs = first->f0.f8;
    const u32 their_length = word(game, theirs - 0xCu);
    put(game, frame.at(0x24u), their_length);
    const u32 our_length = word(game, ours - 0xCu);
    put(game, frame.at(0x28u), our_length);
    const Ptr<Object_089BC7E4_shortest> shortest = our_length < their_length ? frame.at(0x28u) : frame.at(0x24u);
    s32 order = static_cast<s32>(their_length - our_length);
    const u32 compared = gt_libc_memcmp(game, theirs, ours, shortest->length);
    if (compared != 0u) order = static_cast<s32>(compared);
    const u32 string_block = ours - 0xCu;
    if (string_block != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, ours - 4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, string_block);
    if (order != 0) return;

    Ptr<Object_089BC7E4_model> model = self->model;
    if (model == 0u) return;
    if (model->f4 == 0u) return;
    const Ptr<Object_089BC7E4_first> head = list->f0;
    func_08B5C094(game, pointer_cast<Object_08B5C094>(head));
    const Ptr<Object_08838DA8_1> head_string = head->f0.f8;
    const u32 head_block = head_string - 0xCu;
    if (head_block != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, head_string - 4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, head_block);
    free_memory(game, head);

    model = self->model;
    Ptr<Object_089BC7E4_model> target = 0u;
    if (model != 0u && model->f4 != 0u) target = model;
    const Ptr<Object_089BC7E4_table> table = target->table;
    const u32 method = table->f100;
    call_pointer(game, method, {target, context, map, list});

    GT_LOCAL(u32, added, 0x10u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&added), text_08CA5D44, frame.at(4u));
    const Ptr<Object_089BC7E4_first> position = list->f0;
    const u32 node = allocate_memory(game, 0x0Cu, 4u);
    if (node + 8u != 0u) String_copy(game, node + 8u, &added);
    ListNode_hook(game, node, address_of(position->f0));
    const u32 added_string = added;
    const u32 added_block = added_string - 0xCu;
    if (added_block == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, added_string - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, added_block);
}

// Tail call 0x089BE4BC(word at 0x08CF4CE4), with v0 = 0x08CF0000.
GT_FUNCTION(0x089BE7E4u, mNode_fill_class, Word, (Game &game)) {
    return mNode_register_members(game, g_node_class);
}

// Stores value (a1) at object+0x2A8 and tail-calls 0x08B7BB6C(object+0x268, a2).
GT_FUNCTION(0x089BE874u, func_089BE874, Void, (Game &game, Ptr<Object_089BE874> object, u32 value, u32 next)) {
    object->f2A8 = value;
    libc_strcpy(game, object + 0x268u, next);
}

// Tail call 0x089BE978(1, 0xFFFF).
GT_FUNCTION(0x089BEA08u, mMovieFace_enlist_at_start, Word, (Game &game)) {
    return mMovieFace_enlist_class(game, 0x1u, 0xFFFFu);
}

// Tail call 0x089C09AC(word at 0x08CF4D74), with v0 = 0x08CF0000.
GT_FUNCTION(0x089C0D9Cu, mMovieFace_fill_class, Word, (Game &game)) {
    return mMovieFace_register_members(game, g_movie_face_class);
}

} // namespace gt::game
