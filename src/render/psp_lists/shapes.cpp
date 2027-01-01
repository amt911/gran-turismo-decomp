// Points of the plane, taken through a matrix of 3 x 3 and drawn.
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/render/commands.hpp"
#include "gt/render/output.hpp"
#include "gt/render/state.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08B5.hpp"
#include "gt/vector_math.hpp"

#include <bit>

namespace gt::game {

using namespace structured;
using render::Command;

namespace {

// Draws `count` points of the plane, two floats each, taken through the matrix of 3 x 3 at `matrix`: one vertex each, with its colour and its place. With
// `before`, each vertex starts with two words of that list. With `colours`, four floats a vertex, the colour is its own, its alpha times `opacity`; without, the
// one that was set.
void draw_points(Game &game, u32 shape, u32 matrix, u32 count, u32 points, u32 before, u32 colours, float opacity) {
    const u32 size = before != 0u ? 24u : 16u;
    const u32 vertices = render_state->vertices_top - count * size;
    render_state->vertices_top = vertices;

    const auto row = [&](u32 at) { return math::Vector{math::load_float(game, at), math::load_float(game, at + 0xCu), math::load_float(game, at + 0x18u), 0.0f}; };
    const math::Vector first = row(matrix), second = row(matrix + 4u);
    const u32 set_colour = word(game, address_of(render_state->colour));
    const math::Vector to_bytes{255.0f, 255.0f, 255.0f, opacity * 255.0f};

    for (u32 i = 0u; static_cast<s32>(i) < static_cast<s32>(count); ++i) {
        u32 colour = set_colour;
        if (colours != 0u)
            colour = math::bytes_word<math::ToByte::Nearest>(math::between_0_and_1(math::load_vector(game, colours + 16u * i)) * to_bytes);
        const math::Vector point{math::load_float(game, points + 8u * i), math::load_float(game, points + 8u * i + 4u), 1.0f, 0.0f};
        u32 vertex = vertices + size * i;
        if (before != 0u) {
            put(game, vertex, word(game, before + 8u * i));
            put(game, vertex + 4u, word(game, before + 8u * i + 4u));
            vertex += 8u;
        }
        put(game, vertex, colour);
        math::store3(game, vertex + 4u, {math::dot3(first, point), math::dot3(second, point), 0.0f});
    }
    render::write_draw(&render_state, vertices, before != 0u ? 0x19Fu : 0x19Cu, shape, count);
}

} // namespace

// Draws `count` points of the plane, through the matrix of 3 x 3, in the colour that was set.
GT_FUNCTION(0x08B53898u, PspLists_draw_points, Void, (Game &game, u32 shape, u32 matrix, u32 count, u32 points)) {
    if (count != 0u) draw_points(game, shape, matrix, count, points, 0u, 0u, 0.0f);
}

// As PspLists_draw_points, with a place in the texture (two floats) and a colour (four) for each point, when they are given.
GT_FUNCTION(0x08B53978u, PspLists_draw_textured_points, Void, (Game &game, u32 shape, u32 matrix, u32 count, Ptr<Object_089C5148_3> points,
            Ptr<Object_089C5148_4> texture_places, u32 colours, float opacity)) {
    if (count != 0u) draw_points(game, shape, matrix, count, points, texture_places, colours, opacity);
}

// As PspLists_draw_points, with two words for each point (`colours`) when they are given.
GT_FUNCTION(0x08B53D2Cu, PspLists_draw_coloured_points, Void, (Game &game, u32 shape, Ptr<Object_08B53D2C_1> matrix, u32 count, u32 points, u32 colours)) {
    if (count != 0u) draw_points(game, shape, matrix, count, points, colours, 0u, 0.0f);
}

// As PspLists_draw_points, with a colour of four floats for each point when they are given; `value`: their opacity.
GT_FUNCTION(0x08B53EFCu, draw_transformed_2d_vertices, Void, (Game &game, u32 primitive, u32 matrix, u32 count, u32 coordinates, u32 colours, float value)) {
    if (count != 0u) draw_points(game, primitive, matrix, count, coordinates, 0u, colours, value);
}

} // namespace gt::game
