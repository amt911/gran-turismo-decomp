// Structured rewrites of functions from 08AF3870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF3870_r2147 {

using namespace gt::game::structured;

namespace {

static void copy_vector_r2147(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

// A column of a 4x4 matrix (three floats, 0x10 apart) into a vector.
static void copy_column_r2147(Runtime &rt, u32 to, u32 column) {
    for (u32 row = 0u; row < 3u; ++row) put(rt, to + row * 4u, word(rt, column + row * 0x10u));
}

// 0x08B509EC (look-at matrix into view): eye, centre and up.x / up.y in f12-f19, up.z on the stack.
static void look_at_r2147(Runtime &rt, AllegrexContext &ctx, u32 view, u32 eye, u32 centre, u32 up, u32 stack) {
    const float up_z = float_at(rt, up + 8u);
    const float eye_x = float_at(rt, eye), eye_y = float_at(rt, eye + 4u), eye_z = float_at(rt, eye + 8u);
    const float centre_x = float_at(rt, centre), centre_y = float_at(rt, centre + 4u), centre_z = float_at(rt, centre + 8u);
    const float up_x = float_at(rt, up), up_y = float_at(rt, up + 4u);
    put_float(rt, stack, up_z);
    call(rt, ctx, 0x08B509ECu, {view}, {eye_x, eye_y, eye_z, centre_x, centre_y, centre_z, up_x, up_y});
}

} // namespace

} // namespace st_08AF3870_r2147
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AF3870_r2147;

