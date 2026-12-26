// Structured rewrites of functions from 08C111CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Inserts into the string-keyed tree of a0 a node for the name at a3 next to node a2 (the side flag is set by a1 or the name order);
// returns the new 0x18-byte node.
GT_FUNCTION(0x08C1C0A4u, func_08C1C0A4, Word, (Game &game, u32 owner, u32 force, u32 neighbour, u32 key)) {
    Frame frame(game, 0x30u);
    const u32 header = owner + 4u;
    u32 left = 1u;
    if (force == 0u && neighbour != header) {
        const u32 text = word(game, key);
        const u32 other_text = word(game, neighbour + 0x10u);
        const u32 length = word(game, text - 0xCu);
        const u32 other_length = word(game, other_text - 0xCu);
        put(game, frame.at(0u), length);
        put(game, frame.at(4u), other_length);
        const u32 shorter = other_length < length ? other_length : length;
        u32 order = length - other_length;
        const u32 compared = gt_libc_memcmp(game, text, other_text, shorter);
        if (compared != 0u) order = compared;
        if (signed_of(order) >= 0) left = 0u;
    }
    const u32 node = func_08A5BC20(game, 0x18u, 4u);
    const u32 entry = node + 0x10u;
    if (entry != 0u) {
        func_08B88F44(game, entry, key);
        func_08A40C24(game, node + 0x14u, key + 4u);
    }
    func_08B5F2B8(game, left, node, neighbour, header);
    put(game, owner + 0x14u, word(game, owner + 0x14u) + 1u);
    return node;
}

// Inserts a new node with the text of `holder` next to `node` in the list of `owner` and returns it. `left` is forced by
// `force`, by the end node, or by the text comparing lower. Arguments: owner, force, node, holder.
GT_FUNCTION(0x08C2FC7Cu, func_08C2FC7C, Word, (Game &game, u32 owner, u32 force, u32 node, u32 holder)) {
    Frame frame(game, 0x30u);
    const u32 end = owner + 4u;
    u32 left = 1u;
    if (force == 0u && node != end) {
        const u32 text = word(game, holder);
        const u32 other = word(game, node + 0x10u);
        const u32 length = word(game, text - 0xCu);
        const u32 other_length = word(game, other - 0xCu);
        put(game, frame.at(0u), length);
        put(game, frame.at(4u), other_length);
        const u32 shorter = other_length < length ? other_length : length;
        u32 order = gt_libc_memcmp(game, text, other, shorter);
        if (order == 0u) order = length - other_length;
        if (signed_of(order) >= 0) left = 0u;
    }
    const u32 made = func_08A5BC20(game, 0x18u, 4u);
    const u32 value = made + 0x10u;
    if (value != 0u) {
        func_08B88F44(game, value, holder);
        put(game, value + 4u, word(game, holder + 4u));
    }
    func_08B5F2B8(game, left, made, node, end);
    put(game, owner + 0x14u, word(game, owner + 0x14u) + 1u);
    return made;
}

// Same insert as 0x08C333A0 for the owner a0, flag a1, node a2 and text holder a3; returns the new node.
GT_FUNCTION(0x08C339E8u, func_08C339E8, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 owner = a0, flag = a1, node = a2, holder = a3;
    Frame frame(game, 0x30u);
    const u32 link = owner + 4u;
    bool mark = true;
    if (flag == 0u && node != link) {
        const u32 holder_head = word(game, holder);
        const u32 node_head = word(game, node + 0x10u);
        const u32 holder_length = word(game, holder_head - 0xCu);
        const u32 node_length = word(game, node_head - 0xCu);
        put(game, frame.at(0u), holder_length);
        put(game, frame.at(4u), node_length);
        const u32 shorter = node_length < holder_length ? node_length : holder_length;
        const u32 compared = gt_libc_memcmp(game, holder_head, node_head, shorter);
        const s32 verdict = signed_of(compared != 0u ? compared : holder_length - node_length);
        if (verdict >= 0) mark = false;
    }
    const u32 made = func_08A5BC20(game, 0x18u, 4u);
    const u32 part = made + 0x10u;
    if (part != 0u) {
        func_08B88F44(game, part, holder);
        put(game, part + 4u, word(game, holder + 4u));
    }
    func_08B5F2B8(game, mark ? 1u : 0u, made, node, link);
    put(game, owner + 0x14u, word(game, owner + 0x14u) + 1u);
    return made;
}

// Inserts the text holder a3 into the list of the owner a0 as a 0x1C-byte node (ordered by the keys at +4 and the texts),
// flags it when the flag a1 is clear and the node a2 is not the head, links it through 0x08B5F2B8 and returns the node.
GT_FUNCTION(0x08C34990u, func_08C34990, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 owner = a0, flag = a1, node = a2, holder = a3;
    Frame frame(game, 0x30u);
    const u32 link = owner + 4u;
    bool mark = true;
    if (flag == 0u && node != link) {
        const u32 holder_key = word(game, holder + 4u);
        const u32 node_key = word(game, node + 0x14u);
        if (holder_key >= node_key) {
            if (node_key < holder_key) {
                mark = false;
            } else {
                const u32 holder_head = word(game, holder);
                const u32 node_head = word(game, node + 0x10u);
                const u32 holder_length = word(game, holder_head - 0xCu);
                const u32 node_length = word(game, node_head - 0xCu);
                put(game, frame.at(0u), holder_length);
                put(game, frame.at(4u), node_length);
                const u32 shorter = node_length < holder_length ? node_length : holder_length;
                const u32 compared = gt_libc_memcmp(game, holder_head, node_head, shorter);
                if (signed_of(compared != 0u ? compared : holder_length - node_length) >= 0) mark = false;
            }
        }
    }
    const u32 made = func_08A5BC20(game, 0x1Cu, 4u);
    const u32 part = made + 0x10u;
    if (part != 0u) {
        func_08B88F44(game, part, holder);
        put(game, part + 4u, word(game, holder + 4u));
        put(game, part + 8u, word(game, holder + 8u));
    }
    func_08B5F2B8(game, mark ? 1u : 0u, made, node, link);
    put(game, owner + 0x14u, word(game, owner + 0x14u) + 1u);
    return made;
}

} // namespace gt::game
