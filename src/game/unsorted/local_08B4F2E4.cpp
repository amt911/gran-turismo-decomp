// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/vector_math.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The sine and the cosine, with the numbers of the series that each of the three has.
math::SineCosine turn(Game &game, float angle, u32 numbers) {
    const math::Vector series = math::load_vector(game, numbers);
    return {math::sine(angle, series), math::cosine(angle, series)};
}

} // namespace

// Rotates the matrix by the angle about the first axis. Returns the upper half of the coefficients address left in v0.
// Differs from the original only in the bits of a NaN, as the previous C did.
GT_FUNCTION(0x08B4F2E4u, rotate_about_x, Word, (Game &game, u32 matrix, float angle)) {
    math::store(game, matrix, math::load_matrix(game, matrix) * math::rotation_about_x(turn(game, angle, data_rotate_about_x_constants)));
    return 0x08CB0000u;
}

// Rotates the matrix by the angle about the second axis.
// Differs from the original only in the bits of a NaN, as the previous C did.
GT_FUNCTION(0x08B4F3B0u, rotate_about_y, Void, (Game &game, u32 matrix, float angle)) {
    math::store(game, matrix, math::load_matrix(game, matrix) * math::rotation_about_y(turn(game, angle, data_rotate_about_y_constants)));
}

// Rotates the matrix by the angle about the third axis. Returns the upper half of the coefficients address left in v0.
// Differs from the original only in the bits of a NaN, as the previous C did.
GT_FUNCTION(0x08B4F47Cu, rotate_about_z, Word, (Game &game, u32 matrix, float angle)) {
    math::store(game, matrix, math::load_matrix(game, matrix) * math::rotation_about_z(turn(game, angle, data_rotate_about_z_constants)));
    return 0x08CB0000u;
}

} // namespace gt::game
