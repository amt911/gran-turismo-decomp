// Structured rewrites of functions from 08905000 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// First entry (among the halfword count at +2) of the box object a0 whose 0x08909184 value for point a1 is >= 0, else -1.0f.
GT_FUNCTION(0x08909348u, func_08909348, Float, (Game &game, u32 bounds, u32 point)) {
    Frame frame(game, 0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16, 0x0u}, {17, 0x4u}, {18, 0x8u}});
    const float px = float_at(game, point);
    if (px < float_at(game, bounds + 0x28u)) {
        return -1.0f;
    }
    const float py = float_at(game, point + 4u);
    if (py < float_at(game, bounds + 0x2Cu)) {
        return -1.0f;
    }
    const float pz = float_at(game, point + 8u);
    if (pz < float_at(game, bounds + 0x30u)) {
        return -1.0f;
    }
    if (float_at(game, bounds + 0x34u) < px) {
        return -1.0f;
    }
    if (float_at(game, bounds + 0x38u) < py) {
        return -1.0f;
    }
    if (float_at(game, bounds + 0x3Cu) < pz) {
        return -1.0f;
    }
    const u32 count = u16_at(game, bounds + 2u);
    if (count == 0u) {
        return -1.0f;
    }
    s32 index = 0;
    do {
        const u32 list = word(game, bounds + 0x1Cu);
        const u32 item = word(game, word(game, bounds + 0x20u) + static_cast<u32>(index) * 4u);
        const float distance = func_08909184(game, item, point, list);
        ++index;
        if (0.0f <= distance) return distance;
    } while (index < signed_of(u16_at(game, bounds + 2u)));
      // the failed `index < count` test
    return -1.0f;
}

} // namespace gt::game
