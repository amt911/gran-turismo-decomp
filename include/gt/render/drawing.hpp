// Vertices, draws and rectangles, the switches, and the texture's options. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// writes Light0=0
inline u32 disable(Game &game, u32 what) { return game::PspLists_disable(game, what); }

// read: takes bytes from the end of the memory of the list; the vertices go there
inline u32 take_vertices(Game &game, u32 bytes) { return game::PspLists_take_vertices(game, bytes); }

// read: 480
inline u32 screen_width(Game &game) { return game::PspLists_screen_width(game); }

// read: 272
inline u32 screen_height(Game &game) { return game::PspLists_screen_height(game); }

// read: the place of a light as it was given (what = 13)
inline void get_light(Game &game, u32 number, u32 what, Ptr<game::Object_08B55140_2> values) { game::PspLists_get_light(game, number, what, values); }

// read: what set_depth_range keeps
inline void get_depth_range(Game &game, Ptr<u32> nearest, Ptr<u32> farthest) { game::PspLists_get_depth_range(game, nearest, farthest); }

// read: what set_viewport keeps
inline void get_viewport(Game &game, u32 x, u32 y, u32 width, u32 height) { game::PspLists_get_viewport(game, x, y, width, height); }

// writes Base Vertices VertexFormat Draw
inline void draw_textured_rectangle_scaled(Game &game, float left, float top, float right, float bottom, float start_u, float start_v, float end_u,
        float end_v) {
    game::PspLists_draw_textured_rectangle_scaled(game, left, top, right, bottom, start_u, start_v, end_u, end_v);
}

// writes Base Vertices VertexFormat Draw
inline void draw_textured_rectangle(Game &game, u32 left, u32 top, u32 right, u32 bottom, u32 start_u, u32 start_v, u32 end_u, u32 end_v) {
    game::PspLists_draw_textured_rectangle(game, left, top, right, bottom, start_u, start_v, end_u, end_v);
}

// writes Base Vertices VertexFormat Draw
inline void fill_rectangle(Game &game, u32 left, u32 top, u32 right, u32 bottom) { game::PspLists_fill_rectangle(game, left, top, right, bottom); }

// read: the depth of the vertices of the rectangles, 0xFFFF at most
inline void set_flat_depth(Game &game, u32 depth) { game::PspLists_set_flat_depth(game, depth); }

// writes Draw
inline u32 draw_vertices(Game &game, u32 shape, u32 vertices) { return game::PspLists_draw_vertices(game, shape, vertices); }

// writes Base Vertices
inline void set_vertices(Game &game, u32 vertices) { game::PspLists_set_vertices(game, vertices); }

// writes VertexFormat
inline void set_vertex_format(Game &game, u32 weights, u32 weight, u32 normal, u32 colour, u32 texture, u32 place) {
    game::PspLists_set_vertex_format(game, weights, weight, normal, colour, texture, place);
}

// writes Base Vertices VertexFormat Draw
inline void draw_line(Game &game, Ptr<game::Vector3> from, Ptr<game::Vector3> to) { game::PspLists_draw_line(game, from, to); }

// writes Base Vertices VertexFormat Draw
inline u32 fill_rectangle_in_space(Game &game, float left, float top, float right, float bottom) {
    return game::PspLists_fill_rectangle_in_space(game, left, top, right, bottom);
}

// writes TextureOffsetU TextureOffsetV
inline void set_texture_offset(Game &game, float u, float v) { game::PspLists_set_texture_offset(game, u, v); }

// writes TextureScaleU TextureScaleV
inline void set_texture_scale(Game &game, float u, float v) { game::PspLists_set_texture_scale(game, u, v); }

// writes TextureSize0=1286
inline void set_texture_size_powers(Game &game, u32 level, u32 width_power, u32 height_power) {
    game::PspLists_set_texture_size_powers(game, level, width_power, height_power);
}

// writes TextureSize0=1286
inline void set_texture_size(Game &game, u32 level, u32 width, u32 height) { game::PspLists_set_texture_size(game, level, width, height); }

// writes TextureMapping+9
inline void set_texture_option(Game &game, u32 option, u32 value) { game::PspLists_set_texture_option(game, option, value); }

// writes Texture0 TextureWidth0 TextureMapping+3 TextureMapping+11
inline void set_texture(Game &game, u32 level, u32 pixels, u32 format, u32 row) { game::PspLists_set_texture(game, level, pixels, format, row); }

// writes TextureMapping+11
inline void flush_texture(Game &game) { game::PspLists_flush_texture(game); }

}  // namespace gt::render
