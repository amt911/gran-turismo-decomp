// Structured rewrites of functions from 08902120 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Walks the binary space tree of `tree` (one byte per node: split axis in the top two bits, position in the low six) along the
// segment `ray` (origin, direction) clipped to `box`, handing each leaf cell to 0x0890171C; returns 1 as soon as one answers non-zero.
void func_08902120(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 query = argument(ctx, 1);
    const u32 box = argument(ctx, 2);
    const u32 ray = argument(ctx, 3);
    GuestFrame frame(ctx, 0x600u);
    const u32 span = frame.at(0u);          // t at entry, t at exit
    const u32 near_point = frame.at(8u);
    const u32 far_point = frame.at(0x14u);
    const u32 lower_bounds = frame.at(0x20u);
    const u32 upper_bounds = frame.at(0x2Cu);
    const u32 stack = frame.at(0x38u);      // records of 0x2C bytes: t_min, t_max, node, cell, level, box[6]

    if (call(rt, ctx, 0x08908260u, {box, ray, span, span + 4u}) == 0u) {
        give(ctx, 0u);
        return;
    }
    put_float(rt, stack, float_at(rt, span));
    put_float(rt, stack + 4u, float_at(rt, span + 4u));
    put(rt, stack + 0x10u, word(rt, tree + 0x94u) - 1u);
    for (u32 i = 0u; i < 6u; ++i) put(rt, stack + 0x14u + i * 4u, word(rt, box + i * 4u));
    put(rt, stack + 8u, 0u);
    put(rt, stack + 0xCu, 0u);

    s32 depth = 1;
    do {
        --depth;
        u32 record = stack + static_cast<u32>(depth) * 0x2Cu;
        const float t_min = float_at(rt, record);
        put_float(rt, span, t_min);
        float t_max = float_at(rt, record + 4u);
        put_float(rt, span + 4u, t_max);
        u32 node = word(rt, record + 8u);
        s32 level = s32_at(rt, record + 0x10u);
        u32 cell = word(rt, record + 0xCu);
        for (u32 i = 0u; i < 6u; ++i) put(rt, lower_bounds + i * 4u, word(rt, record + 0x14u + i * 4u));

        while (level >= 0) {
            const u32 packed = u8_at(rt, word(rt, tree + 0x98u) + node);
            const u32 axis = (packed >> 6) * 4u;
            const float upper = float_at(rt, upper_bounds + axis);
            const float fraction = (static_cast<float>(packed & 0x3Fu) + 0.5f) * 0.015625f;
            const float lower = float_at(rt, lower_bounds + axis);
            const float direction = float_at(rt, ray + axis + 0xCu);
            const float origin = float_at(rt, ray + axis);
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
                put_float(rt, first_side + axis, split);
            } else if (t < t_min) {
                node = second_node;
                cell = second_cell;
                put_float(rt, second_side + axis, split);
            } else {
                // The segment crosses the plane: keep the second child for later, up to where this one ends.
                put_float(rt, record + 4u, t_max);
                put_float(rt, record, t);
                put(rt, record + 8u, second_node);
                put(rt, record + 0xCu, second_cell);
                put(rt, record + 0x10u, static_cast<u32>(level));
                for (u32 i = 0u; i < 3u; ++i) {
                    const u32 low = word(rt, lower_bounds + i * 4u);
                    const u32 high = word(rt, upper_bounds + i * 4u);
                    put(rt, record + 0x14u + i * 4u, low);
                    put(rt, record + 0x20u + i * 4u, high);
                }
                put_float(rt, first_side + axis, split);
                put_float(rt, record + (upper_first ? 0x20u : 0x14u) + axis, split);
                t_max = t;
                ++depth;
                record += 0x2Cu;
                put_float(rt, span + 4u, t);
                node = first_node;
                cell = first_cell;
            }
        }

        const float dx = float_at(rt, ray + 0xCu);
        const float dy = float_at(rt, ray + 0x10u);
        const float dz = float_at(rt, ray + 0x14u);
        const float x = float_at(rt, ray);
        const float y = float_at(rt, ray + 4u);
        const float z = float_at(rt, ray + 8u);
        put_float(rt, near_point, x + psp_mul(t_min, dx));
        put_float(rt, far_point, x + psp_mul(dx, t_max));
        put_float(rt, near_point + 4u, y + psp_mul(t_min, dy));
        put_float(rt, far_point + 4u, y + psp_mul(t_max, dy));
        put_float(rt, near_point + 8u, z + psp_mul(t_min, dz));
        put_float(rt, far_point + 8u, z + psp_mul(t_max, dz));
        if (call(rt, ctx, 0x0890171Cu, {tree, query, near_point, far_point, cell}) != 0u) {
            give(ctx, 1u);
            return;
        }
    } while (depth > 0);
    give(ctx, 0u);
}

