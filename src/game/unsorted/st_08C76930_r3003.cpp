// Structured rewrites of functions from 08C76930 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "game_exception.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies (result, pointer to the string data, position, count): if position is within the string 0x08C768C8 fills the
// result and the result is returned; otherwise 0x08B5AEDC throws out_of_range with the message 0x08CB5968.
GT_FUNCTION(0x08C76930u, func_08C76930, Word, (Game &game, u32 result, u32 slot, u32 position, u32 a3)) {
    const u32 data = word(game, slot);
    Frame frame(game, 0x10u);
    const Saved saved(game, frame, {{16u, 0x0u}, {31u, 0x4u}});
    VisibleRegisters registers(game);
    registers.set(0, result);
    if (word(game, data - 0xCu) < position) {
        registers.leave_to_throw();
        leave_through(game, frame, throw_out_of_range_address, 0x08C76978u, {text_08CB5968});
        return data;
    }
    get_substring_3(game, result, slot, position, a3);
    return result;
}

} // namespace gt::game
