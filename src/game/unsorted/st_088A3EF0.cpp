// Structured rewrites of functions from 088A3EF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A3EF0 {

using namespace gt::game::structured;

namespace {

} // namespace

} // namespace st_088A3EF0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088A3EF0;

// Forwards to 0x08955AD0(object at self+0x18, 0.0f) when it exists, otherwise returns 0.
GT_FUNCTION(0x088A3EF0u, Class_08CC29A8_get_car_wheel_vector, Word, (Game &game, Ptr<Object_088A3654> self, Ptr<Vector3> out, u32 index)) {
    const Ptr<Car> car = self->car;
    if (car != 0u) {
        return get_interpolated_wheel_vector(game, car, out, index, 0.0f);
    }
    return 0u;
}

} // namespace gt::game

