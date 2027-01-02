// Structured rewrites of functions from 08C5477C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "game_exception.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up `byte` in the 256-byte table of the object at self+0x7C (+0x1D; state at +0x1C: 0 empty, 1 built, 2 mismatch).
// An empty table is built by virtual +0x1C and checked against the identity; virtual +0x18 then answers for the byte.
GT_FUNCTION(0x08C5477Cu, func_08C5477C, Word, (Game &game, u32 self, u32 a1)) {
    const u32 byte = static_cast<u32>(static_cast<s8>(a1));
    Frame frame(game, 0x110u);
    const u32 object = word(game, self + 0x7Cu);
    if (object == 0u) {
        // No object: the original's unwinder finds s1 at the null object, and the caller's registers and return address in the frame.
        const Saved callers(game, frame, {{16u, 0x100u}, {17u, 0x104u}, {18u, 0x108u}, {31u, 0x10Cu}});
        VisibleRegisters registers(game);
        registers.set(1, object);
        registers.leave_to_throw();
        leave_through(game, frame, throw_bad_cast_address, 0x08C54880u, {});
        return 0u;
    }
    if (s8_at(game, object + 0x1Cu) != 0) {
        return static_cast<u32>(s8_at(game, object + 0x1Du + (byte & 0xFFu)));
    }
    for (u32 i = 0u; i != 0x100u; ++i) put8(game, frame.at(i), i);
    const u32 table = object + 0x1Du;
    call_virtual(game, object, 0x1Cu, {object, frame.at(0u), frame.at(0x100u), table});
    put8(game, object + 0x1Cu, 1u);
    if (call_address(game, guest::memcmp, {frame.at(0u), table, 0x100u}).v0 != 0u) put8(game, object + 0x1Cu, 2u);
    return static_cast<u32>(static_cast<s8>(call_virtual(game, object, 0x18u, {object, byte}).v0));
}

} // namespace gt::game
