// Structured rewrites of functions from 088A25A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDD.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Writes to out (argument 3) a capped, speed-scaled 3D direction from the second point to the first point scaled by the
// projection ratio; the third component is the negated float at object+0x44. Arguments: object, first, second, out.
GT_FUNCTION(0x088ACA78u, compute_capped_projection_direction, Void, (Game &game, Ptr<Object_088AB42C> object, Ptr<Object_088AB868_2> first, Ptr<Object_088ACA78_2> second, Ptr<Vector3> out)) {
    GT_FRAME(0x30u);
    const float length_squared = func_08B4A708(game, first);
    float ratio = 0.0f;
    if (length_squared != 0.0f) ratio = dot_vector2(game, pointer_cast<Object_08B4ABCC>(second), pointer_cast<Object_08B4ABCC_1>(first)) / length_squared;
    const float scaled_y = ratio * first->y;
    const float scaled_x = ratio * first->x;
    const float dy = scaled_y - second->position_y;
    const float dx = scaled_x - second->position_x;
    const float dz = -object->motion.f8;
    const float speed_root = std::sqrt(length_squared);
    const float squared = dx * dx + dy * dy + dz * dz;
    if (squared == 0.0f) {
        out->z = 0.0f;
        out->x = 0.0f;
        out->y = 0.0f;
        return;
    }
    const float inverse = 1.0f / std::sqrt(squared);
    const float gain = speed_root * g_projection_gain;
    const float cap = object->mass;
    float scale = inverse * gain;
    if (cap < scale) scale = cap;
    out->z = scale * dz;
    out->x = scale * dx;
    out->y = scale * dy;
}

// a0 = self, a1 = an argument of 0x08B4AD90, a2/a3 = two vectors. Builds the vectors at self + 8 and at a3 + 8 from
// the record at +0x3D0 of self (0x08B4AD90, 0x08B4AC30, 0x08B4AC0C), measures the record at +0x3CC of self with
// 0x08B4ABCC and adds its +0x29C; when that total is above zero, runs 0x08B4A560 on the -0.5 scaled total and
// applies it to both vectors.
GT_FUNCTION(0x088ACBA0u, push_apart_along_normal, Void, (Game &game, Ptr<Object_088AB42C> self, Ptr<Vector4> first_argument, Ptr<Vector4> vector_a, Ptr<Object_088AB42C> vector_b)) {
    GT_FRAME(0x50u);
    GT_LOCAL(float[2], local_0, 0u);
    GT_LOCAL(float[2], local_8, 8u);
    GT_LOCAL(Object_08B4ABCC_1, local_10, 0x10u);
    GT_LOCAL(Object_088AB868, local_18, 0x18u);
    GT_LOCAL(Object_088AB868, local_20, 0x20u);
    GT_LOCAL(float[2], local_28, 0x28u);
    const u32 index = self->outer_index;
    multiply_matrix2_by_vector_copy(game, &local_20, vector_a, vector_b + index * 0x28u + 0x284u);
    local_0[0] = vector_b->pose.x;
    local_0[1] = vector_b->pose.y;
    subtract_vector2(game, &local_0[0], &local_0[0], address_of(self->pose.x));
    local_8[0] = local_0[0];
    local_8[1] = local_0[1];
    add_vector2(game, &local_8[0], &local_8[0], pointer_cast<float>(&local_20));
    const u32 other = self->inner_index;
    local_10.y = local_8[1];
    local_10.x = local_8[0];
    multiply_matrix2_by_vector_copy(game, &local_18, first_argument, self + other * 0x28u + 0x294u);
    const float measured = dot_vector2(game, pointer_cast<Object_08B4ABCC>(&local_18), &local_10);
    const u32 other_index = self->inner_index;
    const float total = measured + float_at(game, self + other_index * 0x28u + 0x29Cu);
    const float scale = -total * 0.5f;
    if (total <= 0.0f) return;  // NaN goes on
    local_28[0] = float_of(local_18.x);
    local_28[1] = float_of(local_18.y);
    scale_vector2(game, &local_28[0], scale);
    add_vector2(game, address_of(vector_b->pose.x), address_of(vector_b->pose.x), &local_28[0]);
    subtract_vector2(game, address_of(self->pose.x), address_of(self->pose.x), &local_28[0]);
}

} // namespace gt::game
