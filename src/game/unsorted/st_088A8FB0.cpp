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
GT_FUNCTION(0x088A8FB0u, Class_08CC2CB8_get_third_car_float, Float, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->car;
    if (object == 0u) {
        return 0.0f;
    }
    return func_08955978(game, object);
}

// Asks the object at +0xC (a1 = the incoming a1, unchanged), or answers 0.0 without one.
GT_FUNCTION(0x088A93B0u, Class_08CC2CB8_get_fifth_car_float, Float, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->car;
    if (object == 0u) {
        return 0.0f;
    }
    return func_089564FC(game, object);
}

// Asks the object at +0xC (a1 = the incoming a1, unchanged), or answers 0.0 without one.
GT_FUNCTION(0x088A93D0u, Class_08CC2CB8_get_sixth_car_float, Float, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->car;
    if (object == 0u) {
        return 0.0f;
    }
    return func_08955984(game, object);
}

// Calls 0x088FACE8 on the object at self+0x1C with the rectangle at self+0 and the pair at self+0x10 / 0x14; when
// that second word is negative, 0x088FAB84 first computes the pair from the centre of the rectangle.
GT_FUNCTION(0x088AB5D0u, visit_segments_in_rectangle, Void, (Game &game, Ptr<Object_088AB5D0> self, u32 first, Ptr<Object_088AB42C> second)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_088FACE8_1, pair, 0u);
    GT_LOCAL(Vector3, centre, 8u);
    GT_LOCAL(Object_088D2D10_1, query, 0x14u);
    u32 pair_first = self->pair_first;
    u32 pair_second = self->pair_second;
    const Ptr<Object_08898918_1> object = self->f1C;
    if (signed_of(pair_second) < 0) {
        const float sum_x = self->first_x + self->second_x;
        const float sum_y = self->first_y + self->second_y;
        const float raised = self->height + 1.0f;
        query.f34 = 0xFFFFFFFFu;
        centre.x = sum_x * 0.5f;
        centre.y = raised;
        centre.z = sum_y * 0.5f;
        query.f30 = 0u;
        const u32 found = cast_down_to_floor(game, object, &query, &centre);
        if (found == 0u) return;
        pair_second = query.f34;
        pair_first = query.f30;
    }
    const float end_y = self->second_y;
    const float start_x = self->first_x;
    const float start_y = self->first_y;
    const float end_x = self->second_x;
    pair.f4 = pair_second;
    pair.f0 = pair_first;
    visit_segments_in_area(game, object, &pair, first, second, start_x, start_y, end_x, end_y);
}

} // namespace gt::game
