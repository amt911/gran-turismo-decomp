// Functions from 08B4C000 on, in address order.
#include "gt/globals/08CB6.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// Rotates a quaternion about one axis by the given angle.
GT_FUNCTION(0x08B4C068u, rotate_about_z_2, Void, (Game &game, Ptr<Vector4> quaternion, float angle)) {
    const float half = hot::psp_mul(angle, 0.5f);
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    compute_sine_cosine(game, address_of(local_0), &local_4, half);
    const float s = local_0;
    const float c = local_4;
    const float x = quaternion->x;
    const float y = quaternion->y;
    const float z = quaternion->z;
    const float w = quaternion->w;
    const float new_y = hot::psp_mul(c, y) + hot::psp_mul(x, s);
    const float new_w = hot::psp_mul(c, w) - hot::psp_mul(s, z);
    const float new_x = hot::psp_mul(x, c) - hot::psp_mul(y, s);
    const float new_z = hot::psp_mul(s, w) + hot::psp_mul(c, z);
    quaternion->y = new_y;
    quaternion->w = new_w;
    quaternion->x = new_x;
    quaternion->z = new_z;
}

// compute_sine_cosine gives the sine and cosine of half of each angle, kept in the frame; `out` is made of their products.
GT_FUNCTION(0x08B4C0F8u, set_from_angles_yx, Void, (Game &game, Ptr<Vector4> out, float first_angle, float second_angle)) {
    const float first_half = hot::psp_mul(first_angle, 0.5f);
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    compute_sine_cosine(game, address_of(local_0), &local_4, first_half);
    const float second_half = hot::psp_mul(second_angle, 0.5f);
    compute_sine_cosine(game, address_of(local_8), &local_C, second_half);
    const float first_sin = local_0, first_cos = local_4;
    const float second_sin = local_8, second_cos = local_C;
    const float z = -hot::psp_mul(first_sin, second_sin);
    const float x = hot::psp_mul(first_sin, second_cos);
    const float w = hot::psp_mul(second_cos, first_cos);
    const float y = hot::psp_mul(first_cos, second_sin);
    out->x = x;
    out->w = w;
    out->y = y;
    out->z = z;
}

GT_FUNCTION(0x08B4C188u, rotate_by_angles_yx, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    set_from_angles_yx(game, &local, f0, f1);
    func_08B4B858(game, self, &local);
}

GT_FUNCTION(0x08B4C1BCu, set_from_angles_yx_2, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    set_from_angles_yx(game, &local, f0, f1);
    func_08B4B864(game, self, &local);
}

GT_FUNCTION(0x08B4C27Cu, rotate_by_angles_xy, Void, (Game &game, Ptr<Vector4> self, float angle_a, float angle_b)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    set_from_angles_xy(game, &local, angle_a, angle_b);
    func_08B4B858(game, self, &local);
}

GT_FUNCTION(0x08B4C2B0u, set_from_angles_xy_2, Void, (Game &game, Ptr<Vector4> self, float angle_a, float angle_b)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    set_from_angles_xy(game, &local, angle_a, angle_b);
    func_08B4B864(game, self, &local);
}

GT_FUNCTION(0x08B4C374u, set_from_half_angle_products, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    store_half_angle_products(game, address_of(local), f0, f1);
    func_08B4B858(game, self, &local);
}

GT_FUNCTION(0x08B4C3A8u, multiply_by_angle_pair, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    store_half_angle_products(game, address_of(local), f0, f1);
    func_08B4B864(game, self, &local);
}

GT_FUNCTION(0x08B4C468u, rotate_by_angles_yz, Void, (Game &game, Ptr<Vector4> self, float angle_a, float angle_b)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    set_from_angles_yz(game, &local, angle_a, angle_b);
    func_08B4B858(game, self, &local);
}

GT_FUNCTION(0x08B4C49Cu, set_from_angles_yz_2, Void, (Game &game, Ptr<Vector4> self, float angle_a, float angle_b)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    set_from_angles_yz(game, &local, angle_a, angle_b);
    func_08B4B864(game, self, &local);
}

GT_FUNCTION(0x08B4C560u, set_from_swapped_half_angle_products, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    store_half_angle_products_swapped(game, address_of(local), f0, f1);
    func_08B4B858(game, self, &local);
}

GT_FUNCTION(0x08B4C594u, multiply_by_swapped_angle_pair, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    store_half_angle_products_swapped(game, address_of(local), f0, f1);
    func_08B4B864(game, self, &local);
}

GT_FUNCTION(0x08B4C654u, rotate_by_angles_zx, Void, (Game &game, Ptr<Vector4> self, float angle_a, float angle_b)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    set_from_angles_zx(game, &local, angle_a, angle_b);
    func_08B4B858(game, self, &local);
}

GT_FUNCTION(0x08B4C688u, set_from_angles_zx_2, Void, (Game &game, Ptr<Vector4> self, float angle_a, float angle_b)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    set_from_angles_zx(game, &local, angle_a, angle_b);
    func_08B4B864(game, self, &local);
}

GT_FUNCTION(0x08B4C79Cu, rotate_by_euler_zyx, Void, (Game &game, Ptr<Vector4> self, float first, float second, float third)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    set_from_euler_zyx(game, &local, first, second, third);
    func_08B4B858(game, self, &local);
}

GT_FUNCTION(0x08B4C7D0u, set_from_euler_zyx_2, Void, (Game &game, Ptr<Vector4> self, float first, float second, float third)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    set_from_euler_zyx(game, &local, first, second, third);
    func_08B4B864(game, self, &local);
}

GT_FUNCTION(0x08B4C8E4u, set_from_euler_add_y, Void, (Game &game, Ptr<Vector4> self, float angle_x, float angle_y, float angle_z)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, from_angles, 0u);
    quaternion_from_euler_add_y(game, address_of(from_angles), angle_x, angle_y, angle_z);
    func_08B4B858(game, self, &from_angles);
}

GT_FUNCTION(0x08B4C918u, multiply_by_euler_add_y, Void, (Game &game, Ptr<Vector4> self, float angle_x, float angle_y, float angle_z)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, from_angles, 0u);
    quaternion_from_euler_add_y(game, address_of(from_angles), angle_x, angle_y, angle_z);
    func_08B4B864(game, self, &from_angles);
}

GT_FUNCTION(0x08B4CA2Cu, set_from_composed_three_angles, Void, (Game &game, Ptr<Vector4> self, float angle_x, float angle_y, float angle_z)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, from_angles, 0u);
    compose_three_angles(game, &from_angles, angle_x, angle_y, angle_z);
    func_08B4B858(game, self, &from_angles);
}

GT_FUNCTION(0x08B4CA60u, multiply_by_three_angles, Void, (Game &game, Ptr<Vector4> self, float angle_x, float angle_y, float angle_z)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, from_angles, 0u);
    compose_three_angles(game, &from_angles, angle_x, angle_y, angle_z);
    func_08B4B864(game, self, &from_angles);
}

GT_FUNCTION(0x08B4CB74u, set_from_composed_angles_ttff, Void, (Game &game, Ptr<Vector4> self, float angle_x, float angle_y, float angle_z)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, from_angles, 0u);
    compose_three_angles_ttff(game, &from_angles, angle_x, angle_y, angle_z);
    func_08B4B858(game, self, &from_angles);
}

GT_FUNCTION(0x08B4CBA8u, multiply_by_three_angles_ttff, Void, (Game &game, Ptr<Vector4> self, float angle_x, float angle_y, float angle_z)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, from_angles, 0u);
    compose_three_angles_ttff(game, &from_angles, angle_x, angle_y, angle_z);
    func_08B4B864(game, self, &from_angles);
}

GT_FUNCTION(0x08B4CCBCu, set_from_euler_add_w, Void, (Game &game, Ptr<Vector4> self, float angle_x, float angle_y, float angle_z)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, from_angles, 0u);
    quaternion_from_euler_add_w(game, address_of(from_angles), angle_x, angle_y, angle_z);
    func_08B4B858(game, self, &from_angles);
}

GT_FUNCTION(0x08B4CCF0u, multiply_by_euler_add_w, Void, (Game &game, Ptr<Vector4> self, float angle_x, float angle_y, float angle_z)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, from_angles, 0u);
    quaternion_from_euler_add_w(game, address_of(from_angles), angle_x, angle_y, angle_z);
    func_08B4B864(game, self, &from_angles);
}

GT_FUNCTION(0x08B4CE04u, rotate_vector_by_composed_angles, Void, (Game &game, Ptr<Vector4> self, float angle_x, float angle_y, float angle_z)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, from_angles, 0u);
    compose_three_angles_tftf(game, &from_angles, angle_x, angle_y, angle_z);
    func_08B4B858(game, self, &from_angles);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B4CE38 (a0 = quaternion, f12 / f13 / f14 = three angles): 0x08B4CD24 builds a quaternion in the frame from the
// angles and 0x08B4B864 multiplies a0 by it in place; v0 is that call's answer.
GT_FUNCTION(0x08B4CE38u, multiply_by_three_angles_tftf, Void, (Game &game, Ptr<Vector4> self, float first, float second, float third)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local_0, 0u);
    compose_three_angles_tftf(game, &local_0, first, second, third);
    func_08B4B864(game, self, &local_0);
}

// Whether two nine-float records are equal.
GT_FUNCTION(0x08B4CE6Cu, is_matrix3_equal, Word, (Game &game, Ptr<Object_08B4CE6C> left, Ptr<Object_08B4CE6C_1> right)) {
    const bool equal = left->f0 == right->matrix_element_0 &&
                       left->matrix_element_3 == right->matrix_element_3 &&
                       left->matrix_element_6 == right->f18 &&
                       left->f4 == right->matrix_element_1 &&
                       left->matrix_element_4 == right->matrix_element_4 &&
                       left->matrix_element_7 == right->matrix_element_7 &&
                       left->matrix_element_2 == right->matrix_element_2 &&
                       left->matrix_element_5 == right->matrix_element_5 &&
                       left->matrix_element_8 == right->matrix_element_8;
    return equal ? 1u : 0u;
}

// Copies four words, if there is a source.
GT_FUNCTION(0x08B4CF50u, copy_xyzw_quad_from_source, Void, (Game &game, Ptr<Object_08B4CF50> target, Ptr<Object_08B4CF50_1> source)) {
    if (source == 0u) return;
    const u32 x = source->x_component;
    const u32 z = source->z_component;
    const u32 y = source->f4;
    const u32 w = source->w_component;
    target->x_component = x;
    target->fC = w;
    target->z_component = z;
    target->y_component = y;
}