// For a position (a float triple) not below the object's height at +0x24, clamps its height to +0x30 and calls 0x08908A14,
// or 0x08901DB8 when the object has both lists (+0x8C, +0x90). Arguments: object, query, position.
void func_08902554(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 query = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    float height = float_at(rt, position + 4u);
    const float floor = float_at(rt, object + 0x24u);
    if (height < floor) {
        give(ctx, 0u);
        return;
    }
    const u32 first_list = word(rt, object + 0x8Cu);
    const u32 second_list = first_list != 0u ? word(rt, object + 0x90u) : 0u;
    if (second_list == 0u) {
        const float ceiling = float_at(rt, object + 0x30u);
        if (!(height < ceiling)) height = ceiling;
        const float x = float_at(rt, position);
        const float z = float_at(rt, position + 8u);
        const u32 probe = frame.at(0x18u);
        put_float(rt, probe + 4u, height);
        put_float(rt, probe, x);
        put_float(rt, probe + 0x10u, -1.0f);
        put(rt, probe + 0xCu, 0u);
        put(rt, probe + 0x14u, 0u);
        put_float(rt, probe + 8u, z);
        give(ctx, 0u);
        call(rt, ctx, 0x08908A14u, {query, object, probe, position, query});
    } else {
        const float ceiling = float_at(rt, object + 0x30u);
        const float x = float_at(rt, position);
        const u32 low_end = frame.at(0u);
        const u32 high_end = frame.at(0xCu);
        put_float(rt, low_end, x);
        if (!(height < ceiling)) height = ceiling;
        const u32 last = word(rt, object + 0x94u) - 1u;
        const float z = float_at(rt, position + 8u);
        put_float(rt, low_end + 4u, height);
        put_float(rt, high_end, x);
        put_float(rt, high_end + 4u, floor);
        put_float(rt, high_end + 8u, z);
        put_float(rt, low_end + 8u, z);
        give(ctx, second_list);
        call(rt, ctx, 0x08901DB8u, {object, query, object + 0x20u, low_end, high_end, 0u, last, 0u});
    }
}

// Tests the segment from `from` to `to` against the object: through 0x088FB8F8 and 0x08901DB8 when it has both lists
// (+0x8C, +0x90), else by building {from, to - from} and calling 0x08908A14. Arguments: object, query, from, to.
void func_089030EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 query = argument(ctx, 1);
    const u32 from = argument(ctx, 2);
    const u32 to = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 delta = frame.at(0u);
    const u32 segment = frame.at(0x18u);

    if (word(rt, object + 0x8Cu) != 0u) {
        const u32 second_list = word(rt, object + 0x90u);
        if (second_list != 0u) {
            const u32 bounds = object + 0x20u;
            const u32 clipped = frame.at(0xCu);
            give(ctx, second_list);
            if (call(rt, ctx, 0x088FB8F8u, {bounds, delta, clipped, from, to}) != 0u) {
                const u32 last = word(rt, object + 0x94u) - 1u;
                call(rt, ctx, 0x08901DB8u, {object, query, bounds, delta, clipped, 0u, last, 0u});
            }
            return;
        }
    }
    const float dz_end = float_at(rt, to + 8u);
    const float dx = float_at(rt, to) - float_at(rt, from);
    const float dy = float_at(rt, to + 4u) - float_at(rt, from + 4u);
    const float dz = dz_end - float_at(rt, from + 8u);
    put_float(rt, delta, dx);
    put_float(rt, delta + 4u, dy);
    put_float(rt, delta + 8u, dz);
    call(rt, ctx, guest::memmove, {segment, from, 12u});
    call(rt, ctx, guest::memmove, {segment + 12u, delta, 12u});
    call(rt, ctx, 0x08908A14u, {query, object, segment});
}

