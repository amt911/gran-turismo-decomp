// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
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
            (Game &game, u32 vector, u32 push_a, u32 push_b, u32 scale_pointer, u32 table, float scale, float step)) {
    const float x = float_at(game, vector);
    const float z = float_at(game, vector + 8u);
    const float gain = float_at(game, scale_pointer);
    const float limit = (gain * scale) * float_at(game, table + 0x10u);
    put_float(game, vector + 4u, 0.0f);
    const float length = std::sqrt(x * x + z * z);
    if (length == 0.0f) {
        return 1u;
    }
    const float threshold = limit * step;
    if (length < threshold) {
        put_float(game, vector, 0.0f);
        put_float(game, vector + 8u, 0.0f);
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
        put_float(game, vector, 0.0f);
        put_float(game, vector + 8u, 0.0f);
        put_float(game, vector + 4u, 0.0f);
        return 1u;
    }
    put_float(game, vector, shrunk_x);
    put_float(game, vector + 8u, shrunk_z);
    const float ratio = float_at(game, push_b + 0xCu) / float_at(game, push_b + 8u);
    const float base_x = gain * float_at(game, table + 0x14u) + ratio * float_at(game, push_a);
    put_float(game, vector, shrunk_x + step * base_x);
    const float base_z = gain * float_at(game, table + 0x18u) + ratio * float_at(game, push_a + 8u);
    put_float(game, vector + 8u, shrunk_z + step * base_z);
    return 0u;
}

// Asks 0x08905594 which of two quad edges (from `second` / `third`) is hit and writes (distance along it, wrapped
// position or -1) to `output`, or (0, -1) on a miss. a0 = output, a1 = object, a2 = input, a3 / t0 = point rows.
GT_FUNCTION(0x08902C00u, func_08902C00, Void, (Game &game, u32 output, u32 object, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0xB0u);
    const u32 record = frame.at(0x48u);

    const u32 first_hit = func_08905594(game, record, first, second, third, second + 0xCu, third + 0xCu);
    if (first_hit == 0u) {
        if (func_08905594(game, record, first, second + 0xCu, third + 0xCu, second + 0x18u, third + 0x18u) == 0u) {
            put_float(game, output, 0.0f);
            put_float(game, output + 4u, -1.0f);
            return;
        }
    }
    float wrapped = -1.0f;
    if (std::fabs(float_at(game, record + 8u)) < float_of(0x7F7FFFFFu)) {
        const float limit = float_at(game, second + 0x24u);
        float end = float_at(game, third + 0x24u);
        const float span = float_at(game, object + 0x14u);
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
    const u32 row_a = second + step;
    const u32 row_b = third + step;
    const float second_dx = float_at(game, row_a + 0xCu) - float_at(game, row_a);
    const float second_dz = float_at(game, row_a + 0x14u) - float_at(game, row_a + 8u);
    const float third_dx = float_at(game, row_b + 0xCu) - float_at(game, row_b);
    const float third_dz = float_at(game, row_b + 0x14u) - float_at(game, row_b + 8u);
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
    put_float(game, output, psp_mul(std::sqrt(squared), scale));
    put_float(game, output + 4u, wrapped);
}

} // namespace gt::game
