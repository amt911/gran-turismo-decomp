// Structured rewrites of functions from 08C7359C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C7359C {

using namespace gt::game::structured;

} // namespace st_08C7359C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C7359C;

// Searches the string a0 points to (length at -0xC) for the range [offset, offset + size) via
// 0x08B8D5D8(base + offset, end, value, size + value); returns the found address minus base, or -1 when the length is too
// small or the result is the end with size non-zero.
GT_FUNCTION(0x08C735D0u, find_substring_3, Word, (Game &game, Ptr<Object_08C735D0> slot, u32 value, u32 offset, u32 size)) {
    Frame frame(game, 0x10u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 base = slot->base;
    const u32 length = word(game, base - 0xCu);
    const u32 end = base + length;
    const u32 wanted = offset + size;
    if (length < wanted) {
        return 0xFFFFFFFFu;
    }
    const u32 found = search_subsequence(game, base + offset, end, value, size + value, 0x08B8D5C4u);
    if (found == end && size != 0u) {
        return 0xFFFFFFFFu;
    }
    return found - base;
}

} // namespace gt::game

