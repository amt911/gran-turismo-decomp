// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F381C_r481 {

using namespace gt::game::structured;

// a0 = vector, a1 / a2 = push records, a3 = scale pointer, t0 = table, f12 = scale, f13 = step: clears y, shrinks the
// horizontal (x, z) by the limit [a3] * f12 * [t0+0x10] * f13, pushes it along the records, and returns 1 when the
// vector is at rest or reset to zero, else 0.
void func_088F6C78(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 push_a = argument(ctx, 1);
    const u32 push_b = argument(ctx, 2);
    const u32 scale_pointer = argument(ctx, 3);
    const u32 table = argument(ctx, 4);
    const float scale = float_argument(ctx, 0);
    const float step = float_argument(ctx, 1);
    const float x = float_at(rt, vector);
    const float z = float_at(rt, vector + 8u);
    const float gain = float_at(rt, scale_pointer);
    const float limit = (gain * scale) * float_at(rt, table + 0x10u);
    put_float(rt, vector + 4u, 0.0f);
    const float length = std::sqrt(x * x + z * z);
    if (length == 0.0f) {
        give(ctx, 1u);
        return;
    }
    const float threshold = limit * step;
    if (length < threshold) {
        give(ctx, 1u);
        put_float(rt, vector, 0.0f);
        put_float(rt, vector + 8u, 0.0f);
        return;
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
        give(ctx, 1u);
        put_float(rt, vector, 0.0f);
        put_float(rt, vector + 8u, 0.0f);
        put_float(rt, vector + 4u, 0.0f);
        return;
    }
    give(ctx, 0u);
    put_float(rt, vector, shrunk_x);
    put_float(rt, vector + 8u, shrunk_z);
    const float ratio = float_at(rt, push_b + 0xCu) / float_at(rt, push_b + 8u);
    const float base_x = gain * float_at(rt, table + 0x14u) + ratio * float_at(rt, push_a);
    put_float(rt, vector, shrunk_x + step * base_x);
    const float base_z = gain * float_at(rt, table + 0x18u) + ratio * float_at(rt, push_a + 8u);
    put_float(rt, vector + 8u, shrunk_z + step * base_z);
    give(ctx, 0u);
}

// Asks 0x08905594 which of two quad edges (from `second` / `third`) is hit and writes (distance along it, wrapped
// position or -1) to `output`, or (0, -1) on a miss. a0 = output, a1 = object, a2 = input, a3 / t0 = point rows.
void func_08902C00(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0xB0u);
    const u32 record = frame.at(0x48u);

    const u32 first_hit = call(rt, ctx, 0x08905594u, {record, first, second, third, second + 0xCu, third + 0xCu});
    if (first_hit == 0u) {
        if (call(rt, ctx, 0x08905594u, {record, first, second + 0xCu, third + 0xCu, second + 0x18u, third + 0x18u}) == 0u) {
            put_float(rt, output, 0.0f);
            put_float(rt, output + 4u, -1.0f);
            give(ctx, output);
            return;
        }
    }
    float wrapped = -1.0f;
    if (std::fabs(float_at(rt, record + 8u)) < float_of(0x7F7FFFFFu)) {
        const float limit = float_at(rt, second + 0x24u);
        float end = float_at(rt, third + 0x24u);
        const float span = float_at(rt, object + 0x14u);
        if (end < limit) end += span;
        wrapped = limit + psp_mul(end - limit, float_at(rt, record));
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
    const float second_dx = float_at(rt, row_a + 0xCu) - float_at(rt, row_a);
    const float second_dz = float_at(rt, row_a + 0x14u) - float_at(rt, row_a + 8u);
    const float third_dx = float_at(rt, row_b + 0xCu) - float_at(rt, row_b);
    const float third_dz = float_at(rt, row_b + 0x14u) - float_at(rt, row_b + 8u);
    put_float(rt, across + 8u, third_dz);
    put_float(rt, along + 8u, second_dz);
    put_float(rt, along, second_dx);
    put_float(rt, across, third_dx);
    put(rt, along + 4u, 0u);
    put(rt, across + 4u, 0u);
    call(rt, ctx, 0x08B4AA68u, {across, across, along});
    put_float(rt, mid, float_at(rt, across));
    put_float(rt, mid + 4u, float_at(rt, across + 4u));
    put_float(rt, mid + 8u, float_at(rt, across + 8u));
    call(rt, ctx, 0x08B4A5E8u, {mid}, {float_at(rt, record)});
    put_float(rt, reach, float_at(rt, along));
    put_float(rt, reach + 4u, float_at(rt, along + 4u));
    put_float(rt, reach + 8u, float_at(rt, along + 8u));
    call(rt, ctx, 0x08B4AA34u, {reach, reach, mid});
    put_float(rt, measure, float_at(rt, reach));
    put_float(rt, measure + 4u, float_at(rt, reach + 4u));
    put_float(rt, measure + 8u, float_at(rt, reach + 8u));
    const float squared = call_float(rt, ctx, 0x08B4A720u, {measure});
    float scale = float_at(rt, record + 4u);
    if (first_hit != 0u) scale -= 1.0f;
    put_float(rt, output, psp_mul(std::sqrt(squared), scale));
    put_float(rt, output + 4u, wrapped);
    give(ctx, output);
}

} // namespace st_088F381C_r481
} // namespace gt::game

GT_DECOMP(0x088F6C78u, gt::game::st_088F381C_r481::func_088F6C78, gt::ReturnKind::Word);
GT_DECOMP(0x08902C00u, gt::game::st_088F381C_r481::func_08902C00, gt::ReturnKind::Word);
