// Structured rewrites of functions from 088A8FB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088F.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Asks the object at +0xC (a1 = the incoming a1, unchanged), or answers 0.0 without one.
GT_FUNCTION(0x088A8FB0u, func_088A8FB0, Float, (Game &game, Ptr<Object_08899D84> a0)) {
    const Ptr<Car> object = a0->fC;
    if (object == 0u) {
        return 0.0f;
    }
    return func_08955978(game, object);
}

// Asks the object at +0xC (a1 = the incoming a1, unchanged), or answers 0.0 without one.
GT_FUNCTION(0x088A93B0u, func_088A93B0, Float, (Game &game, Ptr<Object_08899D84> a0)) {
    const Ptr<Car> object = a0->fC;
    if (object == 0u) {
        return 0.0f;
    }
    return func_089564FC(game, object);
}

// Asks the object at +0xC (a1 = the incoming a1, unchanged), or answers 0.0 without one.
GT_FUNCTION(0x088A93D0u, func_088A93D0, Float, (Game &game, Ptr<Object_08899D84> a0)) {
    const Ptr<Car> object = a0->fC;
    if (object == 0u) {
        return 0.0f;
    }
    return func_08955984(game, object);
}

// Calls 0x088FACE8 on the object at self+0x1C with the rectangle at self+0 and the pair at self+0x10 / 0x14; when
// that second word is negative, 0x088FAB84 first computes the pair from the centre of the rectangle.
GT_FUNCTION(0x088AB5D0u, func_088AB5D0, Void, (Game &game, Ptr<Object_088AB5D0> a0, u32 a1, Ptr<Object_088AB42C> a2)) {
    const Ptr<Object_088AB5D0> self = a0;
    const u32 first = a1;
    const Ptr<Object_088AB42C> second = a2;
    GT_FRAME(0x70u);
    GT_LOCAL(Object_088FACE8_1, local_0, 0u);
    GT_LOCAL(Vector3, local_8, 8u);
    GT_LOCAL(Object_088D2D10_1, local_14, 0x14u);
    u32 flags = self->f10;
    u32 count = self->f14;
    const Ptr<Object_08898918_1> object = self->f1C;
    if (signed_of(count) < 0) {
        const float sum_x = self->f0 + self->f8;
        const float sum_y = self->f4 + self->fC;
        const float raised = self->f18 + 1.0f;
        local_14.f34 = 0xFFFFFFFFu;
        local_8.x = sum_x * 0.5f;
        local_8.y = raised;
        local_8.z = sum_y * 0.5f;
        local_14.f30 = 0u;
        const u32 found = func_088FAB84(game, object, &local_14, &local_8);
        if (found == 0u) return;
        count = local_14.f34;
        flags = local_14.f30;
    }
    const float height = self->fC;
    const float x = self->f0;
    const float y = self->f4;
    const float width = self->f8;
    local_0.f4 = count;
    local_0.f0 = flags;
    func_088FACE8(game, object, &local_0, first, second, x, y, width, height);
}

} // namespace gt::game
