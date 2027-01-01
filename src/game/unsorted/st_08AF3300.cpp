// Structured rewrites of functions from 08AF3300 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Fits a camera to points: a0 = output (projection from +0x20, view at +0x60, window rectangle at +4), a1 = camera object,
// a2 = point count, a3 = 12-byte points, t0 = their transform. Four passes move the eye until the points fill the window.
GT_FUNCTION(0x08AF3300u, fit_camera_to_points, Void, (Game &game, Ptr<Object_08AF3300> self, u32 camera, s32 count, u32 points, u32 transform)) {
    Frame frame(game, 0x240u);
    const u32 stack = frame.at(0x0u);
    const u32 scales = frame.at(0x10u);      // one per axis
    const u32 offsets = frame.at(0x18u);     // one per axis
    const u32 eye = frame.at(0x5Cu);
    const u32 up = frame.at(0x68u);
    const u32 direction = frame.at(0x74u);
    const u32 target = frame.at(0x80u);
    const u32 point = frame.at(0x8Cu);
    const u32 projected = frame.at(0x98u);
    const u32 camera_matrix = frame.at(0xF0u);
    const u32 view = frame.at(0x130u);
    const u32 view_transform = frame.at(0x170u);
    const u32 extents = frame.at(0x1B0u);    // minimum x, y, then maximum x, y
    const u32 lower_points = frame.at(0x1C0u);
    const u32 upper_points = frame.at(0x1D8u);

    put(game, frame.at(0x1F0u), points);
    put(game, frame.at(0x1F4u), transform);
    call_virtual(game, camera, 0xCu, {camera_matrix, camera});
    func_08B507B8(game, camera_matrix);
    call_virtual(game, camera, 8u, {frame.at(0xB0u), camera});
    copy_matrix4_vfpu(game, self + 0x20u, frame.at(0xB0u));

    const float inverse_height = 1.0f / self->height;
    const float inverse_width = 1.0f / self->width;
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, eye + offset, word(game, frame.at(0x120u) + offset));
    put_float(game, scales + 4u, inverse_height);
    put_float(game, scales, inverse_width);
    put(game, frame.at(0x14u), bits_of(inverse_height));
    put(game, frame.at(0x10u), bits_of(inverse_width));
    for (u32 offset = 0u; offset < 12u; offset += 4u) {
        put(game, up + offset, word(game, frame.at(0x100u) + offset));
        put(game, direction + offset, word(game, frame.at(0x110u) + offset));
    }

    for (u32 pass = 0u; pass < 4u; ++pass) {
        for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, target + offset, word(game, eye + offset));
        subtract_vector3(game, target, target, direction);
        const float up_z = float_at(game, up + 8u);
        const float eye_x = float_at(game, eye), eye_y = float_at(game, eye + 4u), eye_z = float_at(game, eye + 8u);
        const float target_x = float_at(game, target), target_y = float_at(game, target + 4u), target_z = float_at(game, target + 8u);
        const float up_x = float_at(game, up), up_y = float_at(game, up + 4u);
        put_float(game, stack, up_z);
        build_look_at_matrix(game, view, eye_x, eye_y, eye_z, target_x, target_y, target_z, up_x, up_y);
        func_08B4E9CC(game, view_transform, view, word(game, frame.at(0x1F4u)));  // reloaded from its slot

        put(game, extents + 4u, 0x7F7FFFFFu);
        put(game, extents + 0xCu, 0xFF7FFFFFu);
        put(game, extents, 0x7F7FFFFFu);
        put(game, extents + 8u, 0xFF7FFFFFu);
        u32 source = count > 0 ? word(game, frame.at(0x1F0u)) : 0u;  // the points, reloaded on every pass
        for (s32 index = 0; index < count; ++index, source += 12u) {
            for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, point + offset, word(game, source + offset));
            transform_point_by_matrix4(game, projected, view_transform, point);
            for (u32 axis = 0u; axis < 2u; ++axis) {
                const float depth = -float_at(game, projected + 8u);
                const float ratio = float_at(game, projected + axis * 4u) / depth;
                const Ptr<Object_08AF3300_minimum> minimum = extents + axis * 4u;
                if (ratio < minimum->minimum_ratio) {
                    minimum->minimum_ratio = ratio;
                    for (u32 offset = 0u; offset < 12u; offset += 4u) {
                        put(game, extents + 0x10u + axis * 12u + offset, word(game, projected + offset));
                    }
                }
                if (minimum->maximum_ratio < ratio) {
                    minimum->maximum_ratio = ratio;
                    for (u32 offset = 0u; offset < 12u; offset += 4u) {
                        put(game, extents + 0x28u + axis * 12u + offset, word(game, projected + offset));
                    }
                }
            }
        }

        // The window is (self + 4, self + 8) to (self + 0xC, self + 0x10).
        const float low_y = self->window_low[1u];
        const float high_y = self->window_high[1u];
        const float low_x = self->window_low[0u];
        const float high_x = self->window_high[0u];
        const float extent_x = float_at(game, extents + 8u) - float_at(game, extents);
        const float size_x = psp_mul(high_x - low_x, inverse_width);
        const float size_y = psp_mul(inverse_height, high_y - low_y);
        const float extent_y = float_at(game, extents + 0xCu) - float_at(game, extents + 4u);
        const u32 axis = (extent_x / size_x <= extent_y / size_y) ? 1u : 0u;

        // The tighter axis fixes the distance of the eye and its own offset.
        const float scale = float_at(game, scales + axis * 4u);
        const float high = psp_mul(scale, self->window_high[axis]);
        const float low = psp_mul(self->window_low[axis], scale);
        const Ptr<float> lower_point = lower_points + axis * 12u;
        const Ptr<float> upper_point = upper_points + axis * 12u;
        const float lower_depth = -lower_point[2u];
        const float upper_depth = -upper_point[2u];
        const float product = psp_mul(low, high);
        const float lower_side = lower_point[axis];
        const float upper_side = upper_point[axis];
        const float offset = (psp_mul(lower_depth, product) - psp_mul(upper_depth, product) - psp_mul(high, lower_side) +
                              psp_mul(low, upper_side)) /
                             (high - low);
        const float distance = (upper_side + (psp_mul(low, lower_depth) - psp_mul(high, upper_depth) - lower_side)) /
                               (high - low);

        // The other axis only needs its offset at that distance.
        const u32 other = axis ^ 1u;
        const float other_scale = float_at(game, scales + other * 4u);
        const float other_high = psp_mul(other_scale, self->window_high[other]);
        const float other_low = psp_mul(self->window_low[other], other_scale);
        const Ptr<float> other_lower = lower_points + other * 12u;
        const Ptr<float> other_upper = upper_points + other * 12u;
        put_float(game, offsets + axis * 4u, offset);
        const float from_lower = distance - other_lower[2u];
        const float from_upper = distance - other_upper[2u];
        const float other_lower_side = other_lower[other];
        const float other_upper_side = other_upper[other];
        const float other_offset =
            (psp_mul(from_upper, psp_mul(other_low, from_lower)) + psp_mul(from_upper, psp_mul(other_high, from_lower)) -
             psp_mul(other_lower_side, from_upper) - psp_mul(from_lower, other_upper_side)) /
            (from_lower + from_upper);
        put_float(game, offsets + other * 4u, other_offset);
          // left in v0: the vector calls below and after the loop do not set it

        // eye += direction * distance - view x axis * offset x - view y axis * offset y.
        for (u32 offset_index = 0u; offset_index < 12u; offset_index += 4u) {
            put(game, frame.at(0x38u) + offset_index, word(game, direction + offset_index));
        }
        scale_vector3(game, frame.at(0x38u), distance);
        const float offset_x = float_at(game, offsets);
        for (u32 row = 0u; row < 3u; ++row) put(game, frame.at(0x2Cu) + row * 4u, word(game, view + row * 0x10u));
        scale_vector3(game, frame.at(0x2Cu), offset_x);
        for (u32 offset_index = 0u; offset_index < 12u; offset_index += 4u) {
            put(game, frame.at(0x44u) + offset_index, word(game, frame.at(0x38u) + offset_index));
        }
        subtract_vector3(game, frame.at(0x44u), frame.at(0x44u), frame.at(0x2Cu));
        const float offset_y = float_at(game, offsets + 4u);
        for (u32 row = 0u; row < 3u; ++row) put(game, frame.at(0x20u) + row * 4u, word(game, view + 4u + row * 0x10u));
        scale_vector3(game, frame.at(0x20u), offset_y);
        for (u32 offset_index = 0u; offset_index < 12u; offset_index += 4u) {
            put(game, frame.at(0x50u) + offset_index, word(game, frame.at(0x44u) + offset_index));
        }
        subtract_vector3(game, frame.at(0x50u), frame.at(0x50u), frame.at(0x20u));
        add_vector3(game, eye, eye, frame.at(0x50u));
    }

    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, projected + offset, word(game, eye + offset));
    subtract_vector3(game, projected, projected, direction);
    const float up_z = float_at(game, up + 8u);
    const float eye_x = float_at(game, eye), eye_y = float_at(game, eye + 4u), eye_z = float_at(game, eye + 8u);
    const float target_x = float_at(game, projected), target_y = float_at(game, projected + 4u), target_z = float_at(game, projected + 8u);
    const float up_x = float_at(game, up), up_y = float_at(game, up + 4u);
    put_float(game, stack, up_z);
    build_look_at_matrix(game, address_of(self->look_at_matrix), eye_x, eye_y, eye_z, target_x, target_y, target_z, up_x, up_y);
}

