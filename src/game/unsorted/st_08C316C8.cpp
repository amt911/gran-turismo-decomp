// Structured rewrites of functions from 08C316C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C316C8 {

using namespace gt::game::structured;

// Map lookup by string: `map` has its head node at +4 and the root at +8, nodes hold the key text at +0x10. Walks the
// tree comparing *key_ref with each node key and returns the lower bound of the key, or the head if the key orders before it.
void func_08C316C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 map = argument(ctx, 0);
    const u32 key_ref = argument(ctx, 1);
    const u32 head = map + 4u;
    GuestFrame frame(ctx, 0x30u);
    u32 found = head;
    u32 node = word(rt, map + 8u);
    if (node != 0u) {
        const u32 key = word(rt, key_ref);
        do {
            const u32 text = word(rt, node + 0x10u);
            const u32 node_length = word(rt, text - 0xCu);
            const u32 key_length = word(rt, key - 0xCu);
            put(rt, frame.at(4u), node_length);
            put(rt, frame.at(0u), key_length);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            const u32 compared = call(rt, ctx, guest::memcmp, {text, key, shorter});
            const s32 order = signed_of(compared != 0u ? compared : node_length - key_length);
            if (order < 0) {
                node = word(rt, node + 0xCu);
            } else {
                found = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    if (found == head) {
        give(ctx, head);
        return;
    }
    const u32 key = word(rt, key_ref);
    const u32 key_length = word(rt, key - 0xCu);
    put(rt, frame.at(0u), key_length);
    const u32 text = word(rt, found + 0x10u);
    const u32 node_length = word(rt, text - 0xCu);
    put(rt, frame.at(4u), node_length);
    const u32 shorter = node_length < key_length ? node_length : key_length;
    const u32 compared = call(rt, ctx, guest::memcmp, {key, text, shorter});
    const s32 order = signed_of(compared != 0u ? compared : key_length - node_length);
    give(ctx, order < 0 ? head : found);
}

// Insertion parent in the tree at `tree` (head at +4, root at +8) for `key` (text at +0, number at +4). Nodes order by the
// number at +0x14, then by the text at +0x10; returns the last node from which the walk went to +8, or the head.
void func_08C3483C(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 parent = tree + 4u;
    u32 node = word(rt, tree + 8u);
    if (node != 0u) {
        const u32 number = word(rt, key + 4u);
        do {
            const u32 node_number = word(rt, node + 0x14u);
            bool before = number < node_number;
            if (!before && !(node_number < number)) {
                const u32 key_text = word(rt, key);
                const u32 key_length = word(rt, key_text - 0xCu);
                const u32 node_text = word(rt, node + 0x10u);
                const u32 node_length = word(rt, node_text - 0xCu);
                put(rt, frame.at(0u), key_length);
                put(rt, frame.at(4u), node_length);
                const u32 shorter = node_length < key_length ? node_length : key_length;
                const u32 compared = call(rt, ctx, guest::memcmp, {key_text, node_text, shorter});
                before = signed_of(compared != 0u ? compared : key_length - node_length) < 0;
            }
            if (before) {
                parent = node;
                node = word(rt, node + 8u);
            } else {
                node = word(rt, node + 0xCu);
            }
        } while (node != 0u);
    }
    give(ctx, parent);
}

} // namespace st_08C316C8
} // namespace gt::game

GT_DECOMP(0x08C316C8u, gt::game::st_08C316C8::func_08C316C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C3483Cu, gt::game::st_08C316C8::func_08C3483C, gt::ReturnKind::Word);
