// The four stacks of matrices, their products and their inverses. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// numbers: multiplies by the projection without perspective of these six planes
inline void orthographic(Game &game, float left, float right, float bottom, float top, float nearest, float farthest) {
    game::PspLists_orthographic(game, left, right, bottom, top, nearest, farthest);
}

// numbers: turns about z, degrees
inline u32 rotate_z(Game &game, float angle) { return game::PspLists_rotate_z(game, angle); }

// numbers: turns about y, degrees
inline u32 rotate_y(Game &game, float angle) { return game::PspLists_rotate_y(game, angle); }

// numbers: turns about x, degrees
inline u32 rotate_x(Game &game, float angle) { return game::PspLists_rotate_x(game, angle); }

// numbers: turns about an axis of any length, degrees
inline void rotate(Game &game, float angle, float x, float y, float z) { game::PspLists_rotate(game, angle, x, y, z); }

// numbers: makes it larger along each axis
inline void scale(Game &game, float x, float y, float z) { game::PspLists_scale(game, x, y, z); }

// numbers: moves it
inline u32 translate(Game &game, float x, float y, float z) { return game::PspLists_translate(game, x, y, z); }

// numbers: its inverse
inline void invert_matrix(Game &game) { game::PspLists_invert_matrix(game); }

// numbers: rows and columns change places
inline void transpose_matrix(Game &game) { game::PspLists_transpose_matrix(game); }

// numbers: what it moves becomes 0
inline void clear_translation(Game &game) { game::PspLists_clear_translation(game); }

// numbers: the identity
inline void load_identity(Game &game) { game::PspLists_load_identity(game); }

// numbers: multiply_matrix, from any address
inline void multiply_matrix_unaligned(Game &game, u32 matrix) { game::PspLists_multiply_matrix_unaligned(game, matrix); }

// numbers: by this one, which acts first
inline u32 multiply_matrix(Game &game, u32 matrix) { return game::PspLists_multiply_matrix(game, matrix); }

// numbers: writes the one of that number, transposed or inverted if asked for
inline void get_matrix(Game &game, u32 which, u32 out, u32 transposed, u32 inverted) { game::PspLists_get_matrix(game, which, out, transposed, inverted); }

// numbers: writes the one at the top
inline void store_matrix(Game &game, u32 out) { game::PspLists_store_matrix(game, out); }

// numbers: this one takes the place of the top
inline u32 load_matrix(Game &game, u32 matrix) { return game::PspLists_load_matrix(game, matrix); }

// numbers: back to the one under it
inline u32 pop_matrix(Game &game) { return game::PspLists_pop_matrix(game); }

// numbers: a copy of the top goes over it
inline u32 push_matrix(Game &game) { return game::PspLists_push_matrix(game); }

// numbers: the stack that all the others work on: 0 the world, 1 the projection, 2 the texture, 3 one that is never sent
inline void select_matrices(Game &game, u32 which) { game::PspLists_select_matrices(game, which); }

}  // namespace gt::render
