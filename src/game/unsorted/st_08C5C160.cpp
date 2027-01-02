// Structured rewrites of functions from 08C5C160 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/functions/08B5.hpp"
#include "game_exception.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// String member (a0 = string, a1 = pointer to the string data, a2 = position, a3 = count): cuts count to what the
// string has past position and tail-calls 0x08C74DD8(a0, data + position, min(count, rest), count); a position past
// the length throws (0x08B5AEDC with the text at 0x08CB58A0).
GT_FUNCTION(0x08C74F24u, func_08C74F24, Word, (Game &game, u32 string, u32 a1, u32 position, u32 count)) {
    const u32 data = word(game, a1);
    const u32 length = word(game, data - 0xCu);
    {
        Frame frame(game, 0x10u);
        Saved saved(game, frame, {{31u, 0x0u}});
        if (length < position) {
            leave_through(game, frame, throw_out_of_range_address, 0x08C74F6Cu, {text_08CB58A0});  // the out-of-range throw: does not return
            return 1u;
        }
    }
    return assign_characters(game, string, data + position, count < length - position ? count : length - position);
}

// String member (a0 = string, a1 = position, a2 = count, a3 unused, t0 = a signed byte): cuts count to what the string
// has past position and tail-calls 0x08C74FAC(a0, position, min(count, rest), a3, (s32)(s8)t0); a position past the
// length throws (0x08B5AEDC with the text at 0x08CB58D8).
GT_FUNCTION(0x08C75080u, func_08C75080, Word, (Game &game, u32 string, u32 position, u32 count, u32 unused, u32 a4)) {
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(a4)));
    const u32 length = word(game, word(game, string) - 0xCu);
    {
        Frame frame(game, 0x10u);
        Saved saved(game, frame, {{31u, 0x0u}});
        if (length < position) {
            leave_through(game, frame, throw_out_of_range_address, 0x08C750C0u, {text_08CB58D8});  // the out-of-range throw: does not return
            return 1u;
        }
    }
    return func_08C74FAC(game, string, position, count < length - position ? count : length - position, unused, filler);
}

// String member (a0 = string, a1 = position, a2 = value, a3 = a signed byte): tail-calls 0x08C74FAC(a0, position, 0,
// value, (s32)(s8)a3); a position past the length throws (0x08B5AEDC with the text at 0x08CB58F0).
GT_FUNCTION(0x08C75118u, func_08C75118, Word, (Game &game, u32 string, u32 position, u32 value, u32 a3)) {
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(a3)));
    const u32 data = word(game, string);
    const u32 length = word(game, data - 0xCu);
    {
        Frame frame(game, 0x10u);
        Saved saved(game, frame, {{31u, 0x0u}});
        if (length < position) {
            leave_through(game, frame, throw_out_of_range_address, 0x08C75158u, {text_08CB58F0});  // the out-of-range throw: does not return
            return data;
        }
    }
    return func_08C74FAC(game, string, position, 0u, value, filler);
}

} // namespace gt::game
