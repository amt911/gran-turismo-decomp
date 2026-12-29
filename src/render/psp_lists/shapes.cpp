// Points of the plane, taken through a matrix of 3 x 3 and drawn.
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/render/commands.hpp"
#include "gt/render/state.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08B5.hpp"
#include "gt/vfpu.hpp"

#include <bit>

namespace gt::game {

using namespace structured;
using render::Command;

namespace {

namespace v = gt::vfpu;

// The vector registers these functions work in (columns of matrices 0, 1 and 4) and the lanes of a column.
enum Vector_h00 : u32 { C000 = 0x00u, C010 = 0x01u, C020 = 0x02u, C030 = 0x03u, C100 = 0x04u, C110 = 0x05u, C400 = 0x10u, C410 = 0x11u };

constexpr u32 lane_r185(u32 column, u32 index) { return column + index * 0x20u; }

// The original's compile-time vector operations: the generic source-prefix helper differs for constant-plus-absolute lanes.
template <u32 Destination, u32 Source, u32 Length>
void move_exact(auto &context) {
    float lanes[4]{};
    context.template read_vfpu_vector_with_source_prefix_ct<Source, Length, 0u>(lanes);
    context.template write_vfpu_vector_with_destination_prefix_ct<Destination, Length>(lanes);
}

template <u32 Destination, u32 Source, u32 Target, u32 Length>
void dot_exact(auto &context) {
    context.template execute_vfpu_vdot_ct<Destination, Source, Target, Length>();
}

u32 emit_primitive(Game &game, u32 prim, u32 count, u32 vertices, u32 vertex_type) {
    const Ptr<render::List> list = render_state->list;
    const u32 base = render::base_of(vertices);
    const u32 address = render::command(Command::Vertices, vertices);
    const u32 type = render::command(Command::VertexFormat, vertex_type);
    const u32 draw = render::draw(prim, count);
    const u32 end = list + 0x10u;
    list->word[0] = base;
    list->word[1] = address;
    list->word[2] = type;
    list->word[3] = draw;
    render_state->list = end;
    // The registers as the asm leaves them.
    return end;
}

constexpr u32 lane_h00(u32 column, u32 index) { return column + index * 0x20u; }

// Puts `count` vertices in vertex memory (a color of 8 bytes when `colors` is not 0, the depth, u, v and 0) and the four commands that
// draw them in the display list. (u, v) is the 2D point of `points` through the 3x3 matrix at `matrix`.
void draw_points_h00(Runtime &rt, AllegrexContext &ctx, u32 primitive, u32 matrix, u32 count, u32 points, u32 colors) {
    const u32 vertex_size = colors != 0u ? 0x18u : 0x10u;
    const u32 vertices = render_state->vertices_top - count * vertex_size;
    render_state->vertices_top = vertices;

    v::unary(ctx, 0u, C010, C000, 4u);
    v::load_scalar(rt, ctx, C020, address_of(render_state->colour));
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

    const Ptr<render::List> list = render_state->list;
    const u32 vertex_type = colors != 0u ? 0x19Fu : 0x19Cu;
    list->word[0] = render::base_of(vertices);
    list->word[1] = render::command(render::Command::Vertices, vertices);
    list->word[2] = render::command(render::Command::VertexFormat, vertex_type);
    list->word[3] = render::draw(primitive, count);
    render_state->list = list + 0x10u;
    give(ctx, list + 0x10u);
}

} // namespace

// Draws `count` (a2) 2D points (a3, 8 bytes each) through the 3x3 matrix a1 as the primitive a0: takes count 16-byte vertices
// from the top of the graphics state's vertex area, puts the commands that draw them in the display list and returns the
// advanced list pointer (0 when count is 0).
GT_FUNCTION(0x08B53898u, PspLists_draw_points, Void, (Game &game, u32 shape, u32 matrix, u32 count, u32 points)) {
    if (count == 0u) return;
    const u32 vertices = render_state->vertices_top - count * 16u;
    render_state->vertices_top = vertices;

    move_exact<0x01u, 0x00u, 4u>(game.ctx);                                  // vmov.q C010, C000
    v::load_scalar(game.rt, game.ctx, 0x02u, address_of(render_state->colour));  // lv.s S020, 0x2C4
    v::load_scalar(game.rt, game.ctx, 0x00u, matrix);
    v::load_scalar(game.rt, game.ctx, lane_r185(0x00u, 1u), matrix + 0xCu);
    v::load_scalar(game.rt, game.ctx, lane_r185(0x00u, 2u), matrix + 0x18u);
    v::vector_init(game.ctx, lane_r185(0x02u, 3u), 1u, false);                  // vzero.s S023
    v::load_scalar(game.rt, game.ctx, lane_r185(0x01u, 0u), matrix + 4u);
    v::vector_init(game.ctx, lane_r185(0x03u, 2u), 1u, true);                   // vone.s S032
    v::load_scalar(game.rt, game.ctx, lane_r185(0x01u, 1u), matrix + 0x10u);
    v::load_scalar(game.rt, game.ctx, lane_r185(0x01u, 2u), matrix + 0x1Cu);
    move_exact<0x04u, 0x00u, 4u>(game.ctx);                                  // vmov.q C100, C000
    if (signed_of(count) > 0) {
        u32 vertex = vertices;
        for (u32 i = 0u; i < count; ++i, vertex += 0x10u) {
            move_exact<0x00u, 0x03u, 4u>(game.ctx);                          // vmov.q C000, C030
            v::load_scalar(game.rt, game.ctx, lane_r185(0x00u, 0u), points);
            v::load_scalar(game.rt, game.ctx, lane_r185(0x00u, 1u), points + 4u);
            points += 8u;
            move_exact<0x03u, 0x00u, 4u>(game.ctx);                          // vmov.q C030, C000
            dot_exact<0x22u, 0x04u, 0x03u, 3u>(game.ctx);
            dot_exact<0x42u, 0x01u, 0x03u, 3u>(game.ctx);
            v::store_quad_left(game.rt, game.ctx, 0x02u, vertex + 0xCu);
            v::store_quad_right(game.rt, game.ctx, 0x02u, vertex);
        }
    }
    const Ptr<render::List> list = render_state->list;
    const u32 base = render::base_of(vertices);
    const u32 address = render::command(Command::Vertices, vertices);
    const u32 vertex_type = render::command(Command::VertexFormat, 0x00019Cu);
    const u32 prim = render::draw(shape, count);
    list->word[0] = base;
    list->word[1] = address;
    list->word[2] = vertex_type;
    list->word[3] = prim;
    render_state->list = list + 0x10u;
}

// PspLists_draw_textured_points(prim, uv_matrix, count, uvs, t0 = words, t1 = colors, f12 = alpha): the general form of
// PspLists_draw_points / PspLists_draw_coloured_points. With `words` each vertex starts with two of its words (8 bytes a vertex) and is 24 bytes,
// type 0x19F; without, 16 bytes, type 0x19C. With `colors` (four floats a vertex) each vertex's colour is the colour
// clamped to [0, 1] times (255, 255, 255, alpha x 255), packed to bytes (vsat0, vmul, vf2in 23, vi2uc) into the lane
// before (u, v, z); without, the lane holds the float at the state block's +0x2C4 as PspLists_draw_points. count 0 does nothing.
GT_FUNCTION(0x08B53978u, PspLists_draw_textured_points, Void, (Game &game, u32 shape, u32 matrix, u32 count, Ptr<Object_089C5148_3> points,
            Ptr<Object_089C5148_4> texture_places, u32 colours, float opacity)) {
    if (count == 0u) return;
    const bool wide = texture_places != 0u;
    const u32 stride = wide ? 24u : 16u;
    const u32 vertices = render_state->vertices_top - count * stride;
    render_state->vertices_top = vertices;
    if (colours != 0u) {
        const u32 alpha = std::bit_cast<u32>(opacity);
        v::unary(game.ctx, 0u, 0x01u, 0x00u, 4u);              // vmov.q C010, C000
        v::unary(game.ctx, 0u, 0x02u, 0x00u, 4u);              // vmov.q C020, C000
        if (wide) {
            v::load_scalar(game.rt, game.ctx, 0x01u, matrix);
            v::move_to(game.ctx, alpha, 0x60u);                // mtv S003
            v::load_scalar(game.rt, game.ctx, 0x21u, matrix + 0xCu);
            v::load_scalar(game.rt, game.ctx, 0x41u, matrix + 0x18u);
            v::unary(game.ctx, 0u, 0x04u, 0x00u, 4u);          // vmov.q C100, C000
            v::load_scalar(game.rt, game.ctx, 0x02u, matrix + 4u);
            v::load_half(game.ctx, 0x04u, 0x5BF8u);            // vfim.s S100, 255
            v::load_scalar(game.rt, game.ctx, 0x22u, matrix + 0x10u);
            v::load_half(game.ctx, 0x24u, 0x5BF8u);            // vfim.s S101, 255
            v::load_scalar(game.rt, game.ctx, 0x42u, matrix + 0x1Cu);
            v::load_half(game.ctx, 0x44u, 0x5BF8u);            // vfim.s S102, 255
            v::unary(game.ctx, 0u, 0x05u, 0x01u, 4u);          // vmov.q C110, C010
            v::binary(game.ctx, v::Binary::Mul, 0x64u, 0x64u, 0x04u, 1u);  // vmul.s S103, S103, S100
            v::vector_init(game.ctx, 0x40u, 1u, true);         // vone.s S002
            v::vector_init(game.ctx, 0x63u, 1u, false);        // vzero.s S033 (the blez's delay slot)
            for (u32 i = 0u; i < count && static_cast<s32>(count) > 0; ++i) {
                const u32 at = vertices + 8u + 24u * i;
                v::load_quad(game.rt, game.ctx, 0x01u, colours);     // lv.q C010
                v::load_scalar(game.rt, game.ctx, 0x00u, points);
                v::unary(game.ctx, 4u, 0x01u, 0x01u, 4u);      // vsat0.q C010, C010
                v::load_scalar(game.rt, game.ctx, 0x20u, points + 4u);
                put(game, at - 8u, bits(texture_places->f0));
                v::binary(game.ctx, v::Binary::Mul, 0x01u, 0x01u, 0x04u, 4u);  // vmul.q C010, C010, C100
                put(game, at - 4u, bits(texture_places->f4));
                colours += 0x10u;
                ++points;
                v::float_to_int(game.ctx, 16u, 0x01u, 0x01u, 23u, 4u);  // vf2in.q C010, C010, 23
                v::pack_ints(game.ctx, 0u, 0x03u, 0x01u, 4u);  // vi2uc.q S030, C010
                ++texture_places;
                v::dot(game.ctx, 0x23u, 0x05u, 0x00u, 3u);     // vdot.t S031, C110, C000
                v::dot(game.ctx, 0x43u, 0x02u, 0x00u, 3u);     // vdot.t S032, C020, C000
                v::store_quad_left(game.rt, game.ctx, 0x03u, at + 0xCu);
                v::store_quad_right(game.rt, game.ctx, 0x03u, at);
            }
        } else {
            v::load_scalar(game.rt, game.ctx, 0x01u, matrix);
            v::move_to(game.ctx, alpha, 0x60u);                // mtv S003
            v::load_scalar(game.rt, game.ctx, 0x21u, matrix + 0xCu);
            v::load_scalar(game.rt, game.ctx, 0x41u, matrix + 0x18u);
            v::unary(game.ctx, 0u, 0x04u, 0x00u, 4u);          // vmov.q C100, C000
            v::vector_init(game.ctx, 0x45u, 1u, true);         // vone.s S112
            v::load_half(game.ctx, 0x04u, 0x5BF8u);            // vfim.s S100, 255
            v::load_scalar(game.rt, game.ctx, 0x02u, matrix + 4u);
            v::load_half(game.ctx, 0x24u, 0x5BF8u);            // vfim.s S101, 255
            v::load_scalar(game.rt, game.ctx, 0x22u, matrix + 0x10u);
            v::load_half(game.ctx, 0x44u, 0x5BF8u);            // vfim.s S102, 255
            v::load_scalar(game.rt, game.ctx, 0x42u, matrix + 0x1Cu);
            v::binary(game.ctx, v::Binary::Mul, 0x64u, 0x64u, 0x04u, 1u);  // vmul.s S103, S103, S100
            v::unary(game.ctx, 0u, 0x06u, 0x01u, 4u);          // vmov.q C120, C010
            v::vector_init(game.ctx, 0x63u, 1u, false);        // vzero.s S033 (the blez's delay slot)
            for (u32 i = 0u; i < count && static_cast<s32>(count) > 0; ++i) {
                const u32 at = vertices + 16u * i;
                v::load_quad(game.rt, game.ctx, 0x00u, colours);     // lv.q C000
                v::unary(game.ctx, 0u, 0x01u, 0x05u, 4u);      // vmov.q C010, C110
                v::load_scalar(game.rt, game.ctx, 0x01u, points);
                v::unary(game.ctx, 4u, 0x00u, 0x00u, 4u);      // vsat0.q C000, C000
                v::load_scalar(game.rt, game.ctx, 0x21u, points + 4u);
                v::binary(game.ctx, v::Binary::Mul, 0x00u, 0x00u, 0x04u, 4u);  // vmul.q C000, C000, C100
                v::unary(game.ctx, 0u, 0x05u, 0x01u, 4u);      // vmov.q C110, C010
                colours += 0x10u;
                ++points;
                v::float_to_int(game.ctx, 16u, 0x00u, 0x00u, 23u, 4u);  // vf2in.q C000, C000, 23
                v::pack_ints(game.ctx, 0u, 0x03u, 0x00u, 4u);  // vi2uc.q S030, C000
                v::dot(game.ctx, 0x23u, 0x06u, 0x05u, 3u);     // vdot.t S031, C120, C110
                v::dot(game.ctx, 0x43u, 0x02u, 0x05u, 3u);     // vdot.t S032, C020, C110
                v::store_quad_left(game.rt, game.ctx, 0x03u, at + 0xCu);
                v::store_quad_right(game.rt, game.ctx, 0x03u, at);
            }
        }
    } else {
        v::unary(game.ctx, 0u, 0x01u, 0x00u, 4u);              // vmov.q C010, C000
        if (wide) {
            v::load_scalar(game.rt, game.ctx, 0x00u, matrix);
            v::load_scalar(game.rt, game.ctx, 0x20u, matrix + 0xCu);
            v::load_scalar(game.rt, game.ctx, 0x40u, matrix + 0x18u);
            v::load_scalar(game.rt, game.ctx, 0x02u, address_of(render_state->colour));
        } else {
            v::load_scalar(game.rt, game.ctx, 0x02u, address_of(render_state->colour));
            v::load_scalar(game.rt, game.ctx, 0x00u, matrix);
            v::load_scalar(game.rt, game.ctx, 0x20u, matrix + 0xCu);
            v::load_scalar(game.rt, game.ctx, 0x40u, matrix + 0x18u);
        }
        v::load_scalar(game.rt, game.ctx, 0x01u, matrix + 4u);
        v::vector_init(game.ctx, 0x62u, 1u, false);            // vzero.s S023
        v::vector_init(game.ctx, 0x43u, 1u, true);             // vone.s S032
        v::load_scalar(game.rt, game.ctx, 0x21u, matrix + 0x10u);
        v::load_scalar(game.rt, game.ctx, 0x41u, matrix + 0x1Cu);
        v::unary(game.ctx, 0u, 0x04u, 0x00u, 4u);              // vmov.q C100, C000 (the blez's delay slot)
        for (u32 i = 0u; i < count && static_cast<s32>(count) > 0; ++i) {
            const u32 at = wide ? vertices + 8u + 24u * i : vertices + 16u * i;
            v::unary(game.ctx, 0u, 0x00u, 0x03u, 4u);          // vmov.q C000, C030
            v::load_scalar(game.rt, game.ctx, 0x00u, points);
            v::load_scalar(game.rt, game.ctx, 0x20u, points + 4u);
            if (wide) {
                put(game, at - 8u, bits(texture_places->f0));
                put(game, at - 4u, bits(texture_places->f4));
                ++texture_places;
            }
            ++points;
            v::unary(game.ctx, 0u, 0x03u, 0x00u, 4u);          // vmov.q C030, C000
            v::dot(game.ctx, 0x22u, 0x04u, 0x03u, 3u);         // vdot.t S021, C100, C030
            v::dot(game.ctx, 0x42u, 0x01u, 0x03u, 3u);         // vdot.t S022, C010, C030
            v::store_quad_left(game.rt, game.ctx, 0x02u, at + 0xCu);
            v::store_quad_right(game.rt, game.ctx, 0x02u, at);
        }
    }
    emit_primitive(game, shape, count, vertices, wide ? 0x19Fu : 0x19Cu);
}

// Draws `count` (a2) 2D points (a3) through the 3x3 matrix a1 as the primitive a0, with 8 bytes of color each when t0 is not 0.
GT_FUNCTION(0x08B53D2Cu, PspLists_draw_coloured_points, Void, (Game &game, u32 shape, Ptr<Object_08B53D2C_1> matrix, u32 count, u32 points, u32 colours)) {
    if (count != 0u) draw_points_h00(game.rt, game.ctx, shape, matrix, count, points, colours);
}

// Writes a3's two coordinates per vertex and a colour into a new block of a1 vertices of the display list and appends
// its draw commands: a0 the primitive, a1 the matrix, a2 the vertex count, t0 optional source colours.
GT_FUNCTION(0x08B53EFCu, func_08B53EFC, Void, (Game &game, u32 primitive, u32 matrix, u32 count, u32 coordinates, u32 colours, float value)) {
    if (count == 0u) return;
    const Ptr<render::State> state = &render_state;
    u32 vertices;
    if (colours != 0u) {
        const u32 top = state->vertices_top;
        vertices = top - (count << 4);
        const u32 depth = std::bit_cast<u32>(value);
        state->vertices_top = vertices;
        v::unary(game.ctx, 0u, 1u, 0u, 4u);
        v::unary(game.ctx, 0u, 2u, 0u, 4u);
        v::load_scalar(game.rt, game.ctx, 1u, matrix);
        v::move_to(game.ctx, depth, 96u);
        v::load_scalar(game.rt, game.ctx, 33u, matrix + 0xCu);
        v::load_scalar(game.rt, game.ctx, 65u, matrix + 0x18u);
        v::unary(game.ctx, 0u, 4u, 0u, 4u);
        v::vector_init(game.ctx, 69u, 1u, true);
        v::load_half(game.ctx, 4u, 0x5BF8u);
        v::load_scalar(game.rt, game.ctx, 2u, matrix + 4u);
        v::load_half(game.ctx, 36u, 0x5BF8u);
        v::load_scalar(game.rt, game.ctx, 34u, matrix + 0x10u);
        v::load_half(game.ctx, 68u, 0x5BF8u);
        v::load_scalar(game.rt, game.ctx, 66u, matrix + 0x1Cu);
        v::binary(game.ctx, v::Binary::Mul, 100u, 100u, 4u, 1u);
        v::unary(game.ctx, 0u, 6u, 1u, 4u);
        v::vector_init(game.ctx, 99u, 1u, false);
        if (static_cast<s32>(count) > 0) {
            u32 out = vertices;
            u32 done = 0u;
            do {
                v::load_quad(game.rt, game.ctx, 0u, colours);
                v::unary(game.ctx, 0u, 1u, 5u, 4u);
                v::load_scalar(game.rt, game.ctx, 1u, coordinates);
                v::unary(game.ctx, 4u, 0u, 0u, 4u);
                v::load_scalar(game.rt, game.ctx, 33u, coordinates + 4u);
                ++done;
                v::binary(game.ctx, v::Binary::Mul, 0u, 0u, 4u, 4u);
                v::unary(game.ctx, 0u, 5u, 1u, 4u);
                colours += 0x10u;
                coordinates += 8u;
                v::float_to_int(game.ctx, 16u, 0u, 0u, 23u, 4u);
                v::pack_ints(game.ctx, 0u, 3u, 0u, 4u);
                v::dot(game.ctx, 35u, 6u, 5u, 3u);
                v::dot(game.ctx, 67u, 2u, 5u, 3u);
                v::store_quad_left(game.rt, game.ctx, 3u, out + 0xCu);
                v::store_quad_right(game.rt, game.ctx, 3u, out);
                out += 0x10u;
            } while (count != done);
        }
    } else {
        const u32 top = state->vertices_top;
        vertices = top - (count << 4);
        state->vertices_top = vertices;
        v::unary(game.ctx, 0u, 1u, 0u, 4u);
        v::load_scalar(game.rt, game.ctx, 2u, address_of(state->colour));
        v::load_scalar(game.rt, game.ctx, 0u, matrix);
        v::load_scalar(game.rt, game.ctx, 32u, matrix + 0xCu);
        v::load_scalar(game.rt, game.ctx, 64u, matrix + 0x18u);
        v::vector_init(game.ctx, 98u, 1u, false);
        v::load_scalar(game.rt, game.ctx, 1u, matrix + 4u);
        v::vector_init(game.ctx, 67u, 1u, true);
        v::load_scalar(game.rt, game.ctx, 33u, matrix + 0x10u);
        v::load_scalar(game.rt, game.ctx, 65u, matrix + 0x1Cu);
        v::unary(game.ctx, 0u, 4u, 0u, 4u);
        if (static_cast<s32>(count) > 0) {
            u32 out = vertices;
            u32 done = 0u;
            do {
                v::unary(game.ctx, 0u, 0u, 3u, 4u);
                v::load_scalar(game.rt, game.ctx, 0u, coordinates);
                v::load_scalar(game.rt, game.ctx, 32u, coordinates + 4u);
                ++done;
                coordinates += 8u;
                v::unary(game.ctx, 0u, 3u, 0u, 4u);
                v::dot(game.ctx, 34u, 4u, 3u, 3u);
                v::dot(game.ctx, 66u, 1u, 3u, 3u);
                v::store_quad_left(game.rt, game.ctx, 2u, out + 0xCu);
                v::store_quad_right(game.rt, game.ctx, 2u, out);
                out += 0x10u;
            } while (count != done);
        }
    }
    const Ptr<render::List> list = state->list;
    const u32 base = render::base_of(vertices);
    const u32 draw = render::draw(primitive, count);
    const u32 address = render::command(Command::Vertices, vertices);
    const u32 format = render::command(Command::VertexFormat, 0x00019Cu);
    list->word[0] = base;
    list->word[1] = address;
    list->word[2] = format;
    list->word[3] = draw;
    state->list = list + 0x10u;
}

} // namespace gt::game