// Copies a 3x3 matrix (a1 may be null).
GT_FUNCTION(0x08B4CF80u, copy_matrix3, Void, (Game &game, Ptr<Object_08B4CF80> out, Ptr<Object_08B4CF80_1> in)) {
    if (in == 0u) return;
    const u32 m0 = in->matrix_element_0;
    const u32 m3 = in->matrix_element_3;
    const u32 m6 = in->matrix_element_6;
    const u32 m1 = in->f4;
    const u32 m4 = in->f10;
    const u32 m7 = in->matrix_element_7;
    const u32 m2 = in->matrix_element_2;
    const u32 m5 = in->matrix_element_5;
    const u32 m8 = in->matrix_element_8;
    out->matrix_element_0 = m0;
    out->matrix_element_8 = m8;
    out->matrix_element_3 = m3;
    out->matrix_element_6 = m6;
    out->matrix_element_1 = m1;
    out->matrix_element_4 = m4;
    out->f1C = m7;
    out->f8 = m2;
    out->matrix_element_5 = m5;
}

// 0x08B4CFD8 (a0 = the destination 2x2, a1 = the left matrix, a2 = the right matrix; each as +0, +4, +8, +0xC):
// dst = left * right, row by row, the inputs re-read for every element (they may alias the destination); f0 = dst +0xC.
GT_FUNCTION(0x08B4CFD8u, multiply_matrix2, Void, (Game &game, Ptr<Vector4> destination, Ptr<Vector4> left, Ptr<Vector4> right)) {
    destination->x = left->x * right->x + left->z * right->y;
    destination->z = left->x * right->z + left->z * right->w;
    destination->y = left->y * right->x + left->w * right->y;
    const float bottom_right = left->y * right->z + left->w * right->w;
    destination->w = bottom_right;
}

// Copy four floats from source into dest, swapping the middle two (dest+4 = source+8, dest+8 = source+4).
GT_FUNCTION(0x08B4D05Cu, copy_matrix2_transposed, Void, (Game &game, Ptr<Object_08B4D05C> dest, Ptr<Vector4> source)) {
    dest->x = bits_of(source->x);
    dest->y = bits_of(source->y);
    dest->z = bits_of(source->z);
    const float w = source->w;
    dest->w = bits_of(w);
}

// func_08B4D0C8(v): swaps the floats at v + 4 and v + 8 (f0 / f1 keep the two loaded values).
GT_FUNCTION(0x08B4D0C8u, func_08B4D0C8, Void, (Game &game, Ptr<Object_08B4D0C8> v)) {
    const float upper_value = v->f8;
    const float lower_value = v->lower_value;
    v->lower_value = upper_value;
    v->f8 = lower_value;
}

// Adds two elements of a float array into another pair (stride 4).
GT_FUNCTION(0x08B4D0DCu, add_matrix2_column, Void, (Game &game, Ptr<float> base, u32 index, u32 source_index)) {
    const Ptr<float> to = address_of(base[index]);
    const float addend = base[source_index];
    const float value = *to;
    const Ptr<float> second = address_of(base[index + 0x2u]);
    *to = value + addend;
    const float other = base[source_index + 2u];
    *second += other;
}

// Adds one 2D point of an array to another.
GT_FUNCTION(0x08B4D11Cu, add_matrix2_row, Void, (Game &game, Ptr<Object_08B4D11C> base, u32 index, u32 source_index)) {
    const Ptr<Object_08B4D11C> to = base + index * 8u;
    const Ptr<Object_08B4D11C> from = base + source_index * 8u;
    const float addend = from->addend;
    const float value = to->addend;
    const Ptr<float> second = address_of(base[index].f4);
    to->addend = value + addend;
    const float other = from->f4;
    *second += other;
}

// Scales elements index and index + 2.
GT_FUNCTION(0x08B4D15Cu, scale_matrix2_column, Void, (Game &game, Ptr<float> elements, u32 index, float scale)) {
    const float value = elements[index];
    const Ptr<float> second = address_of(elements[index + 2u]);
    elements[index] = hot::psp_mul(value, scale);
    *second = hot::psp_mul(scale, *second);
}

// Scales both floats of one pair.
GT_FUNCTION(0x08B4D18Cu, scale_matrix2_row, Void, (Game &game, Ptr<Object_08B4D18C> pairs, u32 index, float scale)) {
    const Ptr<Object_08B4D18C> first = pairs + (index << 3);
    const float value = first->f0;
    const Ptr<float> second = address_of(first->f4);
    first->f0 = hot::psp_mul(value, scale);
    *second = hot::psp_mul(scale, *second);
}

// Adds one 2D point of an array, scaled, to another.
GT_FUNCTION(0x08B4D204u, add_scaled_matrix2_row, Void, (Game &game, Ptr<Object_08B4D204> base, u32 index, u32 source_index, float scale)) {
    const Ptr<Object_08B4D204> from = base + source_index * 8u;
    const float first = from->f0;
    const Ptr<Object_08B4D204> to = base + index * 8u;
    const float addend = hot::psp_mul(first, scale);
    const float value = to->f0;
    const Ptr<float> second = address_of(base[index].f4);
    to->f0 = value + addend;
    const float next = from->f4;
    const float held = *second;
    *second = held + hot::psp_mul(scale, next);
}

// dst = B * A for two 3x3 float matrices (row-major): dst[3r+c] = B[3r]*A[c] + B[3r+1]*A[3+c] + B[3r+2]*A[6+c], summed left to right.
// Entries are stored column by column, each read just before its store, so dst may overlap a or b. Only NaN bits may differ.
GT_FUNCTION(0x08B4D24Cu, multiply_matrix3, Void, (Game &game, Ptr<float> dst, Ptr<float> a, Ptr<float> b)) {
    for (u32 column = 0u; column < 3u; ++column) {
        for (u32 row = 0u; row < 3u; ++row) {
            const float first = psp_mul(a[column], b[3u * row]);
            const float second = psp_mul(a[3u + column], b[3u * row + 1u]);
            const float third = psp_mul(a[6u + column], b[3u * row + 2u]);
            dst[3u * row + column] = (first + second) + third;
        }
    }
}

// Transposes the 3x3 part of a matrix with 4-word rows.
GT_FUNCTION(0x08B4D400u, transpose_matrix3_in_place, Void, (Game &game, Ptr<Object_08B4D400> self)) {
    const u32 at_0c = self->matrix_element_3;
    const u32 at_18 = self->matrix_element_6;
    const u32 at_1c = self->matrix_element_7;
    const u32 at_04 = self->f4;
    const u32 at_08 = self->matrix_element_2;
    const u32 at_14 = self->f14;
    self->matrix_element_3 = at_04;
    self->f14 = at_1c;
    self->matrix_element_6 = at_08;
    self->f4 = at_0c;
    self->matrix_element_7 = at_14;
    self->matrix_element_2 = at_18;
}

