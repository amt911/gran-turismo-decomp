// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// Shared by insert_attribute_string_key / find_or_insert_string_key_3 (the same unique-key insert of a red-black tree whose keys are counted strings: a string's length is the word at data - 0xC, a node's key pointer is at node + 0x10, left / right children at node + 8 / 0xC, the tree's header at tree + 4, its leftmost node at tree[0xC]).
// The descent compares the key with each node: n = min(lengths), r = gt_libc_memcmp(key, node key, n) (a memcmp), the order is r when non-zero, else the length difference; a negative order goes left. The last node visited is parent; when the key does not belong before parent the predecessor candidate is parent itself,
// otherwise parent is the leftmost node (insert at once) or its predecessor get_previous_tree_node(parent) is compared again (order of predecessor against key, memcmp(predecessor key, key, n)); an order >= 0 means the key exists (flag 0, result = that node), a negative one inserts with `insert`(tree, 0, parent, key) (flag 1, result = the new node).
// v0 = the node, v1 = the word at sp + 0xC whose low byte is the flag (the upper bytes are stale stack, not compared).
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (compared != 0u) order = compared;`; `if (insert_now) node = call_set(rt, ctx, insert, {tree, 0u, parent, key});`; `const u32 flag = insert_now ? 1u : 0u;`.
u64 rb_find_insert_pair(Game &game, u32 tree, u32 key, u32 insert) {
    GT_FRAME(0x40u);
    u32 node = word(game, tree + 8u);
    u32 parent = tree + 4u;
    bool predecessor_check = false;
    if (node != 0u) {
        for (;;) {
            const u32 text = word(game, key);
            const u32 key_length = word(game, text - 0xCu);
            const u32 node_text = word(game, node + 0x10u);
            const u32 node_length = word(game, node_text - 0xCu);
            u32 order = key_length - node_length;
            const u32 shorter = node_length < key_length ? node_length : key_length;
            const u32 compared = gt_libc_memcmp(game, text, node_text, shorter);
            if (compared != 0u) order = compared;
            const u32 next = (order >> 31) == 0u ? word(game, node + 0xCu) : word(game, node + 8u);
            const bool goes_left = (order >> 31) != 0u;
            if (next != 0u) {
                node = next;
                continue;
            }
            parent = node;
            if (!goes_left) predecessor_check = true;
            break;
        }
    }
    bool insert_now = false;
    if (!predecessor_check) {
        if (parent == word(game, tree + 0xCu)) {
            insert_now = true;
        } else {
            node = get_previous_tree_node(game, parent);
        }
    }
    if (!insert_now) {
        const u32 node_text = word(game, node + 0x10u);
        const u32 text = word(game, key);
        const u32 node_length = word(game, node_text - 0xCu);
        const u32 key_length = word(game, text - 0xCu);
        const u32 shorter = key_length < node_length ? key_length : node_length;
        u32 order = node_length - key_length;
        const u32 compared = gt_libc_memcmp(game, node_text, text, shorter);
        if (compared != 0u) order = compared;
        insert_now = signed_of(order) < 0;
    }
    if (insert_now) node = call_address(game, insert, {tree, 0u, parent, key}).v0;
    const u32 flag = insert_now ? 1u : 0u;
    put8(game, frame.at(0xCu), flag);
    return pair(node, word(game, frame.at(0xCu)));
}

float arcsine_poly(float z) {
    float p = hot::psp_mul(z, std::bit_cast<float>(0x3D0F2DE7u));
    p = p + std::bit_cast<float>(0x3BEC93BCu);
    p = hot::psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3CCA7312u);
    p = hot::psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3CF68352u);
    p = hot::psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3D36EF92u);
    p = hot::psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3D999946u);
    p = hot::psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3E2AAAABu);
    p = hot::psp_mul(z, p);
    return p + 1.0f;
}

} // namespace

// compute_arcsine(f12 = x; f0 result): arcsine. |x| <= 0.5: x * p(x * x) (returned at once, no sign step). Otherwise h = (1 - |x|) * 0.5, s = sqrt(h), r = (s * p(s * s)) * -2 + 0x3F490FDB + 0x3F490FDB (pi/4 twice); for |x| > 1 r is 0x3FC90FDB (pi/2) instead; r is negated when x < 0.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (std::fabs(x) <= one) {`.
GT_FUNCTION(0x08B49D98u, compute_arcsine, Float, (Game &, float x)) {
    const float half = 0.5f;
    const float one = 1.0f;
    float result = std::bit_cast<float>(0x3FC90FDBu);
    if (std::fabs(x) <= half) {
        const float z = hot::psp_mul(x, x);
        return hot::psp_mul(x, arcsine_poly(z));
    }
    const float quarter_turn = std::bit_cast<float>(0x3F490FDBu);
    const float h = hot::psp_mul(one - std::fabs(x), half);
    const float s = std::sqrt(h);
    if (std::fabs(x) <= one) {
        const float z = hot::psp_mul(s, s);
        result = hot::psp_mul(s, arcsine_poly(z));
        result = hot::psp_mul(result, std::bit_cast<float>(0xC0000000u));
        result = result + quarter_turn;
        result = result + quarter_turn;
    }
    if (x < 0.0f) result = -result;
    return result;
}

GT_FUNCTION(0x08BAF940u, insert_unique_tree_key, DoubleWord, (Game &game, Ptr<Object_0896BF44> tree, u32 key)) {
    return rb_find_insert_pair(game, tree, key, 0x08BAF828u);
}

// find_or_insert_string_key_3(tree = a0, key = a1): the same for another instance (node constructor insert_string_tree_node).
GT_FUNCTION(0x08BE9D90u, find_or_insert_string_key_3, DoubleWord, (Game &game, Ptr<Object_0896BF44> tree, u32 key)) {
    return rb_find_insert_pair(game, tree, key, 0x08BE9C90u);
}

GT_FUNCTION(0x08BF754Cu, find_or_insert_rb_pair, DoubleWord, (Game &game, Ptr<Object_0896BF44> tree, u32 key)) {
    return rb_find_insert_pair(game, tree, key, 0x08BF7448u);
}

// insert_dom_node_string_key(tree = a0, key = a1): unique-key insert of a counted string key (rb_find_insert with the node constructor insert_string_keyed_node).
GT_FUNCTION(0x08C1BF48u, insert_dom_node_string_key, DoubleWord, (Game &game, Ptr<Object_0896BF44> tree, u32 key)) {
    return rb_find_insert_pair(game, tree, key, 0x08C1BE44u);
}

// insert_attribute_string_key(tree = a0, key = a1): unique-key insert of a counted string key (rb_find_insert with the node constructor insert_string_keyed_node_2).
GT_FUNCTION(0x08C1C1A8u, insert_attribute_string_key, DoubleWord, (Game &game, Ptr<Object_0896BF44> tree, u32 key)) {
    return rb_find_insert_pair(game, tree, key, 0x08C1C0A4u);
}

GT_FUNCTION(0x08C2FD7Cu, insert_unique_key_with_pair_lookup, DoubleWord, (Game &game, Ptr<Object_0896BF44> tree, u32 key)) {
    return rb_find_insert_pair(game, tree, key, 0x08C2FC7Cu);
}

} // namespace gt::game
