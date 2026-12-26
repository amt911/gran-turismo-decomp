// Structured rewrites of functions from 08ABC5B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Virtual call (slot +0x30) on the object that *holder points to, or -1 when holder or the object is null.
GT_FUNCTION(0x08ABC5B0u, func_08ABC5B0, Word, (Game &game, u32 holder, u32 value)) {
    if (holder == 0u) {
        return 0xFFFFFFFFu;
    }
    const u32 object = word(game, holder);
    if (object == 0u) {
        return 0xFFFFFFFFu;
    }
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x30u);
    low_word_before(game, table);
    return call_address(game, method, {object, holder, value}).v0;
}

// Calls slot +0x28 on the first word of self; a null self returns untouched and a zero first word returns with v0 = 0.
GT_FUNCTION(0x08ABCC1Cu, func_08ABCC1C, Void, (Game &game, u32 self)) {
    if (self == 0u) return;
    const u32 child = word(game, self);
    if (child == 0u) return;
    const u32 table = word(game, child);
    call_address(game, word(game, table + 0x28u), {child, self});
}

// Tail-calls 0x08ABD144 with the pointer stored at 0x08CFFABC.
GT_FUNCTION(0x08ABD180u, func_08ABD180, Void, (Game &game)) {
    func_08ABD144(game, word(game, 0x08CFFABCu));
}

// Tail-calls 0x08ABD144 with the pointer stored at 0x08CFFAB8.
GT_FUNCTION(0x08ABD18Cu, func_08ABD18C, Void, (Game &game)) {
    func_08ABD144(game, word(game, 0x08CFFAB8u));
}

// Tail-calls 0x08ABD6BC with (1, 0xFFFF).
GT_FUNCTION(0x08ABD70Cu, func_08ABD70C, Word, (Game &game)) {
    return func_08ABD6BC(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08ABD6BC with (0, 0xFFFF).
GT_FUNCTION(0x08ABD718u, func_08ABD718, Word, (Game &game)) {
    return func_08ABD6BC(game, 0u, 0xFFFFu);
}

// Returns the 64-bit value stored at 0x08CDC588.
GT_FUNCTION(0x08ABD78Cu, func_08ABD78C, DoubleWord, (Game &game)) {
    return pair(word(game, 0x08CDC588u), word(game, 0x08CDC58Cu));
}

// Tail-calls 0x08ABDF94 with (1, 0xFFFF).
GT_FUNCTION(0x08ABDFF0u, func_08ABDFF0, Void, (Game &game)) {
    func_08ABDF94(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08ABDF94 with (0, 0xFFFF).
GT_FUNCTION(0x08ABDFFCu, func_08ABDFFC, Void, (Game &game)) {
    func_08ABDF94(game, 0u, 0xFFFFu);
}

// Initialises the structure at self with the value argument: sets its vtable and float field, clears the 16x4 word table at
// self+0x1C, calls 0x08B28DCC, 0x08ABF694 and the heap lock on self+0x11C, fills each row's first word with value, then unlocks.
GT_FUNCTION(0x08ABF30Cu, func_08ABF30C, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CD6390u);
    put_float(game, self + 8u, 1.0f);
    put(game, self + 4u, 0u);
    const u32 table = self + 0x1Cu;
    for (u32 row = 0u; row < 0x10u; ++row) {
        for (u32 column = 0u; column < 4u; ++column) put(game, table + 0x10u * row + 4u * column, 0u);
    }
    const u32 tail = table + 0x100u;
    func_08B28DCC(game, tail);
    func_08ABF694(game, self + 0x144u);
    put(game, self + 0x154u, 0u);
    gt_libc_page_heap_heap_lock(game, tail);
    for (u32 row = 0u; row < 0x10u; ++row) put(game, table + 0x10u * row, value);
    frame.close();
    gt_libc_page_heap_heap_unlock(game, tail);
}

// Unlinks the node at the index in header+0xC from the 8-byte node array at nodes: a null previous link (+0x18) means the
// header's head (+4) takes the next link (+0x1C) and vice versa with the header's tail (+8); then clears the node's links.
GT_FUNCTION(0x08ABF7ECu, func_08ABF7EC, Void, (Game &game, u32 header, u32 nodes)) {
    u32 index = word(game, header + 0xCu);
    u32 node = nodes + index * 8u;
    const u32 prev = word(game, node + 0x18u);
    if (prev != 0u) {
        put(game, prev + index * 8u + 0x1Cu, word(game, node + 0x1Cu));
        index = word(game, header + 0xCu);
    } else {
        put(game, header + 4u, word(game, node + 0x1Cu));
    }
    node = nodes + index * 8u;
    const u32 next = word(game, node + 0x1Cu);
    if (next != 0u) {
        put(game, next + index * 8u + 0x18u, word(game, node + 0x18u));
        index = word(game, header + 0xCu);
    } else {
        put(game, header + 8u, word(game, node + 0x18u));
    }
    const u32 cleared = nodes + index * 8u;
    put(game, cleared + 0x18u, 0u);
    put(game, cleared + 0x1Cu, 0u);
}

// Tail-calls 0x08B221B4 with the pointer at self+0x58, or returns 0 when it is null.
GT_FUNCTION(0x08ABFBA0u, func_08ABFBA0, Word, (Game &game, u32 self, u32 a1)) {
    const u32 object = word(game, self + 0x58u);
    if (object == 0u) return object;
    return func_08B221B4(game, object, a1);
}

} // namespace gt::game
