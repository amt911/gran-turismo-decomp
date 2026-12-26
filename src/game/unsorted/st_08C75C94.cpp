// Structured rewrites of functions from 08C75C94 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// File buffer open(buffer = a0, name = a1, mode = a2): returns the buffer, or 0 when already open, when the open fails or
// when the seek to the end asked by mode bit 1 fails (the file is then closed again).
GT_FUNCTION(0x08C7835Cu, func_08C7835C, Word, (Game &game, u32 buffer, u32 name, u32 mode)) {
    Frame frame(game, 0x60u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {31u, 0x50u}});
    const u32 file = buffer + 0x24u;
    if (func_08B61534(game, file) != 0u) {
        return 0u;
    }
    func_08B615E0(game, file, name, mode);
    if (func_08B61534(game, file) == 0u) {
        return 0u;
    }
    func_08C76AA4(game, buffer);
    const u32 start = word(game, buffer + 0x78u);
    u32 area[6];
    for (u32 i = 0u; i < 6u; ++i) area[i] = word(game, buffer + 0x30u + i * 4u);
    put(game, buffer + 0xCu, start);
    for (u32 i = 0u; i < 6u; ++i) put(game, buffer + 0x60u + i * 4u, area[i]);
    put(game, buffer + 0x2Cu, mode);
    put8(game, buffer + 0x81u, 0u);
    put8(game, buffer + 0x82u, 0u);
    put(game, buffer + 4u, start);
    put(game, buffer + 8u, start);
    put(game, buffer + 0x14u, 0u);
    put(game, buffer + 0x10u, 0u);
    put(game, buffer + 0x18u, 0u);
    for (u32 i = 0u; i < 6u; ++i) put(game, buffer + 0x48u + i * 4u, area[i]);
    if ((mode & 2u) != 0u) {
        // seekoff(result, buffer, offset 0, from the end = 2, mode)
        call_virtual(game, buffer, 0x10u, {frame.at(0x20u), buffer, 0u, 0u, 2u, mode});
        const u32 fields[8] = {word(game, frame.at(0x20u)), word(game, frame.at(0x24u)), word(game, frame.at(0x28u)),
                               word(game, frame.at(0x2Cu)), word(game, frame.at(0x30u)), word(game, frame.at(0x34u)),
                               word(game, frame.at(0x38u)), word(game, frame.at(0x3Cu))};
        for (u32 i = 0u; i < 8u; ++i) put(game, frame.at(i * 4u), fields[i]);
        const u32 position = fields[0];
        const u32 state = fields[1];
        if (position == 0xFFFFFFFFu && state == 0xFFFFFFFFu) {
            func_08C78130(game, buffer);
            return 0u;
        }
    }
    return buffer;
}

} // namespace gt::game
