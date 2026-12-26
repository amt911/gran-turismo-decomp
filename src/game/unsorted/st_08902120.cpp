// Structured rewrites of functions from 08902120 on, in address order (each was a register-style body before; same address, same behaviour).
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

static void copy_vector_044(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

} // namespace st_08902120
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08902120;

// Walks the binary space tree of `tree` (one byte per node: split axis in the top two bits, position in the low six) along the
// segment `ray` (origin, direction) clipped to `box`, handing each leaf cell to 0x0890171C; returns 1 as soon as one answers non-zero.
GT_FUNCTION(0x08902120u, func_08902120, Word, (Game &game, u32 tree, u32 query, u32 box, u32 ray)) {
    Frame frame(game, 0x600u);
    const u32 span = frame.at(0u);          // t at entry, t at exit
    const u32 near_point = frame.at(8u);
    const u32 far_point = frame.at(0x14u);
    const u32 lower_bounds = frame.at(0x20u);
    const u32 upper_bounds = frame.at(0x2Cu);
    const u32 stack = frame.at(0x38u);      // records of 0x2C bytes: t_min, t_max, node, cell, level, box[6]

    if (func_08908260(game, box, ray, span, span + 4u) == 0u) {
        return 0u;
    }
    put_float(game, stack, float_at(game, span));
    put_float(game, stack + 4u, float_at(game, span + 4u));
    put(game, stack + 0x10u, word(game, tree + 0x94u) - 1u);
    for (u32 i = 0u; i < 6u; ++i) put(game, stack + 0x14u + i * 4u, word(game, box + i * 4u));
    put(game, stack + 8u, 0u);
    put(game, stack + 0xCu, 0u);

    s32 depth = 1;
    do {
        --depth;
        u32 record = stack + static_cast<u32>(depth) * 0x2Cu;
        const float t_min = float_at(game, record);
        put_float(game, span, t_min);
        float t_max = float_at(game, record + 4u);
        put_float(game, span + 4u, t_max);
        u32 node = word(game, record + 8u);
        s32 level = s32_at(game, record + 0x10u);
        u32 cell = word(game, record + 0xCu);
        for (u32 i = 0u; i < 6u; ++i) put(game, lower_bounds + i * 4u, word(game, record + 0x14u + i * 4u));

        while (level >= 0) {
            const u32 packed = u8_at(game, word(game, tree + 0x98u) + node);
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
                put_float(game, record + 4u, t_max);
                put_float(game, record, t);
                put(game, record + 8u, second_node);
                put(game, record + 0xCu, second_cell);
                put(game, record + 0x10u, static_cast<u32>(level));
                for (u32 i = 0u; i < 3u; ++i) {
                    const u32 low = word(game, lower_bounds + i * 4u);
                    const u32 high = word(game, upper_bounds + i * 4u);
                    put(game, record + 0x14u + i * 4u, low);
                    put(game, record + 0x20u + i * 4u, high);
                }
                put_float(game, first_side + axis, split);
                put_float(game, record + (upper_first ? 0x20u : 0x14u) + axis, split);
                t_max = t;
                ++depth;
                record += 0x2Cu;
                put_float(game, span + 4u, t);
                node = first_node;
                cell = first_cell;
            }
        }

        const float dx = float_at(game, ray + 0xCu);
        const float dy = float_at(game, ray + 0x10u);
        const float dz = float_at(game, ray + 0x14u);
        const float x = float_at(game, ray);
        const float y = float_at(game, ray + 4u);
        const float z = float_at(game, ray + 8u);
        put_float(game, near_point, x + psp_mul(t_min, dx));
        put_float(game, far_point, x + psp_mul(dx, t_max));
        put_float(game, near_point + 4u, y + psp_mul(t_min, dy));
        put_float(game, far_point + 4u, y + psp_mul(t_max, dy));
        put_float(game, near_point + 8u, z + psp_mul(t_min, dz));
        put_float(game, far_point + 8u, z + psp_mul(t_max, dz));
        if (func_0890171C(game, tree, query, near_point, far_point, cell) != 0u) {
            return 1u;
        }
    } while (depth > 0);
    return 0u;
}

