// Structured rewrites of functions from 08C11A30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C11A30 {

using namespace gt::game::structured;

namespace {

// Drops one use of the reference counted string whose characters are at `text` (the shared empty string is left alone).
static void release_text_r14(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Inserts the 0x60-byte value a2 at position a1 of the vector a0 (appending in place when there is room, else through
// 0x08C11600); gives back where it ended up.
void func_08C11A30(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 begin = word(rt, vector);
    u32 end = word(rt, vector + 4u);
    const u32 capacity = word(rt, vector + 8u);
    // The compiler's exact division by 0x60: shift by 5, then multiply by the inverse of 3 (kept modulo 2^32).
    const u32 index = static_cast<u32>(signed_of(position - begin) >> 5) * 0xAAAAAAABu;
    if (end == capacity || end != position) {
        call(rt, ctx, 0x08C11600u, {vector, position, value, capacity, end});
        begin = word(rt, vector);
    } else {
        if (end != 0u) {
            const u32 field_4 = word(rt, value + 4u);
            const float x = float_at(rt, value + 0xCu);
            const float y = float_at(rt, value + 0x10u);
            const float z = float_at(rt, value + 0x14u);
            const float w = float_at(rt, value + 0x18u);
            const float extra = float_at(rt, value + 0x1Cu);
            const u32 field_8 = word(rt, value + 8u);
            put(rt, end, 0x08CCFF88u);
            put(rt, end + 4u, field_4);
            put(rt, end + 8u, field_8);
            put_float(rt, end + 0xCu, x);
            put_float(rt, end + 0x10u, y);
            put_float(rt, end + 0x14u, z);
            put_float(rt, end + 0x18u, w);
            put_float(rt, end + 0x1Cu, extra);
            call(rt, ctx, 0x0896418Cu, {end + 0x20u, value + 0x20u});
            put(rt, end + 0x30u, word(rt, value + 0x30u));
            call(rt, ctx, 0x0896418Cu, {end + 0x40u, value + 0x40u});
            put(rt, end + 0x50u, word(rt, value + 0x50u));
            end = word(rt, vector + 4u);
            begin = word(rt, vector);
        }
        put(rt, vector + 4u, end + 0x60u);
    }
    give(ctx, begin + index * 0x60u);
}

// Erases the nodes [first, last) of a tree (tree, first, last): the whole tree at once when the range covers it,
// otherwise node by node (unlink, release the string at +0x1C and the member at +0x10, free 0x24 bytes, count down).
void func_08C2BD64(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0), first = argument(ctx, 1), last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 header = tree + 4u;
    const u32 leftmost = word(rt, tree + 0xCu);
    if (leftmost == first && last == header) {
        give(ctx, leftmost);  // the clear below may leave v0 untouched
        call(rt, ctx, 0x08C2BA70u, {tree, word(rt, tree + 8u)});
        put(rt, tree + 0x10u, header);
        put(rt, tree + 0x14u, 0u);
        put(rt, tree + 0xCu, header);
        put(rt, tree + 8u, 0u);
        return;
    }
    give(ctx, 0x08D70000u);  // the upper half of the empty string's address, loaded before the loop test
    for (u32 current = first; current != last;) {
        const u32 next = call(rt, ctx, 0x08B5F100u, {current});
        const u32 node = call(rt, ctx, 0x08B5F444u, {current, header});
        current = next;
        release_text_r14(rt, ctx, word(rt, node + 0x1Cu), frame.at(0u));
        call(rt, ctx, 0x08A69D68u, {node + 0x10u});
        call(rt, ctx, 0x08A5BC54u, {node, 0x24u, 4u});
        const u32 count = word(rt, tree + 0x14u) - 1u;
        put(rt, tree + 0x14u, count);
        give(ctx, count);
    }
}

} // namespace st_08C11A30
} // namespace gt::game

GT_DECOMP(0x08C11A30u, gt::game::st_08C11A30::func_08C11A30, gt::ReturnKind::Word);
GT_DECOMP(0x08C2BD64u, gt::game::st_08C11A30::func_08C2BD64, gt::ReturnKind::Word);