// Writes into `out` a point beside the track at the place given by `input` (float 0: signed lateral offset, float 1: distance
// along the track), 3.0 above it unless 0x08904A04 finds a height. Returns `out`. Arguments: out, track, input.
void func_08904A8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 track = argument(ctx, 1);
    const u32 input = argument(ctx, 2);
    GuestFrame frame(ctx, 0x100u);

    const float position = call_float(rt, ctx, 0x08903504u, {track}, {float_at(rt, input + 4u)});
    const u32 index = call(rt, ctx, 0x0890345Cu, {track}, {position});
    const u32 records = word(rt, track + 0x60u);  // 0x28 bytes each
    const u32 count = u16_at(rt, track + 0x3Cu);
    const u32 current = records + index * 0x28u;
    const u32 following = records + (index + 1u != count ? (index + 1u) * 0x28u : 0u);
    const float length = float_at(rt, current + 0x24u);
    const float travelled = call_float(rt, ctx, 0x08903568u, {track, 0u}, {position, length});
    const float span = call_float(rt, ctx, 0x08903568u, {track, 0u}, {float_at(rt, following + 0x24u), length});
    const float ratio = travelled / span;

    const u32 origin = frame.at(0x78u);
    const u32 step = frame.at(0x60u);
    const u32 centre = frame.at(0x6Cu);
    copy_vector_044(rt, origin, current + 0xCu);
    copy_vector_044(rt, step, following + 0xCu);
    copy_vector_044(rt, centre, following + 0xCu);
    // The centre point: origin + (following - origin) * ratio (0x08B4AA68 subtracts, 0x08B4A5E8 scales, 0x08B4AA34 adds).
    call(rt, ctx, 0x08B4AA68u, {step, step, origin});
    const u32 centre_step = frame.at(0x48u);
    copy_vector_044(rt, centre_step, step);
    copy_vector_044(rt, centre, step);
    call(rt, ctx, 0x08B4A5E8u, {centre_step}, {ratio});
    const u32 centre_sum = frame.at(0x54u);
    copy_vector_044(rt, centre_sum, centre_step);
    call(rt, ctx, 0x08B4AA34u, {centre_sum, centre_sum, origin});
    const float lateral = float_at(rt, input);
    copy_vector_044(rt, centre, centre_sum);

    // The same interpolation on the edge of the side asked for.
    const u32 side = 0.0f <= lateral ? 0x18u : 0u;
    const u32 edge_step = frame.at(0x3Cu);
    copy_vector_044(rt, origin, current + side);
    copy_vector_044(rt, edge_step, following + side);
    call(rt, ctx, 0x08B4AA68u, {edge_step, edge_step, origin});
    const u32 edge_scaled = frame.at(0x24u);
    copy_vector_044(rt, edge_scaled, edge_step);
    call(rt, ctx, 0x08B4A5E8u, {edge_scaled}, {ratio});
    const u32 edge_sum = frame.at(0x30u);
    copy_vector_044(rt, edge_sum, edge_scaled);
    call(rt, ctx, 0x08B4AA34u, {edge_sum, edge_sum, origin});

    // Unit vector from the centre to the edge, scaled by the offset and added to the centre.
    const u32 across = frame.at(0x18u);
    copy_vector_044(rt, across, edge_sum);
    call(rt, ctx, 0x08B4AA68u, {across, across, centre});
    const u32 direction = frame.at(0x84u);
    copy_vector_044(rt, direction, across);
    const float squared = call_float(rt, ctx, 0x08B4A720u, {direction});
    call(rt, ctx, 0x08B4A5E8u, {direction}, {1.0f / std::sqrt(squared)});
    const u32 offset = frame.at(0xCu);
    const float distance = std::fabs(float_at(rt, input));
    copy_vector_044(rt, offset, direction);
    call(rt, ctx, 0x08B4A5E8u, {offset}, {distance});
    const u32 point = frame.at(0u);
    const u32 x = word(rt, offset), y = word(rt, offset + 4u), z = word(rt, offset + 8u);
    put(rt, out, x);
    put(rt, out + 4u, y);
    put(rt, out + 8u, z);
    put(rt, point, x);
    put(rt, point + 4u, y);
    put(rt, point + 8u, z);
    call(rt, ctx, 0x08B4AA34u, {point, point, centre});

    const float height = float_at(rt, point + 4u) + 3.0f;
    const u32 final_z = word(rt, point + 8u);
    const u32 final_x = word(rt, point);
    put(rt, out + 8u, final_z);
    put(rt, out, final_x);
    put_float(rt, out + 4u, height);

    const u32 hit = frame.at(0x90u);
    put(rt, hit + 0x34u, 0xFFFFFFFFu);
    put(rt, hit + 0x30u, 0u);
    if (call(rt, ctx, 0x08904A04u, {track, hit, out}) != 0u) put(rt, out + 4u, word(rt, hit + 4u));
    give(ctx, out);
}

