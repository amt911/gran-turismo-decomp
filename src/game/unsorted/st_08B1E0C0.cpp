// Structured rewrites of functions from 08B1E0C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08B1E0C0u, func_08B1E0C0, Word, (Game &game, Ptr<Object_08B1E0C0> self, u32 value)) {
    const Ptr<Object_08B1E0C0_node> node = address_of(self->f4);
    self->f0 = 0x08CD9360u;
    const u32 head = word(game, 0x08D773E4u);
    node->f4 = self;
    self->f4.f0 = head;
    put(game, 0x08D773E4u, node);
    self->fC = value;
    return head;
}

// Initialises the object at `self` (vtable 0x08CD9370), records `value` at +0xC, pushes its node at +4 onto the global
// list at 0x08D773E8, clears the byte at +0x10 and tail-calls 0x08B1E1C0.
GT_FUNCTION(0x08B1E2D4u, func_08B1E2D4, Void, (Game &game, Ptr<Object_08B1E11C> self, u32 value)) {
    const Ptr<Object_08B1E1E0_node> node = address_of(self->f4);
    self->f0 = 0x08CD9370u;
    const u32 head = word(game, 0x08D773E8u);
    node->f4 = self;
    self->f4.f0 = head;
    put(game, 0x08D773E8u, node);
    self->fC = value;
    self->f10 = 0u;
    func_08B1E1C0(game, self);
}

// Same as 08B1E2D4: initialises `self` with vtable 0x08CD9370, links it into the list at 0x08D773E8, clears +0x10 and
// tail-calls 0x08B1E1C0.
GT_FUNCTION(0x08B1E304u, func_08B1E304, Word, (Game &game, Ptr<Object_08B1E11C> self, u32 value)) {
    const Ptr<Object_08B1E1E0_node> node = address_of(self->f4);
    self->f0 = 0x08CD9370u;
    const u32 head = word(game, 0x08D773E8u);
    node->f4 = self;
    self->f4.f0 = head;
    put(game, 0x08D773E8u, node);
    self->fC = value;
    self->f10 = 0u;
    return func_08B1E1C0(game, self);
}

// Initialises the object at `self` (vtable 0x08CD9360), records `value` at +0xC and pushes its node at +4 onto the global
// list at 0x08D773E4. Returns the old list head in v0.
GT_FUNCTION(0x08B1E364u, func_08B1E364, Void, (Game &game, Ptr<Object_08B1E0C0> self, u32 value)) {
    const Ptr<Object_08B1E0C0_node> node = address_of(self->f4);
    self->f0 = 0x08CD9360u;
    const u32 head = word(game, 0x08D773E4u);
    node->f4 = self;
    self->f4.f0 = head;
    put(game, 0x08D773E4u, node);
    self->fC = value;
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
GT_FUNCTION(0x08B1E9F0u, func_08B1E9F0, Void, (Game &game, Ptr<Object_08B1E97C> self)) {
    u32 target = 0u;
    Ptr<Object_08B1E9F0_object> object = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 buffer = self->f8;
        if (buffer != 0u) func_08B61FC0(game, buffer);
        object = self->f0;
        if (object != 0u) target = object->f0->f4;
    }
    if (object != 0u) call_address(game, target, {object});
}

// Tail-calls 0x08B1ED2C with arguments (1, 0xFFFF).
GT_FUNCTION(0x08B1ED54u, func_08B1ED54, Word, (Game &game)) {
    return func_08B1ED2C(game, 1u, 0xFFFFu);
}

// Wraps two queries on self+8 (0x08B34D40 then 0x08B34D80); returns 1 when the words at self match `expect_first` and
// `expect_second`, else 0.
GT_FUNCTION(0x08B1F4F4u, func_08B1F4F4, Word, (Game &game, Ptr<Object_08B1F1C4> self, u32 expect_first, u32 expect_second)) {
    const Ptr<Object_08B2C2C8> member = address_of(self->f8);
    Frame frame(game, 0x20u);
    func_08B34D40(game, member);
    u32 same = 1u;
    if (self->f0 != expect_first) {
        same = 0u;
    } else if (self->f4 != expect_second) {
        same = 0u;
    }
    func_08B34D80(game, member);
    return same;
}

// Calls 0x08B34D40 on self+8, stores `first` at self and `second` at self+4, then tail-calls 0x08B34D80 on self+8.
GT_FUNCTION(0x08B1F6D8u, func_08B1F6D8, Void, (Game &game, Ptr<Object_08B19FF4> self, u32 first, u32 second)) {
    const Ptr<Object_08B2C2C8> member = address_of(self->f8);
    {
        Frame frame(game, 0x20u);
        func_08B34D40(game, member);
        self->f0 = first;
        self->f4 = second;
    }
    func_08B34D80(game, member);
}

// Inserts `node` before `before` in the list at `list`; with `before` null it tail-calls 0x08B1FBEC(list, node) instead.
// Returns the predecessor of the node.
GT_FUNCTION(0x08B1FC10u, func_08B1FC10, Void, (Game &game, Ptr<Object_08B1FC10> list, Ptr<Object_0886B5A4> before, Ptr<Object_0886B5A4> node)) {
    if (before == 0u) {
        func_08B1FBEC(game, pointer_cast<Object_08B1F928>(list), node);
        return;
    }
    const Ptr<Object_0886B5A4> prev = before->f4;
    node->f8 = before;
    node->f4 = prev;
    if (prev != 0u) prev->f8 = node;
    else list->f4 = node;
    before->f4 = node;
}

// Unless the byte at self+0xC is set, asks 0x08B20824(self, index+1) when index+1 is below the limit at self+8; returns
// the negated answer as a byte (1 when the call is not made or the flag is set).
GT_FUNCTION(0x08B20878u, func_08B20878, Word, (Game &game, Ptr<Object_08B20878> self)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (self->fC == 0u) {
        const u32 next = self->f0 + 1u;
        result = 1u;
        if (signed_of(next) < signed_of(self->f8)) {
            const u32 answer = func_08B20824(game);
            result = (answer ^ 1u) & 0xFFu;
        }
    }
    return result;
}

} // namespace gt::game
