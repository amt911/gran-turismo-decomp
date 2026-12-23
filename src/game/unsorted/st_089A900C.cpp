// Structured rewrites of functions from 089A900C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"
#include "gt/vfpu.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A900C {

using namespace gt::game::structured;

namespace {

namespace v = gt::vfpu;

// The graphics library's state: +0x5C the end of the display list, +0x60 the start of the vertex memory in use (it grows down),
// +0x170 / +0x180 the scale and offset of the 2D coordinates, +0x2C4 the depth of 2D vertices.
constexpr u32 kGraphicsState_h00 = 0x08D6CE00u;

// The vector registers these functions work in (columns of matrices 0, 1 and 4) and the lanes of a column.
enum Vector_h00 : u32 { C000 = 0x00u, C010 = 0x01u, C020 = 0x02u, C030 = 0x03u, C100 = 0x04u, C110 = 0x05u, C400 = 0x10u, C410 = 0x11u };
constexpr u32 lane_h00(u32 column, u32 index) { return column + index * 0x20u; }

// from += (to - from) * the factor in S030, over `length` lanes; C000 is the scratch vector.
void approach_h00(AllegrexContext &ctx, u32 from, u32 to, u32 length) {
    v::binary(ctx, v::Binary::Sub, C000, to, from, length);
    v::scale(ctx, C000, C000, C030, length);
    v::binary(ctx, v::Binary::Add, from, from, C000, length);
}

// Copies 64 bytes, a vector at a time.
void copy_block_h00(Runtime &rt, AllegrexContext &ctx, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x40u; offset += 0x10u) {
        const u32 vector = offset % 0x20u == 0u ? C010 : C000;
        v::load_quad(rt, ctx, vector, from + offset);
        v::store_quad(rt, ctx, vector, to + offset);
    }
}

// Sets a vector's four lanes.
void set_vector_h00(AllegrexContext &ctx, u32 vector, const float (&values)[4]) {
    for (u32 i = 0u; i < 4u; ++i) v::move_to(ctx, bits_of(values[i]), lane_h00(vector, i));
}

// Puts `count` vertices in vertex memory (a color of 8 bytes when `colors` is not 0, the depth, u, v and 0) and the four commands that
// draw them in the display list. (u, v) is the 2D point of `points` through the 3x3 matrix at `matrix`.
void draw_points_h00(Runtime &rt, AllegrexContext &ctx, u32 primitive, u32 matrix, u32 count, u32 points, u32 colors) {
    const u32 vertex_size = colors != 0u ? 0x18u : 0x10u;
    const u32 vertices = word(rt, kGraphicsState_h00 + 0x60u) - count * vertex_size;
    put(rt, kGraphicsState_h00 + 0x60u, vertices);

    v::unary(ctx, 0u, C010, C000, 4u);
    v::load_scalar(rt, ctx, C020, kGraphicsState_h00 + 0x2C4u);
    v::vector_init(ctx, lane_h00(C020, 3u), 1u, false);
    v::vector_init(ctx, lane_h00(C030, 2u), 1u, true);
    for (u32 row = 0u; row < 3u; ++row) {
        v::load_scalar(rt, ctx, lane_h00(C000, row), matrix + row * 0xCu);
        v::load_scalar(rt, ctx, lane_h00(C010, row), matrix + row * 0xCu + 4u);
    }
    v::unary(ctx, 0u, C100, C000, 4u);

    if (signed_of(count) > 0) {
        u32 vertex = vertices;
        for (u32 i = 0u; i < count; ++i, vertex += vertex_size) {
            const u32 point = points + i * 8u, color = colors + i * 8u;
            const u32 first_color = colors != 0u ? word(rt, color) : 0u;
            v::unary(ctx, 0u, C000, C030, 4u);
            v::load_scalar(rt, ctx, lane_h00(C000, 0u), point);
            v::load_scalar(rt, ctx, lane_h00(C000, 1u), point + 4u);
            v::unary(ctx, 0u, C030, C000, 4u);
            u32 position = vertex;
            if (colors != 0u) {
                put(rt, vertex, first_color);
                put(rt, vertex + 4u, word(rt, color + 4u));
                position += 8u;
            }
            v::dot(ctx, lane_h00(C020, 1u), C100, C030, 3u);
            v::dot(ctx, lane_h00(C020, 2u), C010, C030, 3u);
            v::store_quad_left(rt, ctx, C020, position + 0xCu);
            v::store_quad_right(rt, ctx, C020, position);
        }
    }

    const u32 list = word(rt, kGraphicsState_h00 + 0x5Cu);
    const u32 vertex_type = colors != 0u ? 0x19Fu : 0x19Cu;
    put(rt, list, 0x10000000u | (vertices >> 24) << 16);                                  // BASE
    put(rt, list + 4u, 0x01000000u | (vertices & 0x00FFFFFFu));                           // VADDR
    put(rt, list + 8u, 0x12000000u | vertex_type);                                        // VTYPE
    put(rt, list + 0xCu, 0x04000000u | (primitive & 7u) << 16 | (count & 0xFFFFu));       // PRIM
    put(rt, kGraphicsState_h00 + 0x5Cu, list + 0x10u);
    give(ctx, list + 0x10u);
}

} // namespace

