// Functions that share the helpers of this file.
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Looks up the key at `key_address` (unsigned) in a tree whose end node is at tree + 4 and whose root is at tree + 8.
// Nodes: children at +8 and +0xC, key at +0x10. Gives the node with that key, or the end node.
u32 tree_find(Game &game, u32 tree, u32 key_address) {
    const u32 end = tree + 4u;
    u32 node = word(game, tree + 8u);
    u32 candidate = end;
    if (node != 0u) {
        const u32 key = word(game, key_address);
        while (node != 0u) {
            if (word(game, node + 16u) < key) {
                node = word(game, node + 12u);
            } else {
                candidate = node;
                node = word(game, node + 8u);
            }
        }
    }
    if (candidate == end) return end;
    return word(game, key_address) < word(game, candidate + 16u) ? end : candidate;
}

} // namespace

// Seek in a stream that is a window of a file: origin 0 start, 1 current, 2 end. Answers the new position (64-bit), or -1
// with the error code at stream + 4. A failed seek is retried once after func_08B1297C(owner, stream).
GT_FUNCTION(0x08B12ABCu, func_08B12ABC, DoubleWord, (Game &game, u32 owner, u32 stream, u32 origin, u32, u32 offset)) {
    Frame frame(game, 0x20u);
    const u64 failure = pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    if (word(game, stream + 0xCu) != 0u) {
        put(game, stream + 4u, 2u);
        return failure;
    }
    // window: +0 descriptor, +4 start in the file, +8 position, +0xC bytes left
    const u32 window = word(game, stream + 0x10u);
    const u32 current = word(game, window + 8u);
    const u32 end = current + word(game, window + 0xCu);
    u32 target = 0u;
    if (origin == 0u || origin == 1u || origin == 2u) {
        target = origin == 1u ? current + offset : origin == 2u ? end + offset : offset;
        if (signed_of(target) < 0 || end < target) {
            put(game, stream + 4u, 15u);
            return failure;
        }
    }
    u32 reached = 0u;
    bool done = false;
    if (s32_at(game, window + 0x10u) > 0) {
        const u32 start = word(game, window + 4u);
        const u64 result = func_08B33B30(game, word(game, window), stream, target + start, 0u, 0u);
        reached = static_cast<u32>(result);
        done = signed_of(static_cast<u32>(result >> 32)) >= 0;
        if (!done) func_08B1297C(game, owner, stream);
    }
    if (!done) {
        const u32 start = word(game, window + 4u);
        const u64 result = func_08B33B30(game, word(game, window), stream, target + start, 0u, 0u);
        reached = static_cast<u32>(result);
        if (signed_of(static_cast<u32>(result >> 32)) < 0) {
            put(game, stream + 4u, func_08B1830C(game, reached));
            return failure;
        }
    }
    const u32 position = reached - word(game, window + 4u);
    put(game, window + 0xCu, end - position);
    put(game, window + 8u, position);
    return pair(position, 0u);
}

// The node of `tree` with the key at `key_address`, or the end node.
GT_FUNCTION(0x08C0080Cu, func_08C0080C, Word, (Game &game, u32 tree, u32 key_address)) {
    return tree_find(game, tree, key_address);
}

// The node of `tree` with the key at `key_address`, or the end node.
GT_FUNCTION(0x08C0EDF0u, func_08C0EDF0, Word, (Game &game, u32 tree, u32 key_address)) {
    return tree_find(game, tree, key_address);
}

// The node of `tree` with the key at `key_address`, or the end node.
GT_FUNCTION(0x08C1D1ACu, func_08C1D1AC, Word, (Game &game, u32 tree, u32 key_address)) {
    return tree_find(game, tree, key_address);
}

// The node of `tree` with the key at `key_address`, or the end node.
GT_FUNCTION(0x08C1D288u, func_08C1D288, Word, (Game &game, u32 tree, u32 key_address)) {
    return tree_find(game, tree, key_address);
}

// The node of `tree` with the key at `key_address`, or the end node.
GT_FUNCTION(0x08C25C78u, func_08C25C78, Word, (Game &game, u32 tree, u32 key_address)) {
    return tree_find(game, tree, key_address);
}

// The node of `tree` with the key at `key_address`, or the end node.
GT_FUNCTION(0x08C27D1Cu, func_08C27D1C, Word, (Game &game, u32 tree, u32 key_address)) {
    return tree_find(game, tree, key_address);
}

// The node of `tree` with the key at `key_address`, or the end node.
GT_FUNCTION(0x08C27D74u, func_08C27D74, Word, (Game &game, u32 tree, u32 key_address)) {
    return tree_find(game, tree, key_address);
}

} // namespace gt::game
