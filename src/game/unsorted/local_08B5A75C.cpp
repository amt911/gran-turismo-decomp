// Functions that share the helpers of this file.
#include "gt/globals/08D6C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 current_matrix() {
    return render_state->matrices.top[render_state->matrices.stack];
}

} // namespace

// func_08B5A75C(out, p): out = the first three lanes of current matrix x (p, 1).
GT_FUNCTION(0x08B5A75Cu, func_08B5A75C, Void, (Game &game, Ptr<Vector4> out, u32 p)) {
    const u32 matrix = current_matrix();
    for (u32 row = 0u; row < 3u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, p + 4u * row);
    vfpu::vector_init(game.ctx, 0x60u, 1u, true);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, matrix + 0x10u * column);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_scalar(game.rt, game.ctx, 0x01u, out);
    vfpu::store_scalar(game.rt, game.ctx, 0x21u, out + 4u);
    vfpu::store_scalar(game.rt, game.ctx, 0x41u, out + 8u);
}

// func_08B5A7A8(out, p): out = current matrix x (p, 1) (vtfm4.q C010, E100, C000 with S003 = 1), stored svl / svr.
GT_FUNCTION(0x08B5A7A8u, func_08B5A7A8, Void, (Game &game, u32 out, Ptr<Object_088F7BE8> p)) {
    const u32 matrix = current_matrix();
    for (u32 row = 0u; row < 3u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, p + 4u * row);
    vfpu::vector_init(game.ctx, 0x60u, 1u, true);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, matrix + 0x10u * column);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, out + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, out);
}

// func_08B5A7F0(out, v): out = current matrix x v (a 4-vector), stored svl / svr.
GT_FUNCTION(0x08B5A7F0u, func_08B5A7F0, Void, (Game &game, u32 out, u32 v)) {
    const u32 matrix = current_matrix();
    for (u32 row = 0u; row < 4u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, v + 4u * row);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, matrix + 0x10u * column);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, out + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, out);
}

} // namespace gt::game
