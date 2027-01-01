// Structured rewrites of functions from 08902120 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088D.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08902120 {

using namespace gt::game::structured;

namespace {

static void copy_vector_044(Game &game, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, to + offset, word(game, from + offset));
}

} // namespace

} // namespace st_08902120
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08902120;

// Walks the binary space tree of `tree` (one byte per node: split axis in the top two bits, position in the low six) along the
// segment `ray` (origin, direction) clipped to `box`, handing each leaf cell to 0x0890171C; returns 1 as soon as one answers non-zero.
GT_FUNCTION(0x08902120u, intersect_ray_with_tree, Word, (Game &game, Ptr<Object_08900DE8> tree, Ptr<Object_088D2D10_1> query, Ptr<float> box, Ptr<Object_08902120_3> ray)) {
    GT_FRAME(0x600u);
    GT_LOCAL(float[2], span, 0u);          // t at entry, t at exit
    GT_LOCAL(Vector3, near_point, 8u);
    GT_LOCAL(Vector3, far_point, 0x14u);
    const u32 lower_bounds = frame.at(0x20u);
    const u32 upper_bounds = frame.at(0x2Cu);
    const u32 stack = frame.at(0x38u);      // records of 0x2C bytes: t_min, t_max, node, cell, level, box[6]

    if (intersect_ray_with_box(game, box, address_of(ray->x), &span[0], &span[1]) == 0u) {
        return 0u;
    }
    put_float(game, stack, span[0]);
    put_float(game, stack + 4u, span[1]);
    put(game, stack + 0x10u, tree->level_count - 1u);
    for (u32 i = 0u; i < 6u; ++i) put(game, stack + 0x14u + i * 4u, bits(box[i]));
    put(game, stack + 8u, 0u);
    put(game, stack + 0xCu, 0u);

    s32 depth = 1;
    do {
        --depth;
        Ptr<Object_08902120_record> record = stack + static_cast<u32>(depth) * 0x2Cu;
        const float t_min = record->t_min;
        span[0] = t_min;
        float t_max = record->f4;
        span[1] = t_max;
        u32 node = record->f8;
        s32 level = signed_of(record->level);
        u32 cell = record->fC;
        for (u32 i = 0u; i < 6u; ++i) put(game, lower_bounds + i * 4u, record->lower_bounds[i]);

        while (level >= 0) {
            const u32 packed = u8_at(game, tree->far_nodes + node);
            const u32 axis = (packed >> 6) * 4u;
            const float upper = float_at(game, upper_bounds + axis);
            const float fraction = (static_cast<float>(packed & 0x3Fu) + 0.5f) * 0.015625f;
            const float lower = float_at(game, lower_bounds + axis);
            const float direction = float_at(game, ray + axis + 0xCu);
            const float origin = float_at(game, ray + axis);
            const float split = (1.0f - fraction) * lower + fraction * upper;
            const float distance = split - origin;
            float t;
            if (direction == 0.0f)
                t = float_of(distance < 0.0f ? 0xFF7FFFFFu : 0x7F7FFFFFu);
            else
                t = distance / direction;

            const bool upper_first = !(0.0f < distance);
            const u32 upper_child = node + (1u << (static_cast<u32>(level) & 31u));
            const u32 lower_child = node + 1u;
            const u32 first_node = upper_first ? upper_child : lower_child;
            const u32 second_node = upper_first ? lower_child : upper_child;
            const u32 first_cell = upper_first ? cell * 2u + 1u : cell * 2u;
            const u32 second_cell = upper_first ? cell * 2u : cell * 2u + 1u;
            const u32 first_side = upper_first ? lower_bounds : upper_bounds;
            const u32 second_side = upper_first ? upper_bounds : lower_bounds;
            --level;

            if (t_max < t || t < 0.0f) {
                node = first_node;
                cell = first_cell;
                put_float(game, first_side + axis, split);
            } else if (t < t_min) {
                node = second_node;
                cell = second_cell;
                put_float(game, second_side + axis, split);
            } else {
                // The segment crosses the plane: keep the second child for later, up to where this one ends.
                record->f4 = t_max;
                record->t_min = t;
                record->f8 = second_node;
                record->fC = second_cell;
                record->level = static_cast<u32>(level);
                for (u32 i = 0u; i < 3u; ++i) {
                    const u32 low = word(game, lower_bounds + i * 4u);
                    const u32 high = word(game, upper_bounds + i * 4u);
                    record->lower_bounds[i] = low;
                    record->lower_bounds[i + 3u] = high;
                }
                put_float(game, first_side + axis, split);
                put_float(game, record + (upper_first ? 0x20u : 0x14u) + axis, split);
                t_max = t;
                ++depth;
                ++record;
                span[1] = t;
                node = first_node;
                cell = first_cell;
            }
        }

        const float dx = ray->dx;
        const float dy = ray->dy;
        const float dz = ray->dz;
        const float x = ray->x;
        const float y = ray->y;
        const float z = ray->f8;
        near_point.x = x + psp_mul(t_min, dx);
        far_point.x = x + psp_mul(dx, t_max);
        near_point.y = y + psp_mul(t_min, dy);
        far_point.y = y + psp_mul(t_max, dy);
        near_point.z = z + psp_mul(t_min, dz);
        far_point.z = z + psp_mul(t_max, dz);
        if (intersect_segment_with_cell(game, tree, query, &near_point, &far_point, cell) != 0u) {
            return 1u;
        }
    } while (depth > 0);
    return 0u;
}

