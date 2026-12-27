// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = vector, a1 / a2 = push records, a3 = scale pointer, t0 = table, f12 = scale, f13 = step: clears y, shrinks the
// horizontal (x, z) by the limit [a3] * f12 * [t0+0x10] * f13, pushes it along the records, and returns 1 when the
// vector is at rest or reset to zero, else 0.
GT_FUNCTION(0x088F6C78u, func_088F6C78, Word,
            (Game &game, Ptr<Vector3> vector, Ptr<Object_088F6C78_1> push_a, Ptr<Object_088F6C78_2> push_b, Ptr<float> scale_pointer, Ptr<Object_088F67C0> table, float scale, float step)) {
    const float x = vector->x;
    const float z = vector->z;
    const float gain = *scale_pointer;
    const float limit = (gain * scale) * table->f10;
    vector->y = 0.0f;
    const float length = std::sqrt(x * x + z * z);
    if (length == 0.0f) {
        return 1u;
    }
    const float threshold = limit * step;
    if (length < threshold) {
        vector->x = 0.0f;
        vector->z = 0.0f;
        return 1u;
    }
    const float shrink_x = step * ((limit * x) / length);
    const float shrink_z = step * ((limit * z) / length);
    float shrunk_x = x - shrink_x;
    float shrunk_z = z - shrink_z;
    float square_x = 0.0f;
    float square_z = 0.0f;
    if (x * shrunk_x < 0.0f) {
        shrunk_x = 0.0f;
        square_x = 0.0f;
    } else {
        square_x = shrunk_x * shrunk_x;
    }
    if (z * shrunk_z < 0.0f) {
        shrunk_z = 0.0f;
    } else {
        square_z = shrunk_z * shrunk_z;
    }
    if (std::sqrt(square_x + square_z) < threshold) {
        vector->x = 0.0f;
        vector->z = 0.0f;
        vector->y = 0.0f;
        return 1u;
    }
    vector->x = shrunk_x;
    vector->z = shrunk_z;
    const float ratio = push_b->fC / push_b->f8;
    const float base_x = gain * table->f14 + ratio * push_a->f0;
    vector->x = shrunk_x + step * base_x;
    const float base_z = gain * table->f18 + ratio * push_a->f8;
    vector->z = shrunk_z + step * base_z;
    return 0u;
}

// Asks 0x08905594 which of two quad edges (from `second` / `third`) is hit and writes (distance along it, wrapped
// position or -1) to `output`, or (0, -1) on a miss. a0 = output, a1 = object, a2 = input, a3 / t0 = point rows.
GT_FUNCTION(0x08902C00u, func_08902C00, Void, (Game &game, Ptr<Object_08902C00> output, Ptr<Object_08900DE8> object, Ptr<Object_08902C00_2> first, Ptr<Object_08902C00_3> second, Ptr<Object_08902C00_3> third)) {
    Frame frame(game, 0xB0u);
    const u32 record = frame.at(0x48u);

    const u32 first_hit = func_08905594(game, record, address_of(first->f0), address_of(second->f0), address_of(third->f0), second + 0xCu, third + 0xCu);
    if (first_hit == 0u) {
        if (func_08905594(game, record, address_of(first->f0), address_of(second->fC), address_of(third->fC), address_of(second->f18), address_of(third->f18)) == 0u) {
            output->f0 = 0.0f;
            output->f4 = -1.0f;
            return;
        }
    }
    float wrapped = -1.0f;
    if (std::fabs(float_at(game, record + 8u)) < float_of(0x7F7FFFFFu)) {
        const float limit = second->f24;
        float end = third->f24;
        const float span = object->f14;
        if (end < limit) end += span;
        wrapped = limit + psp_mul(end - limit, float_at(game, record));
        if (span < wrapped) wrapped -= span;
    }

    // The edge that was hit starts at point 0 or point 1 of each row.
    const u32 step = first_hit != 0u ? 0u : 0xCu;
    const u32 work = first_hit != 0u ? 0x24u : 0u;
    const u32 across = frame.at(work);
    const u32 mid = frame.at(work + 0xCu);
    const u32 reach = frame.at(work + 0x18u);
    const u32 along = frame.at(0x54u);
    const u32 measure = frame.at(0x60u);
    const Ptr<Object_08902C00_row_a> row_a = second + step;
    const Ptr<Object_08902C00_row_b> row_b = third + step;
    const float second_dx = row_a->fC - row_a->f0;
    const float second_dz = row_a->f14 - row_a->f8;
    const float third_dx = row_b->fC - row_b->f0;
    const float third_dz = row_b->f14 - row_b->f8;
    put_float(game, across + 8u, third_dz);
    put_float(game, along + 8u, second_dz);
    put_float(game, along, second_dx);
    put_float(game, across, third_dx);
    put(game, along + 4u, 0u);
    put(game, across + 4u, 0u);
    func_08B4AA68(game, across, across, along);
    put_float(game, mid, float_at(game, across));
    put_float(game, mid + 4u, float_at(game, across + 4u));
    put_float(game, mid + 8u, float_at(game, across + 8u));
    func_08B4A5E8(game, mid, float_at(game, record));
    put_float(game, reach, float_at(game, along));
    put_float(game, reach + 4u, float_at(game, along + 4u));
    put_float(game, reach + 8u, float_at(game, along + 8u));
    func_08B4AA34(game, reach, reach, mid);
    put_float(game, measure, float_at(game, reach));
    put_float(game, measure + 4u, float_at(game, reach + 4u));
    put_float(game, measure + 8u, float_at(game, reach + 8u));
    const float squared = func_08B4A720(game, measure);
    float scale = float_at(game, record + 4u);
    if (first_hit != 0u) scale -= 1.0f;
    output->f0 = psp_mul(std::sqrt(squared), scale);
    output->f4 = wrapped;
}

} // namespace gt::game
