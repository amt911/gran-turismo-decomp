// A point through the matrices of the moment. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// numbers: a point through one of the matrices, by number
inline void transform_point_with(Game &game, u32 which, u32 out, u32 point, u32 transposed, u32 inverted) {
    game::PspLists_transform_point_with(game, which, out, point, transposed, inverted);
}

// numbers: the same without its translation
inline void transform_direction_with(Game &game, u32 which, u32 out, u32 direction, u32 transposed, u32 inverted) {
    game::PspLists_transform_direction_with(game, which, out, direction, transposed, inverted);
}

// numbers: the same with the fourth number of the vector
inline void transform_vector_with(Game &game, u32 which, u32 out, u32 vector, u32 transposed, u32 inverted) {
    game::PspLists_transform_vector_with(game, which, out, vector, transposed, inverted);
}

// numbers: a point through the inverse of the matrix at the top of the stack that is chosen
inline void transform_point_back(Game &game, u32 out, u32 point) { game::PspLists_transform_point_back(game, out, point); }

// numbers: a point through the matrix at the top of the stack that is chosen
inline void transform_point(Game &game, Ptr<game::Vector4> out, u32 point) { game::PspLists_transform_point(game, out, point); }

// numbers: the same, with the fourth number of the result
inline void transform_point_to_vector(Game &game, u32 out, Ptr<game::Object_088F7BE8> point) { game::PspLists_transform_point_to_vector(game, out, point); }

// numbers: the same with the fourth number of the vector
inline void transform_vector(Game &game, u32 out, u32 vector) { game::PspLists_transform_vector(game, out, vector); }

// read: set_colour, from four numbers from 0 to 1
inline u32 set_colour_from(Game &game, float red, float green, float blue, float alpha) {
    return game::PspLists_set_colour_from(game, red, green, blue, alpha);
}

}  // namespace gt::render
