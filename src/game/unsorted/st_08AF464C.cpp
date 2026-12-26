// Structured rewrites of functions from 08AF464C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08AF6D14(self); if it returns non-zero, tail-calls 0x08AF7504(self) after closing the frame, otherwise
// returns that result (v0 from the first call).
GT_FUNCTION(0x08AF75A0u, func_08AF75A0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 holds = func_08AF6D14(game, self);
    if (holds != 0u) {
        frame.close();
        func_08AF7504(game, self);
    }
}

// When +0x34 of the object is set, gets a [begin, end) range of 8-byte entries from 0x08AF9DF0(object, a3, a2, a3) and
// calls 0x08AFA208(object, a1, low byte of a2, entry +4, t0) on each.
GT_FUNCTION(0x08AFA2BCu, func_08AFA2BC, Void, (Game &game, u32 object, u32 target, u32 selector, u32 key, u32 extra)) {
    Frame frame(game, 0x40u);
    if (word(game, object + 0x34u) == 0u) {
        return;
    }
    const u64 range = func_08AF9DF0(game, object, key, selector, key);
    const u32 end = static_cast<u32>(range >> 32);
    put(game, frame.at(0x10u), static_cast<u32>(range));
    put(game, frame.at(0x14u), end);
    put(game, frame.at(0u), static_cast<u32>(range));
    put(game, frame.at(4u), end);
    for (u32 entry = static_cast<u32>(range); entry != end; entry += 8u) {
        func_08AFA208(game, object, target, selector & 0xFFu, word(game, entry + 4u), extra);
    }
}

} // namespace gt::game
