// Structured rewrites of functions from 08AD5834 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// For each of the 32 words at the object's (a0) +0x84: when the word is not negative, calls 0x08ADBA04(word) and
// stores -1 in it.
GT_FUNCTION(0x08AD5834u, func_08AD5834, Void, (Game &game, Ptr<Object_08AD5834> self)) {
    Frame frame(game, 0x20u);
    for (u32 index = 0u; index < 32u; ++index) {
        const u32 value = self->f84[index];
          // stays in v0 unless the callee changes it
        if (signed_of(value) >= 0) {
            func_08ADBA04(game, value);
            self->f84[index] = 0xFFFFFFFFu;
        }
    }
}

} // namespace gt::game
