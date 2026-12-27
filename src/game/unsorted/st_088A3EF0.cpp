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

// Forwards to 0x08955AD0(object at a0+0x18, 0.0f) when it exists, otherwise returns the null object value (v0 = 0).
GT_FUNCTION(0x088A3EF0u, func_088A3EF0, Word, (Game &game, Ptr<Object_088A3654> a0, Ptr<Vector3> a1, u32 a2)) {
    const Ptr<Car> object = a0->f0[0u].f18;
    if (object != 0u) {
        return func_08955AD0(game, object, a1, a2, 0.0f);
    }
    return 0u;
}

} // namespace gt::game

