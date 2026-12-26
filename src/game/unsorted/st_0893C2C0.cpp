// Structured rewrites of functions from 0893C2C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self): calls 0x08BF0630; if the object's field at +0x14 is zero, tail calls 0x0896BA38(self), otherwise returns the object.
GT_FUNCTION(0x0898AA8Cu, func_0898AA8C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 answer = func_08BF0630(game);
        const u32 object = answer;
        const u32 field = word(game, object + 0x14u);
        if (field != 0u) {
            return object;
        }
    }
    return func_0896BA38(game, self);
}

} // namespace gt::game
