// Structured rewrites of functions from 088902EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up a0, a1, a2 with 0x0888FEF0; when found, notifies 0x088A6DE4(a2, byte-reversed word at found+4). Returns 1 if found, else 0.
GT_FUNCTION(0x088902ECu, func_088902EC, Word, (Game &game, u32 a0, u32 a1, u32 third)) {
    Frame frame(game, 0x10u);
    const u32 found = func_0888FEF0(game, a0, a1);
    if (found == 0u) {
        return 0u;
    }
    func_088A6DE4(game, third, __builtin_bswap32(word(game, found + 4u)));
    return 1u;
}

// For the three pointers at a0+0x44, +0x48 and +0x4C: each non-null one is passed to 0x0888F3E0 and then 0x08B64654.
GT_FUNCTION(0x08891014u, func_08891014, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 entry = word(game, self + 0x44u + index * 4u);
        if (entry != 0u) {
            func_0888F3E0(game);
            func_08B64654(game, entry);
        }
    }
}

// Returns 1 when the type byte at self+0x6C is not 1 or the word at self+0x50+4*self->[0x74] differs from 0x481907FF, else 0.
GT_FUNCTION(0x08891290u, func_08891290, Word, (Game &game, u32 self)) {
    if (u8_at(game, self + 0x6Cu) != 1u) {
        return 0u;
    }
    const u32 cell = word(game, self + word(game, self + 0x74u) * 4u + 0x50u);
    return cell != 0x481907FFu ? 1u : 0u;
}

// Resets the fields of the object at a0 to their defaults.
GT_FUNCTION(0x08891424u, func_08891424, Void, (Game &game, u32 self)) {
    put(game, self + 0x54u, 0x481907FFu);
    put8(game, self + 0x6Cu, 0u);
    put(game, self + 0x50u, 0x481907FFu);
    put(game, self + 0x5Cu, 0u);
    put(game, self + 0x60u, 0u);
    put8(game, self + 0x68u, 0u);
    put8(game, self + 0x69u, 0u);
}

// Tail-calls 0x08891BF8 with the object pointed to by a0.
GT_FUNCTION(0x08891C54u, func_08891C54, Void, (Game &game, u32 a0, u32 a1)) {
    func_08891BF8(game, word(game, a0), a1);
}

// Tail-calls 0x08892140 with the object pointed to by a0.
GT_FUNCTION(0x088921D8u, func_088921D8, Void, (Game &game, u32 a0)) {
    func_08892140(game, word(game, a0));
}

} // namespace gt::game