GT_FUNCTION(0x08B4D434u, copy_matrix3_transposed, Void, (Game &game, u32 destination, u32 source)) {
    for (unsigned column = 0u; column < 3u; ++column) {
        for (unsigned row = 0u; row < 3u; ++row) {
            const float value = float_at(game, source + column * 0xCu + row * 4u);
            put_float(game, destination + row * 0xCu + column * 4u, value);
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------------------
// 0x08B4D480 (a0 = destination matrix, a1 = source matrix): 0x08B4D434 copies the source's nine floats into the frame
// in row-major order, then the frame is copied to a0 in the same order.
GT_FUNCTION(0x08B4D480u, get_transposed_matrix3, Void, (Game &game, Ptr<float> dest, u32 source)) {
    GT_FRAME(0x40u);
    copy_matrix3_transposed(game, frame.at(0u), source);
    for (unsigned i = 0; i < 9u; ++i) dest[i] = float_at(game, frame.at(4u * i));
}

// Adds the elements vb[0], vb[3], vb[6] to va[0], va[3], va[6].
GT_FUNCTION(0x08B4D4F0u, add_matrix3_column, Void, (Game &game, Ptr<float> base, u32 index, u32 source_index)) {
    const Ptr<float> first = address_of(base[index]);
    const Ptr<float> second = address_of(base[index + 3u]);
    const Ptr<float> third = address_of(base[index + 6u]);
    const float addend = base[source_index];
    *first += addend;
    const float addend2 = base[source_index + 3u];
    *second += addend2;
    const float addend3 = base[source_index + 6u];
    *third += addend3;
}

// Adds one row of a three-wide matrix to another.
GT_FUNCTION(0x08B4D54Cu, add_matrix3_row, Void, (Game &game, Ptr<float> matrices, u32 destination_row, u32 source_row)) {
    const u32 destination = destination_row * 3u;
    const Ptr<float> first = address_of(matrices[destination]);
    const float x = matrices[source_row * 3u];
    *first += x;
    const Ptr<float> second = address_of(matrices[destination + 0x1u]);
    const float y = matrices[(source_row * 3u) + 1u];
    *second += y;
    const Ptr<float> third = address_of(matrices[destination + 0x2u]);
    const float z = matrices[(source_row * 3u) + 2u];
    *third += z;
}

// Scales three floats of a column (stride 3 words) by f12.
GT_FUNCTION(0x08B4D5B8u, scale_matrix3_column, Void, (Game &game, Ptr<float> base, u32 index, float scale)) {
    const Ptr<float> first = address_of(base[index]);
    const Ptr<float> second = address_of(base[index + 3u]);
    const Ptr<float> third = address_of(base[index + 6u]);
    *first = hot::psp_mul(*first, scale);
    *second = hot::psp_mul(scale, *second);
    *third = hot::psp_mul(scale, *third);
}

// Scales the three floats of vector `index` by f12.
GT_FUNCTION(0x08B4D600u, scale_matrix3_row, Void, (Game &game, Ptr<float> base, u32 vector_index, float scale)) {
    const u32 element = vector_index * 3u;
    const Ptr<float> x = address_of(base[element]);
    const Ptr<float> y = address_of(base[element + 1u]);
    const Ptr<float> z = address_of(base[element + 2u]);
    *x = hot::psp_mul(*x, scale);
    *y = hot::psp_mul(scale, *y);
    *z = hot::psp_mul(scale, *z);
}

// adds `factor` times the elements `from`, `from` + 3 and `from` + 6 of the array to the elements `to`, `to` + 3 and `to` + 6
GT_FUNCTION(0x08B4D650u, add_scaled_matrix3_column, Void, (Game &game, Ptr<float> base, u32 to, u32 from, float factor)) {
    const Ptr<float> first = address_of(base[to]);
    const Ptr<float> second = address_of(base[to + 3u]);
    const Ptr<float> third = address_of(base[to + 6u]);
    const float first_add = base[from] * factor;
    *first = *first + first_add;
    const float second_source = base[from + 3u];
    *second = *second + factor * second_source;
    const float third_source = base[from + 6u];
    const float third_value = *third;
    *third = third_value + factor * third_source;
}

// Adds a scaled row of a three-wide matrix to another.
GT_FUNCTION(0x08B4D6B8u, add_scaled_matrix3_row, Void, (Game &game, Ptr<float> matrices, u32 destination_row, u32 source_row, float scale)) {
    const u32 destination = destination_row * 3u;
    const Ptr<float> first = address_of(matrices[destination]);
    const float x = hot::psp_mul(matrices[source_row * 3u], scale);
    *first += x;
    const Ptr<float> second = address_of(matrices[destination + 0x1u]);
    const float y = matrices[(source_row * 3u) + 1u];
    const float old_y = *second;
    *second = old_y + hot::psp_mul(scale, y);
    const Ptr<float> third = address_of(matrices[destination + 0x2u]);
    const float z = matrices[(source_row * 3u) + 2u];
    const float old_z = *third;
    *third = old_z + hot::psp_mul(scale, z);
}

// out = a1 * a2: three columns of the product of two 4x4 float matrices (rows 0x10 apart in a1), and a1's last column copied.
GT_FUNCTION(0x08B4D730u, multiply_matrix4_keep_last_column, Void, (Game &game, u32 out, Ptr<float> left, Ptr<Vector3> right)) {
    for (u32 column = 0u; column < 3u; ++column) {
        for (u32 row = 0u; row < 4u; ++row) {
            const Ptr<Vector3> weights = right + column * 0x10u;
            const float first = hot::psp_mul(left[row], weights->x);
            const float second = hot::psp_mul(left[row + 4u], weights->y);
            const float third = hot::psp_mul(left[row + 8u], weights->z);
            put_float(game, out + column * 0x10u + row * 4u, (first + second) + third);
        }
    }
    for (u32 offset = 0x30u; offset <= 0x3Cu; offset += 4u) put(game, out + offset, word(game, left + offset));
}

// `out` = the transpose of the 3x3 of `a` times the 3x3 of `b`; the last row is copied from `a`. Every product is a psp_mul (it keeps the PSP's
// inf*0 NaN and no FMA contraction reorders it) and every sum goes left to right. Returns the raw word of the first value of that last row.
GT_FUNCTION(0x08B4D994u, multiply_rotation_keep_translation, Word, (Game &game, Ptr<Object_08B4D994> out, Ptr<Object_08B4D994_1> a, Ptr<Object_08B4D994_2> b)) {
    GT_FRAME(0x70u);
    const float ax0 = a->x0, ay0 = a->y0, az0 = a->f8, aw0 = a->w0;
    const float ax1 = a->x1, ay1 = a->y1, az1 = a->f18, aw1 = a->w1;
    const float ax2 = a->x2, ay2 = a->y2, az2 = a->z2, aw2 = a->w2;
    const float ax3 = a->x3, ay3 = a->f34, az3 = a->f38, aw3 = a->w3;
    const float bx0 = b->x0, by0 = b->y0, bz0 = b->z0;
    const float bx1 = b->x1, by1 = b->y1, bz1 = b->z1;
    const float bx2 = b->x2, by2 = b->y2, bz2 = b->z2;
    const float out_x0 = hot::psp_mul(ax0, bx0) + hot::psp_mul(ax1, by0) + hot::psp_mul(ax2, bz0);
    const float out_y0 = hot::psp_mul(ay0, bx0) + hot::psp_mul(ay1, by0) + hot::psp_mul(ay2, bz0);
    const float out_z0 = hot::psp_mul(az0, bx0) + hot::psp_mul(az1, by0) + hot::psp_mul(az2, bz0);
    const float out_w0 = hot::psp_mul(aw0, bx0) + hot::psp_mul(aw1, by0) + hot::psp_mul(aw2, bz0);
    const float out_x1 = hot::psp_mul(ax0, bx1) + hot::psp_mul(ax1, by1) + hot::psp_mul(ax2, bz1);
    const float out_y1 = hot::psp_mul(ay0, bx1) + hot::psp_mul(ay1, by1) + hot::psp_mul(ay2, bz1);
    const float out_z1 = hot::psp_mul(az0, bx1) + hot::psp_mul(az1, by1) + hot::psp_mul(az2, bz1);
    const float out_w1 = hot::psp_mul(aw0, bx1) + hot::psp_mul(aw1, by1) + hot::psp_mul(aw2, bz1);
    const float out_x2 = hot::psp_mul(ax0, bx2) + hot::psp_mul(ax1, by2) + hot::psp_mul(ax2, bz2);
    const float out_y2 = hot::psp_mul(ay0, bx2) + hot::psp_mul(ay1, by2) + hot::psp_mul(ay2, bz2);
    const float out_z2 = hot::psp_mul(az0, bx2) + hot::psp_mul(az1, by2) + hot::psp_mul(az2, bz2);
    const float out_w2 = hot::psp_mul(aw0, bx2) + hot::psp_mul(aw1, by2) + hot::psp_mul(aw2, bz2);
    out->x0 = out_x0;
    out->y0 = out_y0;
    out->z0 = out_z0;
    out->w0 = out_w0;
    out->x1 = out_x1;
    out->f14 = out_y1;
    out->z1 = out_z1;
    out->w1 = out_w1;
    out->x2 = out_x2;
    out->f24 = out_y2;
    out->f28 = out_z2;
    out->w2 = out_w2;
    out->x3 = ax3;
    out->f34 = ay3;
    out->z3 = az3;
    out->w3 = aw3;
    return std::bit_cast<u32>(ax3);
}

// 0x08B4DBC4 (a0 = the first matrix, also the destination, a1 = the second): composes the two 3 x 4 row-major
// matrices in place, out(i, j) = (a1(i,0) * a0(0,j) + a1(i,1) * a0(1,j)) + a1(i,2) * a0(2,j) for the rows i = 0..2
// and columns j = 0..3, each term in that order in single precision (a1's fourth column and a0's fourth row are
// never read). The twelve results are built on the frame and copied back four words at a time; f20-f30 and s0-s7
// are preserved.
GT_FUNCTION(0x08B4DBC4u, premultiply_matrix3x4_in_place, Void, (Game &game, Ptr<Object_08B4DBC4> self, u32 other)) {
    GT_FRAME(0x60u);
    // the operands as the original loads them: a0 row by row (3 rows of 4 floats) and a1 (3 rows of 3)
    float left[3][4];
    for (unsigned row = 0; row < 3u; ++row)
        for (unsigned column = 0; column < 4u; ++column) left[row][column] = float_at(game, self + 0x10u * row + 0x4u * column);
    float right[3][3];
    for (unsigned row = 0; row < 3u; ++row)
        for (unsigned column = 0; column < 3u; ++column) right[row][column] = float_at(game, other + 0x10u * row + 0x4u * column);
    for (unsigned row = 0; row < 3u; ++row) {
        for (unsigned column = 0; column < 4u; ++column) {
            const float sum = (hot::psp_mul(right[row][0], left[0][column]) + hot::psp_mul(right[row][1], left[1][column])) + hot::psp_mul(right[row][2], left[2][column]);
            put_float(game, frame.at(0x10u * row + 0x4u * column), sum);
        }
    }
    for (unsigned offset = 0; offset < 0x30u; offset += 0x10u) {
        for (unsigned index = 0; index < 4u; ++index) put(game, self + offset + 0x4u * index, word(game, frame.at(offset + 0x4u * index)));
    }
    // the copy loop's last loads stay in v0 / v1, and f0 keeps the last product
}

// Translates the matrix at a0 by the translation row of the matrix at a1, in matrix space.
GT_FUNCTION(0x08B4DDD4u, translate_in_local_space, Void, (Game &game, Ptr<Object_08B4DDD4> matrix, Ptr<Object_08B4DDD4_1> other)) {
    const float x = other->translation_x, y = other->translation_y, z = other->translation_z;
    float row[4];
    for (u32 column = 0; column < 4; ++column) {
        const u32 offset = column * 4u;
        const float along_x = hot::psp_mul(float_at(game, matrix + offset), x);
        const float along_y = hot::psp_mul(float_at(game, matrix + 0x10u + offset), y);
        const float along_z = hot::psp_mul(float_at(game, matrix + 0x20u + offset), z);
        row[column] = ((along_x + along_y) + along_z) + float_at(game, matrix + 0x30u + offset);
    }
    matrix->translation_0 = row[0];
    matrix->translation_3 = row[3];
    matrix->f34 = row[1];
    matrix->translation_2 = row[2];
}

// Sum of the four floats at +0, +0x14, +0x28, +0x3C, added in that order.
GT_FUNCTION(0x08B4DE94u, get_trace, Float, (Game &game, Ptr<Object_08B4DE94> self)) {
    const float a = self->f0;
    const float b = self->trace_b;
    const float c = self->trace_c;
    const float d = self->trace_d;
    return ((a + b) + c) + d;
}

// The sum of the sixteen elements of a 4x4 matrix, column by column.
GT_FUNCTION(0x08B4DEB4u, sum_matrix4_elements, Float, (Game &game, Ptr<float> matrix)) {
    float sum = *matrix;
    for (const u32 offset : {0x10u, 0x20u, 0x30u, 0x4u, 0x14u, 0x24u, 0x34u, 0x8u, 0x18u, 0x28u, 0x38u, 0xCu, 0x1Cu, 0x2Cu, 0x3Cu})
        sum = sum + float_at(game, matrix + offset);
    return sum;
}

// Sum of the squares of a 4x4 matrix, column by column.
GT_FUNCTION(0x08B4DF34u, sum_squared_matrix4_elements, Float, (Game &game, Ptr<float> matrix)) {
    const float first = *matrix;
    float sum = hot::psp_mul(first, first);
    for (const u32 offset : {0x10u, 0x20u, 0x30u, 0x4u, 0x14u, 0x24u, 0x34u, 0x8u, 0x18u, 0x28u, 0x38u, 0xCu, 0x1Cu, 0x2Cu, 0x3Cu}) {
        const float value = float_at(game, matrix + offset);
        sum += hot::psp_mul(value, value);
    }
    return sum;
}

// Inverts in place a 4x4 matrix made of a rotation and a translation: the 3x3 is transposed and the translation becomes
// minus its dot product with each of the old rows.
GT_FUNCTION(0x08B4DFF4u, invert_rigid_transform, Void, (Game &game, Ptr<Object_08B4DFF4> matrix)) {
    const float x0 = matrix->row0_x, y0 = matrix->row0_y, z0 = matrix->row0_z;
    const float x1 = matrix->f10, y1 = matrix->row1_y, z1 = matrix->f18;
    const float x2 = matrix->row2_x, y2 = matrix->row2_y, z2 = matrix->row2_z;
    const float tx = matrix->translation_x, ty = matrix->translation_y, tz = matrix->translation_z;
    const float new_tx = hot::psp_mul(-x0, tx) - hot::psp_mul(y0, ty) - hot::psp_mul(z0, tz);
    const float new_ty = hot::psp_mul(tx, -x1) - hot::psp_mul(ty, y1) - hot::psp_mul(tz, z1);
    const float new_tz = hot::psp_mul(tx, -x2) - hot::psp_mul(ty, y2) - hot::psp_mul(tz, z2);
    matrix->f10 = y0;
    matrix->row2_x = z0;
    matrix->translation_z = new_tz;
    matrix->translation_x = new_tx;
    matrix->row0_y = x1;
    matrix->row2_y = z1;
    matrix->translation_y = new_ty;
    matrix->row0_z = x2;
    matrix->f18 = y2;
}

// Adds one column of a 4x4 matrix to another.
GT_FUNCTION(0x08B4E094u, add_matrix4_column, Void, (Game &game, Ptr<float> matrix, u32 column, u32 index)) {
    const Ptr<float> first = address_of(matrix[column]);
    const float x = matrix[index];
    *first += x;
    const Ptr<float> second = address_of(matrix[column + 0x4u]);
    const float y = matrix[index + 4u];
    *second += y;
    const Ptr<float> third = address_of(matrix[column + 0x8u]);
    const float z = matrix[index + 8u];
    *third += z;
    const Ptr<float> fourth = address_of(matrix[column + 0xCu]);
    const float w = matrix[index + 12u];
    *fourth += w;
}

// Adds one row of a 4x4 matrix to another.
GT_FUNCTION(0x08B4E10Cu, add_matrix4_row, Void, (Game &game, Ptr<Object_08B4E10C> matrix, u32 row, u32 index)) {
    const Ptr<Vector4> source = address_of(matrix->rows[index]);
    const Ptr<Vector4> first = address_of(matrix->rows[row]);
    const float x = source->x;
    first->x += x;
    const u32 base = row << 2;
    const Ptr<float> second = ((base + 0x1u) << 2) + matrix;
    const float y = source->y;
    *second += y;
    const Ptr<float> third = ((base + 0x2u) << 2) + matrix;
    const float z = source->z;
    *third += z;
    const Ptr<float> fourth = ((base + 0x3u) << 2) + matrix;
    const float w = source->w;
    *fourth += w;
}

// Scales one column of a 4x4 matrix.
GT_FUNCTION(0x08B4E188u, scale_matrix4_column, Void, (Game &game, Ptr<float> matrix, u32 column, float scale)) {
    const Ptr<float> first = address_of(matrix[column]);
    *first = hot::psp_mul(*first, scale);
    const Ptr<float> second = address_of(matrix[column + 0x4u]);
    *second = hot::psp_mul(scale, *second);
    const Ptr<float> third = address_of(matrix[column + 0x8u]);
    *third = hot::psp_mul(scale, *third);
    const Ptr<float> fourth = address_of(matrix[column + 0xCu]);
    *fourth = hot::psp_mul(scale, *fourth);
}

// Scales one row of a 4x4 matrix.
GT_FUNCTION(0x08B4E1E8u, scale_matrix4_row, Void, (Game &game, Ptr<Object_08B4E1E8> matrix, u32 row, float scale)) {
    const Ptr<float> first = address_of(matrix->f0[row * 4u]);
    *first = hot::psp_mul(*first, scale);
    const u32 base = row << 2;
    const Ptr<float> second = address_of(matrix->f0[base + 0x1u]);
    *second = hot::psp_mul(scale, *second);
    const Ptr<float> third = address_of(matrix->f0[base + 0x2u]);
    *third = hot::psp_mul(scale, *third);
    const Ptr<float> fourth = address_of(matrix->f0[base + 0x3u]);
    *fourth = hot::psp_mul(scale, *fourth);
}

// Adds the source vector times the factor to the destination vector, element by element.
GT_FUNCTION(0x08B4E2D4u, add_scaled_matrix4_row, Void, (Game &game, Ptr<Vector4> base, u32 index, u32 source_index, float factor)) {
    const Ptr<Vector4> destination = (index << 4) + base;
    const Ptr<Vector4> source = (source_index << 4) + base;
    const float x = hot::psp_mul(source->x, factor);
    destination->x += x;
    const float y = hot::psp_mul(factor, source->y);
    destination->y += y;
    const float z = hot::psp_mul(factor, source->z);
    destination->z += z;
    const float w = source->w;
    const float last = destination->w;
    destination->w = last + hot::psp_mul(factor, w);
}

// The perspective projection matrix for a field of view, an aspect ratio and the near and far planes; its fourth column is 0, 0, -1, 0.
GT_FUNCTION(0x08B4E360u, build_perspective_matrix, Void, (Game &game, Ptr<Object_0886CBE8_1> out, float fov, float aspect, float near_z, float far_z)) {
    const float half_fov = hot::psp_mul(fov, 0.5f);
    GT_FRAME(0x20u);
    const float top = hot::psp_mul(compute_tangent(game, half_fov), near_z);
    const float bottom = -top;
    const float right = hot::psp_mul(top, aspect);
    const float left = hot::psp_mul(bottom, aspect);
    const float per_depth = 1.0f / (far_z - near_z);
    const float per_height = 1.0f / (top - bottom);
    const float per_width = 1.0f / (right - left);
    const float twice_near = near_z + near_z;
    const float depth_offset = hot::psp_mul(near_z, hot::psp_mul(far_z, -2.0f));
    out->m23 = -1.0f;
    out->rotation_w = 0.0f;
    out->row_1.up_x = 0.0f;
    out->rotation_vector.position[0u] = 0.0f;
    out->m01 = 0.0f;
    out->rotation_vector.position[1u] = 0.0f;
    out->m22 = hot::psp_mul(per_depth, -(near_z + far_z));
    out->rotation_vector.position[2u] = hot::psp_mul(per_depth, depth_offset);
    out->row_1.up_y = hot::psp_mul(per_height, twice_near);
    out->m00 = hot::psp_mul(per_width, twice_near);
    out->m20 = hot::psp_mul(per_width, left + right);
    out->m21 = hot::psp_mul(per_height, top + bottom);
    out->m02 = 0.0f;
    out->row_1.up_z = 0.0f;
    out->m03 = 0.0f;
    out->m13 = 0.0f;
}

// out = the 3x3 matrix of products of two vectors' components, stored by columns.
GT_FUNCTION(0x08B4E468u, compute_outer_product3, Void, (Game &game, u32 out, u32 a, u32 b)) {
    const auto product = [&](u32 to, u32 from_a, u32 from_b) {
        put_float(game, out + to, hot::psp_mul(float_at(game, a + from_a), float_at(game, b + from_b)));
    };
    product(0x0u, 0x0u, 0x0u);
    product(0xCu, 0x0u, 0x4u);
    product(0x18u, 0x0u, 0x8u);
    product(0x4u, 0x4u, 0x0u);
    product(0x10u, 0x4u, 0x4u);
    product(0x1Cu, 0x4u, 0x8u);
    product(0x8u, 0x8u, 0x0u);
    product(0x14u, 0x8u, 0x4u);
    product(0x20u, 0x8u, 0x8u);
}

// Rotates the matrix at a0 by the angle f15 around the axis (f12, f13, f14), sine and cosine from the polynomial at 0x08CB69C0.
GT_FUNCTION(0x08B4E4FCu, rotate_about_axis, Word, (Game &game, u32 matrix, float value, float direction_y, float direction_z, float rotation_angle)) {
    const u32 angle = std::bit_cast<u32>(rotation_angle);
    vfpu::constant(game.ctx, 0u, 1u, 8u);
    vfpu::load_half(game.ctx, 72u, 0x3800u);
    vfpu::constant(game.ctx, 32u, 1u, 9u);
    vfpu::move_to(game.ctx, angle, 40u);
    vfpu::constant(game.ctx, 64u, 1u, 6u);
    vfpu::constant(game.ctx, 96u, 1u, 15u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 8u, 40u, 0u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 64u, 64u, 72u, 1u);
    vfpu::load_quad(game.rt, game.ctx, 12u, matrix);
    vfpu::load_quad(game.rt, game.ctx, 13u, matrix + 0x10u);
    vfpu::load_quad(game.rt, game.ctx, 14u, matrix + 0x20u);
    vfpu::load_quad(game.rt, game.ctx, 15u, matrix + 0x30u);
    vfpu::load_quad(game.rt, game.ctx, 1u, data_rotate_about_axis_constants);
    vfpu::unary(game.ctx, 1u, 8u, 8u, 2u);
    const u32 axis_x = std::bit_cast<u32>(value);
    vfpu::scale(game.ctx, 72u, 8u, 64u, 2u);
    const u32 axis_y = std::bit_cast<u32>(direction_y);
    vfpu::float_to_int(game.ctx, 17u, 72u, 72u, 0u, 2u);
    const u32 axis_z = std::bit_cast<u32>(direction_z);
    vfpu::int_to_float(game.ctx, 72u, 72u, 0u, 2u);
    vfpu::move_to(game.ctx, axis_x, 9u);
    vfpu::scale(game.ctx, 72u, 72u, 96u, 2u);
    vfpu::move_to(game.ctx, axis_y, 41u);
    vfpu::prefix(game.ctx, 1u, 0xE5u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 8u, 8u, 0u, 2u);
    vfpu::move_to(game.ctx, axis_z, 73u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 8u, 8u, 72u, 2u);
    vfpu::dot(game.ctx, 105u, 9u, 9u, 3u);
    vfpu::unary(game.ctx, 1u, 8u, 8u, 2u);
    vfpu::unary(game.ctx, 17u, 105u, 105u, 1u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 8u, 8u, 0u, 2u);
    vfpu::scale(game.ctx, 9u, 9u, 105u, 3u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0u, 8u, 8u, 2u);
    vfpu::vector_init(game.ctx, 105u, 1u, false);
    vfpu::scale(game.ctx, 72u, 0u, 97u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 64u, 0u, 8u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 72u, 72u, 65u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 72u, 72u, 0u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE5u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 72u, 72u, 1u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 72u, 72u, 0u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 72u, 72u, 1u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 72u, 72u, 64u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 8u, 72u, 8u, 2u);
    vfpu::vector_init(game.ctx, 104u, 1u, true);
    vfpu::unary(game.ctx, 2u, 72u, 8u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 104u, 104u, 40u, 1u);
    vfpu::scale(game.ctx, 10u, 9u, 104u, 3u);
    vfpu::unary(game.ctx, 0u, 4u, 40u, 1u);
    vfpu::scale(game.ctx, 32u, 9u, 10u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 5u, 72u, 73u, 1u);
    vfpu::scale(game.ctx, 33u, 9u, 42u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 6u, 8u, 41u, 1u);
    vfpu::scale(game.ctx, 34u, 9u, 74u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 36u, 8u, 73u, 1u);
    vfpu::unit(game.ctx, 35u, 4u);
    vfpu::unary(game.ctx, 0u, 37u, 40u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 38u, 72u, 9u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 68u, 72u, 41u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 69u, 8u, 9u, 1u);
    vfpu::unary(game.ctx, 0u, 70u, 40u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 32u, 32u, 36u, 3u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 33u, 33u, 37u, 3u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 34u, 34u, 38u, 3u);
    vfpu::matrix_multiply(game.ctx, 8u, 44u, 0u, 4u);
    vfpu::store_quad(game.rt, game.ctx, 11u, matrix + 0x30u);
    vfpu::store_quad(game.rt, game.ctx, 8u, matrix);
    vfpu::store_quad(game.rt, game.ctx, 9u, matrix + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 10u, matrix + 0x20u);
    return axis_z;
}

// Jumps to the function at 0x08B4E4FC.
GT_FUNCTION(0x08B4E628u, func_08B4E628, Word, (Game &game, u32 matrix, float first, float second, float third, float fourth)) {
    return rotate_about_axis(game, matrix, first, second, third, fourth);
}

// Zeroes the 4x4 matrix at a0 (vmzero.q M000, stored column by column, the fourth first).
GT_FUNCTION(0x08B4E630u, func_08B4E630, Void, (Game &game, u32 out)) {
    vfpu::matrix_init(game.ctx, 0x00u, 4u, 6u);
    vfpu::store_quad(game.rt, game.ctx, 0x03u, out + 0x30u);
    vfpu::store_quad(game.rt, game.ctx, 0x00u, out);
    vfpu::store_quad(game.rt, game.ctx, 0x01u, out + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 0x02u, out + 0x20u);
}

// func_08B4E648(m): m = the 4x4 identity, built in VFPU M000 (vmidt.q, left there) and stored column by column in the
// original's order (C030, C000, C010, C020).
GT_FUNCTION(0x08B4E648u, func_08B4E648, Void, (Game &game, u32 m)) {
    vfpu::matrix_init(game.ctx, 0u, 4u, 3u);
    vfpu::store_quad(game.rt, game.ctx, 3u, m + 0x30u);
    vfpu::store_quad(game.rt, game.ctx, 0u, m);
    vfpu::store_quad(game.rt, game.ctx, 1u, m + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 2u, m + 0x20u);
}

// True when the two 16-float blocks compare equal.
GT_FUNCTION(0x08B4E660u, is_matrix4_equal, Word, (Game &game, Ptr<float> left, Ptr<float> right)) {
    u32 result = 1u;
    for (u32 index = 0u; index != 0x10u; ++index) {
        if (!(right[index] == left[index])) {
            result = 0u;
            break;
        }
    }
    return result;
}

// Outer product of two 2D vectors into a 2x2 matrix.
GT_FUNCTION(0x08B4E6BCu, compute_outer_product2, Void, (Game &game, Ptr<Vector4> out, Ptr<Object_08B4E6BC_1> a, Ptr<Object_08B4E6BC_2> b)) {
    const float b0 = b->f0;
    out->x = hot::psp_mul(a->x, b0);
    const float b1 = b->f4;
    out->z = hot::psp_mul(a->x, b1);
    const float again = b->f0;
    out->y = hot::psp_mul(a->y, again);
    const float left_y = a->y;
    out->w = hot::psp_mul(left_y, b->f4);
}

// 0x08B4E700: copies the matrix at a1 to a0 transposed.
GT_FUNCTION(0x08B4E700u, copy_matrix4_transposed, Void, (Game &game, u32 target, u32 source)) {
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 0u, column, source + 16u * column);
    for (unsigned row = 0u; row < 4u; ++row) vfpu::store_quad(game.rt, game.ctx, 0x20u + 0u * 4u + row, target + 16u * row);
}

// func_08B4E724: tail jump to copy_matrix4_transposed with the caller's registers.
GT_FUNCTION(0x08B4E724u, func_08B4E724, Void, (Game &game, u32 target, u32 source)) {
    copy_matrix4_transposed(game, target, source);
}

// copy_matrix4_vfpu(to, from): copies a 4x4 matrix through VFPU M000 (left loaded), stored C030, C000, C010, C020.
GT_FUNCTION(0x08B4E734u, copy_matrix4_vfpu, Void, (Game &game, u32 to, u32 from)) {
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, column, from + 0x10u * column);
    vfpu::store_quad(game.rt, game.ctx, 3u, to + 0x30u);
    vfpu::store_quad(game.rt, game.ctx, 0u, to);
    vfpu::store_quad(game.rt, game.ctx, 1u, to + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 2u, to + 0x20u);
}

// 0x08B4E878 (a0 = out, a1 = matrix, a2 = vector): 0x08B4E734(out, matrix, vector), then each of out's +0x30..+0x3C is
// increased by the matching matrix row (+0 / +0x10 / +0x20, +4 / +0x14 / +0x24, ...) dotted with the vector's +0x30..+0x38.
GT_FUNCTION(0x08B4E878u, copy_and_translate_by_vector, Void, (Game &game, Ptr<Object_08B4E878> out, Ptr<Object_08B4E780_1> matrix, Ptr<Object_08B4E878_2> vector)) {
    GT_FRAME(0x10u);
    copy_matrix4_vfpu(game, out, matrix);
    const float o0 = out->translation_x, o1 = out->translation_y;
    const float o2 = out->translation_z, o3 = out->f3C;
    const float first0 = vector->f30, first1 = vector->translation_y;
    const float first2 = vector->translation_z;
    out->translation_x = o0 + ((hot::psp_mul(matrix->m0, first0) + hot::psp_mul(matrix->m4, first1)) +
                                    hot::psp_mul(matrix->m8, first2));
    const float second0 = vector->f30, second1 = vector->translation_y;
    const float second2 = vector->translation_z;
    out->translation_y = o1 + ((hot::psp_mul(matrix->m1, second0) + hot::psp_mul(matrix->m5, second1)) +
                                     hot::psp_mul(matrix->m9, second2));
    const float third0 = vector->f30, third1 = vector->translation_y;
    const float third2 = vector->translation_z;
    out->translation_z = o2 + ((hot::psp_mul(matrix->m2, third0) + hot::psp_mul(matrix->m6, third1)) +
                                     hot::psp_mul(matrix->m10, third2));
    const float fourth0 = vector->f30, fourth1 = vector->translation_y;
    const float fourth2 = vector->translation_z;
    out->f3C = o3 + ((hot::psp_mul(matrix->m3, fourth0) + hot::psp_mul(matrix->m7, fourth1)) +
                                     hot::psp_mul(matrix->m11, fourth2));
}

// multiply_matrix4(out, a, b): out = a x b for 4x4 matrices: a in M200, b in M000, vmmul.q M100, E200, M000, the result
// stored C130, C100, C110, C120 (all left in the VFPU).
GT_FUNCTION(0x08B4E994u, multiply_matrix4, Void, (Game &game, u32 out, u32 a, u32 b)) {
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 8u + column, a + 0x10u * column);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, column, b + 0x10u * column);
    vfpu::matrix_multiply(game.ctx, 4u, 0x28u, 0u, 4u);
    vfpu::store_quad(game.rt, game.ctx, 7u, out + 0x30u);
    vfpu::store_quad(game.rt, game.ctx, 4u, out);
    vfpu::store_quad(game.rt, game.ctx, 5u, out + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 6u, out + 0x20u);
}