// For a position (a float triple) not below the object's height at +0x24, clamps its height to +0x30 and calls 0x08908A14,
// or 0x08901DB8 when the object has both lists (+0x8C, +0x90). Arguments: object, query, position.
GT_FUNCTION(0x08902554u, func_08902554, Word, (Game &game, u32 object, u32 query, u32 position)) {
    Frame frame(game, 0x40u);
    float height = float_at(game, position + 4u);
    const float floor = float_at(game, object + 0x24u);
    if (height < floor) {
        return 0u;
    }
    const u32 first_list = word(game, object + 0x8Cu);
    const u32 second_list = first_list != 0u ? word(game, object + 0x90u) : 0u;
    if (second_list == 0u) {
        const float ceiling = float_at(game, object + 0x30u);
        if (!(height < ceiling)) height = ceiling;
        const float x = float_at(game, position);
        const float z = float_at(game, position + 8u);
        const u32 probe = frame.at(0x18u);
        put_float(game, probe + 4u, height);
        put_float(game, probe, x);
        put_float(game, probe + 0x10u, -1.0f);
        put(game, probe + 0xCu, 0u);
        put(game, probe + 0x14u, 0u);
        put_float(game, probe + 8u, z);
        return func_08908A14(game, query, object, probe);
    } else {
        const float ceiling = float_at(game, object + 0x30u);
        const float x = float_at(game, position);
        const u32 low_end = frame.at(0u);
        const u32 high_end = frame.at(0xCu);
        put_float(game, low_end, x);
        if (!(height < ceiling)) height = ceiling;
        const u32 last = word(game, object + 0x94u) - 1u;
        const float z = float_at(game, position + 8u);
        put_float(game, low_end + 4u, height);
        put_float(game, high_end, x);
        put_float(game, high_end + 4u, floor);
        put_float(game, high_end + 8u, z);
        put_float(game, low_end + 8u, z);
        return func_08901DB8(game, object, query, object + 0x20u, low_end, high_end, 0u, last, 0u);
    }
}

// Tests the segment from `from` to `to` against the object: through 0x088FB8F8 and 0x08901DB8 when it has both lists
// (+0x8C, +0x90), else by building {from, to - from} and calling 0x08908A14. Arguments: object, query, from, to.
GT_FUNCTION(0x089030ECu, func_089030EC, Word, (Game &game, u32 object, u32 query, u32 from, u32 to)) {
    u32 result = 0u;
    Frame frame(game, 0x50u);
    const u32 delta = frame.at(0u);
    const u32 segment = frame.at(0x18u);

    if (word(game, object + 0x8Cu) != 0u) {
        const u32 second_list = word(game, object + 0x90u);
        if (second_list != 0u) {
            const u32 bounds = object + 0x20u;
            const u32 clipped = frame.at(0xCu);
            if ((result = func_088FB8F8(game, bounds, delta, clipped, from, to)) != 0u) {
                const u32 last = word(game, object + 0x94u) - 1u;
                return func_08901DB8(game, object, query, bounds, delta, clipped, 0u, last, 0u);
            }
            return result;
        }
    }
    const float dz_end = float_at(game, to + 8u);
    const float dx = float_at(game, to) - float_at(game, from);
    const float dy = float_at(game, to + 4u) - float_at(game, from + 4u);
    const float dz = dz_end - float_at(game, from + 8u);
    put_float(game, delta, dx);
    put_float(game, delta + 4u, dy);
    put_float(game, delta + 8u, dz);
    gt_libc_memmove(game, segment, from, 12u);
    gt_libc_memmove(game, segment + 12u, delta, 12u);
    return func_08908A14(game, query, object, segment);
}