// For a position (a float triple) not below the object's height at +0x24, clamps its height to +0x30 and calls 0x08908A14,
// or 0x08901DB8 when the object has both lists (+0x8C, +0x90). Arguments: object, query, position.
GT_FUNCTION(0x08902554u, cast_down_from_position, Word, (Game &game, Ptr<Object_08900DE8> object, Ptr<Object_088D2D10_1> query, Ptr<Vector3> position)) {
    GT_FRAME(0x40u);
    float height = position->y;
    const float floor = object->floor;
    if (height < floor) {
        return 0u;
    }
    const u32 first_list = object->first_list;
    const Ptr<Object_0890171C_grid> second_list = first_list != 0u ? Ptr<Object_0890171C_grid>(object->grid) : nullptr;
    if (second_list == 0u) {
        const float ceiling = object->ceiling;
        if (!(height < ceiling)) height = ceiling;
        const float x = position->x;
        const float z = position->z;
        const u32 probe = frame.at(0x18u);
        put_float(game, probe + 4u, height);
        put_float(game, probe, x);
        put_float(game, probe + 0x10u, -1.0f);
        put(game, probe + 0xCu, 0u);
        put(game, probe + 0x14u, 0u);
        put_float(game, probe + 8u, z);
        return intersect_ray_with_tree_2(game, query, object, probe);
    } else {
        const float ceiling = object->ceiling;
        const float x = position->x;
        GT_LOCAL(float[3], low_end, 0u);
        GT_LOCAL(float[3], high_end, 0xCu);
        low_end[0] = x;
        if (!(height < ceiling)) height = ceiling;
        const u32 last = object->level_count - 1u;
        const float z = position->z;
        low_end[1] = height;
        high_end[0] = x;
        high_end[1] = floor;
        high_end[2] = z;
        low_end[2] = z;
        return intersect_segment_with_tree_2(game, object, query, address_of(object->bounds), &low_end[0], &high_end[0], 0u, last, 0u);
    }
}