// Camera fitting for a point cloud (self, camera, count, points, transform): computes the camera matrix and projection,
// then four passes aim the view at the points' centre and solve a shift and a scale per axis. Writes view at self+0x60,
// projection at self+0x20.
GT_FUNCTION(0x08AF3870u, fit_view_and_projection_to_points, Void, (Game &game, Ptr<Object_08AF3300> self, u32 camera, s32 count, u32 points, u32 transform)) {
    GT_FRAME(0x240u);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_1C, 0x1Cu);
    GT_LOCAL(float, local_28, 0x28u);
    GT_LOCAL(float, local_34, 0x34u);
    GT_LOCAL(float, local_40, 0x40u);
    GT_LOCAL(Vector3, local_4C, 0x4Cu);
    const u32 stack = frame.at(0x0u);
    GT_LOCAL(Vector3, centre, 0x58u);
    const u32 eye = frame.at(0x64u);
    GT_LOCAL(u32[3], up, 0x70u);
    const u32 scales = frame.at(0x7Cu);
    const u32 shifts = frame.at(0x88u);
    const u32 camera_matrix = frame.at(0xB0u);
    GT_LOCAL(Object_08AF4B0C, projection, 0xF0u);
    const u32 view = frame.at(0x130u);
    const u32 view_transform = frame.at(0x170u);
    const u32 extents = frame.at(0x1B0u);
    // The original reloads both from the frame after the calls, so a callee that writes there is honoured.
    const u32 points_slot = frame.at(0x1F0u);
    const u32 transform_slot = frame.at(0x1F4u);

    // The two trailing arguments are stored into the caller's own argument area before the first call.
    put(game, points_slot, points);
    put(game, transform_slot, transform);

    call_virtual(game, camera, 0xCu, {camera_matrix, camera});
    func_08B507B8(game, camera_matrix);
    call_virtual(game, camera, 8u, {address_of(projection), camera});
    const float aspect = func_08AF4B0C(game, &projection);

    bits(centre.x) = 0u;
    put(game, eye, word(game, frame.at(0xE0u)));
    put(game, eye + 4u, word(game, frame.at(0xE4u)));
    bits(centre.y) = 0u;
    put(game, eye + 8u, word(game, frame.at(0xE8u)));
    up[0] = word(game, frame.at(0xC0u));
    bits(centre.z) = 0u;
    up[1] = word(game, frame.at(0xC4u));
    up[2] = word(game, frame.at(0xC8u));

    u32 point = count > 0 ? word(game, points_slot) : 0u;
    for (s32 index = 0; index < count; ++index, point += 12u) {
        copy_vector_r2147(game, scales, point);
        transform_point_by_matrix4(game, shifts, word(game, transform_slot), scales);
        add_vector3(game, &centre.x, &centre.x, shifts);
    }
    divide_vector3_by_scalar(game, &centre, static_cast<float>(count));

    for (u32 pass = 0u; pass < 4u; ++pass) {
          // left by the two delay loops below
        look_at_r2147(game.rt, game.ctx, view, eye, address_of(centre), address_of(up[0]), stack);
        func_08B4E9CC(game, view_transform, view, word(game, transform_slot));

        put(game, extents + 4u, 0x7F7FFFFFu);
        put(game, extents + 0xCu, 0xFF7FFFFFu);
        put(game, extents, 0x7F7FFFFFu);
        put(game, extents + 8u, 0xFF7FFFFFu);
        u32 cursor = count > 0 ? word(game, points_slot) : 0u;
        for (s32 index = 0; index < count; ++index, cursor += 12u) {
            copy_vector_r2147(game, frame.at(0x94u), cursor);
            transform_point_by_matrix4(game, frame.at(0xA0u), view_transform, frame.at(0x94u));
            // Track the points with the lowest and highest projected coordinate per axis; the records at extents+0x10.. and
            // extents+0x28.. walk in steps of 12 bytes, one record per axis updated.
            Ptr<Vector3> low_record = extents + 0x10u;
            u32 high_record = extents + 0x20u;
            for (u32 axis = 0u; axis < 2u; ++axis) {
                const float scaled = float_at(game, frame.at(0xA0u) + axis * 4u) / -float_at(game, frame.at(0xA8u));
                if (scaled < float_at(game, extents + axis * 4u)) {
                    put_float(game, extents + axis * 4u, scaled);
                    low_record->x = float_at(game, frame.at(0xA0u));
                    low_record->y = float_at(game, frame.at(0xA4u));
                    low_record->z = float_at(game, frame.at(0xA8u));
                }
                ++low_record;
                if (float_at(game, extents + 8u + axis * 4u) < scaled) {
                    put_float(game, extents + 8u + axis * 4u, scaled);
                    put_float(game, high_record + 8u, float_at(game, frame.at(0xA0u)));
                    put_float(game, high_record + 0xCu, float_at(game, frame.at(0xA4u)));
                    put_float(game, high_record + 0x10u, float_at(game, frame.at(0xA8u)));
                }
                high_record += 0xCu;
            }
        }

        for (u32 axis = 0u; axis < 2u; ++axis) {
            const float upper = float_at(game, extents + 8u + axis * 4u);
            const float lower = float_at(game, extents + axis * 4u);
            const float window_low = self->window_low[axis];
            const float window_high = self->window_high[axis];
            const float low_lower = psp_mul(window_low, lower);
            const float high_lower = psp_mul(window_high, lower);
            const float high_upper = psp_mul(window_high, upper);
            const float middle = window_low - window_high - psp_mul(upper, low_lower) + psp_mul(upper, high_lower);
            const float constant = psp_mul(psp_mul(psp_mul(window_low, upper) - high_lower, -4.0f), high_upper - low_lower);
            const float leading = low_lower - high_upper;
            const float root = std::sqrt(psp_mul(middle, middle) + constant);
            const Ptr<float> shift_slot = shifts + axis * 4u;
            if (leading == 0.0f) {
                *shift_slot = (lower + upper) / (psp_mul(lower, upper) - 1.0f);
            } else {
                const float half = 0.5f / leading;
                float shift = psp_mul(half, middle + root);
                const float alternate = psp_mul(half, middle - root);
                if (1.0f <= psp_mul(lower, shift) || 1.0f <= psp_mul(upper, shift)) shift = alternate;
                *shift_slot = shift;
            }
            const float shift = *shift_slot;
            const float span = window_high - window_low;
            const float lower_ratio = (lower + shift) / (1.0f - psp_mul(lower, shift));
            const float upper_ratio = (upper + shift) / (1.0f - psp_mul(upper, shift));
            put_float(game, scales + axis * 4u, (upper_ratio - lower_ratio) / span);
        }

        const float scale_y = float_at(game, scales + 4u);
        const float scale_x = float_at(game, scales);
        const float fitted_x = psp_mul(aspect, scale_y);
        if (fitted_x < scale_x) {
            const float fitted_y = scale_x / aspect;
            const float inverse_x = 1.0f / scale_x;
            const float window_low = self->window_low[1u];
            const float window_high = self->window_high[1u];
            const float lower = float_at(game, extents + 4u);
            const float upper = float_at(game, extents + 0xCu);
            const float inverse_y = 1.0f / fitted_y;
            projection.inverse_x = inverse_x;
            projection.inverse_y = inverse_y;
            const float shift = compute_tangent_of_difference(game, fitted_y, window_low, window_high, lower, upper);
            put_float(game, shifts + 4u, shift);
        } else {
            const float inverse_y = 1.0f / scale_y;
            const float inverse_x = 1.0f / fitted_x;
            const float window_low = self->window_low[0u];
            const float window_high = self->window_high[0u];
            const float lower = float_at(game, extents);
            const float upper = float_at(game, extents + 8u);
            projection.inverse_y = inverse_y;
            projection.inverse_x = inverse_x;
            const float shift = compute_tangent_of_difference(game, fitted_x, window_low, window_high, lower, upper);
            put_float(game, shifts, shift);
        }

        bits(local_4C.x) = bits(centre.x);
        bits(local_4C.z) = bits(centre.z);
        bits(local_4C.y) = bits(centre.y);
        subtract_vector3(game, &local_4C.x, &local_4C.x, eye);
        const float distance = std::sqrt(get_squared_length_vector3(game, &local_4C));

        copy_column_r2147(game, address_of(local_28), view);
        scale_vector3(game, &local_28, distance);
        const float shift_x = float_at(game, shifts);
        copy_vector_r2147(game, address_of(local_34), address_of(local_28));
        scale_vector3(game, &local_34, shift_x);

        copy_column_r2147(game, address_of(local_10), view + 4u);
        scale_vector3(game, &local_10, distance);
        const float shift_y = float_at(game, shifts + 4u);
        copy_vector_r2147(game, address_of(local_1C), address_of(local_10));
        scale_vector3(game, &local_1C, shift_y);

        copy_vector_r2147(game, address_of(local_40), address_of(local_34));
        add_vector3(game, &local_40, &local_40, &local_1C);
        subtract_vector3(game, &centre.x, &centre.x, &local_40);
    }

      // the delay slot of the pass loop's branch
    look_at_r2147(game.rt, game.ctx, self + 0x60u, eye, address_of(centre), address_of(up[0]), stack);
    copy_matrix4_vfpu(game, self + 0x20u, address_of(projection));
}

} // namespace gt::game
