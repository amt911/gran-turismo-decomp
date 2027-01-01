// Structured rewrites of functions from 08B62344 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies up to `count` bytes from `offset` of the object in *slot: 0x08C76750 gets the range's two ends and `extra`, its
// answer goes to *out. An offset past the object's size (at -0xC) throws 0x08B5AEDC.
GT_FUNCTION(0x08C769D8u, func_08C769D8, Word, (Game &game, u32 out, u32 slot, u32 offset, u32 count, u32 extra)) {
    Frame *frame = new Frame(game, 0x10u);
    bool throwing = false;
    u32 result = 0u;
    {
        const SavedAndReloaded callers(game, *frame, {{16u, 0x0u}, {31u, 0x4u}});
        VisibleRegisters registers(game);
        registers.set(0, out);
        const u32 data = word(game, slot);
        const u32 size = word(game, data - 0xCu);
        if (size < offset) {
            throw_out_of_range(game, text_08CB594C);
            result = call_address(game, 0x08C76A38u, {}).v0;
            put(game, frame->at(0u), out);
            put(game, frame->at(4u), 0x08C76A38u);
            throwing = true;
        } else {
            const u32 remaining = size - offset;
            if (count > remaining) count = remaining;
            result = func_08C76750(game, data + offset, offset + (data + count));
            put(game, out, result);
        }
    }
    if (!throwing) delete frame;
    return result;
}

} // namespace gt::game