GT_FUNCTION(0x08B4E9CCu, func_08B4E9CC, Void, (Game &game, Ptr<Object_0886CBE8_1> out, u32 first, u32 second)) {
    multiply_matrix4(game, out, first, second);
}

GT_FUNCTION(0x08B4E9D4u, func_08B4E9D4, Void, (Game &game, u32 out, u32 operand)) {
    multiply_matrix4(game, out, out, operand);
}

// copy_sixteen_words(dst, src): a null src does nothing; otherwise the sixteen words of src are copied to dst (all loaded first, stored in the order of the
// original: word 0, 15, 4, 8, 12, 1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11).
// Branches: none that matter, both outcomes of the null test are taken or are a plain return.
GT_FUNCTION(0x08B4E9E0u, copy_sixteen_words, Void, (Game &game, Ptr<u32> destination, Ptr<u32> source)) {
    if (source == 0u) return;
    u32 w[16];
    for (u32 i : {0u, 4u, 8u, 12u, 1u, 5u, 9u, 13u, 2u, 6u, 10u, 14u, 3u, 7u, 11u, 15u}) w[i] = source[i];
    for (u32 i : {0u, 15u, 4u, 8u, 12u, 1u, 5u, 9u, 13u, 2u, 6u, 10u, 14u, 3u, 7u, 11u}) destination[i] = w[i];
}

