// Structured rewrites of functions from 0888FEB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up a byte-swapped word in the table at +0xDC of the object that 0x0888F550 returns for
// argument 0, at entry (argument 1 << 5); the word is byte-swapped too.
GT_FUNCTION(0x0888FEB4u, func_0888FEB4, Word, (Game &game, u32 a0, u32 index)) {
    const u32 base = [&] {
        Frame frame(game, 0x10u);
        return func_0888F550(game, a0);
    }();
    const u32 table = __builtin_bswap32(word(game, base + 0xDCu));
    const u32 result = __builtin_bswap32(word(game, table + (index << 5)));
    return result;
}

} // namespace gt::game
