// Structured rewrites of functions from 08C7359C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Address of the character at `position` in the string object (character data pointer at +0, length at data - 0xC).
// A position not below the length calls the out-of-range thrower 0x08B5AEDC with the text at 0x08CB581C.
GT_FUNCTION(0x08C7359Cu, func_08C7359C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 data = word(game, a0);
    const u32 position = a1;
    Frame frame(game, 0x10u);
    const Saved callers(game, frame, {{31u, 0x0u}});
    if (position < word(game, data - 0xCu)) {
        return data + position;
    }
    throw_out_of_range(game, text_08CB581C);  // does not come back
    return 0u;
}

} // namespace gt::game

