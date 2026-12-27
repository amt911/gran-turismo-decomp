// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

// The state block of the graphics library (a table of matrix pointers at +0xD00, the stack index at +0xD10, dirty words at +0xD18 /
// +0xD1C merged with the words at +0xD20 / +0xD24): multiplies the current matrix by a rotation about one axis through the angle f12
// (degrees; the angle is reduced modulo 4 turns of 0.25 with vf2iz, then vrot builds sine and cosine into two columns of the identity)
// and marks the block dirty. v0 is the constant 0x3C360B61 (the angle scale, left by the original).
u32 rotate_current_matrix(Game &game, u32 block, float f0, u32 identity_column, u32 first_column, u32 first_pattern, u32 second_column, u32 second_pattern) {
    const u32 angle = std::bit_cast<u32>(f0);
    const u32 matrix = word(game, block + (word(game, block + 0xD10u) << 2) + 0xD00u);
    const u32 pending = word(game, block + 0xD18u) | word(game, block + 0xD20u);
    vfpu::move_to(game.ctx, angle, 0x08u);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 3u, column, matrix + 16u * column);
    vfpu::unit(game.ctx, identity_column, 4u);
    put(game, block + 0xD18u, pending);
    vfpu::unit(game.ctx, 3u, 4u);
    vfpu::move_to(game.ctx, 0x3C360B61u, 0x28u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x48u, 0x08u, 0x28u, 1u);
    vfpu::load_half(game.ctx, 0x08u, 0x3400u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x28u, 0x48u, 0x08u, 1u);
    vfpu::float_to_int(game.ctx, 17u, 0x28u, 0x28u, 0u, 1u);
    vfpu::int_to_float(game.ctx, 0x28u, 0x28u, 0u, 1u);
    vfpu::load_half(game.ctx, 0x08u, 0x4400u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x28u, 0x28u, 0x08u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 0x48u, 0x48u, 0x28u, 1u);
    vfpu::rotation(game.ctx, first_column, 0x48u, 4u, first_pattern);
    vfpu::rotation(game.ctx, second_column, 0x48u, 4u, second_pattern);
    vfpu::matrix_multiply(game.ctx, 4u, 0x2Cu, 0u, 4u);
    put(game, block + 0xD1Cu, word(game, block + 0xD1Cu) | word(game, block + 0xD24u));
    for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 4u + column, matrix + 16u * column);
    return 0x3C360B61u;   // the constant the original leaves in v0
}

} // namespace

// 0x08B5608C rotates in the plane of the columns 1 and 2 ([0, C, S] and [0, -S, C]); the same routine with columns 0 and 1 is 0x08B55F14,
// which no synthetic case reached and is left recompiled.
GT_FUNCTION(0x08B5608Cu, func_08B5608C, Word, (Game &game, Ptr<Object_08B5608C> block, float f0)) {
    return rotate_current_matrix(game, block, f0, 0u, 1u, 9u, 2u, 22u);
}

} // namespace gt::game
