// Structured rewrites of functions from 08C46A5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Erases the 4-byte element at a1 from the list whose end pointer is at a0 + 4: memmoves [a1 + 4, end) down over a1 when
// needed, shrinks the end by 4 and returns a1.
GT_FUNCTION(0x08C47150u, func_08C47150, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 list = a0, element = a1;
    Frame frame(game, 0x10u);
    const u32 next = element + 4u;
    const u32 end = word(game, list + 4u);
    if (end != next) gt_libc_memmove(game, element, next, end - next);
    put(game, list + 4u, word(game, list + 4u) - 4u);
}

// Same list erase step as 08C47150: moves [a1 + 4, end) over a1 when the end pointer at a0 + 4 differs, shrinks the end
// by 4 and returns a1.
GT_FUNCTION(0x08C471ACu, func_08C471AC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 list = a0, element = a1;
    Frame frame(game, 0x10u);
    const u32 next = element + 4u;
    const u32 end = word(game, list + 4u);
    if (end != next) gt_libc_memmove(game, element, next, end - next);
    put(game, list + 4u, word(game, list + 4u) - 4u);
    return element;
}

// Finds the string `*key_ref` in the tree of the map (header at map+4, root at map+8; node string at +0x10, children at +8 and
// +0xC). Returns the node with that string or the last one not below it; the header when the key is below it or there is none.
GT_FUNCTION(0x08C4E950u, func_08C4E950, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 map = a0, key_ref = a1;
    Frame frame(game, 0x30u);
    const u32 header = map + 4u;
    u32 found = header;
    u32 node = word(game, map + 8u);
    if (node != 0u) {
        const u32 key = word(game, key_ref);
        do {
            const u32 node_length = word(game, word(game, node + 0x10u) - 0xCu);
            const u32 key_length = word(game, key - 0xCu);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            put(game, frame.at(4u), node_length);
            put(game, frame.at(0u), key_length);
            s32 order = signed_of(node_length - key_length);
            const u32 compared = gt_libc_memcmp(game, word(game, node + 0x10u), key, shorter);
            if (compared != 0u) order = signed_of(compared);
            if (order < 0) {
                node = word(game, node + 0xCu);
            } else {
                found = node;
                node = word(game, node + 8u);
            }
        } while (node != 0u);
    }
    u32 result = header;
    if (found != header) {
        const u32 key = word(game, key_ref);
        const u32 key_length = word(game, key - 0xCu);
        const u32 node_length = word(game, word(game, found + 0x10u) - 0xCu);
        const u32 shorter = node_length < key_length ? node_length : key_length;
        put(game, frame.at(0u), key_length);
        put(game, frame.at(4u), node_length);
        s32 order = signed_of(key_length - node_length);
        const u32 compared = gt_libc_memcmp(game, key, word(game, found + 0x10u), shorter);
        if (compared != 0u) order = signed_of(compared);
        if (order >= 0) result = found;
    }
    return result;
}

} // namespace gt::game