// Tests the segment from `from` to `to` against the object: through 0x088FB8F8 and 0x08901DB8 when it has both lists
// (+0x8C, +0x90), else by building {from, to - from} and calling 0x08908A14. Arguments: object, query, from, to.
GT_FUNCTION(0x089030ECu, intersect_segment, Word, (Game &game, Ptr<Object_08900DE8> object, Ptr<Object_088D2D10_1> query, Ptr<Object_088FA58C_2> from, Ptr<Object_088FA58C_3> to)) {
    u32 result = 0u;
    GT_FRAME(0x50u);
    GT_LOCAL(float[3], delta, 0u);
    const u32 segment = frame.at(0x18u);

    if (object->first_list != 0u) {
        const Ptr<Object_0890171C_grid> second_list = object->grid;
        if (second_list != 0u) {
            const Ptr<float> bounds = address_of(object->bounds);
            GT_LOCAL(Object_088FB8F8_2, clipped, 0xCu);
            if ((result = copy_and_clip_segment(game, bounds, pointer_cast<Object_088FB8F8_1>(&delta[0]), &clipped, address_of(from->x), address_of(to->x))) != 0u) {
                const u32 last = object->level_count - 1u;
                return intersect_segment_with_tree_2(game, object, query, bounds, &delta[0], &clipped.f0, 0u, last, 0u);
            }
            return result;
        }
    }
    const float dz_end = to->z;
    const float dx = float_at(game, to) - float_at(game, from);
    const float dy = to->y - from->y;
    const float dz = dz_end - from->z;
    delta[0] = dx;
    delta[1] = dy;
    delta[2] = dz;
    gt_libc_memmove(game, segment, address_of(from->x), 12u);
    gt_libc_memmove(game, segment + 12u, pointer_cast<u8>(&delta[0]), 12u);
    return intersect_ray_with_tree_2(game, query, object, segment);
}

// Writes into `out` a point beside the track at the place given by `input` (float 0: signed lateral offset, float 1: distance
// along the track), 3.0 above it unless 0x08904A04 finds a height. Returns `out`. Arguments: out, track, input.
GT_FUNCTION(0x08904A8Cu, get_point_beside_track_2, Void, (Game &game, Ptr<Object_088D2D2C> out, Ptr<Object_08903350> track, Ptr<Object_08904A8C_2> input)) {
    GT_FRAME(0x100u);

    const float position = wrap_by_period_2(game, track, input->position);
    const u32 index = find_key_index_before_2(game, track, position);
    const Ptr<Object_08905000_3> records = track->points;  // 0x28 bytes each
    const u32 count = track->record_count;
    const Ptr<Object_08905000_3> current = records + index * 0x28u;
    const Ptr<Object_08904A8C_following> following = records + (index + 1u != count ? (index + 1u) * 0x28u : 0u);
    const float length = current->track_position;
    const float travelled = get_wrapped_difference(game, track, 0u, position, length);
    const float span = get_wrapped_difference(game, track, 0u, following->track_position, length);
    const float ratio = travelled / span;

    GT_LOCAL(float, origin, 0x78u);
    GT_LOCAL(float, step, 0x60u);
    GT_LOCAL(float, centre, 0x6Cu);
    copy_vector_044(game, address_of(origin), current + 0xCu);
    copy_vector_044(game, address_of(step), following + 0xCu);
    copy_vector_044(game, address_of(centre), following + 0xCu);
    // The centre point: origin + (following - origin) * ratio (0x08B4AA68 subtracts, 0x08B4A5E8 scales, 0x08B4AA34 adds).
    subtract_vector3(game, &step, &step, &origin);
    GT_LOCAL(float, centre_step, 0x48u);
    copy_vector_044(game, address_of(centre_step), address_of(step));
    copy_vector_044(game, address_of(centre), address_of(step));
    scale_vector3(game, &centre_step, ratio);
    GT_LOCAL(float, centre_sum, 0x54u);
    copy_vector_044(game, address_of(centre_sum), address_of(centre_step));
    add_vector3(game, &centre_sum, &centre_sum, &origin);
    const float lateral = input->lateral;
    copy_vector_044(game, address_of(centre), address_of(centre_sum));

    // The same interpolation on the edge of the side asked for.
    const u32 side = 0.0f <= lateral ? 0x18u : 0u;
    GT_LOCAL(float, edge_step, 0x3Cu);
    copy_vector_044(game, address_of(origin), current + side);
    copy_vector_044(game, address_of(edge_step), following + side);
    subtract_vector3(game, &edge_step, &edge_step, &origin);
    GT_LOCAL(float, edge_scaled, 0x24u);
    copy_vector_044(game, address_of(edge_scaled), address_of(edge_step));
    scale_vector3(game, &edge_scaled, ratio);
    GT_LOCAL(float, edge_sum, 0x30u);
    copy_vector_044(game, address_of(edge_sum), address_of(edge_scaled));
    add_vector3(game, &edge_sum, &edge_sum, &origin);

    // Unit vector from the centre to the edge, scaled by the offset and added to the centre.
    GT_LOCAL(float, across, 0x18u);
    copy_vector_044(game, address_of(across), address_of(edge_sum));
    subtract_vector3(game, &across, &across, &centre);
    GT_LOCAL(Vector3, direction, 0x84u);
    copy_vector_044(game, address_of(direction), address_of(across));
    const float squared = get_squared_length_vector3(game, &direction);
    scale_vector3(game, &direction.x, 1.0f / std::sqrt(squared));
    const u32 offset = frame.at(0xCu);
    const float distance = std::fabs(float(input->lateral));
    copy_vector_044(game, offset, address_of(direction));
    scale_vector3(game, offset, distance);
    const u32 point = frame.at(0u);
    const u32 x = word(game, offset);
    const u32 y = word(game, offset + 4u);
    const u32 z = word(game, offset + 8u);
    bits(out->point.x) = x;
    bits(out->point.y) = y;
    bits(out->point.z) = z;
    put(game, point, x);
    put(game, point + 4u, y);
    put(game, point + 8u, z);
    add_vector3(game, point, point, &centre);

    const float height = float_at(game, point + 4u) + 3.0f;
    const u32 final_z = word(game, point + 8u);
    const u32 final_x = word(game, point);
    bits(out->point.z) = final_z;
    bits(out->point.x) = final_x;
    out->point.y = height;

    GT_LOCAL(Object_088D2D10_1, hit, 0x90u);
    hit.f34 = 0xFFFFFFFFu;
    hit.f30 = 0u;
    if (cast_segment_down_to_floor(game, track, &hit, address_of(out->point)) != 0u) bits(out->point.y) = bits(hit.y);
}

