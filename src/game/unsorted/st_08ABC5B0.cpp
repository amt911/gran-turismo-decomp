// Structured rewrites of functions from 08ABC5B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABC5B0 {

using namespace gt::game::structured;

// Virtual call (slot +0x30) on the object that *holder points to, or -1 when holder or the object is null.
void func_08ABC5B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    if (holder == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 object = word(rt, holder);
    if (object == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x30u);
    give(ctx, table);
    tail_call(ctx, method, {object, holder, value});
}

// Calls slot +0x28 on the first word of self; a null self returns untouched and a zero first word returns with v0 = 0.
void func_08ABCC1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    if (self == 0u) return;
    const u32 child = word(rt, self);
    give(ctx, child);
    if (child == 0u) return;
    const u32 table = word(rt, child);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x28u), {child, self});
}

// Tail-calls 0x08ABD144 with the pointer stored at 0x08CFFABC.
void func_08ABD180(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08ABD144u, {word(rt, 0x08CFFABCu)});
}

// Tail-calls 0x08ABD144 with the pointer stored at 0x08CFFAB8.
void func_08ABD18C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08ABD144u, {word(rt, 0x08CFFAB8u)});
}

// Tail-calls 0x08ABD6BC with (1, 0xFFFF).
void func_08ABD70C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ABD6BCu, {1u, 0xFFFFu});
}

// Tail-calls 0x08ABD6BC with (0, 0xFFFF).
void func_08ABD718(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ABD6BCu, {0u, 0xFFFFu});
}

// Returns the 64-bit value stored at 0x08CDC588.
void func_08ABD78C(Runtime &rt, AllegrexContext &ctx) {
    give_pair(ctx, word(rt, 0x08CDC588u), word(rt, 0x08CDC58Cu));
}

// Tail-calls 0x08ABDF94 with (1, 0xFFFF).
void func_08ABDFF0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ABDF94u, {1u, 0xFFFFu});
}

// Tail-calls 0x08ABDF94 with (0, 0xFFFF).
void func_08ABDFFC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ABDF94u, {0u, 0xFFFFu});
}

// Initialises the structure at self with the value argument: sets its vtable and float field, clears the 16x4 word table at
// self+0x1C, calls 0x08B28DCC, 0x08ABF694 and the heap lock on self+0x11C, fills each row's first word with value, then unlocks.
void func_08ABF30C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CD6390u);
    give_float(ctx, 1.0f);
    put_float(rt, self + 8u, 1.0f);
    put(rt, self + 4u, 0u);
    const u32 table = self + 0x1Cu;
    for (u32 row = 0u; row < 0x10u; ++row) {
        for (u32 column = 0u; column < 4u; ++column) put(rt, table + 0x10u * row + 4u * column, 0u);
    }
    const u32 tail = table + 0x100u;
    call(rt, ctx, 0x08B28DCCu, {tail});
    call(rt, ctx, 0x08ABF694u, {self + 0x144u});
    put(rt, self + 0x154u, 0u);
    call(rt, ctx, guest::heap_lock, {tail});
    for (u32 row = 0u; row < 0x10u; ++row) put(rt, table + 0x10u * row, value);
    give(ctx, tail);
    tail_call(ctx, guest::heap_unlock, {tail});
}

// Unlinks the node at the index in header+0xC from the 8-byte node array at nodes: a null previous link (+0x18) means the
// header's head (+4) takes the next link (+0x1C) and vice versa with the header's tail (+8); then clears the node's links.
void func_08ABF7EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 header = argument(ctx, 0);
    const u32 nodes = argument(ctx, 1);
    u32 index = word(rt, header + 0xCu);
    u32 node = nodes + index * 8u;
    const u32 prev = word(rt, node + 0x18u);
    if (prev != 0u) {
        put(rt, prev + index * 8u + 0x1Cu, word(rt, node + 0x1Cu));
        index = word(rt, header + 0xCu);
    } else {
        put(rt, header + 4u, word(rt, node + 0x1Cu));
    }
    node = nodes + index * 8u;
    const u32 next = word(rt, node + 0x1Cu);
    if (next != 0u) {
        put(rt, next + index * 8u + 0x18u, word(rt, node + 0x18u));
        index = word(rt, header + 0xCu);
    } else {
        put(rt, header + 8u, word(rt, node + 0x18u));
    }
    const u32 cleared = nodes + index * 8u;
    put(rt, cleared + 0x18u, 0u);
    put(rt, cleared + 0x1Cu, 0u);
    give(ctx, cleared);
}

// Tail-calls 0x08B221B4 with the pointer at self+0x58, or returns 0 when it is null.
void func_08ABFBA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 0x58u);
    give(ctx, object);
    if (object == 0u) return;
    tail_call(ctx, 0x08B221B4u, {object});
}

} // namespace st_08ABC5B0
} // namespace gt::game

GT_DECOMP(0x08ABC5B0u, gt::game::st_08ABC5B0::func_08ABC5B0, gt::ReturnKind::Word);
GT_DECOMP(0x08ABCC1Cu, gt::game::st_08ABC5B0::func_08ABCC1C, gt::ReturnKind::Word);
GT_DECOMP(0x08ABD180u, gt::game::st_08ABC5B0::func_08ABD180, gt::ReturnKind::Word);
GT_DECOMP(0x08ABD18Cu, gt::game::st_08ABC5B0::func_08ABD18C, gt::ReturnKind::Word);
GT_DECOMP(0x08ABD70Cu, gt::game::st_08ABC5B0::func_08ABD70C, gt::ReturnKind::Word);
GT_DECOMP(0x08ABD718u, gt::game::st_08ABC5B0::func_08ABD718, gt::ReturnKind::Word);
GT_DECOMP(0x08ABD78Cu, gt::game::st_08ABC5B0::func_08ABD78C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08ABDFF0u, gt::game::st_08ABC5B0::func_08ABDFF0, gt::ReturnKind::Word);
GT_DECOMP(0x08ABDFFCu, gt::game::st_08ABC5B0::func_08ABDFFC, gt::ReturnKind::Word);
GT_DECOMP(0x08ABF30Cu, gt::game::st_08ABC5B0::func_08ABF30C, gt::ReturnKind::Word);
GT_DECOMP(0x08ABF7ECu, gt::game::st_08ABC5B0::func_08ABF7EC, gt::ReturnKind::Word);
GT_DECOMP(0x08ABFBA0u, gt::game::st_08ABC5B0::func_08ABFBA0, gt::ReturnKind::Word);
