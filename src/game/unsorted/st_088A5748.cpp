// Structured rewrites of functions from 088A5748 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Releases the object held at self + 0x4C0: 0x0892FBE0 on it, then its second virtual function if it is still there, and clears the field.
GT_FUNCTION(0x088A5748u, func_088A5748, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, self + 0x4C0u);
    if (object == 0u) return;
    func_0892FBE0(game, object);
    const u32 current = word(game, self + 0x4C0u);
    if (current != 0u) {
        const u32 table = word(game, current);
        const u32 method = word(game, table + 4u);
        low_word_before(game, table);  // v0 holds the table, not the target, when the method starts
        call_address(game, method, {current});
    }
    put(game, self + 0x4C0u, 0u);
}

} // namespace gt::game
