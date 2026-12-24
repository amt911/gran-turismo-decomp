// Structured rewrites of functions from 08C111CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C111CC {

using namespace gt::game::structured;

// Inserts into the string-keyed tree of a0 a node for the name at a3 next to node a2 (the side flag is set by a1 or the name order);
// returns the new 0x18-byte node.
void func_08C1C0A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 force = argument(ctx, 1);
    const u32 neighbour = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 header = owner + 4u;
    u32 left = 1u;
    if (force == 0u && neighbour != header) {
        const u32 text = word(rt, key);
        const u32 other_text = word(rt, neighbour + 0x10u);
        const u32 length = word(rt, text - 0xCu);
        const u32 other_length = word(rt, other_text - 0xCu);
        put(rt, frame.at(0u), length);
        put(rt, frame.at(4u), other_length);
        const u32 shorter = other_length < length ? other_length : length;
        u32 order = length - other_length;
        const u32 compared = call(rt, ctx, guest::memcmp, {text, other_text, shorter});
        if (compared != 0u) order = compared;
        if (signed_of(order) >= 0) left = 0u;
    }
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 entry = node + 0x10u;
    if (entry != 0u) {
        call(rt, ctx, 0x08B88F44u, {entry, key});
        call(rt, ctx, 0x08A40C24u, {node + 0x14u, key + 4u});
    }
    call(rt, ctx, 0x08B5F2B8u, {left, node, neighbour, header});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, node);
}

// Inserts a new node with the text of `holder` next to `node` in the list of `owner` and returns it. `left` is forced by
// `force`, by the end node, or by the text comparing lower. Arguments: owner, force, node, holder.
void func_08C2FC7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 force = argument(ctx, 1);
    const u32 node = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 end = owner + 4u;
    u32 left = 1u;
    if (force == 0u && node != end) {
        const u32 text = word(rt, holder);
        const u32 other = word(rt, node + 0x10u);
        const u32 length = word(rt, text - 0xCu);
        const u32 other_length = word(rt, other - 0xCu);
        put(rt, frame.at(0u), length);
        put(rt, frame.at(4u), other_length);
        const u32 shorter = other_length < length ? other_length : length;
        u32 order = call(rt, ctx, guest::memcmp, {text, other, shorter});
        if (order == 0u) order = length - other_length;
        if (signed_of(order) >= 0) left = 0u;
    }
    const u32 made = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 value = made + 0x10u;
    if (value != 0u) {
        call(rt, ctx, 0x08B88F44u, {value, holder});
        put(rt, value + 4u, word(rt, holder + 4u));
    }
    call(rt, ctx, 0x08B5F2B8u, {left, made, node, end});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, made);
}

// Same insert as 0x08C333A0 for the owner a0, flag a1, node a2 and text holder a3; returns the new node.
void func_08C339E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0), flag = argument(ctx, 1), node = argument(ctx, 2), holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 link = owner + 4u;
    bool mark = true;
    if (flag == 0u && node != link) {
        const u32 holder_head = word(rt, holder);
        const u32 node_head = word(rt, node + 0x10u);
        const u32 holder_length = word(rt, holder_head - 0xCu);
        const u32 node_length = word(rt, node_head - 0xCu);
        put(rt, frame.at(0u), holder_length);
        put(rt, frame.at(4u), node_length);
        const u32 shorter = node_length < holder_length ? node_length : holder_length;
        const u32 compared = call(rt, ctx, 0x08B36170u, {holder_head, node_head, shorter});
        const s32 verdict = signed_of(compared != 0u ? compared : holder_length - node_length);
        if (verdict >= 0) mark = false;
    }
    const u32 made = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 part = made + 0x10u;
    if (part != 0u) {
        call(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 4u, word(rt, holder + 4u));
    }
    call(rt, ctx, 0x08B5F2B8u, {mark ? 1u : 0u, made, node, link});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, made);
}

// Inserts the text holder a3 into the list of the owner a0 as a 0x1C-byte node (ordered by the keys at +4 and the texts),
// flags it when the flag a1 is clear and the node a2 is not the head, links it through 0x08B5F2B8 and returns the node.
void func_08C34990(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0), flag = argument(ctx, 1), node = argument(ctx, 2), holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 link = owner + 4u;
    bool mark = true;
    if (flag == 0u && node != link) {
        const u32 holder_key = word(rt, holder + 4u);
        const u32 node_key = word(rt, node + 0x14u);
        if (holder_key >= node_key) {
            if (node_key < holder_key) {
                mark = false;
            } else {
                const u32 holder_head = word(rt, holder);
                const u32 node_head = word(rt, node + 0x10u);
                const u32 holder_length = word(rt, holder_head - 0xCu);
                const u32 node_length = word(rt, node_head - 0xCu);
                put(rt, frame.at(0u), holder_length);
                put(rt, frame.at(4u), node_length);
                const u32 shorter = node_length < holder_length ? node_length : holder_length;
                const u32 compared = call(rt, ctx, 0x08B36170u, {holder_head, node_head, shorter});
                if (signed_of(compared != 0u ? compared : holder_length - node_length) >= 0) mark = false;
            }
        }
    }
    const u32 made = call(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    const u32 part = made + 0x10u;
    if (part != 0u) {
        call(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 4u, word(rt, holder + 4u));
        put(rt, part + 8u, word(rt, holder + 8u));
    }
    call(rt, ctx, 0x08B5F2B8u, {mark ? 1u : 0u, made, node, link});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, made);
}

} // namespace st_08C111CC
} // namespace gt::game

GT_DECOMP(0x08C1C0A4u, gt::game::st_08C111CC::func_08C1C0A4, gt::ReturnKind::Word);
GT_DECOMP(0x08C2FC7Cu, gt::game::st_08C111CC::func_08C2FC7C, gt::ReturnKind::Word);
GT_DECOMP(0x08C339E8u, gt::game::st_08C111CC::func_08C339E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C34990u, gt::game::st_08C111CC::func_08C34990, gt::ReturnKind::Word);
