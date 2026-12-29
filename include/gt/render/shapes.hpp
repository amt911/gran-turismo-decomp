// Points of the plane, taken through a matrix of 3 x 3 and drawn. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// writes Base Vertices VertexFormat Draw
inline void draw_points(Game &game, u32 shape, u32 matrix, u32 count, u32 points) { game::PspLists_draw_points(game, shape, matrix, count, points); }

// writes Base Vertices VertexFormat Draw
inline void draw_textured_points(Game &game, u32 shape, u32 matrix, u32 count, Ptr<game::Object_089C5148_3> points,
        Ptr<game::Object_089C5148_4> texture_places, u32 colours, float opacity) {
    game::PspLists_draw_textured_points(game, shape, matrix, count, points, texture_places, colours, opacity);
}

// writes Base Vertices VertexFormat Draw
inline void draw_coloured_points(Game &game, u32 shape, Ptr<game::Object_08B53D2C_1> matrix, u32 count, u32 points, u32 colours) {
    game::PspLists_draw_coloured_points(game, shape, matrix, count, points, colours);
}

}  // namespace gt::render
