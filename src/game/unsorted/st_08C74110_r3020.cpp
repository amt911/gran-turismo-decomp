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

// Compares count characters of the string (argument 0 points to its data, length at data-0xC) from position with the C string
// text: returns memcmp's answer, or compared length - text length when that is 0. A position past the end throws.
GT_FUNCTION(0x08C74110u, func_08C74110, Word, (Game &game, u32 string, u32 position, u32 count, u32 text)) {
    Frame frame(game, 0x40u);
    const Saved callers(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u}, {31u, 0x34u}});
    const u32 data = word(game, string);
    put(game, frame.at(0x10u), count);
    const u32 length = word(game, data - 0xCu);
    VisibleRegisters registers(game);
    if (length < position) {
        registers.set(2, position);
        registers.set(3, text);
        registers.set(4, data);
        registers.leave_to_throw();
        leave_through(game, frame, throw_out_of_range_address, 0x08C741BCu, {text_08CB5830});  // the out-of-range throw: does not return
        return 1u;
    }
    registers.set(2, position);
    registers.set(3, text);
    registers.set(4, data);
    const u32 rest = length - position;
    const u32 cut = count < rest ? count : rest;
    put(game, frame.at(0x10u), cut);
    registers.set(0, cut);
    const u32 text_length = call_address(game, guest::strlen, {text, position, count, text}).v0;
    put(game, frame.at(0u), text_length);
    const u32 shorter = word(game, frame.at(text_length < cut ? 0u : 0x10u));  // reread from the stack
    const u32 difference = cut - text_length;
    registers.set(1, text_length);
    registers.set(0, difference);
    const u32 answer = call_address(game, guest::memcmp, {data + position, text, shorter}).v0;
    return answer == 0u ? difference : answer;
}

} // namespace gt::game
