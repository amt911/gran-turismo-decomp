// Structured rewrites of functions from 088858B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = this, f12 = scale: 0x08885994(this->+0xC, this->+8), then finishes with the tail call 0x08884C80(this->+0xC, scale).
GT_FUNCTION(0x08885B50u, func_08885B50, Void, (Game &game, u32 self, float scale)) {
    Frame frame(game, 0x20u);
    func_08885994(game, word(game, self + 0xCu), word(game, self + 8u));
    {
        const u32 held = word(game, self + 0xCu);
        frame.close();
        func_08884C80(game, held, scale);
        (void)scale;  // the scale (f12) is passed on by the tail call's caller convention
    }
}

// a0 = this: destroys the members at +0x190 and +0x194 through their virtual +0x2C, runs the base teardown 0x08884B98,
// frees the blocks behind +0x188 and +0x184, releases the reference at +0x6C and finally destroys the sub-object at +0x50.
GT_FUNCTION(0x08885CECu, func_08885CEC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    u32 member = word(game, self + 0x190u);
    if (member != 0u) {
        call_virtual(game, member, 0x2Cu, {member});
        put(game, self + 0x190u, 0u);
    }
    member = word(game, self + 0x194u);
    if (member != 0u) {
        call_virtual(game, member, 0x2Cu, {member});
        put(game, self + 0x194u, 0u);
    }
    func_08884B98(game, self);
    const u32 empty = 0x08D75298u;
    u32 block = word(game, self + 0x188u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(func_08B60804(game, block - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B93554(game, block - 0xCu);
        }
    }
    block = word(game, self + 0x184u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(func_08B60804(game, block - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B93554(game, block - 0xCu);
        }
    }
    release_block(game, word(game, self + 0x6Cu));
    put(game, self + 0x50u, 0x08CC1798u);
    func_08AF86DC(game, self + 0x50u);
}

// a0 = this: stores vtable 0x08CC16E8, runs 0x0888598C(this), releases the object at +0xC (0x08885CEC, 0x08B64654), clears
// +0xC, stores vtable 0x08CBF428 and finishes with the tail call 0x08B64654(this).
GT_FUNCTION(0x08885E48u, func_08885E48, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC16E8u);
    func_0888598C(game, self);
    const u32 held = word(game, self + 0xCu);
    if (held != 0u) {
        func_08885CEC(game, held);
        func_08B64654(game, held);
    }
    put(game, self + 0xCu, 0u);
    put(game, self, 0x08CBF428u);
    frame.close();
    func_08B64654(game, self);
}

// a0 = this: stores vtable 0x08CC16E8, runs 0x0888598C(this), releases the object at +0xC (0x08885CEC, 0x08B64654), clears
// +0xC, stores vtable 0x08CBF428 (also left in v0).
GT_FUNCTION(0x08885F14u, func_08885F14, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC16E8u);
    func_0888598C(game, self);
    const u32 held = word(game, self + 0xCu);
    if (held != 0u) {
        func_08885CEC(game, held);
        func_08B64654(game, held);
    }
    put(game, self + 0xCu, 0u);
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

// Tail-calls the virtual method at vtable slot +0x18 of the member object at a0+4.
GT_FUNCTION(0x08886EDCu, func_08886EDC, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 4u);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x18u);
    return call_pointer(game, target, {object}).v0;
}

// Tail-calls the virtual method at vtable slot +0x1C of the member object at a0+4.
GT_FUNCTION(0x08886EF4u, func_08886EF4, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 4u);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x1Cu);
    return call_pointer(game, target, {object}).v0;
}

// Tail-calls the virtual method at vtable slot +0x20 of the member object at a0+4.
GT_FUNCTION(0x08886F0Cu, func_08886F0C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 4u);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x20u);
    return call_pointer(game, target, {object}).v0;
}

// Tail-calls the virtual method at vtable slot +0x24 of the member object at a0+4.
GT_FUNCTION(0x08886F24u, func_08886F24, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 4u);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x24u);
    return call_pointer(game, target, {object}).v0;
}

// Tail-calls the virtual method at vtable slot +0x28 of the member object at a0+4.
GT_FUNCTION(0x08886F3Cu, func_08886F3C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 4u);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x28u);
    return call_pointer(game, target, {object}).v0;
}

// Tail-calls the virtual method at vtable slot +0x10 of the member object at a0+4.
GT_FUNCTION(0x08886F5Cu, func_08886F5C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 4u);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x10u);
    return call_pointer(game, target, {object}).v0;
}

// Copies the pair 0x08887094(a1, a2) returns into *a0 (word and shared pointer), retaining the shared pointer; returns a0.
GT_FUNCTION(0x08887180u, func_08887180, Word, (Game &game, u32 out, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 answer = func_08887094(game, a1, a2);
    const u32 source = answer;
    put(game, out, word(game, source));
    const u32 shared = word(game, source + 4u);
    put(game, out + 4u, shared);
    retain_block(game, shared);
    return out;
}

} // namespace gt::game
