// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F381C_r481 {

using namespace gt::game::structured;

// Builds the rotated square of the item `params[3]` around the point in `params`, tests its corners against a plane and
// draws it whole (0x088F3254) or cut into two parts (0x088F2F90). a0 = the object, a1 = the parameters (x, y, z, item index).
void func_088F381C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 params = argument(ctx, 1);
    GuestFrame frame(ctx, 0x160u);
    const u32 sine = frame.at(0x0u), cosine = frame.at(0x4u);
    const u32 plane = frame.at(0x8u);      // four floats: normal and distance
    const u32 corners = frame.at(0x68u);   // four points of three floats
    const u32 cuts = frame.at(0x98u);      // four points of three floats
    const u32 near_side = frame.at(0x18u), far_side = frame.at(0x2Cu);
    const u32 vertices = frame.at(0xC8u), extra = frame.at(0x40u);

    const u32 item = word(rt, self + 4u) + word(rt, params + 0xCu) * 0x40u;
    const u32 material = call(rt, ctx, 0x088F3084u, {self, item});
    put(rt, frame.at(0x11Cu), material);

    const float angle = float_at(rt, item + 0x14u);
    const float half_size = float_at(rt, item + 8u);
    const float size = half_size + half_size;
    call_full(rt, ctx, 0x08B580F0u, {sine, cosine}, {angle});

    const float first = psp_mul(float_at(rt, item + 8u), float_at(rt, sine));
    const float x = float_at(rt, params);
    const float y = float_at(rt, params + 4u);
    const float z = float_at(rt, params + 8u);
    const float second_factor = float_at(rt, cosine);
    put_float(rt, sine, first);
    const float second = psp_mul(float_at(rt, item + 8u), second_factor);
    const float sum = first + second;
    const float difference = second - first;
    put_float(rt, cosine, second);

    put_float(rt, corners, difference + x);
    put_float(rt, corners + 4u, sum + y);
    put_float(rt, corners + 8u, z);
    put_float(rt, corners + 0xCu, x - sum);
    put_float(rt, corners + 0x10u, difference + y);
    put_float(rt, corners + 0x14u, z);
    put_float(rt, corners + 0x18u, x - difference);
    put_float(rt, corners + 0x1Cu, y - sum);
    put_float(rt, corners + 0x20u, z);
    put_float(rt, corners + 0x24u, sum + x);
    put_float(rt, corners + 0x28u, y - difference);
    put_float(rt, corners + 0x2Cu, z);

    call(rt, ctx, 0x08B569A0u, {plane});
    call(rt, ctx, 0x08B568DCu, {word(rt, self + 0x1B0u)});
    call(rt, ctx, 0x08B5A7F0u, {plane, item + 0x30u});
    call(rt, ctx, 0x08B56940u, {plane});

    const float distance = float_at(rt, plane + 0xCu);
    const u32 kind = u8_at(rt, item + 2u) >> 6;
    put(rt, self + 0x1ACu, plane);
    put(rt, self + 0x1A4u, 0x08C8A220u + kind * 0x20u);
    put(rt, self + 0x1A8u, corners);

    u32 behind = 0u;  // one bit per corner behind the plane
    if (!(distance < 0.0f)) {
        for (u32 i = 0u; i != 4u; ++i) {
            const u32 corner = corners + i * 0xCu;
            const float side = psp_mul(float_at(rt, corner), float_at(rt, plane)) +
                               psp_mul(float_at(rt, corner + 4u), float_at(rt, plane + 4u)) +
                               psp_mul(float_at(rt, corner + 8u), float_at(rt, plane + 8u)) +
                               float_at(rt, plane + 0xCu);
            if (side < 0.0f) {
                behind |= 1u << i;
                call(rt, ctx, 0x088F32A4u, {self, cuts + i * 0xCu, corner});
            }
        }
        if (behind == 0u) {
            call(rt, ctx, 0x088F3254u, {self, corners, material, kind});
            return;
        }
        if (behind == 0xFu) {
            call(rt, ctx, 0x088F3254u, {self, corners, material, kind});
            return;
        }
    } else {
        call(rt, ctx, 0x088F3254u, {self, corners, material, kind});
        return;
    }

    const u32 edges = behind << 4;
    u32 near_edge = 0xFFFFFFFFu, far_edge = 0xFFFFFFFFu;
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 mask = 0x33u << i;
        const u32 hit = edges & mask;
        if (hit == 0u || hit == (mask & 0xF0u)) continue;
        if (hit == 0x10u << i) {
            const float t = call_float(rt, ctx, 0x088F3304u, {self, far_side, i});
            far_edge = i;
            call(rt, ctx, 0x088F3400u, {self, far_side, cuts + i * 0xCu}, {psp_mul(size, t)});
        } else {
            const float t = call_float(rt, ctx, 0x088F3304u, {self, near_side, i});
            near_edge = i;
            call(rt, ctx, 0x088F3400u, {self, near_side, cuts + 0xCu + i * 0xCu}, {psp_mul(size, 1.0f - t)});
        }
    }

    const u32 behind_count =
        call(rt, ctx, 0x088F3484u, {self, near_edge, far_edge, vertices, extra, near_side, far_side, cuts});
    call(rt, ctx, 0x088F3564u, {self, behind_count, vertices, extra});
    call(rt, ctx, 0x088F2F90u, {self, vertices, extra, material, word(rt, item + 4u), behind_count});
    const u32 front_count =
        call(rt, ctx, 0x088F3484u, {self, far_edge, near_edge, vertices, extra, far_side, near_side, corners});
    call(rt, ctx, 0x088F3564u, {self, front_count, vertices, extra});
    call(rt, ctx, 0x088F2F90u, {self, vertices, extra, material, material, front_count});
}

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

// Binary search over the 0x28-byte entries of the table at word(self + 0x58) (keys at +0x24 relative to the first key,
// f12 the key shifted by +0x14 when negative): returns the last index whose key is below f12, or 0 when fewer than two.
void func_08900F94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    float x = float_argument(ctx, 0);
    const u32 table = word(rt, self + 0x58u);
    const float first_key = float_at(rt, table + 0x24u);
    const s32 count = static_cast<s32>(word(rt, self + 0x54u));
    x -= first_key;
    if (x < 0.0f) x += float_at(rt, self + 0x14u);
    if (count < 2) {
        give(ctx, 0u);
        return;
    }
    s32 high = count;
    s32 low = 1;
    while (true) {
        const s32 mid = (high + low) / 2;
        float key = float_at(rt, table + 40u * static_cast<u32>(mid) + 0x24u) - first_key;
        if (key < 0.0f) key += float_at(rt, self + 0x14u);
        if (key < x) {
            low = mid + 1;
        } else {
            high = mid;
        }
        if (low >= high) break;
    }
    give(ctx, static_cast<u32>(low - 1));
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

GT_DECOMP(0x088F381Cu, gt::game::st_088F381C_r481::func_088F381C, gt::ReturnKind::Word);
GT_DECOMP(0x088F6C78u, gt::game::st_088F381C_r481::func_088F6C78, gt::ReturnKind::Word);
GT_DECOMP(0x08900F94u, gt::game::st_088F381C_r481::func_08900F94, gt::ReturnKind::Word);
GT_DECOMP(0x08902C00u, gt::game::st_088F381C_r481::func_08902C00, gt::ReturnKind::Word);
