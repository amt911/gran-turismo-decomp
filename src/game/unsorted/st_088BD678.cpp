// Structured rewrites of functions from 088BD678 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088C.hpp"
#include "gt/functions/088B.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Float-returning leaf: when 088BBC40(x) holds it tail-calls 088BD574(x), otherwise returns 0.0.
GT_FUNCTION(0x088BD678u, func_088BD678, Float, (Game &game, u32, u32 x)) {
    Frame frame(game, 0x10u);
    const u32 held = func_088BBC40(game, x);
    frame.close();
    return held != 0u ? func_088BD574(game, x) : 0.0f;
}

} // namespace gt::game

namespace gt::game {

using namespace structured;

// Tail-calls 088C35F0(1, 0xFFFF).
GT_FUNCTION(0x088C36D8u, func_088C36D8, Word, (Game &game)) {
    return func_088C35F0(game, 1u, 0xFFFFu);
}

// Tail-calls 088C4910(1, 0xFFFF).
GT_FUNCTION(0x088C49E4u, func_088C49E4, Word, (Game &game)) {
    return func_088C4910(game, 1u, 0xFFFFu);
}

// Tail-calls 088C4BA4(self, 50) when the byte at +3 of the object at self->+8 is 2 and the byte at +0x96 of self->+0x18
// is set, else 088C4BA4(self, 0).
GT_FUNCTION(0x088C4D28u, func_088C4D28, Void, (Game &game, u32 self)) {
    const s32 kind = s8_at(game, word(game, self + 0x8u) + 0x3u);
    u32 amount = 0u;
    if (kind == 2) {
        if (u8_at(game, word(game, self + 0x18u) + 0x96u) != 0u) amount = 50u;
    }
    func_088C4BA4(game, self, amount);
}

// Returns the word at the object stored at *(self+0x10)+4*index, i.e. *(*(self+0x10)+4*index).
GT_FUNCTION(0x088C547Cu, func_088C547C, Word, (Game &game, u32 self, u32 index)) {
    const u32 entry = word(game, word(game, self + 0x10u) + index * 4u);
    return word(game, entry);
}

// Returns the word at *(self+0x10)+4*index plus 0x40.
GT_FUNCTION(0x088C5494u, func_088C5494, Word, (Game &game, u32 self, u32 index)) {
    return word(game, word(game, self + 0x10u) + index * 4u) + 0x40u;
}

// Calls 088C541C(self, 4); returns 0 when it returns null, else the word it points to minus 6 when that word is 7 or more.
GT_FUNCTION(0x088C55C4u, func_088C55C4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 result = func_088C541C(game, self, 4u);
    if (result == 0u) {
        return 0u;
    }
    const u32 value = word(game, result);
    if (static_cast<s32>(value) < 7) {
        return 0u;
    }
    return value - 6u;
}

// Tail-calls 088C7C40(0, 0xFFFF).
GT_FUNCTION(0x088C7D38u, func_088C7D38, Word, (Game &game)) {
    return func_088C7C40(game, 0u, 0xFFFFu);
}

// Tail-calls 088C7C40(1, 0xFFFF).
GT_FUNCTION(0x088C7D44u, func_088C7D44, Word, (Game &game)) {
    return func_088C7C40(game, 1u, 0xFFFFu);
}

// Tail-calls 088C97DC(0, 0xFFFF).
GT_FUNCTION(0x088C98D8u, func_088C98D8, Word, (Game &game)) {
    return func_088C97DC(game, 0u, 0xFFFFu);
}

} // namespace gt::game
