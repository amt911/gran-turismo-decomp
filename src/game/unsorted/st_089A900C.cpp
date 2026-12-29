// Structured rewrites of functions from 089A900C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D6C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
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
constexpr u32 kGraphicsState_h00 = &g_08D6CE00;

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
            const u32 point = points + i * 8u;
            const u32 color = colors + i * 8u;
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

} // namespace st_089A900C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089A900C;

// Draws `count` (a2) 2D points (a3) through the 3x3 matrix a1 as the primitive a0, with 8 bytes of color each when t0 is not 0.
GT_FUNCTION(0x08B53D2Cu, func_08B53D2C, Void, (Game &game, u32 a0, Ptr<Object_08B53D2C_1> a1, u32 count, u32 a3, u32 a4)) {
    if (count != 0u) draw_points_h00(game.rt, game.ctx, a0, a1, count, a3, a4);
}

} // namespace gt::game