// 2x2 matrix product in place.
GT_FUNCTION(0x08B4EA70u, multiply_matrix2_in_place, Void, (Game &game, Ptr<Vector4> self, Ptr<Vector4> other)) {
    const float other_w = other->w, other_x = other->x, other_y = other->y, other_z = other->z;
    const float self_x = self->x, self_z = self->z, self_y = self->y, self_w = self->w;
    // both matrices hold x, y as the first column and z, w as the second
    const float product_z = hot::psp_mul(self_x, other_z) + hot::psp_mul(self_z, other_w);
    const float product_y = hot::psp_mul(other_x, self_y) + hot::psp_mul(other_y, self_w);
    const float product_w = hot::psp_mul(other_z, self_y) + hot::psp_mul(other_w, self_w);
    const float product_x = hot::psp_mul(self_x, other_x) + hot::psp_mul(self_z, other_y);
    self->z = product_z;
    self->w = product_w;
    self->x = product_x;
    self->y = product_y;
}

// Copies the 16 bytes the called function writes into a local vector to `self`.
GT_FUNCTION(0x08B4EAD4u, set_matrix2_product, Void, (Game &game, Ptr<Object_08B4EAD4> self, Ptr<Vector4> left, Ptr<Vector4> right)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, out, 0u);
    multiply_matrix2(game, &out, left, right);
    const u32 x = bits(out.x);
    const u32 w = bits(out.w);
    const u32 z = bits(out.z);
    const u32 y = bits(out.y);
    self->z = z;
    self->x = x;
    self->w = w;
    self->y = y;
}

