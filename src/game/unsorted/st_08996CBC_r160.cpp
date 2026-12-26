// Structured rewrites of functions from 08996CBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Compares two 4-float vectors (a0, a1); if any component differs, runs 0x089C1EAC (with the float argument) on each
// component pair; the last call is a tail call after the frame is closed.
GT_FUNCTION(0x089C1F00u, func_089C1F00, Void, (Game &game, u32 left, u32 right, float amount)) {
    {
        Frame frame(game, 0x20u);
        if (float_at(game, left) == float_at(game, right) &&
            float_at(game, left + 4u) == float_at(game, right + 4u) &&
            float_at(game, left + 8u) == float_at(game, right + 8u) &&
            float_at(game, left + 0xCu) == float_at(game, right + 0xCu)) {
            return;
        }
        func_089C1EAC(game, left, right, amount);
        func_089C1EAC(game, left + 4u, right + 4u, amount);
        func_089C1EAC(game, left + 8u, right + 8u, amount);
    }
    func_089C1EAC(game, left + 0xCu, right + 0xCu, amount);  // f12 still holds `amount`
}

// Stores float f12 into the entry self->vtable[0x1D4](self, index) + 0x1C; with the byte at self+0x8C set the index counts
// from the end: count(self) - index - 1. Leaves the entry in v0.
GT_FUNCTION(0x089D8474u, func_089D8474, Word, (Game &game, u32 self, u32 index, float value)) {
    Frame frame(game, 0x20u);
    const u32 vtable = word(game, self);
    const u32 reversed = u8_at(game, self + 0x8Cu);
    const u32 entry_at = word(game, vtable + 0x1D4u);
    if (reversed != 0u) {
        const u32 count = call_pointer(game, word(game, vtable + 0x1C8u), {self, index}).v0;
        index = count - index - 1u;
    }
    const u32 entry = call_pointer(game, entry_at, {self, index}).v0;
    put_float(game, entry + 0x1Cu, value);
    return entry;
}

} // namespace gt::game
