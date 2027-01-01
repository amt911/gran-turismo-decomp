// Structured rewrites of functions from 08C74110 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "game_exception.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Compare member (a0 = string, a1 = position, a2 = count, a3 = other characters, t0 = their number): a position past
// the length throws 0x08B5AEDC(0x08CB5830); 0x08B36170 compares the smaller of count and number, and a zero answer
// yields cut - number.
GT_FUNCTION(0x08C741BCu, func_08C741BC, Word, (Game &game, u32 string, u32 position, u32 count, u32 other, u32 number, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x20u);
    const Saved callers(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 data = word(game, string);
    const u32 length = word(game, data - 0xCu);
    put(game, frame.at(0u), count);
    put(game, frame.at(4u), number);
    if (length < position) {
        leave_through(game, frame, throw_out_of_range_address, 0x08C74240u, {text_08CB5830});  // the out-of-range throw: does not return
        return 0u;
    }
    const u32 rest = length - position;
    const u32 cut = count < rest ? count : rest;
    put(game, frame.at(0u), cut);
    const u32 compared = number < cut ? number : cut;
    const u32 answer = call_address(game, 0x08B36170u, {data + position, other, compared}).v0;
    const u32 difference = cut - number;
    return answer == 0u ? difference : answer;
}

} // namespace gt::game