// Writes into `out` a point beside the track at the place given by `input` (float 0: signed lateral offset, float 1: distance
// along the track), 3.0 above it unless 0x08904A04 finds a height. Returns `out`. Arguments: out, track, input.
GT_FUNCTION(0x08904A8Cu, func_08904A8C, Void, (Game &game, u32 out, u32 track, u32 input)) {
    Frame frame(game, 0x100u);

    const float position = func_08903504(game, track, float_at(game, input + 4u));
    const u32 index = func_0890345C(game, track, position);
    const u32 records = word(game, track + 0x60u);  // 0x28 bytes each
    const u32 count = u16_at(game, track + 0x3Cu);
    const u32 current = records + index * 0x28u;
    const u32 following = records + (index + 1u != count ? (index + 1u) * 0x28u : 0u);
    const float length = float_at(game, current + 0x24u);
    const float travelled = func_08903568(game, track, 0u, position, length);
    const float span = func_08903568(game, track, 0u, float_at(game, following + 0x24u), length);
    const float ratio = travelled / span;

    const u32 origin = frame.at(0x78u);
    const u32 step = frame.at(0x60u);
    const u32 centre = frame.at(0x6Cu);
    copy_vector_044(game, origin, current + 0xCu);
    copy_vector_044(game, step, following + 0xCu);
    copy_vector_044(game, centre, following + 0xCu);
    // The centre point: origin + (following - origin) * ratio (0x08B4AA68 subtracts, 0x08B4A5E8 scales, 0x08B4AA34 adds).
    func_08B4AA68(game, step, step, origin);
    const u32 centre_step = frame.at(0x48u);
    copy_vector_044(game, centre_step, step);
    copy_vector_044(game, centre, step);
    func_08B4A5E8(game, centre_step, ratio);
    const u32 centre_sum = frame.at(0x54u);
    copy_vector_044(game, centre_sum, centre_step);
    func_08B4AA34(game, centre_sum, centre_sum, origin);
    const float lateral = float_at(game, input);
    copy_vector_044(game, centre, centre_sum);

    // The same interpolation on the edge of the side asked for.
    const u32 side = 0.0f <= lateral ? 0x18u : 0u;
    const u32 edge_step = frame.at(0x3Cu);
    copy_vector_044(game, origin, current + side);
    copy_vector_044(game, edge_step, following + side);
    func_08B4AA68(game, edge_step, edge_step, origin);
    const u32 edge_scaled = frame.at(0x24u);
    copy_vector_044(game, edge_scaled, edge_step);
    func_08B4A5E8(game, edge_scaled, ratio);
    const u32 edge_sum = frame.at(0x30u);
    copy_vector_044(game, edge_sum, edge_scaled);
    func_08B4AA34(game, edge_sum, edge_sum, origin);

    // Unit vector from the centre to the edge, scaled by the offset and added to the centre.
    const u32 across = frame.at(0x18u);
    copy_vector_044(game, across, edge_sum);
    func_08B4AA68(game, across, across, centre);
    const u32 direction = frame.at(0x84u);
    copy_vector_044(game, direction, across);
    const float squared = func_08B4A720(game, direction);
    func_08B4A5E8(game, direction, 1.0f / std::sqrt(squared));
    const u32 offset = frame.at(0xCu);
    const float distance = std::fabs(float_at(game, input));
    copy_vector_044(game, offset, direction);
    func_08B4A5E8(game, offset, distance);
    const u32 point = frame.at(0u);
    const u32 x = word(game, offset), y = word(game, offset + 4u), z = word(game, offset + 8u);
    put(game, out, x);
    put(game, out + 4u, y);
    put(game, out + 8u, z);
    put(game, point, x);
    put(game, point + 4u, y);
    put(game, point + 8u, z);
    func_08B4AA34(game, point, point, centre);

    const float height = float_at(game, point + 4u) + 3.0f;
    const u32 final_z = word(game, point + 8u);
    const u32 final_x = word(game, point);
    put(game, out + 8u, final_z);
    put(game, out, final_x);
    put_float(game, out + 4u, height);

    const u32 hit = frame.at(0x90u);
    put(game, hit + 0x34u, 0xFFFFFFFFu);
    put(game, hit + 0x30u, 0u);
    if (func_08904A04(game, track, hit, out) != 0u) put(game, out + 4u, word(game, hit + 4u));
}

// Releases what the resource at self+0x48 holds (0x08AF98F0 / 0x08AF771C); then, if the block at self+0xA8 is tagged
// "D...DXT1", retags it 'd' and swaps the two words of each of its width * height / 16 pairs from +0x80.
GT_FUNCTION(0x08905D18u, func_08905D18, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 holder = self + 0x48u;
    func_08905BE0(game, word(game, holder));
    u32 resource = word(game, holder);
    for (u32 i = 0u; i < 5u; ++i) {
        const u32 part = word(game, resource + 4u + i * 4u);
        if (part != 0u) {
            func_08AF98F0(game, part, word(game, self + 0x58u + i * 0x10u));
            resource = word(game, holder);
        }
    }
    const u32 extra = word(game, resource + 0x84u);
    if (extra != 0u) {
        func_08AF771C(game, extra, word(game, self + 0xB8u));
        resource = word(game, holder);
    }
    const u32 remaining = word(game, resource + 0x84u);
    if (remaining != 0u) {
        return;
    }
    const u32 image = word(game, self + 0xA8u);
    if (image == 0u) return;
    const s32 tag = s8_at(game, image);
    if (tag != 0x44) return;
    const s32 format_tag = s8_at(game, image + 0x54u);
    if (format_tag != tag) {
        return;
    }
    if (s8_at(game, image + 0x55u) != 0x58) return;
    if (s8_at(game, image + 0x56u) != 0x54) return;
    if (s8_at(game, image + 0x57u) != 0x31) return;
    const u32 area = word(game, image + 0xCu) * word(game, image + 0x10u);
    put8(game, image, 0x64u);
    const u32 biased = signed_of(area) < 0 ? area + 0xFu : area;
    const s32 pairs = signed_of(biased) >> 4;
    u32 cursor = image + 0x80u;
    for (s32 i = 0; i < pairs; ++i) {
        const u32 low = word(game, cursor), high = word(game, cursor + 4u);
        put(game, cursor + 4u, low);
        put(game, cursor, high);
        cursor += 8u;
    }
}

} // namespace gt::game