// The point (s, t) of a 2D quad, written to a0: by s (f12) along the edges from corner 0 to 1 and from corner 3 to 2, then by t (f13)
// between those two points. a1 = the four corners, x and y each.
void func_089A900C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0), corners = argument(ctx, 1);
    const float s = float_argument(ctx, 0), t = float_argument(ctx, 1);
    const auto load_corner = [&](u32 vector, u32 first_lane, u32 corner) {
        v::load_scalar(rt, ctx, lane_h00(vector, first_lane), corners + corner * 8u);
        v::load_scalar(rt, ctx, lane_h00(vector, first_lane + 1u), corners + corner * 8u + 4u);
    };
    v::move_to(ctx, bits_of(s), C030);
    load_corner(C010, 0u, 0u);
    load_corner(C020, 0u, 1u);
    load_corner(C010, 2u, 3u);
    load_corner(C020, 2u, 2u);
    approach_h00(ctx, C010, C020, 4u);
    v::move_to(ctx, bits_of(t), C030);
    approach_h00(ctx, C010, lane_h00(C010, 2u), 2u);
    v::store_scalar(rt, ctx, lane_h00(C010, 0u), result);
    v::store_scalar(rt, ctx, lane_h00(C010, 1u), result + 4u);
}

// The point (s, t) of a quad of four 4-component corners, written to a0: by s (f12) along the edges from corner 0 to 1 and from corner
// 3 to 2, then by t (f13) between those two points. a1 = the corners.
void func_089A9064(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0), corners = argument(ctx, 1);
    const float s = float_argument(ctx, 0), t = float_argument(ctx, 1);
    v::move_to(ctx, bits_of(s), C030);
    v::load_quad(rt, ctx, C010, corners);
    v::load_quad(rt, ctx, C020, corners + 0x10u);
    approach_h00(ctx, C010, C020, 4u);
    v::load_quad(rt, ctx, C110, corners + 0x30u);
    v::load_quad(rt, ctx, C020, corners + 0x20u);
    approach_h00(ctx, C110, C020, 4u);
    v::move_to(ctx, bits_of(t), C030);
    approach_h00(ctx, C010, C110, 4u);
    v::store_quad(rt, ctx, C010, result);
}

// Draws `count` (a2) 2D points (a3) through the 3x3 matrix a1 as the primitive a0.
void func_08B53898(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    if (count != 0u) draw_points_h00(rt, ctx, argument(ctx, 0), argument(ctx, 1), count, argument(ctx, 3), 0u);
}

// Draws `count` (a2) 2D points (a3) through the 3x3 matrix a1 as the primitive a0, with 8 bytes of color each when t0 is not 0.
void func_08B53D2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    if (count != 0u) draw_points_h00(rt, ctx, argument(ctx, 0), argument(ctx, 1), count, argument(ctx, 3), argument(ctx, 4));
}

