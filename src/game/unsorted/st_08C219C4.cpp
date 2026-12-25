// Structured rewrites of functions from 08C219C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C219C4 {

using namespace gt::game::structured;

// Calls two members of the class of a0 through computed-offset descriptors: the offset at a0+0x18 (low bit = virtual
// slot at a0+0x14) selects the first member on *a2, the offset at a0+0x20 (slot at a0+0x1C) selects the second on the
// first result, into frame temporaries; copies the temporary at frame+4 into a1 when different, then destroys both.
void func_08C29CA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), destination = argument(ctx, 1), holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 pointer = word(rt, self + 0x14u);
    const u32 target = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 function = (adjust & 1u) != 0u ? word(rt, word(rt, target) + pointer) : pointer;
    const u32 result = call_pointer(rt, ctx, function, {target, pointer, base, adjust});
    const u32 adjust2 = word(rt, self + 0x20u);
    const u32 target2 = result + static_cast<u32>(signed_of(adjust2) >> 1);
    const u32 pointer2 = word(rt, self + 0x1Cu);
    const u32 function2 = (adjust2 & 1u) != 0u ? word(rt, word(rt, target2) + pointer2) : pointer2;
    call_pointer(rt, ctx, function2, {frame.at(0u), target2});
    call(rt, ctx, 0x08BF7C60u, {frame.at(0x4u), frame.at(0u)});
    if (destination != frame.at(0x4u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0x4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Vector append of the value at a2: if position (a1) is the end and there is room, 0x08A76ABC copies the element in place;
// otherwise 0x08B8A03C grows. Returns the address of the element at index (position - begin) / 4.
void func_08C2F2E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), position = argument(ctx, 1), value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 begin = word(rt, self);
    u32 end = word(rt, self + 4u);
    const u32 capacity = word(rt, self + 8u);
    const s32 index = signed_of(position - begin) >> 2;
    if (end != capacity && end == position) {
        if (end != 0u) {
            call(rt, ctx, 0x08A76ABCu, {end, value});
            end = word(rt, self + 4u);
            begin = word(rt, self);
        }
        put(rt, self + 4u, end + 4u);
    } else {
        call(rt, ctx, 0x08B8A03Cu, {self, position, value, end, argument(ctx, 4), begin});
        begin = word(rt, self);
    }
    give(ctx, begin + static_cast<u32>(index) * 4u);
}

// Finds the node for the key held by holder (a1) in the tree (a0), inserting one with 0x08C339E8 when the key is new;
// returns the node in v0 and in v1 the frame word whose low byte says whether it was inserted.
void func_08C33AE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    u32 node = word(rt, tree + 8u);
    u32 parent = tree + 4u;
    bool below = true;
    if (node != 0u) {
        const u32 key = word(rt, holder);
        while (true) {
            const u32 key_size = word(rt, key - 0xCu);
            put(rt, frame.at(4u), key_size);
            const u32 node_key = word(rt, node + 0x10u);
            const u32 node_size = word(rt, node_key - 0xCu);
            put(rt, frame.at(0u), node_size);
            const u32 shorter = node_size < key_size ? node_size : key_size;
            const u32 answer = call(rt, ctx, guest::memcmp, {key, node_key, shorter});
            const s32 order = signed_of(answer != 0u ? answer : key_size - node_size);
            below = order < 0;
            const u32 next = below ? word(rt, node + 8u) : word(rt, node + 0xCu);
            if (next == 0u) break;
            node = next;
        }
        parent = node;
    }
    u32 result = node;
    u32 inserted = 0u;
    if (below && parent == word(rt, tree + 0xCu)) {
        result = call(rt, ctx, 0x08C339E8u, {tree, 0u, parent, holder});
        inserted = 1u;
    } else {
        if (below) result = call(rt, ctx, 0x08B5F174u, {parent});
        const u32 key = word(rt, holder);
        const u32 node_key = word(rt, result + 0x10u);
        const u32 node_size = word(rt, node_key - 0xCu);
        put(rt, frame.at(0u), node_size);
        const u32 key_size = word(rt, key - 0xCu);
        put(rt, frame.at(4u), key_size);
        const u32 shorter = key_size < node_size ? key_size : node_size;
        const u32 answer = call(rt, ctx, guest::memcmp, {node_key, key, shorter});
        const s32 order = signed_of(answer != 0u ? answer : node_size - key_size);
        if (order < 0) {
            result = call(rt, ctx, 0x08C339E8u, {tree, 0u, parent, holder});
            inserted = 1u;
        }
    }
    put8(rt, frame.at(0xCu), inserted);
    give_pair(ctx, result, word(rt, frame.at(0xCu)));
}

} // namespace st_08C219C4
} // namespace gt::game

GT_DECOMP(0x08C29CA4u, gt::game::st_08C219C4::func_08C29CA4, gt::ReturnKind::Word);
GT_DECOMP(0x08C2F2E4u, gt::game::st_08C219C4::func_08C2F2E4, gt::ReturnKind::Word);
GT_DECOMP(0x08C33AE8u, gt::game::st_08C219C4::func_08C33AE8, gt::ReturnKind::Word);