// Releases what the resource at self+0x48 holds (0x08AF98F0 / 0x08AF771C); then, if the block at self+0xA8 is tagged
// "D...DXT1", retags it 'd' and swaps the two words of each of its width * height / 16 pairs from +0x80.
void func_08905D18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = self + 0x48u;
    call(rt, ctx, 0x08905BE0u, {word(rt, holder)});
    u32 resource = word(rt, holder);
    for (u32 i = 0u; i < 5u; ++i) {
        const u32 part = word(rt, resource + 4u + i * 4u);
        if (part != 0u) {
            call(rt, ctx, 0x08AF98F0u, {part, word(rt, self + 0x58u + i * 0x10u)});
            resource = word(rt, holder);
        }
    }
    const u32 extra = word(rt, resource + 0x84u);
    if (extra != 0u) {
        call(rt, ctx, 0x08AF771Cu, {extra, word(rt, self + 0xB8u)});
        resource = word(rt, holder);
    }
    const u32 remaining = word(rt, resource + 0x84u);
    if (remaining != 0u) {
        give(ctx, remaining);
        return;
    }
    const u32 image = word(rt, self + 0xA8u);
    give(ctx, 0x44u);
    if (image == 0u) return;
    const s32 tag = s8_at(rt, image);
    if (tag != 0x44) return;
    const s32 format_tag = s8_at(rt, image + 0x54u);
    if (format_tag != tag) {
        give(ctx, static_cast<u32>(format_tag));
        return;
    }
    give(ctx, 0x58u);
    if (s8_at(rt, image + 0x55u) != 0x58) return;
    give(ctx, 0x54u);
    if (s8_at(rt, image + 0x56u) != 0x54) return;
    give(ctx, 0x31u);
    if (s8_at(rt, image + 0x57u) != 0x31) return;
    const u32 area = word(rt, image + 0xCu) * word(rt, image + 0x10u);
    put8(rt, image, 0x64u);
    const u32 biased = signed_of(area) < 0 ? area + 0xFu : area;
    const s32 pairs = signed_of(biased) >> 4;
    give(ctx, biased);
    u32 cursor = image + 0x80u;
    for (s32 i = 0; i < pairs; ++i) {
        const u32 low = word(rt, cursor), high = word(rt, cursor + 4u);
        put(rt, cursor + 4u, low);
        put(rt, cursor, high);
        cursor += 8u;
        give(ctx, low);
    }
}

} // namespace st_08902120
} // namespace gt::game

GT_DECOMP(0x08902120u, gt::game::st_08902120::func_08902120, gt::ReturnKind::Word);
GT_DECOMP(0x08902554u, gt::game::st_08902120::func_08902554, gt::ReturnKind::Word);
GT_DECOMP(0x089030ECu, gt::game::st_08902120::func_089030EC, gt::ReturnKind::Word);
GT_DECOMP(0x08904A8Cu, gt::game::st_08902120::func_08904A8C, gt::ReturnKind::Word);
GT_DECOMP(0x08905D18u, gt::game::st_08902120::func_08905D18, gt::ReturnKind::Word);