// Outer product of two 4-vectors into a 4x4 matrix.
GT_FUNCTION(0x08B4EB1Cu, compute_outer_product4, Void, (Game &game, Ptr<float> out, Ptr<float> left, Ptr<float> right)) {
    for (u32 row = 0u; row != 4u; ++row) {
        Ptr<float> other = right;
        for (u32 index = row; index != row + 0x10u; index += 4u) {
            const float factor = *other;
            out[index] = hot::psp_mul(*left, factor);
            ++other;
        }
        ++left;
    }
}

GT_FUNCTION(0x08B4EB70u, set_matrix3_product, Void, (Game &game, Ptr<Object_08B4EB70> self, Ptr<float> left_operand, Ptr<float> right_operand)) {
    // Copies the nine floats 0x08B4D24C leaves in the caller's frame into `self` (a rectangle/matrix block); the
    // callee also reads the caller's left_operand/right_operand, which this function never sets.
    GT_FRAME(0x40u);
    GT_LOCAL(float[9], local_0, 0u);
    multiply_matrix3(game, &local_0[0], left_operand, right_operand);
    const float at00 = local_0[0];
    const float at04 = local_0[1];
    const float at08 = local_0[2];
    const float at0C = local_0[3];
    const float at10 = local_0[4];
    const float at14 = local_0[5];
    const float at18 = local_0[6];
    const float at1C = local_0[7];
    const float at20 = local_0[8];
    self->m10 = at0C;
    self->m00 = at00;
    self->m22 = at20;
    self->m20 = at18;
    self->m01 = at04;
    self->m11 = at10;
    self->m21 = at1C;
    self->m02 = at08;
    self->m12 = at14;
      // $f0 as the original leaves it
}

// func_08B4EBE0(a, b) / func_08B4E9D4(a, b): the same function with (a, a, b) in self..a2.
GT_FUNCTION(0x08B4EBE0u, func_08B4EBE0, Void, (Game &game, Ptr<Object_08B4EB70> self, Ptr<float> operand)) {
    set_matrix3_product(game, self, address_of(self->m00), operand);
}

// Reads a 2x2 block of a 4x4 matrix.
GT_FUNCTION(0x08B4EBECu, get_matrix4_block2, Void, (Game &game, Ptr<Object_08B4EBEC> out, Ptr<u32> matrix, u32 column_index, u32 row_index)) {
    const u32 row = static_cast<u32>(static_cast<s32>(column_index) % 4);
    const u32 block = static_cast<u32>(static_cast<s32>(row_index) / 4);
    const Ptr<u32> low = address_of(matrix[row]);
    out->upper_left = word(game, low + (block << 4));
    out->lower_left = word(game, low + ((block + 0x1u) << 4));
    const Ptr<u32> high = address_of(matrix[row + 0x1u]);
    out->upper_right = word(game, (block << 4) + high);
    out->lower_right = word(game, ((block + 0x1u) << 4) + high);
}

// Reads the 3x3 block of a 4x4 matrix that starts at column column_index % 4, row row_index / 4.
GT_FUNCTION(0x08B4EC64u, get_matrix4_block3, Void, (Game &game, u32 out, u32 matrix, u32 column_index, u32 row_index)) {
    const s32 column = static_cast<s32>(column_index) % 4;
    const s32 row = static_cast<s32>(row_index) / 4;
    for (u32 x = 0; x < 3u; ++x) {
        for (u32 y = 0; y < 3u; ++y) {
            const Ptr<u32> cell = matrix + static_cast<u32>(column) * 4u + x * 4u + ((static_cast<u32>(row) + y) << 4);
            put(game, out + y * 0xCu + x * 4u, *cell);
        }
    }
}

// Writes a 2x2 block of a 4x4 matrix.
GT_FUNCTION(0x08B4ED2Cu, set_matrix4_block2, Void, (Game &game, Ptr<u32> matrix, Ptr<Object_08B4ED2C_1> source, u32 column_index, u32 row_index)) {
    const u32 row = static_cast<u32>(static_cast<s32>(column_index) % 4);
    const u32 block = static_cast<u32>(static_cast<s32>(row_index) / 4);
    const Ptr<u32> low = address_of(matrix[row]);
    put(game, low + (block << 4), source->upper_left);
    put(game, low + ((block + 0x1u) << 4), source->lower_left);
    const Ptr<u32> high = address_of(matrix[row + 0x1u]);
    put(game, (block << 4) + high, source->upper_right);
    put(game, ((block + 0x1u) << 4) + high, source->lower_right);
}

// Copies the four corners of one cell of a grid of 3 columns.
GT_FUNCTION(0x08B4EDA4u, get_matrix3_block2, Void, (Game &game, Ptr<Object_08B4EDA4> out, u32 grid, u32 column_index, u32 row_index)) {
    const s32 column = static_cast<s32>(column_index) % 3;
    const u32 row = static_cast<u32>(static_cast<s32>(row_index) / 3);
    const u32 row_offset = row * 12u;
    const u32 next_row_offset = (row + 1u) * 12u;
    const u32 left = grid + (static_cast<u32>(column) << 2);
    out->upper_left = word(game, left + row_offset);
    const u32 right = grid + (static_cast<u32>(column + 1) << 2);
    out->lower_left = word(game, left + next_row_offset);
    out->upper_right = word(game, row_offset + right);
    out->fC = word(game, next_row_offset + right);
}

// Writes a 3x3 block into a 4x4 matrix, starting at column column_index % 4, row row_index / 4.
GT_FUNCTION(0x08B4EE3Cu, set_matrix4_block3, Void, (Game &game, u32 matrix, u32 in, u32 column_index, u32 row_index)) {
    const s32 column = static_cast<s32>(column_index) % 4;
    const s32 row = static_cast<s32>(row_index) / 4;
    for (u32 x = 0; x < 3u; ++x) {
        for (u32 y = 0; y < 3u; ++y) {
            const Ptr<u32> cell = matrix + static_cast<u32>(column) * 4u + x * 4u + ((static_cast<u32>(row) + y) << 4);
            *cell = word(game, in + y * 0xCu + x * 4u);
        }
    }
}

// Writes a 2x2 block (a1) into a matrix of 12-byte rows (a0) at column a2 % 3, row row_index / 3.
GT_FUNCTION(0x08B4EF04u, set_matrix3_block2, Void, (Game &game, u32 matrix, Ptr<Object_08B4EF04_1> block, s32 index, u32 row_index)) {
    const u32 column = static_cast<u32>(index % 3);
    const u32 row = static_cast<u32>(static_cast<s32>(row_index) / 3);
    const Ptr<Object_08B4EF04_cell> cell = matrix + column * 4u + row * 12u;
    cell->upper_left = block->upper_left;
    const Ptr<Object_08B4EF04_below> below = matrix + column * 4u + (row + 1u) * 12u;
    below->lower_left = block->f8;
    const u32 upper_right = block->upper_right;
    put(game, matrix + (column + 1u) * 4u + row * 12u, upper_right);
    put(game, matrix + (column + 1u) * 4u + (row + 1u) * 12u, block->lower_right);
}

