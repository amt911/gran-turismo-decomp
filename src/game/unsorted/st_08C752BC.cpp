// Structured rewrites of functions from 08C752BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// String resize (a0 = string, a1 = new length, a2 = a signed byte filler): longer tail-calls 0x08C7598C(a0, new - length, filler),
// shorter tail-calls 0x08C74B68(a0, new, length - new, 0), equal returns 0. Above 0x3FFFFFFC reports the errors and runs into 0x08C75AF0.
GT_FUNCTION(0x08C75A68u, func_08C75A68, Word, (Game &game, u32 self, u32 new_length, u32 a2)) {
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(a2)));
    u32 length = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 data = word(game, self);
        length = word(game, data - 0xCu);
        if (0x3FFFFFFCu < new_length) {
            throw_length_error(game, text_08CB5934);
            throw_out_of_range(game, text_08CB5908);
            const GuestResult last = call_address(game, 0x08C75AF0u, {});  // no epilogue: runs into the next function
            frame.release();
            return last.v0;
        }
    }
    if (length < new_length) {
        return func_08C7598C(game, self, new_length - length, filler);
    } else if (new_length < length) {
        return replace_with_gap(game, self, new_length, length - new_length, 0u);
    }
    return 0u;
}

} // namespace gt::game