// (context, first, first_data, second, second_data): tests every block of `first` against every block of `second` with
// 0x08AFDA58 / 0x08AFDCD8, keeping the last hit; flags it, passes it to 0x08B012D8 and returns whether there was one.
GT_FUNCTION(0x08AFFA70u, find_contacts_between_objects, Word, (Game &game, Ptr<Object_08AFD994_1> context, Ptr<Object_08AFD524> first, u32 first_data, Ptr<Object_08AFD524> second, u32 second_data)) {
    Frame frame(game, 0x240u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x210u}, {17u, 0x214u}, {18u, 0x218u}, {19u, 0x21Cu}, {20u, 0x220u},
                           {21u, 0x224u}, {22u, 0x228u}, {23u, 0x22Cu}, {30u, 0x230u}, {31u, 0x234u}});
    const Ptr<Object_088A82F8_2> first_table = first->collision_shape;
    const Ptr<Object_088A82F8_2> second_table = second->collision_shape;
    put(game, frame.at(0x1F8u), first_table);
    put(game, frame.at(0x1F4u), second_table);
    Ptr<u16> hit = 0u;
    if (u16_at(game, word(game, frame.at(0x1F8u)) + 0x7Eu) > 0u) {
        const u32 first_rows = frame.at(0x30u);
        const u32 second_rows = frame.at(0x110u);
        const u32 first_position = frame.at(0x18u);
        const u32 second_position = frame.at(0x24u);
        const u32 first_entries = word(game, frame.at(0x1F8u)) + 0x27Cu;
        put(game, frame.at(0x1FCu), second + 0x20u);
        put(game, frame.at(0x200u), first + 0x20u);
        put(game, frame.at(0x204u), first_entries);
        s32 outer = 0;
        do {
            const u32 i = static_cast<u32>(outer);
            transform_vertices_to_relative_frame(game, first, first_rows, i, second, word(game, frame.at(0x1FCu)), first_position);
            const u32 kind = bit_field(word(game, word(game, frame.at(0x204u))), 8u, 4u);
            const Ptr<Object_08AFFA70_table> table = word(game, frame.at(0x1F4u));
            const u32 second_count = table->second_count;
            put(game, frame.at(0x1F0u), kind);
            if (second_count > 0u) {
                Ptr<Object_08AFFA70_second_entry> second_entry = address_of(table->second_entry);
                s32 inner = 0;
                do {
                    const u32 j = static_cast<u32>(inner);
                    transform_vertices_to_relative_frame(game, second, second_rows, j, first, word(game, frame.at(0x200u)), second_position);
                    const u32 second_kind = bit_field(second_entry->kind, 8u, 4u);
                    put(game, frame.at(8u), hit);
                    ++second_entry;
                    put(game, frame.at(4u), j);
                    put(game, frame.at(0x10u), 0u);
                    put(game, frame.at(0x14u), 0u);
                    put(game, frame.at(0u), second_data);
                    put(game, frame.at(0xCu), frame.at(0x14u));
                    const u32 answer = add_point_plane_contacts(game, first, context, first_data, i, second_rows, second_kind, second_position, second);
                    put(game, frame.at(0xCu), frame.at(0x10u));
                    put(game, frame.at(8u), answer);
                    put(game, frame.at(0u), first_data);
                    put(game, frame.at(4u), i);
                    const u32 answer_2 = add_point_plane_contacts(game, second, context, second_data, j, first_rows, word(game, frame.at(0x1F0u)), first_position, first);
                    put(game, frame.at(4u), answer_2);
                    put(game, frame.at(8u), word(game, frame.at(0x14u)));
                    put(game, frame.at(0u), j);
                    const u32 answer_3 = add_edge_pair_contacts(game, first, context, first_data, i, second_rows, second_position, second, second_data);
                    put(game, frame.at(4u), answer_3);
                    put(game, frame.at(8u), word(game, frame.at(0x10u)));
                    ++inner;
                    put(game, frame.at(0u), i);
                    hit = add_edge_pair_contacts(game, second, context, second_data, j, first_rows, first_position, first, first_data);
                } while (inner < signed_of(u16_at(game, word(game, frame.at(0x1F4u)) + 0x7Eu)));
            }
            ++outer;
            const Ptr<Object_08AFFA70_table_of_first> table_of_first = word(game, frame.at(0x1F8u));
            const u32 next_entry = word(game, frame.at(0x204u)) + 0x200u;
            const s32 first_count = signed_of(table_of_first->first_count);
            put(game, frame.at(0x204u), next_entry);
            if (outer >= first_count) break;
        } while (true);
    }
    if (hit != 0u) {
        *hit |= 1u;
        remove_unflagged_chain_nodes(game, pointer_cast<Object_08B012D8>(hit), context);
    }
    return hit != 0u ? 1u : 0u;
}

} // namespace gt::game