// Can any of `count` (a0) points (a1, x y z each, at any alignment) be inside the view? 0 when all of them are outside one same plane of
// the view volume, by the matrix 0x08B56C34 gives.
void func_08B543B4(Runtime &rt, AllegrexContext &ctx) {
    u32 count = argument(ctx, 0), point = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 matrix = call(rt, ctx, 0x08B56C34u, {0x08D6D0E0u});
    for (u32 column = 0u; column < 4u; ++column) v::load_quad(rt, ctx, C100 + column, matrix + column * 0x10u);
    // One sign bit for each axis: every point so far is outside of that plane.
    u32 all_below = 0x00808080u, all_above = 0x00808080u;
    do {
        const u32 x = unaligned_word(rt, point), y = unaligned_word(rt, point + 4u), z = unaligned_word(rt, point + 8u);
        v::move_to(ctx, x, lane_h00(C000, 0u));
        v::move_to(ctx, y, lane_h00(C000, 1u));
        v::move_to(ctx, z, lane_h00(C000, 2u));
        v::transform(ctx, C010, C100 + 0x20u, C000, 4u, 3u);
        v::prefix(ctx, 1u, 0xF00FFu);  // the target reads as -w, -w, -w, -w
        v::compare3(ctx, C000, C010, C010, 4u, 5u);
        v::prefix(ctx, 0u, 0xFFu);  // the source reads as w, w, w, w
        v::compare3(ctx, C010, C010, C010, 4u, 5u);
        v::pack_ints(ctx, 1u, lane_h00(C000, 0u), C000, 4u);
        v::pack_ints(ctx, 1u, lane_h00(C000, 1u), C010, 4u);
        all_below &= ctx.vfpu_scalar_bits(lane_h00(C000, 0u));
        all_above &= ctx.vfpu_scalar_bits(lane_h00(C000, 1u));
        if ((all_below | all_above) == 0u) return give(ctx, 1u);
        point += 0xCu;
        --count;
    } while (count != 0u);
    give(ctx, 0u);
}

// The address at which the display list a1 is to be called: a copy of it from the cache a0, or the list itself when the cache is off or
// full. List: +0 commands, +4 table of the addresses inside it (8 bytes each), +8 size, +0xC entries of the table, +0x10 its cache entry.
// Cache entry: +0 its list, +4 the copy, +0xC the frame of its last use. Cache: +4 in use, +8 the current frame.
void func_08B54D28(Runtime &rt, AllegrexContext &ctx) {
    const u32 cache = argument(ctx, 0), list = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 commands = word(rt, list), size = word(rt, list + 8u);
    if (word(rt, cache + 4u) == 0u || word(rt, cache + 8u) < 2u) {
        put(rt, list + 0x10u, 0u);
        return give(ctx, commands);
    }
    if (const u32 known = word(rt, list + 0x10u); known != 0u) {
        if (word(rt, known) == list) {
            const u32 copy = word(rt, known + 4u);
            put(rt, known + 0xCu, word(rt, cache + 8u));
            return give(ctx, copy);
        }
        put(rt, list + 0x10u, 0u);
    }
    if (word(rt, 0x08D6CDE8u) >= 500u) return give(ctx, commands);
    const u32 entry = call(rt, ctx, 0x08B54984u, {cache, list, size});
    if (entry == 0u) return give(ctx, commands);

    const u32 current_frame = word(rt, cache + 8u), copy = word(rt, entry + 4u);
    put(rt, entry + 0xCu, current_frame);
    put(rt, list + 0x10u, entry);
    u32 to = copy, from = commands;
    for (s32 left = signed_of(size); left > 0; left -= 0x40, to += 0x40u, from += 0x40u) copy_block_h00(rt, ctx, to, from);

    // An entry of kind 0 names a BASE + VADDR pair of commands: they must point into the copy.
    u32 entries = u16_at(rt, list + 0xCu), address = word(rt, list + 4u);
    for (u32 i = 0u; i < entries; ++i, address += 8u) {
        if (u8_at(rt, address) != 0u) continue;
        const u32 target = word(rt, address + 4u) + copy;
        const u32 pair = (word(rt, address) >> 8) + copy;
        put(rt, pair + 4u, 0x01000000u | (target & 0x00FFFFFFu));
        put(rt, pair, 0x10000000u | (target >> 24) << 16);
        entries = u16_at(rt, list + 0xCu);
    }
    give(ctx, word(rt, entry + 4u));
}