// Builds at a0 the rotation by the angle f15 around the axis (f12, f13, f14), sine and cosine from the polynomial at 0x08CB69D0.
GT_FUNCTION(0x08B4EF9Cu, build_axis_angle_rotation, Word, (Game &game, u32 matrix, float value, float direction_y, float direction_z, float rotation_angle)) {
    const u32 angle = std::bit_cast<u32>(rotation_angle);
    vfpu::constant(game.ctx, 0u, 1u, 8u);
    vfpu::load_half(game.ctx, 72u, 0x3800u);
    vfpu::constant(game.ctx, 32u, 1u, 9u);
    vfpu::move_to(game.ctx, angle, 40u);
    vfpu::constant(game.ctx, 64u, 1u, 6u);
    vfpu::constant(game.ctx, 96u, 1u, 15u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 8u, 40u, 0u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 64u, 64u, 72u, 1u);
    vfpu::load_quad(game.rt, game.ctx, 1u, data_axis_angle_rotation_constants);
    vfpu::unary(game.ctx, 1u, 8u, 8u, 2u);
    const u32 axis_x = std::bit_cast<u32>(value);
    vfpu::scale(game.ctx, 72u, 8u, 64u, 2u);
    const u32 axis_y = std::bit_cast<u32>(direction_y);
    vfpu::float_to_int(game.ctx, 17u, 72u, 72u, 0u, 2u);
    const u32 axis_z = std::bit_cast<u32>(direction_z);
    vfpu::int_to_float(game.ctx, 72u, 72u, 0u, 2u);
    vfpu::move_to(game.ctx, axis_x, 9u);
    vfpu::scale(game.ctx, 72u, 72u, 96u, 2u);
    vfpu::move_to(game.ctx, axis_y, 41u);
    vfpu::prefix(game.ctx, 1u, 0xE5u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 8u, 8u, 0u, 2u);
    vfpu::move_to(game.ctx, axis_z, 73u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 8u, 8u, 72u, 2u);
    vfpu::dot(game.ctx, 105u, 9u, 9u, 3u);
    vfpu::unary(game.ctx, 1u, 8u, 8u, 2u);
    vfpu::unary(game.ctx, 17u, 105u, 105u, 1u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 8u, 8u, 0u, 2u);
    vfpu::scale(game.ctx, 9u, 9u, 105u, 3u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0u, 8u, 8u, 2u);
    vfpu::vector_init(game.ctx, 105u, 1u, false);
    vfpu::scale(game.ctx, 72u, 0u, 97u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 64u, 0u, 8u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 72u, 72u, 65u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 72u, 72u, 0u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE5u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 72u, 72u, 1u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 72u, 72u, 0u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 72u, 72u, 1u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 72u, 72u, 64u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 8u, 72u, 8u, 2u);
    vfpu::vector_init(game.ctx, 104u, 1u, true);
    vfpu::unary(game.ctx, 2u, 72u, 8u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 104u, 104u, 40u, 1u);
    vfpu::scale(game.ctx, 10u, 9u, 104u, 3u);
    vfpu::unary(game.ctx, 0u, 4u, 40u, 1u);
    vfpu::scale(game.ctx, 32u, 9u, 10u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 5u, 72u, 73u, 1u);
    vfpu::scale(game.ctx, 33u, 9u, 42u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 6u, 8u, 41u, 1u);
    vfpu::scale(game.ctx, 34u, 9u, 74u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 36u, 8u, 73u, 1u);
    vfpu::unit(game.ctx, 35u, 4u);
    vfpu::unary(game.ctx, 0u, 37u, 40u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 38u, 72u, 9u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 68u, 72u, 41u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 69u, 8u, 9u, 1u);
    vfpu::unary(game.ctx, 0u, 70u, 40u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 32u, 32u, 36u, 3u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 33u, 33u, 37u, 3u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 34u, 34u, 38u, 3u);
    vfpu::store_quad(game.rt, game.ctx, 3u, matrix + 0x30u);
    vfpu::store_quad(game.rt, game.ctx, 0u, matrix);
    vfpu::store_quad(game.rt, game.ctx, 1u, matrix + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 2u, matrix + 0x20u);
    return axis_z;
}

// Jumps to the function at 0x08B4EF9C.
GT_FUNCTION(0x08B4F0B4u, func_08B4F0B4, Word, (Game &game, u32 matrix, float first, float second, float third, float fourth)) {
    return build_axis_angle_rotation(game, matrix, first, second, third, fourth);
}

// Builds at a0 a matrix from the sine and cosine of the angle f12, approximated with the polynomial at 0x08CB69E0.
GT_FUNCTION(0x08B4F0BCu, build_rotation_x, Word, (Game &game, u32 matrix, float value)) {
    const u32 angle = std::bit_cast<u32>(value);
    vfpu::constant(game.ctx, 0u, 1u, 8u);
    vfpu::load_half(game.ctx, 68u, 0x3800u);
    vfpu::constant(game.ctx, 32u, 1u, 9u);
    vfpu::move_to(game.ctx, angle, 36u);
    vfpu::constant(game.ctx, 64u, 1u, 6u);
    vfpu::constant(game.ctx, 96u, 1u, 15u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 4u, 36u, 0u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 64u, 64u, 68u, 1u);
    vfpu::load_quad(game.rt, game.ctx, 1u, data_rotation_x_constants);
    vfpu::unary(game.ctx, 1u, 4u, 4u, 2u);
    vfpu::scale(game.ctx, 68u, 4u, 64u, 2u);
    vfpu::float_to_int(game.ctx, 17u, 68u, 68u, 0u, 2u);
    vfpu::int_to_float(game.ctx, 68u, 68u, 0u, 2u);
    vfpu::scale(game.ctx, 68u, 68u, 96u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE5u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 4u, 4u, 0u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 4u, 4u, 68u, 2u);
    vfpu::unary(game.ctx, 1u, 4u, 4u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 4u, 4u, 0u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0u, 4u, 4u, 2u);
    vfpu::scale(game.ctx, 68u, 0u, 97u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 64u, 0u, 4u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 68u, 68u, 65u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 68u, 68u, 0u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE5u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 68u, 68u, 1u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 68u, 68u, 0u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 68u, 68u, 1u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 68u, 68u, 64u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 4u, 68u, 4u, 2u);
    vfpu::prefix(game.ctx, 0u, 0xC001u);
    vfpu::unary(game.ctx, 0u, 0u, 4u, 4u);
    vfpu::prefix(game.ctx, 0u, 0x1C004u);
    vfpu::unary(game.ctx, 0u, 1u, 4u, 4u);
    vfpu::unit(game.ctx, 2u, 4u);
    vfpu::unit(game.ctx, 3u, 4u);
    vfpu::store_quad(game.rt, game.ctx, 3u, matrix + 0x30u);
    vfpu::store_quad(game.rt, game.ctx, 0u, matrix);
    vfpu::store_quad(game.rt, game.ctx, 1u, matrix + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 2u, matrix + 0x20u);
    return 0x08CB0000u; // the lui of the coefficients' address
}

// Builds at a0 a matrix from the sine and cosine of the angle f12, approximated with the polynomial at 0x08CB6A00.
GT_FUNCTION(0x08B4F22Cu, make_x_rotation_matrix, Word, (Game &game, u32 matrix, float value)) {
    const u32 angle = std::bit_cast<u32>(value);
    vfpu::constant(game.ctx, 0u, 1u, 8u);
    vfpu::load_half(game.ctx, 68u, 0x3800u);
    vfpu::constant(game.ctx, 32u, 1u, 9u);
    vfpu::move_to(game.ctx, angle, 36u);
    vfpu::constant(game.ctx, 64u, 1u, 6u);
    vfpu::constant(game.ctx, 96u, 1u, 15u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 4u, 36u, 0u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 64u, 64u, 68u, 1u);
    vfpu::load_quad(game.rt, game.ctx, 1u, data_x_rotation_matrix_constants);
    vfpu::unary(game.ctx, 1u, 4u, 4u, 2u);
    vfpu::scale(game.ctx, 68u, 4u, 64u, 2u);
    vfpu::float_to_int(game.ctx, 17u, 68u, 68u, 0u, 2u);
    vfpu::int_to_float(game.ctx, 68u, 68u, 0u, 2u);
    vfpu::scale(game.ctx, 68u, 68u, 96u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE5u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 4u, 4u, 0u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 4u, 4u, 68u, 2u);
    vfpu::unary(game.ctx, 1u, 4u, 4u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 4u, 4u, 0u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0u, 4u, 4u, 2u);
    vfpu::scale(game.ctx, 68u, 0u, 97u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 64u, 0u, 4u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 68u, 68u, 65u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 68u, 68u, 0u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE5u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 68u, 68u, 1u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 68u, 68u, 0u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 68u, 68u, 1u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 68u, 68u, 64u, 2u);
    vfpu::unit(game.ctx, 0u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 4u, 68u, 4u, 2u);
    vfpu::prefix(game.ctx, 0u, 0x9004u);
    vfpu::unary(game.ctx, 0u, 1u, 4u, 4u);
    vfpu::prefix(game.ctx, 0u, 0x29010u);
    vfpu::unary(game.ctx, 0u, 2u, 4u, 4u);
    vfpu::unit(game.ctx, 3u, 4u);
    vfpu::store_quad(game.rt, game.ctx, 3u, matrix + 0x30u);
    vfpu::store_quad(game.rt, game.ctx, 0u, matrix);
    vfpu::store_quad(game.rt, game.ctx, 1u, matrix + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 2u, matrix + 0x20u);
    return 0x08CB0000u; // the lui of the coefficients' address
}

// set_from_rotation_matrix(this, other): q = get_absolute_value_2(other) (a float): below 0.9 (0x3F666666) func_08B509C4(other, &x, &y, &z) then set_from_euler_zyx(this, x, y, z); otherwise func_08B509CC(other, &x, &y, &z) then
// quaternion_from_euler_add_y(this, x, y, z). v0 = the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none: both arms (below 0.9 and not) are taken.
GT_FUNCTION(0x08B4F5E0u, set_from_rotation_matrix, Void, (Game &game, Ptr<Object_0889FBA0> self, u32 other)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const float q = get_absolute_value_2(game, other);
    const bool lower = q < float_of(0x3F666666u);
    call_address(game, lower ? 0x08B509C4u : 0x08B509CCu, {other, address_of(local_0), address_of(local_4), frame.at(8u)});
    const float x = local_0, y = local_4, z = float_at(game, frame.at(8u));
    call_address(game, lower ? 0x08B4C6BCu : 0x08B4C804u, {self}, {x, y, z});
}

GT_FUNCTION(0x08B4F678u, get_perpendicular_vector, Void, (Game &game, Ptr<Vector3> out, Ptr<Vector3> vector, Ptr<Vector3> fallback)) {
    if (vector->x != 0.0f) {
        out->x = -vector->y;
        const float x = vector->x;
        out->z = 0.0f;
        out->y = x;
        return;
    }
    if (vector->y != 0.0f) {
        out->x = 0.0f;
        out->y = -vector->z;
        const float y = vector->y;
        out->z = y;
        return;
    }
    const float z = vector->z;
    if (z != 0.0f) {
        out->x = z;
        out->y = 0.0f;
        out->z = -vector->x;
        return;
    }
    out->x = fallback->x;
    out->y = fallback->y;
    out->z = fallback->z;
}

GT_FUNCTION(0x08B4F714u, func_08B4F714, Void, (Game &game, Ptr<Vector4> quaternion, Ptr<float> first, Ptr<float> second, Ptr<float> third)) {
    convert_quaternion_to_euler_xyz(game, quaternion, first, second, third);
}

