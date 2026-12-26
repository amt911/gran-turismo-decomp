// Structured rewrites of functions from 089DA838 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/089D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sum of the three floats at +0xC, +0x10 and +0x14 of the item vtable[0x1D0](self, index); with the byte at self+0x8C
// set the index counts from the end (count is vtable[0x1C8](self)). Returns the sum in f0.
GT_FUNCTION(0x089DA838u, func_089DA838, Float, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 table = word(game, self);
    const u32 reversed = u8_at(game, self + 0x8Cu);
    const u32 item_at = word(game, table + 0x1D0u);
    if (reversed != 0u) {
        const u32 count = call_pointer(game, word(game, table + 0x1C8u), {self}).v0;
        index = count - index - 1u;
    }
    const u32 item = call_pointer(game, item_at, {self, index}).v0;
    const float x = float_at(game, item + 0xCu);
    const float y = float_at(game, item + 0x10u);
    const float z = float_at(game, item + 0x14u);
    return (x + y) + z;
}

} // namespace gt::game
