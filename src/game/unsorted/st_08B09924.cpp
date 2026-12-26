// Structured rewrites of functions from 08B09924 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08B7C830 with the word at *a0 plus 4, the caller's a1 and selector 9.
GT_FUNCTION(0x08B09924u, func_08B09924, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    return static_cast<u32>(func_08B7C830(game, object + 4u, a1, 9u));
}

// Tail-calls 0x08B7C830 with the word at *a0 plus 0xE, the caller's a1 and selector 9.
GT_FUNCTION(0x08B09934u, func_08B09934, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    return static_cast<u32>(func_08B7C830(game, object + 0xEu, a1, 9u));
}

// Tail-calls 0x08B7C830 with the word at *a0 plus 0x18, the caller's a1 and selector 0x17.
GT_FUNCTION(0x08B09944u, func_08B09944, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    return static_cast<u32>(func_08B7C830(game, object + 0x18u, a1, 0x17u));
}

// Tail-calls 0x08B7C830 with the word at *a0 plus 0x30, the caller's a1 and selector 0x7F.
GT_FUNCTION(0x08B09954u, func_08B09954, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    return static_cast<u32>(func_08B7C830(game, object + 0x30u, a1, 0x7Fu));
}

// Tail-calls 0x08B7C830 with the word at *a0 plus 0xB0, the caller's a1 and selector 2.
GT_FUNCTION(0x08B09964u, func_08B09964, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    return static_cast<u32>(func_08B7C830(game, object + 0xB0u, a1, 2u));
}

// Stores `value` (a2, 1 when zero) into slot `index` (a1) of the words at +0xC4 of the object at *a0 when index < 4.
GT_FUNCTION(0x08B0997Cu, func_08B0997C, Void, (Game &game, u32 holder, u32 index, u32 a2)) {
    const u32 value = a2 != 0u ? a2 : 1u;
    if (index >= 4u) {
        return;
    }
    const u32 slot = word(game, holder) + index * 4u;
    put(game, slot + 0xC4u, value);
}

} // namespace gt::game
