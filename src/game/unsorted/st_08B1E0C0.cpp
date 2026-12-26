// Structured rewrites of functions from 08B1E0C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the object at `self` (vtable 0x08CD9360), records `value` at +0xC and pushes its node at +4 onto the global
// list at 0x08D773E4. Returns the old list head in v0.
GT_FUNCTION(0x08B1E0C0u, func_08B1E0C0, Word, (Game &game, u32 self, u32 value)) {
    const u32 node = self + 4u;
    put(game, self, 0x08CD9360u);
    const u32 head = word(game, 0x08D773E4u);
    put(game, node + 4u, self);
    put(game, self + 4u, head);
    put(game, 0x08D773E4u, node);
    put(game, self + 0xCu, value);
    return head;
}

// Initialises the object at `self` (vtable 0x08CD9370), records `value` at +0xC, pushes its node at +4 onto the global
// list at 0x08D773E8, clears the byte at +0x10 and tail-calls 0x08B1E1C0.
GT_FUNCTION(0x08B1E2D4u, func_08B1E2D4, Void, (Game &game, u32 self, u32 value)) {
    const u32 node = self + 4u;
    put(game, self, 0x08CD9370u);
    const u32 head = word(game, 0x08D773E8u);
    put(game, node + 4u, self);
    put(game, self + 4u, head);
    put(game, 0x08D773E8u, node);
    put(game, self + 0xCu, value);
    put8(game, self + 0x10u, 0u);
    func_08B1E1C0(game, self);
}

// Same as 08B1E2D4: initialises `self` with vtable 0x08CD9370, links it into the list at 0x08D773E8, clears +0x10 and
// tail-calls 0x08B1E1C0.
GT_FUNCTION(0x08B1E304u, func_08B1E304, Word, (Game &game, u32 self, u32 value)) {
    const u32 node = self + 4u;
    put(game, self, 0x08CD9370u);
    const u32 head = word(game, 0x08D773E8u);
    put(game, node + 4u, self);
    put(game, self + 4u, head);
    put(game, 0x08D773E8u, node);
    put(game, self + 0xCu, value);
    put8(game, self + 0x10u, 0u);
    return func_08B1E1C0(game, self);
}

// Initialises the object at `self` (vtable 0x08CD9360), records `value` at +0xC and pushes its node at +4 onto the global
// list at 0x08D773E4. Returns the old list head in v0.
GT_FUNCTION(0x08B1E364u, func_08B1E364, Void, (Game &game, u32 self, u32 value)) {
    const u32 node = self + 4u;
    put(game, self, 0x08CD9360u);
    const u32 head = word(game, 0x08D773E4u);
    put(game, node + 4u, self);
    put(game, self + 4u, head);
    put(game, 0x08D773E4u, node);
    put(game, self + 0xCu, value);
}

// Tail-calls 0x08B1E484 with arguments (0, 0xFFFF).
GT_FUNCTION(0x08B1E510u, func_08B1E510, Word, (Game &game)) {
    return func_08B1E484(game, 0u, 0xFFFFu);
}

// Tail-calls 0x08B1E484 with arguments (1, 0xFFFF).
GT_FUNCTION(0x08B1E51Cu, func_08B1E51C, Word, (Game &game)) {
    return func_08B1E484(game, 1u, 0xFFFFu);
}

// Calls 0x08B61FC0 on the word at self+8 when set; then, when the object pointer at self is set, tail-calls its virtual
// at +4 with the object as argument, otherwise returns with the object pointer in v0.
GT_FUNCTION(0x08B1E9F0u, func_08B1E9F0, Void, (Game &game, u32 self)) {
    u32 target = 0u;
    u32 object = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 buffer = word(game, self + 8u);
        if (buffer != 0u) func_08B61FC0(game, buffer);
        object = word(game, self);
        if (object != 0u) target = word(game, word(game, object) + 4u);
    }
    if (object != 0u) call_address(game, target, {object});
}

// Tail-calls 0x08B1ED2C with arguments (1, 0xFFFF).
GT_FUNCTION(0x08B1ED54u, func_08B1ED54, Word, (Game &game)) {
    return func_08B1ED2C(game, 1u, 0xFFFFu);
}

// Wraps two queries on self+8 (0x08B34D40 then 0x08B34D80); returns 1 when the words at self match `expect_first` and
// `expect_second`, else 0.
GT_FUNCTION(0x08B1F4F4u, func_08B1F4F4, Word, (Game &game, u32 self, u32 expect_first, u32 expect_second)) {
    const u32 member = self + 8u;
    Frame frame(game, 0x20u);
    func_08B34D40(game, member);
    u32 same = 1u;
    if (word(game, self) != expect_first) {
        same = 0u;
    } else if (word(game, self + 4u) != expect_second) {
        same = 0u;
    }
    func_08B34D80(game, member);
    return same;
}

// Calls 0x08B34D40 on self+8, stores `first` at self and `second` at self+4, then tail-calls 0x08B34D80 on self+8.
GT_FUNCTION(0x08B1F6D8u, func_08B1F6D8, Void, (Game &game, u32 self, u32 first, u32 second)) {
    const u32 member = self + 8u;
    {
        Frame frame(game, 0x20u);
        func_08B34D40(game, member);
        put(game, self, first);
        put(game, self + 4u, second);
    }
    func_08B34D80(game, member);
}

// Inserts `node` before `before` in the list at `list`; with `before` null it tail-calls 0x08B1FBEC(list, node) instead.
// Returns the predecessor of the node.
GT_FUNCTION(0x08B1FC10u, func_08B1FC10, Void, (Game &game, u32 list, u32 before, u32 node)) {
    if (before == 0u) {
        func_08B1FBEC(game, list, node);
        return;
    }
    const u32 prev = word(game, before + 4u);
    put(game, node + 8u, before);
    put(game, node + 4u, prev);
    if (prev != 0u) put(game, prev + 8u, node);
    else put(game, list + 4u, node);
    put(game, before + 4u, node);
}

// Unless the byte at self+0xC is set, asks 0x08B20824(self, index+1) when index+1 is below the limit at self+8; returns
// the negated answer as a byte (1 when the call is not made or the flag is set).
GT_FUNCTION(0x08B20878u, func_08B20878, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (u8_at(game, self + 0xCu) == 0u) {
        const u32 next = word(game, self) + 1u;
        result = 1u;
        if (signed_of(next) < signed_of(word(game, self + 8u))) {
            const u32 answer = func_08B20824(game);
            result = (answer ^ 1u) & 0xFFu;
        }
    }
    return result;
}

} // namespace gt::game
