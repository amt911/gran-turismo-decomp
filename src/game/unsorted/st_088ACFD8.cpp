// Structured rewrites of functions from 088ACFD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDD.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/088A.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Slice through the plane set by the +0x42C / +0x430 scales of a0 and of the third matrix (t0); a2 and a3 are the two other
// matrices. Writes the resulting point (two floats) to a1 and returns the interpolation ratio.
GT_FUNCTION(0x088ACFD8u, compute_two_body_impulse, Void, (Game &game, Ptr<Object_088AB42C> self, Ptr<Object_088ACFD8_1> out, Ptr<Vector4> matrix_a, Ptr<Vector4> matrix_b, Ptr<Object_088AB42C> other)) {
    GT_FRAME(0xF0u);
    GT_LOCAL(float[2], local_0, 0u);
    GT_LOCAL(float[2], local_8, 8u);
    GT_LOCAL(float[2], local_10, 0x10u);
    GT_LOCAL(float[2], local_18, 0x18u);
    GT_LOCAL(float[2], local_20, 0x20u);
    GT_LOCAL(float[2], local_28, 0x28u);
    GT_LOCAL(float[2], local_30, 0x30u);
    GT_LOCAL(float[2], local_38, 0x38u);
    GT_LOCAL(Object_08B4ABCC_1, local_40, 0x40u);
    GT_LOCAL(float[2], local_48, 0x48u);
    GT_LOCAL(Object_088AB868, local_50, 0x50u);
    GT_LOCAL(Object_088AB868, local_58, 0x58u);
    GT_LOCAL(Object_088AB868, local_60, 0x60u);
    GT_LOCAL(Object_088AB868, local_68, 0x68u);
    GT_LOCAL(Object_088AB868, local_70, 0x70u);
    GT_LOCAL(Object_08B4ABCC, local_78, 0x78u);
    GT_LOCAL(Object_08B4ABCC, local_80, 0x80u);
    GT_LOCAL(Object_08B4D080, local_88, 0x88u);
    const Ptr<Object_088AB868_2> band = self + 0x3F0u;
    const Ptr<Object_088AB868_2> entries_a = self + 0x294u;
    const Ptr<Object_088AB868_2> entries_b = other + 0x284u;
    const float bend = g_impulse_bend;
    get_transposed_matrix2(game, &local_88, matrix_b);
    multiply_matrix2_by_vector_copy(game, pointer_cast<Object_088AB868>(&local_40), matrix_a, entries_a + self->inner_index * 0x28u);
    multiply_matrix2_by_perpendicular(game, &local_50, matrix_a, band);
    local_30[0] = float_of(local_50.x);
    local_30[1] = float_of(local_50.y);
    scale_vector2(game, &local_30[0], self->motion.fC);
    local_38[1] = self->motion.y;
    local_38[0] = self->motion.x;
    subtract_vector2(game, &local_38[0], &local_38[0], &local_30[0]);
    const float edge_x = local_38[0];
    const u32 index = self->outer_index;
    const float edge_y = local_38[1];
    multiply_matrix2_by_perpendicular(game, &local_58, matrix_b, entries_b + index * 0x28u);
    local_20[0] = float_of(local_58.x);
    local_20[1] = float_of(local_58.y);
    scale_vector2(game, &local_20[0], other->motion.fC);
    local_28[0] = other->motion.x;
    local_28[1] = other->motion.y;
    subtract_vector2(game, &local_28[0], &local_28[0], &local_20[0]);
    local_48[1] = local_28[1];
    local_48[0] = local_28[0];
    const float dot_a = cross_vector2(game, band, entries_a + self->inner_index * 0x28u);
    const float weight_a = psp_mul(dot_a, -1.0f / self->inertia);
    multiply_matrix2_by_perpendicular(game, &local_60, matrix_a, band);
    multiply_matrix2_by_vector_copy(game, &local_68, pointer_cast<Vector4>(&local_88), pointer_cast<Object_088AB868_2>(&local_40));
    const float dot_b =
        cross_vector2(game, entries_b + self->outer_index * 0x28u, pointer_cast<Object_088AB868_2>(&local_68));
    const float weight_b = psp_mul(dot_b, -1.0f / other->inertia);
    multiply_matrix2_by_perpendicular(game, &local_70, matrix_b, entries_b + self->outer_index * 0x28u);
    local_10[0] = float_of(local_60.x);
    local_10[1] = float_of(local_60.y);
    scale_vector2(game, &local_10[0], weight_a);
    local_8[0] = float_of(local_70.x);
    local_8[1] = float_of(local_70.y);
    scale_vector2(game, &local_8[0], weight_b);
    local_18[0] = local_10[0];
    local_18[1] = local_10[1];
    add_vector2(game, &local_18[0], &local_18[0], &local_8[0]);
    const float inverse_a = 1.0f / self->mass;
    const float inverse_b = 1.0f / other->mass;
    local_78.y = local_18[1];
    local_78.x = local_18[0];
    const float inverse_sum = inverse_a + inverse_b;
    const float coupling = dot_vector2(game, &local_78, &local_40);
    const float total = inverse_sum + coupling;
    local_80.x = edge_x;
    local_80.y = edge_y;
    subtract_vector2(game, &local_80.x, &local_80.x, &local_48[0]);
    float ratio = 0.0f;
    if (total != 0.0f) {
        const float along = dot_vector2(game, &local_80, &local_40);
        ratio = psp_mul(-(bend + 1.0f), along) / total;
    }
    local_0[0] = local_40.x;
    local_0[1] = local_40.y;
    scale_vector2(game, &local_0[0], ratio);
    out->impulse_y = local_0[1];
    out->impulse_x = local_0[0];
}

} // namespace gt::game
