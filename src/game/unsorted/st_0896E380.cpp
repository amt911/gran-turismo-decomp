// Structured rewrites of functions from 0896E380 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, amount): for a positive amount calls 0x0898D8A0(self, amount), for a negative one 0x0898D854(self, -amount);
// v0 is 0 when amount is zero. Both callees receive the amount in a1.
GT_FUNCTION(0x0898D8D4u, move_cursor_by, Word, (Game &game, Ptr<mTextBoxFace> self, u32 amount)) {
    GT_FRAME(0x10u);
    if (amount == 0u) {
        return 0u;
    }
    if (signed_of(amount) >= 0) {
        return rewind_cursor(game, self, amount);
    }
    return advance_cursor_2(game, self, 0u - amount);
}

// Tail-calls 0x089A76A4 with the global word at 0x08CF498C.
GT_FUNCTION(0x089A79E8u, mRootTransition_fill_class, Word, (Game &game)) {
    return mRootTransition_register_members(game, g_root_transition_class);
}

} // namespace gt::game
