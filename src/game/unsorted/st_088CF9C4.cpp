// Structured rewrites of functions from 088CF9C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088C.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If word[+0xC0] < word[+0x64] (signed) leaves v0 = 1, else calls 0x088CF978 then 0x088CF2CC(self, word[+0xB4], its
// result), stores that at +0xB4 and adds the float +0xD4 into +0xD0; always clears +0xD4 and +0xB8.
GT_FUNCTION(0x088CF9C4u, func_088CF9C4, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    if (s32_at(game, object + 0xC0u) < s32_at(game, object + 0x64u)) {
    } else {
        const u32 answer = func_088CF978(game, object);
        const u32 result = func_088CF2CC(game, object, word(game, object + 0xB4u), answer);
        put(game, object + 0xB4u, result);
        put_float(game, object + 0xD0u, float_at(game, object + 0xD0u) + float_at(game, object + 0xD4u));
    }
    put(game, object + 0xD4u, 0u);
    put(game, object + 0xB8u, 0u);
}

} // namespace gt::game
