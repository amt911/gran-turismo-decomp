// Structured rewrites of functions from 08AF3870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/types/08AF.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF3870 {

using namespace gt::game::structured;

} // namespace st_08AF3870
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AF3870;

// Fills the result (a0): 0x08AF56D8(sp, source + 0x40, offsets + 0xC, source[+0xC]) gives four floats copied to
// +0..+0xC; the three floats at offsets go to +0x10..+0x18 and the byte at +0x1C is cleared.
GT_FUNCTION(0x08AF5CE4u, build_rotation_and_offset, Void, (Game &game, Ptr<Object_08AF5CE4> result, Ptr<Object_08AF5CE4_1> source, Ptr<Object_08AF5CE4_2> offsets)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local_0, 0u);
    rotate_vector_by_order(game, &local_0, address_of(source->rotation), address_of(offsets->offset_vector), source->rotation_order);
    const float w = local_0.x;
    const float x = local_0.y;
    const float y = local_0.z;
    const float z = local_0.w;
    result->rotation_w = w;
    result->rotation_x = x;
    result->rotation_y = y;
    result->rotation_z = z;
    const float first = offsets->first_offset;
    result->position_x = first;
    const float second = offsets->f4;
    result->position_y = second;
    const float third = offsets->third_offset;
    result->f1C = 0u;
    result->position_z = third;
}

} // namespace gt::game