// Draws a textured rectangle: f12-f15 = its corners (x, y, x, y), scaled and moved by the 2D transform of the graphics state, f16-f19 =
// the texture coordinates of the corners. Both go on as pairs of 16-bit integers.
void func_08B55218(Runtime &rt, AllegrexContext &ctx) {
    const float corners[4] = {float_argument(ctx, 0), float_argument(ctx, 1), float_argument(ctx, 2), float_argument(ctx, 3)};
    const float texture[4] = {float_argument(ctx, 4), float_argument(ctx, 5), float_argument(ctx, 6), float_argument(ctx, 7)};
    u32 first_corner, second_corner, first_texture, second_texture;
    {
        GuestFrame frame(ctx, 0x50u);
        v::store_quad(rt, ctx, C410, frame.at(0x20u));  // the caller's
        v::store_quad(rt, ctx, C400, frame.at(0x10u));
        set_vector_h00(ctx, C010, corners);
        v::load_quad(rt, ctx, C400, kGraphicsState_h00 + 0x170u);
        v::load_quad(rt, ctx, C000, kGraphicsState_h00 + 0x180u);
        v::prefix(ctx, 1u, 0x44u);  // the scale reads as x, y, x, y
        v::binary(ctx, v::Binary::Mul, C400, C010, C400, 4u);
        set_vector_h00(ctx, C010, texture);
        v::prefix(ctx, 1u, 0x44u);  // so does the offset
        v::binary(ctx, v::Binary::Add, C400, C400, C000, 4u);
        v::float_to_int(ctx, 16u, C410, C010, 16u, 4u);
        call(rt, ctx, 0x08B59118u, {kGraphicsState_h00, 0xBFDu});
        v::pack_ints(ctx, 3u, C410, C410, 4u);
        v::float_to_int(ctx, 16u, C400, C400, 16u, 4u);
        v::pack_ints(ctx, 3u, C400, C400, 4u);
        first_corner = ctx.vfpu_scalar_bits(lane_h00(C400, 0u));
        second_corner = ctx.vfpu_scalar_bits(lane_h00(C400, 1u));
        first_texture = ctx.vfpu_scalar_bits(lane_h00(C410, 0u));
        second_texture = ctx.vfpu_scalar_bits(lane_h00(C410, 1u));
        v::load_quad(rt, ctx, C410, frame.at(0x20u));
        v::load_quad(rt, ctx, C400, frame.at(0x10u));
    }
    tail_call(ctx, 0x08B552ECu, {kGraphicsState_h00, first_corner, second_corner, first_texture, second_texture});
}

} // namespace st_089A900C
} // namespace gt::game

GT_DECOMP(0x089A900Cu, gt::game::st_089A900C::func_089A900C, gt::ReturnKind::Word);
GT_DECOMP(0x089A9064u, gt::game::st_089A900C::func_089A9064, gt::ReturnKind::Word);
GT_DECOMP(0x08B53898u, gt::game::st_089A900C::func_08B53898, gt::ReturnKind::Word);
GT_DECOMP(0x08B53D2Cu, gt::game::st_089A900C::func_08B53D2C, gt::ReturnKind::Word);
GT_DECOMP(0x08B543B4u, gt::game::st_089A900C::func_08B543B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B54D28u, gt::game::st_089A900C::func_08B54D28, gt::ReturnKind::Word);
GT_DECOMP(0x08B55218u, gt::game::st_089A900C::func_08B55218, gt::ReturnKind::Word);