// normalize_negated_vector: a float vector at a1 is negated into a0 (its length reciprocal scales the x/y/z part); f0 = the length.
GT_FUNCTION(0x08B4F798u, normalize_negated_vector, Float, (Game &game, Ptr<Object_08B4F798> out, Ptr<Object_08B4F798_1> vector)) {
    GT_FRAME(0x20u);
    const float length = call_pointer(game, 0x08B4A744u, {vector}).f0;
    if (length != 0.0f) {
        const float inverse = 1.0f / length;
        out->x = -vector->x;
        out->y = -vector->f4;
        out->f8 = -vector->z;
        out->fC = vector->fC;
        call_pointer(game, 0x08B4A6A0u, {out}, {inverse});
    }
    return length;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B4F8C4 (a0 = destination quaternion, a1 = a rotation object): the magnitude of a1's float at +8 (0x08C524EC)
// picks the builder: below 0.9 0x08C52868 + 0x08B4C6BC, otherwise 0x08C527C0 + 0x08B4C804, both reading the frame
// triple they fill. v0 is the last call's answer.
GT_FUNCTION(0x08B4F8C4u, set_from_mat4, Word, (Game &game, Ptr<Vector4> self, Ptr<Object_08B4F8C4_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    const float magnitude = get_absolute_value_2(game, pointer_cast<Object_08C524EC>(source));
    const bool below = magnitude < std::bit_cast<float>(0x3F666666u);  // 0.9
    if (below) {
        get_euler_zyx_from_mat4(game, source, &local_0, &local_4, &local_8);
        return set_from_euler_zyx(game, self, local_0, local_4, local_8);
    } else {
        get_euler_yzx_from_mat4(game, source, &local_0, &local_4, &local_8);
        return quaternion_from_euler_add_y(game, self, local_0, local_4, local_8);
    }
}

GT_FUNCTION(0x08B4F95Cu, func_08B4F95C, Void, (Game &game, Ptr<Vector4> source, Ptr<float> out3, Ptr<float> out1, Ptr<float> out2)) {
    get_euler_zyx_from_quaternion(game, source, out3, out1, out2);
}

GT_FUNCTION(0x08B4F964u, func_08B4F964, Void, (Game &game, u32 source, u32 out1, u32 out2, u32 out3)) {
    convert_quaternion_to_euler_yzx(game, source, out1, out2, out3);
}

GT_FUNCTION(0x08B4F96Cu, func_08B4F96C, Void, (Game &game, u32 source, u32 out1, u32 out2, u32 out3)) {
    convert_quaternion_to_euler_zxy(game, source, out1, out2, out3);
}

GT_FUNCTION(0x08B4F974u, func_08B4F974, Void, (Game &game, u32 source, u32 out1, u32 out2, u32 out3)) {
    convert_quaternion_to_euler_xzy(game, source, out1, out2, out3);
}

GT_FUNCTION(0x08B4F97Cu, func_08B4F97C, Void, (Game &game, u32 source, u32 out1, u32 out2, u32 out3)) {
    convert_quaternion_to_euler_yxz(game, source, out1, out2, out3);
}

// The sine of half the angle a clamped cosine gives; normalizes the axis into `axis` and stores the doubled angle.
GT_FUNCTION(0x08B4F984u, get_axis_angle, Float, (Game &game, Ptr<Object_08B4F984> source, Ptr<Object_08B4F984_1> axis, Ptr<float> angle_out)) {
    GT_FRAME(0x20u);
    float cosine = source->fC;
    if (cosine < -1.0f) cosine = -1.0f;
    else if (!(cosine < 1.0f)) cosine = 1.0f;
    const float half = compute_arccosine(game, cosine);
    const float sine = compute_cosine(game, half);
    if (sine == 0.0f) {
        axis->f8 = 0.0f;
        axis->axis_x = 0.0f;
        axis->axis_y = 0.0f;
    } else {
        const float inverse = 1.0f / sine;
        bits(axis->axis_x) = source->axis_x;
        bits(axis->axis_y) = source->f4;
        bits(axis->f8) = source->f8;
        scale_vector3(game, address_of(axis->axis_x), inverse);
    }
    *angle_out = half + half;
    return sine;
}

// slerp_quaternions(out, q0, q1, f12 = t): the spherical interpolation of two 4-float quaternions. t == 0.0f copies q0 and t == 1.0f copies q1 into out. d = dot_vector4(q0, q1) (the dot product, f0); d < 0.0f negates q1 into sp + 0x30 and calls itself with it (slerp_quaternions(out, q0, sp + 0x30; f12 = t)); 1.0f < d calls interpolate_and_normalize(out, q0, q1; f12 = t) (the linear blend).
// Otherwise a = compute_arccosine(f12 = d) (f24) and s = compute_cosine(f12 = a); s == 0.0f copies q0. Else k = 1.0f / s, w0 = compute_cosine(a * (1.0f - t)), w1 = compute_cosine(t * a); the copies of q0 (sp + 0x10) and q1 (sp) are scaled by scale_vector4(copy; f12 = k * w0) and (f12 = k * w1), add_vector4(sp + 0x20, sp + 0x20, sp) adds them (the sum starts as a copy of the scaled q0) and out = the sum.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (t == 0.0f) {`; `if (t == 1.0f) {`; `if (d < 0.0f) {`; `if (1.0f < d) {`; `if (s == 0.0f) {`
GT_FUNCTION(0x08B4FC34u, slerp_quaternions, Void, (Game &game, Ptr<Object_08B4FC34> out, Ptr<Object_088A09DC_1> q0, Ptr<Object_088A09DC_1> q1, float t)) {
    GT_FRAME(0x70u);
    const auto copy4 = [&](Ptr<Object_08B4FC34> destination, Ptr<Object_088A09DC_1> source) {
        bits(destination->quaternion.x) = bits(source->quaternion.x);
        bits(destination->quaternion.y) = bits(source->quaternion.y);
        bits(destination->quaternion.z) = bits(source->quaternion.z);
        bits(destination->quaternion.w) = bits(source->quaternion.w);
    };
    if (t == 0.0f) {
        copy4(out, q0);
        return;
    }
    if (t == 1.0f) {
        copy4(out, q1);
        return;
    }
    const float d = dot_vector4(game, address_of(q0->quaternion), address_of(q1->quaternion));
    if (d < 0.0f) {
        const u32 negated = frame.at(0x30u);
        put_float(game, negated, -q1->quaternion.x);
        put_float(game, negated + 4u, -q1->quaternion.y);
        put_float(game, negated + 8u, -q1->quaternion.z);
        put_float(game, negated + 0xCu, -q1->quaternion.w);
        slerp_quaternions(game, out, q0, negated, t);
        return;
    }
    if (1.0f < d) {
        interpolate_and_normalize(game, address_of(out->quaternion), q0, q1, t);
        return;
    }
    const float a = compute_arccosine(game, d);
    const float s = compute_cosine(game, a);
    if (s == 0.0f) {
        copy4(out, q0);
        return;
    }
    const float k = 1.0f / s;
    const float w0 = compute_cosine(game, hot::psp_mul(a, 1.0f - t));
    const float w1 = compute_cosine(game, hot::psp_mul(t, a));
    const u32 first = frame.at(0x10u);
    const u32 second = frame.at(0u);
    GT_LOCAL(Object_08B4FC34, sum, 0x20u);
    put(game, first, bits(q0->quaternion.x));
    put(game, first + 4u, bits(q0->quaternion.y));
    put(game, first + 8u, bits(q0->quaternion.z));
    put(game, first + 0xCu, bits(q0->quaternion.w));
    scale_vector4(game, first, hot::psp_mul(k, w0));
    put(game, second + 8u, bits(q1->quaternion.z));
    put(game, second + 0xCu, bits(q1->quaternion.w));
    put(game, second, bits(q1->quaternion.x));
    put(game, second + 4u, bits(q1->quaternion.y));
    scale_vector4(game, second, hot::psp_mul(k, w1));
    copy4(&sum, first);
    add_vector4(game, &sum.quaternion.x, &sum.quaternion.x, second);
    bits(out->quaternion.y) = bits(sum.quaternion.y);
    bits(out->quaternion.x) = bits(sum.quaternion.x);
    bits(out->quaternion.w) = bits(sum.quaternion.w);
    bits(out->quaternion.z) = bits(sum.quaternion.z);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B4FFDC (a0 = destination quaternion, a1 / a2 = two vectors, f12 = a scale): quaternion between them. The cross
// product a1 x a2 gives |cross| = sin(angle) and a1 . a2 = cos(angle) decides the half turn; the angle (0x08B49D98) is
// scaled by f12 and handed to 0x08B4BB00 with the normalized cross. Parallel vectors take the perpendicular axis from
// 0x08B4F678 (half turn) or answer the identity quaternion. v0 stays as the entry v0: no callee writes it.
GT_FUNCTION(0x08B4FFDCu, set_scaled_rotation_between_vectors, Void, (Game &game, Ptr<Vector4> dest, Ptr<Vector3> first, Ptr<Vector3> second, float scale)) {
    constexpr float kPi = 3.14159274101257324f;
    GT_FRAME(0x60u);
    GT_LOCAL(Vector3, local_0, 0u);
    GT_LOCAL(Vector3, cross, 0x18u);
    GT_LOCAL(Vector3, axis, 0xCu);
    cross_vector3_interleaved(game, &cross, first, second);
    axis.x = cross.x;
    axis.y = cross.y;
    axis.z = cross.z;
    const float cross_length = std::sqrt(get_squared_length_vector3(game, &axis));
    const float dot = dot_vector3(game, first, second);
    if (cross_length == 0.0f) {
        if (dot < 0.0f) {
            local_0.x = 1.0f;
            local_0.y = 0.0f;
            local_0.z = 0.0f;
            get_perpendicular_vector(game, &axis, second, &local_0);
            const float axis_length = std::sqrt(get_squared_length_vector3(game, &axis));
            scale_vector3(game, &axis.x, 1.0f / axis_length);
            set_from_axis_angle(game, dest, &axis, hot::psp_mul(kPi, scale));
        } else {
            dest->x = 0.0f;
            dest->y = 0.0f;
            dest->z = 0.0f;
            dest->w = 1.0f;
        }
        return;
    }
    float angle = compute_arcsine(game, cross_length);
    if (dot < 0.0f) angle = kPi - angle;
    const float axis_length = std::sqrt(get_squared_length_vector3(game, &axis));
    scale_vector3(game, &axis.x, 1.0f / axis_length);
    set_from_axis_angle(game, dest, &axis, hot::psp_mul(angle, scale));
}

} // namespace gt::game
