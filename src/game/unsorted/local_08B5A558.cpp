// Functions that share the helpers of this file.
#include "gt/globals/08D6C.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08B5A558 (w = 1) and 0x08B5A5E0 (w = 0): the same for a point a2 and the matrix 0x08B56FAC gives for (a0 = matrix, t0 != 0), with the
// plain matrix (vtfm4 M100) when a3 is non-zero and the transpose (E100, after the plain one has run) otherwise.
void transform_point(Game &game, u32 matrix_source, u32 target, u32 point, u32 a3, u32 a4, bool homogeneous_one) {
    const u32 plain = a3 & 0xFFu;
    const u32 flag = a4 & 0xFFu;
    GT_FRAME(0x10u);
    const u32 matrix = func_08B56FAC(game, address_of(render_state->matrices), matrix_source, flag != 0u ? 1u : 0u);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, matrix + 16u * column);
    vfpu::load_scalar(game.rt, game.ctx, 0x00u, point);
    vfpu::load_scalar(game.rt, game.ctx, 0x20u, point + 4u);
    vfpu::load_scalar(game.rt, game.ctx, 0x40u, point + 8u);
    vfpu::vector_init(game.ctx, 0x60u, 1u, homogeneous_one);
    vfpu::transform(game.ctx, 1u, 0x04u, 0u, 4u, 4u);
    if (plain == 0u) vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, target + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, target);
}

} // namespace

GT_FUNCTION(0x08B5A558u, func_08B5A558, Void, (Game &game, u32 matrix_source, u32 target, u32 point, u32 a3, u32 a4)) {
    transform_point(game, matrix_source, target, point, a3, a4, true);
}

GT_FUNCTION(0x08B5A5E0u, func_08B5A5E0, Void, (Game &game, u32 matrix_source, u32 target, u32 point, u32 a3, u32 a4)) {
    transform_point(game, matrix_source, target, point, a3, a4, false);
}

} // namespace gt::game
