// Functions that share the helpers of this file.
#include "gt/types/08B1.hpp"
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
// with the error code at stream + 4. A failed seek is retried once after reopen_file_at_next_offset(owner, stream).
GT_FUNCTION(0x08B12ABCu, Class_08CD7D60_seek_windowed_stream, DoubleWord, (Game &game, Ptr<Object_08B0CE24> owner, Ptr<Object_08B1297C_1> stream, u32 origin, u32, u32 offset)) {
    GT_FRAME(0x20u);
    const u64 failure = pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    if (stream->fC != 0u) {
        stream->f4 = 2u;
        return failure;
    }
    // window: +0 descriptor, +4 start in the file, +8 position, +0xC bytes left
    const Ptr<Object_08B1297C_state> window = stream->state;
    const u32 current = window->current_offset;
    const u32 end = current + window->length;
    u32 target = 0u;
    if (origin == 0u || origin == 1u || origin == 2u) {
        target = origin == 1u ? current + offset : origin == 2u ? end + offset : offset;
        if (signed_of(target) < 0 || end < target) {
            stream->f4 = 15u;
            return failure;
        }
    }
    u32 reached = 0u;
    bool done = false;
    if (signed_of(window->f10) > 0) {
        const u32 start = window->offset;
        const u64 result = seek_file_with_retry(game, window->handle, stream, target + start, 0u, 0u);
        reached = static_cast<u32>(result);
        done = signed_of(static_cast<u32>(result >> 32)) >= 0;
        if (!done) reopen_file_at_next_offset(game, owner, stream);
    }
    if (!done) {
        const u32 start = window->offset;
        const u64 result = seek_file_with_retry(game, window->handle, stream, target + start, 0u, 0u);
        reached = static_cast<u32>(result);
        if (signed_of(static_cast<u32>(result >> 32)) < 0) {
            stream->f4 = classify_status_code(game, reached);
            return failure;
        }
    }
    const u32 position = reached - window->offset;
    window->length = end - position;
    window->current_offset = position;
    return pair(position, 0u);
}

// The node of `tree` with the key at `key_address`, or the end node.
GT_FUNCTION(0x08C0080Cu, find_string_map_node, Word, (Game &game, u32 tree, u32 key_address)) {
    return tree_find(game, tree, key_address);
}

// The node of `tree` with the key at `key_address`, or the end node.
GT_FUNCTION(0x08C0EDF0u, find_class_handler_node, Word, (Game &game, u32 tree, u32 key_address)) {
    return tree_find(game, tree, key_address);
}

// The node of `tree` with the key at `key_address`, or the end node.
GT_FUNCTION(0x08C1D1ACu, find_structure_member_node, Word, (Game &game, Ptr<Object_089BA6E8_2> tree, u32 key_address)) {
    return tree_find(game, tree, key_address);
}

// The node of `tree` with the key at `key_address`, or the end node.
GT_FUNCTION(0x08C1D288u, find_structure_member_for_define, Word, (Game &game, Ptr<Object_089BA6E8_2> tree, Ptr<u32> key_address)) {
    return tree_find(game, tree, key_address);
}

// The node of `tree` with the key at `key_address`, or the end node.
GT_FUNCTION(0x08C25C78u, find_exact_tree_node, Word, (Game &game, Ptr<Object_089BA6E8_2> tree, Ptr<u32> key_address)) {
    return tree_find(game, tree, key_address);
}

// The node of `tree` with the key at `key_address`, or the end node.
GT_FUNCTION(0x08C27D1Cu, find_registry_cached_node, Word, (Game &game, Ptr<Object_089BA6E8_2> tree, Ptr<u32> key_address)) {
    return tree_find(game, tree, key_address);
}

// The node of `tree` with the key at `key_address`, or the end node.
GT_FUNCTION(0x08C27D74u, find_registry_erase_node, Word, (Game &game, Ptr<Object_089BA6E8_2> tree, u32 key_address)) {
    return tree_find(game, tree, key_address);
}

} // namespace gt::game
