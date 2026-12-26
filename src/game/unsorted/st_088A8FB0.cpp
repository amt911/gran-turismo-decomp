// Structured rewrites of functions from 088A8FB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Asks the object at +0xC (a1 = the incoming a1, unchanged), or answers 0.0 without one.
GT_FUNCTION(0x088A8FB0u, func_088A8FB0, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    if (object == 0u) {
        return 0.0f;
    }
    return func_08955978(game, object);
}

// Asks the object at +0xC (a1 = the incoming a1, unchanged), or answers 0.0 without one.
GT_FUNCTION(0x088A93B0u, func_088A93B0, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    if (object == 0u) {
        return 0.0f;
    }
    return func_089564FC(game, object);
}

// Asks the object at +0xC (a1 = the incoming a1, unchanged), or answers 0.0 without one.
GT_FUNCTION(0x088A93D0u, func_088A93D0, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    if (object == 0u) {
        return 0.0f;
    }
    return func_08955984(game, object);
}

// Calls 0x088FACE8 on the object at self+0x1C with the rectangle at self+0 and the pair at self+0x10 / 0x14; when
// that second word is negative, 0x088FAB84 first computes the pair from the centre of the rectangle.
GT_FUNCTION(0x088AB5D0u, func_088AB5D0, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 self = a0, first = a1, second = a2;
    Frame frame(game, 0x70u);
    u32 flags = word(game, self + 0x10u);
    u32 count = word(game, self + 0x14u);
    const u32 object = word(game, self + 0x1Cu);
    if (signed_of(count) < 0) {
        const float sum_x = float_at(game, self) + float_at(game, self + 8u);
        const float sum_y = float_at(game, self + 4u) + float_at(game, self + 0xCu);
        const float raised = float_at(game, self + 0x18u) + 1.0f;
        put(game, frame.at(0x48u), 0xFFFFFFFFu);
        put_float(game, frame.at(8u), sum_x * 0.5f);
        put_float(game, frame.at(0xCu), raised);
        put_float(game, frame.at(0x10u), sum_y * 0.5f);
        put(game, frame.at(0x44u), 0u);
        const u32 found = func_088FAB84(game, object, frame.at(0x14u), frame.at(8u));
        if (found == 0u) return;
        count = word(game, frame.at(0x48u));
        flags = word(game, frame.at(0x44u));
    }
    const float height = float_at(game, self + 0xCu);
    const float x = float_at(game, self);
    const float y = float_at(game, self + 4u);
    const float width = float_at(game, self + 8u);
    put(game, frame.at(4u), count);
    put(game, frame.at(0u), flags);
    func_088FACE8(game, object, frame.at(0u), first, second, x, y, width, height);
}

} // namespace gt::game
