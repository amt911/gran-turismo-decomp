// Structured rewrites of functions from 08A0761C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets bit 4 of the word at self+0x1A0 to whether the floats at self+0x16C and self+0x18C are both 1.0f.
// Returns the updated word.
GT_FUNCTION(0x08A0761Cu, func_08A0761C, Word, (Game &game, u32 self)) {
    const bool both = float_at(game, self + 0x16Cu) == 1.0f && float_at(game, self + 0x18Cu) == 1.0f;
    const u32 flags = with_bit_field(word(game, self + 0x1A0u), both ? 1u : 0u, 4u, 1u);
    put(game, self + 0x1A0u, flags);
    return flags;
}

// self: if the object returned by 0x08C12FF8 has a non-zero field at +0x14, return;
// otherwise tail-call 0x0896BA38(self).
GT_FUNCTION(0x08A08EF8u, func_08A08EF8, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 object = func_08C12FF8(game);
        if (word(game, object + 0x14u) != 0u) return object;
    }
    return func_0896BA38(game, self);
}

// Tail-calls 0x08A08F7C with the object stored at global 0x08CF5E44.
GT_FUNCTION(0x08A09268u, func_08A09268, Word, (Game &game)) {
    return func_08A08F7C(game, word(game, 0x08CF5E44u));
}

// self: stores 1.0f at self+0, +4, +8, +0xC and -1 at self+0x10, then jumps to 0x08A0B09C.
GT_FUNCTION(0x08A0B0CCu, func_08A0B0CC, Void, (Game &game, u32 self, u32 a1)) {
    put_float(game, self, 1.0f);
    put_float(game, self + 4u, 1.0f);
    put_float(game, self + 8u, 1.0f);
    put_float(game, self + 0xCu, 1.0f);
    put(game, self + 0x10u, 0xFFFFFFFFu);
    func_08A0B09C(game, self, a1);
}

// self: stores 1.0f at self+0, +4, +8, +0xC and -1 at self+0x10, then jumps to 0x08A0B09C.
GT_FUNCTION(0x08A0B0F0u, func_08A0B0F0, Void, (Game &game, u32 self, u32 a1)) {
    put_float(game, self, 1.0f);
    put_float(game, self + 4u, 1.0f);
    put_float(game, self + 8u, 1.0f);
    put_float(game, self + 0xCu, 1.0f);
    put(game, self + 0x10u, 0xFFFFFFFFu);
    func_08A0B09C(game, self, a1);
}

// Tail-calls 0x08A0BADC(1, 0xFFFF).
GT_FUNCTION(0x08A0BB2Cu, func_08A0BB2C, Word, (Game &game)) {
    return func_08A0BADC(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A0BF5C with the object stored at global 0x08CF5FD8.
GT_FUNCTION(0x08A0C054u, func_08A0C054, Word, (Game &game)) {
    return func_08A0BF5C(game, word(game, 0x08CF5FD8u));
}

// Tail-calls 0x08A0C124(1, 0xFFFF).
GT_FUNCTION(0x08A0C174u, func_08A0C174, Word, (Game &game)) {
    return func_08A0C124(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A0C338 with the object stored at global 0x08CF5FF4.
GT_FUNCTION(0x08A0C418u, func_08A0C418, Word, (Game &game)) {
    return func_08A0C338(game, word(game, 0x08CF5FF4u));
}

// Tail-calls 0x08A0C580(1, 0xFFFF).
GT_FUNCTION(0x08A0C5D0u, func_08A0C5D0, Word, (Game &game)) {
    return func_08A0C580(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A0C794 with the object stored at global 0x08CF6010.
GT_FUNCTION(0x08A0C874u, func_08A0C874, Word, (Game &game)) {
    return func_08A0C794(game, word(game, 0x08CF6010u));
}

} // namespace gt::game
