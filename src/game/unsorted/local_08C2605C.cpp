// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Deep copy of a node (0x18 bytes: +0 word, +4 parent, +8 next sibling, +0xC first child, +0x10 and +0x14 members) with its
// siblings and their children. `owner` only goes on to the recursion; `recurse` is the function of the family itself.
u32 clone_nodes(Game &game, u32 owner, u32 node, u32 parent, u32 (*recurse)(Game &, u32, u32, u32), u32 (*copy_second)(Game &, u32, u32)) {
    Frame frame(game, 0x20u);
    const u32 created = func_08A5BC20(game, 0x18u, 4u);
    if (created + 0x10u != 0u) {
        func_08A6972C(game, created + 0x10u, node + 0x10u);
        copy_second(game, created + 0x14u, node + 0x14u);
    }
    put(game, created + 0xCu, 0u);
    const u32 value = word(game, node);
    const u32 child = word(game, node + 0xCu);
    put(game, created + 4u, parent);
    put(game, created, value);
    put(game, created + 8u, 0u);
    if (child != 0u) put(game, created + 0xCu, recurse(game, owner, child, created));
    u32 next = word(game, node + 8u);
    u32 previous = created;
    while (next != 0u) {
        const u32 copy = func_08A5BC20(game, 0x18u, 4u);
        if (copy + 0x10u != 0u) {
            func_08A6972C(game, copy + 0x10u, next + 0x10u);
            copy_second(game, copy + 0x14u, next + 0x14u);
        }
        put(game, copy + 0xCu, 0u);
        const u32 next_value = word(game, next);
        const u32 grandchild = word(game, next + 0xCu);
        put(game, copy + 4u, previous);
        put(game, copy + 8u, 0u);
        put(game, copy, next_value);
        put(game, previous + 8u, copy);
        previous = copy;
        if (grandchild != 0u) put(game, copy + 0xCu, recurse(game, owner, grandchild, copy));
        next = word(game, next + 8u);
    }
    return created;
}

} // namespace

// Copies the node list at `node` (and its subtrees) under `parent`; returns the first copy.
GT_FUNCTION(0x08C2605Cu, func_08C2605C, Word, (Game &game, Ptr<Object_089BA6E8_2> owner, u32 node, Ptr<Object_08B5F174> parent)) {
    return clone_nodes(game, owner, node, parent, with_words<func_08C2605C>, with_words<func_08A76ABC>);
}

// Copies the node list at `node` (and its subtrees) under `parent`; returns the first copy.
GT_FUNCTION(0x08C27F70u, func_08C27F70, Word, (Game &game, Ptr<Object_08C00860> owner, u32 node, Ptr<Object_08B5F174> parent)) {
    return clone_nodes(game, owner, node, parent, with_words<func_08C27F70>, with_words<func_08A5D424>);
}

} // namespace gt::game
