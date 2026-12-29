// How big something is on the screen, and whether it is on it. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// read: what the two functions below multiply by
inline void set_size_scale(Game &game, float scale) { game::PspLists_set_size_scale(game, scale); }

// read: how far two points at a fixed distance are on the screen, through the world's matrix and the one asked for
inline float size_on_screen_with(Game &game, u32 point, u32 projection) { return game::PspLists_size_on_screen_with(game, point, projection); }

// read: the same through the world's matrix and the projection
inline float size_on_screen(Game &game, u32 point) { return game::PspLists_size_on_screen(game, point); }

// read: keeps the product of the world's matrix and the projection in `seen`
inline void keep_view(Game &game) { game::PspLists_keep_view(game); }

// read: 0 when all the points are outside the same side of the screen
inline u32 any_point_visible(Game &game, u32 count, u32 points) { return game::PspLists_any_point_visible(game, count, points); }

// read: the same with the eight corners of a box
inline u32 box_visible(Game &game, u32 lowest, u32 highest) { return game::PspLists_box_visible(game, lowest, highest); }

}  // namespace gt::render
