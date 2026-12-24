// Structured rewrites of functions from 08C46A5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C46A5C_r426 {

using namespace gt::game::structured;

// Erases the 4-byte element at a1 from the list whose end pointer is at a0 + 4: memmoves [a1 + 4, end) down over a1 when
// needed, shrinks the end by 4 and returns a1.
void func_08C47150(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0), element = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 next = element + 4u;
    const u32 end = word(rt, list + 4u);
    if (end != next) call(rt, ctx, guest::memmove, {element, next, end - next});
    put(rt, list + 4u, word(rt, list + 4u) - 4u);
    give(ctx, element);
}

// Same list erase step as 08C47150: moves [a1 + 4, end) over a1 when the end pointer at a0 + 4 differs, shrinks the end
// by 4 and returns a1.
void func_08C471AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0), element = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 next = element + 4u;
    const u32 end = word(rt, list + 4u);
    if (end != next) call(rt, ctx, guest::memmove, {element, next, end - next});
    put(rt, list + 4u, word(rt, list + 4u) - 4u);
    give(ctx, element);
}

// Finds the string `*key_ref` in the tree of the map (header at map+4, root at map+8; node string at +0x10, children at +8 and
// +0xC). Returns the node with that string or the last one not below it; the header when the key is below it or there is none.
void func_08C4E950(Runtime &rt, AllegrexContext &ctx) {
    const u32 map = argument(ctx, 0), key_ref = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 header = map + 4u;
    u32 found = header;
    u32 node = word(rt, map + 8u);
    if (node != 0u) {
        const u32 key = word(rt, key_ref);
        do {
            const u32 node_length = word(rt, word(rt, node + 0x10u) - 0xCu);
            const u32 key_length = word(rt, key - 0xCu);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            put(rt, frame.at(4u), node_length);
            put(rt, frame.at(0u), key_length);
            s32 order = signed_of(node_length - key_length);
            const u32 compared = call(rt, ctx, guest::memcmp, {word(rt, node + 0x10u), key, shorter});
            if (compared != 0u) order = signed_of(compared);
            if (order < 0) {
                node = word(rt, node + 0xCu);
            } else {
                found = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    u32 result = header;
    if (found != header) {
        const u32 key = word(rt, key_ref);
        const u32 key_length = word(rt, key - 0xCu);
        const u32 node_length = word(rt, word(rt, found + 0x10u) - 0xCu);
        const u32 shorter = node_length < key_length ? node_length : key_length;
        put(rt, frame.at(0u), key_length);
        put(rt, frame.at(4u), node_length);
        s32 order = signed_of(key_length - node_length);
        const u32 compared = call(rt, ctx, guest::memcmp, {key, word(rt, found + 0x10u), shorter});
        if (compared != 0u) order = signed_of(compared);
        if (order >= 0) result = found;
    }
    give(ctx, result);
}

} // namespace st_08C46A5C_r426
} // namespace gt::game

GT_DECOMP(0x08C47150u, gt::game::st_08C46A5C_r426::func_08C47150, gt::ReturnKind::Word);
GT_DECOMP(0x08C471ACu, gt::game::st_08C46A5C_r426::func_08C471AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C4E950u, gt::game::st_08C46A5C_r426::func_08C4E950, gt::ReturnKind::Word);
