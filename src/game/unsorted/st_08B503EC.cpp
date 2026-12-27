// Structured rewrites of functions from 08B503EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B503EC {

using namespace gt::game::structured;

} // namespace st_08B503EC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B503EC;

// Evaluates 0x08B503AC(index, a, b, d) for the two indices (a1, a2): a tail call when their sum is even, else the call
// with the float result negated.
GT_FUNCTION(0x08B503ECu, func_08B503EC, Float, (Game &game, u32 a0, u32 index_a, u32 index_b)) {
    if (((index_a + index_b) & 1u) == 0u) {
        return func_08B503AC(game, a0, index_a, index_b);
    }
    Frame frame(game, 0x10u);
    const float result = func_08B503AC(game, a0, index_a, index_b);
    return -result;
}

// Same as 0x08B503EC with worker 0x08B504F4.
GT_FUNCTION(0x08B50660u, func_08B50660, Float, (Game &game, u32 a0, u32 index_a, u32 index_b)) {
    if (((index_a + index_b) & 1u) == 0u) {
        return func_08B504F4(game, a0, index_a, index_b);
    }
    Frame frame(game, 0x10u);
    const float result = func_08B504F4(game, a0, index_a, index_b);
    return -result;
}

// Same as 0x08B503EC with worker 0x08B507FC.
GT_FUNCTION(0x08B50900u, func_08B50900, Float, (Game &game, u32 a0, u32 index_a, u32 index_b)) {
    if (((index_a + index_b) & 1u) == 0u) {
        return func_08B507FC(game, a0, index_a, index_b);
    }
    Frame frame(game, 0x10u);
    const float result = func_08B507FC(game, a0, index_a, index_b);
    return -result;
}

// Classifies the 16-bit value at a1: 0x3C00 -> 3, 0x003C -> 2, 0xFEFF -> 2, 0xFFFE -> 3, anything else -> 1.
GT_FUNCTION(0x08B51508u, func_08B51508, Word, (Game &game, u32, u32 a1)) {
    const u32 value = u16_at(game, a1);
    if (value == 0x3C00u) {
        return 3u;
    }
    if (value < 0x3C01u) {
        return value == 0x3Cu ? 2u : 1u;
    }
    if (value == 0xFEFFu) {
        return 2u;
    }
    return value == 0xFFFEu ? 3u : 1u;
}

// Calls 0x08B52148 with the word at object+0xC20 and 0x3E; returns its result.
GT_FUNCTION(0x08B51754u, func_08B51754, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    return func_08B52148(game, word(game, object + 0xC20u), 0x3Eu);
}

// Tail call to 0x08B51898(1, 0xFFFF).
GT_FUNCTION(0x08B518DCu, func_08B518DC, Word, (Game &game)) {
    return func_08B51898(game, 1u, 0xFFFFu);
}

// Tail call to 0x08B51898(0, 0xFFFF).
GT_FUNCTION(0x08B518E8u, func_08B518E8, Word, (Game &game)) {
    return func_08B51898(game, 0u, 0xFFFFu);
}

// Runs the token loop over state[0xC20] (a0): returns 1 unless state[0x14] == 1; reports text between '<' tokens to
// state[0xC], dispatches '!' to 0x08B51774, '?' to 0x08B51754 and other tokens to 0x08B51BF8 (depth +-1, 0 -> 5) plus
// 0x08B518F4; codes 0 (no token), 2 (no token after '<'), 3, 4, 5 as noted.
GT_FUNCTION(0x08B51D60u, func_08B51D60, Word, (Game &game, u32 state)) {
    Frame frame(game, 0x20u);
    if (word(game, state + 0x14u) != 1u) {
        return 1u;
    }
    u32 fresh = 1u;
    u32 position = 0u;
    s32 depth = 0;
    for (;;) {
        const u32 token = func_08B51F38(game, word(game, state + 0xC20u));
        if (token == 0u) {
            return 0u;
        }
        const u32 text = word(game, state + 0xC20u);
        const u32 last = word(game, text + 0x20u) - 1u;
        s32 kind = 0;
        if (u8_at(game, token + 0xCu) != 0u) kind = s8_at(game, token + 0x04u);
        if (fresh != 0u) position = last;
        fresh = 0u;
        if (kind != 0x3C) continue;
        if (depth > 0 && position != last) {
            const u32 callback = word(game, state + 0xCu);
            if (callback != 0u) call_pointer(game, callback, {word(game, state + 0x10u), position, last - position});
        }
        const u32 next = func_08B51F38(game, word(game, state + 0xC20u));
        if (next == 0u) {
            return 2u;
        }
        s32 next_kind = 0;
        if (u8_at(game, next + 0xCu) != 0u) next_kind = s8_at(game, next + 0x04u);
        if (next_kind == 0x21) {
            if (func_08B51774(game, state) == 0u) {
                return 4u;
            }
        } else if (next_kind == 0x3F) {
            if (func_08B51754(game, state) == 0u) {
                return 3u;
            }
        } else {
            const u32 code = func_08B51BF8(game, state);
            if (code == 1u) {
                depth += 1;
            } else if (code == 2u) {
                depth -= 1;
            } else if (code == 0u) {
                return 5u;
            }
            func_08B518F4(game, state);
        }
        fresh = 1u;
    }
}

} // namespace gt::game

