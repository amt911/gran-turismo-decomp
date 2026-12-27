// Structured rewrites of functions from 08C75C94 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// File buffer open(buffer = a0, name = a1, mode = a2): returns the buffer, or 0 when already open, when the open fails or
// when the seek to the end asked by mode bit 1 fails (the file is then closed again).
GT_FUNCTION(0x08C7835Cu, func_08C7835C, Word, (Game &game, Ptr<Object_08C53F94> buffer, u32 name, u32 mode)) {
    Frame frame(game, 0x60u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {31u, 0x50u}});
    const Ptr<Object_08B61528> file = address_of(buffer->f24);
    if (func_08B61534(game, pointer_cast<u32>(file)) != 0u) {
        return 0u;
    }
    func_08B615E0(game, file, name, mode);
    if (func_08B61534(game, pointer_cast<u32>(file)) == 0u) {
        return 0u;
    }
    func_08C76AA4(game, buffer);
    const u32 start = buffer->f78;
    u32 area[6];
    for (u32 i = 0u; i < 6u; ++i) area[i] = buffer->f30[i];
    buffer->fC = start;
    for (u32 i = 0u; i < 6u; ++i) buffer->f60[i] = area[i];
    buffer->f2C = mode;
    buffer->f81 = 0u;
    buffer->f82 = 0u;
    buffer->f4 = start;
    buffer->f8 = start;
    buffer->f14 = 0u;
    buffer->f10 = 0u;
    buffer->f18 = 0u;
    for (u32 i = 0u; i < 6u; ++i) buffer->f48[i] = area[i];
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
            func_08C78130(game, pointer_cast<Object_08C76AFC>(buffer));
            return 0u;
        }
    }
    return buffer;
}

} // namespace gt::game
