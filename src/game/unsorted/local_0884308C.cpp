// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Looks up the object for `source`, converts it, formats the string at +0x20 of the result and stores the text in the holder `out`.
GT_FUNCTION(0x0884308Cu, mReplayInfo_spec_datadir, Void, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder_local, 0xCu);
    GT_LOCAL(u32, record, 4u);
    GT_LOCAL(u32, text, 8u);
    mReplayInfo_holder_from(game, &holder_local, source);
    const Ptr<Object_0881B068> holder = holder_local;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 converted = func_0884177C(game, holder);
    gt_core_holder_destroy(game, &holder_local);
    const u32 value = func_0888EB9C(game, converted);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&record), value + 0x20u, frame.at(1u));
    StringObject_make(game, &text, &record);
    if (out != address_of(text)) gt_core_holder_reset(game, out, text);
    gt_core_holder_destroy(game, &text);
    const u32 characters = record;
    const u32 block = characters - 0xCu;
    if (block == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, block);
}

// Finds the node with the signed key at `key` in the tree of `self` (root at +8, leftmost at +0xC), creating it when absent.
// Returns the node, and in the high word the frame word whose low byte says whether it was created.
GT_FUNCTION(0x08B94DF8u, find_or_insert_by_key, DoubleWord, (Game &game, Ptr<Object_08B93AB0> self, Ptr<s32> key)) {
    GT_FRAME(0x30u);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(self->tree.parent.root);
    Ptr<Object_08B5F174> parent = address_of(self->tree);
    bool goes_left = true;
    if (node != 0u) {
        const s32 key_value = *key;
        for (;;) {
            goes_left = key_value < signed_of(node->entry.f0);
            const Ptr<Object_08B5F174> child = goes_left ? Ptr<Object_08B5F174>(node->leftmost.leftmost) : Ptr<Object_08B5F174>(node->rightmost.f0);
            parent = node;
            if (child == 0u) break;
            node = child;
        }
    }
    Ptr<Object_08B5F174> candidate = node;
    bool create = false;
    if (goes_left) {
        if (parent == self->tree.leftmost.leftmost) {
            create = true;
        } else {
            candidate = get_previous_tree_node(game, parent);
        }
    }
    if (!create) create = signed_of(candidate->entry.f0) < *key;
    Ptr<Object_08B5F174> answer = candidate;
    u32 created = 0u;
    if (create) {
        answer = func_08B94D30(game, self, 0u, parent, pointer_cast<Object_08B94D30_3>(key));
        created = 1u;
    }
    put8(game, frame.at(4u), created);
    return pair(answer, word(game, frame.at(4u)));
}

} // namespace gt::game
