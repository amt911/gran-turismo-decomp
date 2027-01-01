// Structured rewrites of functions from 08C316C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B5.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Map lookup by string: `map` has its head node at +4 and the root at +8, nodes hold the key text at +0x10. Walks the
// tree comparing *key_ref with each node key and returns the lower bound of the key, or the head if the key orders before it.
GT_FUNCTION(0x08C316C8u, find_by_string_key_3, Word, (Game &game, Ptr<Object_0896BF44> map, Ptr<Object_08C316C8_1> key_ref)) {
    const Ptr<Object_08B5F174> head = address_of(map->string_tree);
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    Ptr<Object_08B5F174> found = head;
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(map->string_tree.parent.root);
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> key = key_ref->key;
        do {
            const Ptr<Object_08838DA8_1> text = node->entry.f0;
            const u32 node_length = word(game, text - 0xCu);
            const u32 key_length = word(game, key - 0xCu);
            local_4 = node_length;
            local_0 = key_length;
            const u32 shorter = key_length < node_length ? key_length : node_length;
            const u32 compared = gt_libc_memcmp(game, text, key, shorter);
            const s32 order = signed_of(compared != 0u ? compared : node_length - key_length);
            if (order < 0) {
                node = node->rightmost.f0;
            } else {
                found = node;
                node = node->leftmost.leftmost;
            }
        } while (node != 0u);
    }
    if (found == head) {
        return head;
    }
    const Ptr<Object_08838DA8_1> key = key_ref->key;
    const u32 key_length = word(game, key - 0xCu);
    local_0 = key_length;
    const Ptr<Object_08838DA8_1> text = found->entry.f0;
    const u32 node_length = word(game, text - 0xCu);
    local_4 = node_length;
    const u32 shorter = node_length < key_length ? node_length : key_length;
    const u32 compared = gt_libc_memcmp(game, key, text, shorter);
    const s32 order = signed_of(compared != 0u ? compared : key_length - node_length);
    return order < 0 ? head : found;
}

// Insertion parent in the tree at `tree` (head at +4, root at +8) for `key` (text at +0, number at +4). Nodes order by the
// number at +0x14, then by the text at +0x10; returns the last node from which the walk went to +8, or the head.
GT_FUNCTION(0x08C3483Cu, find_upper_bound_by_key, Word, (Game &game, Ptr<Object_08C345A8> tree, Ptr<Object_08C3483C_1> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    Ptr<Object_08B5F174> parent = address_of(tree->header);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(tree->header.parent.root);
    if (node != 0u) {
        const u32 number = key->number;
        do {
            const Ptr<Object_08A5D460> node_number = node->entry.key;
            bool before = number < node_number;
            if (!before && !(node_number < number)) {
                const Ptr<Object_08838DA8_1> key_text = key->key_text;
                const u32 key_length = word(game, key_text - 0xCu);
                const Ptr<Object_08838DA8_1> node_text = node->entry.f0;
                const u32 node_length = word(game, node_text - 0xCu);
                local_0 = key_length;
                local_4 = node_length;
                const u32 shorter = node_length < key_length ? node_length : key_length;
                const u32 compared = gt_libc_memcmp(game, key_text, node_text, shorter);
                before = signed_of(compared != 0u ? compared : key_length - node_length) < 0;
            }
            if (before) {
                parent = node;
                node = node->leftmost.leftmost;
            } else {
                node = node->rightmost.f0;
            }
        } while (node != 0u);
    }
    return parent;
}

} // namespace gt::game
