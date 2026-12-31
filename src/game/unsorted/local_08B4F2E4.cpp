// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The common start of the three rotations: loads the matrix, and computes the series for the angle with the given coefficients.
void rotation_start(Game &game, u32 matrix, float angle, u32 coefficients) {
    vfpu::constant(game.ctx, 0x00u, 1u, 8u);
    vfpu::load_half(game.ctx, 0x44u, 0x3800u);
    vfpu::constant(game.ctx, 0x20u, 1u, 9u);
    vfpu::move_to(game.ctx, bits_of(angle), 0x24u);
    vfpu::constant(game.ctx, 0x40u, 1u, 6u);
    vfpu::constant(game.ctx, 0x60u, 1u, 15u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 0x04u, 0x24u, 0x00u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x40u, 0x40u, 0x44u, 1u);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 8u + column, matrix + 0x10u * column);
    vfpu::load_quad(game.rt, game.ctx, 0x01u, coefficients);
    vfpu::unary(game.ctx, 1u, 0x04u, 0x04u, 2u);
    vfpu::scale(game.ctx, 0x44u, 0x04u, 0x40u, 2u);
    vfpu::float_to_int(game.ctx, 17u, 0x44u, 0x44u, 0u, 2u);
    vfpu::int_to_float(game.ctx, 0x44u, 0x44u, 0u, 2u);
    vfpu::scale(game.ctx, 0x44u, 0x44u, 0x60u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE5u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 0x04u, 0x04u, 0x00u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 0x04u, 0x04u, 0x44u, 2u);
    vfpu::unary(game.ctx, 1u, 0x04u, 0x04u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 0x04u, 0x04u, 0x00u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x00u, 0x04u, 0x04u, 2u);
    vfpu::scale(game.ctx, 0x44u, 0x00u, 0x61u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x40u, 0x00u, 0x04u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 0x44u, 0x44u, 0x41u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x44u, 0x44u, 0x00u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE5u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 0x44u, 0x44u, 0x01u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x44u, 0x44u, 0x00u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 0x44u, 0x44u, 0x01u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x44u, 0x44u, 0x40u, 2u);
}
// The common end: multiplies the matrix by the rotation and stores the four rows back.
void rotation_end(Game &game, u32 matrix) {
    vfpu::unit(game.ctx, 0x03u, 4u);
    vfpu::matrix_multiply(game.ctx, 4u, 0x28u, 0u, 4u);
    vfpu::store_quad(game.rt, game.ctx, 7u, matrix + 0x30u);
    vfpu::store_quad(game.rt, game.ctx, 4u, matrix);
    vfpu::store_quad(game.rt, game.ctx, 5u, matrix + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 6u, matrix + 0x20u);
}

} // namespace

// Rotates the matrix by the angle about the first axis. Returns the upper half of the coefficients address left in v0.
// Differs from the original only in the bits of a NaN, as the previous C did.
GT_FUNCTION(0x08B4F2E4u, rotate_about_x, Word, (Game &game, u32 matrix, float angle)) {
    rotation_start(game, matrix, angle, data_rotate_about_x_constants);
    vfpu::unit(game.ctx, 0x00u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 0x04u, 0x44u, 0x04u, 2u);
    vfpu::prefix(game.ctx, 0u, 0x09004u);
    vfpu::unary(game.ctx, 0u, 0x01u, 0x04u, 4u);
    vfpu::prefix(game.ctx, 0u, 0x29010u);
    vfpu::unary(game.ctx, 0u, 0x02u, 0x04u, 4u);
    rotation_end(game, matrix);
    return 0x08CB0000u;
}

// Rotates the matrix by the angle about the second axis.
// Differs from the original only in the bits of a NaN, as the previous C did.
GT_FUNCTION(0x08B4F3B0u, rotate_about_y, Void, (Game &game, u32 matrix, float angle)) {
    rotation_start(game, matrix, angle, data_rotate_about_y_constants);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 0x04u, 0x44u, 0x04u, 2u);
    vfpu::prefix(game.ctx, 0u, 0x4A001u);
    vfpu::unary(game.ctx, 0u, 0x00u, 0x04u, 4u);
    vfpu::unit(game.ctx, 0x01u, 4u);
    vfpu::prefix(game.ctx, 0u, 0x0A010u);
    vfpu::unary(game.ctx, 0u, 0x02u, 0x04u, 4u);
    rotation_end(game, matrix);
}

// Rotates the matrix by the angle about the third axis. Returns the upper half of the coefficients address left in v0.
// Differs from the original only in the bits of a NaN, as the previous C did.
GT_FUNCTION(0x08B4F47Cu, rotate_about_z, Word, (Game &game, u32 matrix, float angle)) {
    rotation_start(game, matrix, angle, data_rotate_about_z_constants);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 0x04u, 0x44u, 0x04u, 2u);
    vfpu::prefix(game.ctx, 0u, 0x0C001u);
    vfpu::unary(game.ctx, 0u, 0x00u, 0x04u, 4u);
    vfpu::prefix(game.ctx, 0u, 0x1C004u);
    vfpu::unary(game.ctx, 0u, 0x01u, 0x04u, 4u);
    vfpu::unit(game.ctx, 0x02u, 4u);
    rotation_end(game, matrix);
    return 0x08CB0000u;
}

} // namespace gt::game
