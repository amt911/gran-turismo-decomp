// Structured rewrites of functions from 088824B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// func_088824B8(self, value): calls 0x0888244C(word(self + 0xC), word(self + 8)), then stores the float value
// at +0x16F8 of the object word(self + 0xC).
GT_FUNCTION(0x088824B8u, func_088824B8, Void, (Game &game, u32 self, float value)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0x10u), bits_of(value));
    func_0888244C(game, word(game, self + 0xCu), word(game, self + 8u));
    const u32 object = word(game, self + 0xCu);
    put_float(game, object + 0x16F8u, float_of(word(game, frame.at(0x10u))));
}

// func_08884FE4(self): stores 1.0f at self+0x170 and returns it in f0.
GT_FUNCTION(0x08884FE4u, func_08884FE4, Void, (Game &game, u32 self)) {
    put_float(game, self + 0x170u, 1.0f);
}

// func_088854A8(self): returns the pair {u8 at (word(word(self+0xC)+0x40)->+0x30)+0x13, word at that +0x14}, or {0, 0} when either word is null.
GT_FUNCTION(0x088854A8u, func_088854A8, DoubleWord, (Game &game, u32 self)) {
    u32 low = 0u;
    u32 high = 0u;
    const u32 holder = word(game, word(game, self + 0xCu) + 0x40u);
    if (holder != 0u) {
        const u32 object = word(game, holder + 0x30u);
        high = word(game, object + 0x14u);
        low = u8_at(game, object + 0x13u);
    }
    return pair(low, high);
}

// func_08886E88(): returns the constant 60.0f in f0.
GT_FUNCTION(0x08886E88u, func_08886E88, Float, (Game &)) {
    return 60.0f;
}

// func_08886FCC(self): returns 4 when the byte at self+0xC is zero, else 1.
GT_FUNCTION(0x08886FCCu, func_08886FCC, Word, (Game &game, u32 a0)) {
    const u32 flag = u8_at(game, a0 + 0xCu);
    return flag == 0u ? 4u : 1u;
}

// func_08889D4C(holder, node): appends node to the list at word(holder) (tail at +4, head at +0, count at +8),
// clears node+4, returns node+4 (0 when node is null) and the new count in v1.
GT_FUNCTION(0x08889D4Cu, func_08889D4C, Word, (Game &game, u32 a0, u32 node)) {
    const u32 list = word(game, a0);
    const u32 tail = word(game, list + 4u);
    if (tail != 0u) {
        put(game, list + 4u, node);
        put(game, tail + 4u, node);
    } else {
        put(game, list + 4u, node);
        put(game, list, node);
    }
    const u32 link = node == 0u ? 0u : node + 4u;
    put(game, link, 0u);
    put(game, list + 8u, word(game, list + 8u) + 1u);
    return link;
}

// func_0888A23C(self, a1, a3): tail-calls 0x0888A0F4(node+8, a1, node, a3) with node = word(self).
GT_FUNCTION(0x0888A23Cu, func_0888A23C, Word, (Game &game, u32 a0, u32 a1, u32, u32 a3)) {
    const u32 node = word(game, a0);
    return func_0888A0F4(game, node + 8u, a1, node, a3);
}

// func_0888B29C(self): builds a 0x18-byte record in the frame (0x1B, 0, 0, 0, byte 0) and calls 0x088936A4(word(self+0x18), record).
GT_FUNCTION(0x0888B29Cu, func_0888B29C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0xB0u);
    put(game, frame.at(0u), 0x1Bu);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    put8(game, frame.at(0x14u), 0u);
    return func_088936A4(game, word(game, self + 0x18u), frame.at(0u));
}

} // namespace gt::game