// Releases what the resource at self+0x48 holds (0x08AF98F0 / 0x08AF771C); then, if the block at self+0xA8 is tagged
// "D...DXT1", retags it 'd' and swaps the two words of each of its width * height / 16 pairs from +0x80.
GT_FUNCTION(0x08905D18u, relocate_resource_and_swap_dxt1, Void, (Game &game, Ptr<Object_0890153C> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08905D18_holder> holder = address_of(self->resource_holder);
    relocate_moved_object_members(game, holder->f0);
    Ptr<Object_08905BE0> resource = holder->f0;
    for (u32 i = 0u; i < 5u; ++i) {
        const Ptr<Object_088853F0_1> part = resource->parts[i].f0;
        if (part != 0u) {
            relocate_to_new_base(game, part, self->parts[i].f0);
            resource = holder->f0;
        }
    }
    const Ptr<Object_0890153C> extra = resource->extra.f0;
    if (extra != 0u) {
        relocate_track_block(game, extra, self->fB8);
        resource = holder->f0;
    }
    const Ptr<Object_0890153C> remaining = resource->extra.f0;
    if (remaining != 0u) {
        return;
    }
    const Ptr<Object_08905D18_image> image = self->image;
    if (image == 0u) return;
    const s32 tag = image->tag;
    if (tag != 0x44) return;
    const s32 format_tag = image->format_tag;
    if (format_tag != tag) {
        return;
    }
    if (image->x_char != 0x58) return;
    if (image->t_char != 0x54) return;
    if (image->one_char != 0x31) return;
    const u32 area = image->first_dimension * image->second_dimension;
    image->tag = 0x64u;
    const u32 biased = signed_of(area) < 0 ? area + 0xFu : area;
    const s32 pairs = signed_of(biased) >> 4;
    Ptr<Object_08905D18_cursor> cursor = address_of(image->cursor);
    for (s32 i = 0; i < pairs; ++i) {
        const u32 low = cursor->low;
        const u32 high = cursor->high;
        cursor->high = low;
        cursor->low = high;
        ++cursor;
    }
}

} // namespace gt::game
