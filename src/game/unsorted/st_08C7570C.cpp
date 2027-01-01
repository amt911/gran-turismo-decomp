// Structured rewrites of functions from 08C7570C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "game_exception.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Address of the character at `position` of the string object; a shared representation (word at data-4 not negative) first
// runs 0x08C75524(string, position). A position not below the length goes to the range error at 0x08B5AEDC.
GT_FUNCTION(0x08C7570Cu, func_08C7570C, Word, (Game &game, u32 string, u32 position)) {
    VisibleRegisters registers(game);
    Frame frame(game, 0x10u);
    const Saved callers(game, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    u32 data = word(game, string);
    if (position >= word(game, data - 0xCu)) {
        // No epilogue: if the range error returns, it runs on into the next function with the frame still open.
        registers.set(0, position);
        registers.set(1, string);
        registers.leave_to_throw();
        leave_through(game, frame, throw_out_of_range_address, 0x08C75770u, {text_08CB581C});
        return 0u;
    }
    if (s32_at(game, data - 4u) >= 0) {
        mark_string_unshareable_2(game, Ptr<Object_08C75524>(string));
        data = word(game, string);
    }
    return data + position;
}

} // namespace gt::game
