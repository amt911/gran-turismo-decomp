// Functions that share the helpers of this file.
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The quaternion (at out: x, y, z, w) of three Euler angles, from the sine and cosine of each half angle. The two entry points differ
// only in the signs of the y and w sums. Returns what the last sine/cosine call leaves in v0.
template <bool MinusY, bool MinusW>
u32 euler_quaternion(Game &game, u32 out, float angle_x, float angle_y, float angle_z) {
    const float half = float_of(0x3F000000u);
    const float half_x = psp_mul(angle_x, half);
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    compute_sine_cosine(game, address_of(local_0), &local_4, half_x);
    compute_sine_cosine(game, address_of(local_8), &local_C, psp_mul(angle_y, half));
    const u32 left = compute_sine_cosine(game, address_of(local_10), &local_14, psp_mul(angle_z, half));
    const float sin_y = local_8;
    const float sin_x = local_0;
    const float cos_y = local_C;
    const float cos_x = local_4;
    const float cos_z = local_14;
    const float sin_x_cos_y = psp_mul(sin_x, cos_y);
    const float cos_y_cos_x = psp_mul(cos_y, cos_x);
    const float sin_x_sin_y = psp_mul(sin_x, sin_y);
    const float cos_x_sin_y = psp_mul(cos_x, sin_y);
    const float sin_z = local_10;
    const float w_first = psp_mul(cos_z, cos_y_cos_x);
    const float y_first = psp_mul(cos_z, cos_x_sin_y);
    const float y_second = psp_mul(sin_x_cos_y, sin_z);
    const float w_second = psp_mul(sin_z, sin_x_sin_y);
    const float x_first = psp_mul(sin_x_cos_y, cos_z);
    const float x_second = psp_mul(cos_x_sin_y, sin_z);
    const float z_second = psp_mul(cos_z, sin_x_sin_y);
    const float z_first = psp_mul(sin_z, cos_y_cos_x);
    const float y = MinusY ? y_first - y_second : y_first + y_second;
    const float x = x_first + x_second;
    const float w = MinusW ? w_first - w_second : w_first + w_second;
    const float z = z_first - z_second;
    put_float(game, out + 4u, y);
    put_float(game, out + 0xCu, w);
    put_float(game, out, x);
    put_float(game, out + 8u, z);
    return left;
}

} // namespace

// Euler angles to quaternion at out (y sum added, w sum subtracted). Only the bits of a NaN may differ from the original.
GT_FUNCTION(0x08B4C804u, quaternion_from_euler_add_y, Word, (Game &game, u32 out, float angle_x, float angle_y, float angle_z)) {
    return euler_quaternion<false, true>(game, out, angle_x, angle_y, angle_z);
}

// Euler angles to quaternion at out (y sum subtracted, w sum added). Only the bits of a NaN may differ from the original.
GT_FUNCTION(0x08B4CBDCu, quaternion_from_euler_add_w, Void, (Game &game, u32 out, float angle_x, float angle_y, float angle_z)) {
    euler_quaternion<true, false>(game, out, angle_x, angle_y, angle_z);
}

} // namespace gt::game
