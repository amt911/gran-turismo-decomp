// Structured rewrites of functions from 088AD4C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDD.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Computes a pair of floats for out from the object (+0x3E0, +0x3E4, current 40-byte entry at +0x284, +0x42C, +0x430), a
// 4-float vector and a further record. Arguments: object, out, vector, record.
GT_FUNCTION(0x088AD4C4u, compute_single_body_impulse, Void, (Game &game, Ptr<Object_088AB42C> object, Ptr<Object_088AD4C4_1> out, Ptr<Vector4> vector, u32 record)) {
    GT_FRAME(0x70u);
    GT_LOCAL(float[2], copy, 0u);
    GT_LOCAL(Object_08B4ABCC_1, pair, 8u);
    GT_LOCAL(Object_088AB868, turned, 0x10u);
    GT_LOCAL(Object_088AB868, pushed, 0x18u);
    GT_LOCAL(Vector4, quad, 0x20u);
    const float negated = -object->contact_result.y;
    const float vector_z = vector->z;
    const float vector_y = vector->y;
    const float vector_w = vector->w;
    const float lateral = object->contact_result.x;
    const float vector_x = vector->x;
    quad.z = vector_z;
    quad.y = vector_y;
    quad.w = vector_w;
    pair.y = lateral;
    quad.x = vector_x;
    pair.x = negated;
    const float constant = g_impulse_restitution;
      // left in v0 for a callee that does not write it
    func_08B4D0C8(game, pointer_cast<Object_08B4D0C8>(&quad));
    multiply_matrix2_by_vector_copy(game, &turned, &quad, pointer_cast<Object_088AB868_2>(&pair));
    u32 index = bits(object->contact_result.f8);
    const float projected = cross_vector2(game, object + 0x284u + index * 40u, pointer_cast<Object_088AB868_2>(&turned));
    const float divisor = object->inertia;
    index = bits(object->contact_result.f8);
    const float scaled = -1.0f / divisor;
    multiply_matrix2_by_perpendicular(game, &pushed, vector, object + 0x284u + index * 40u);
    const float product = psp_mul(projected, scaled);
    const float inverse = 1.0f / object->mass;
    const float along = dot_vector2(game, pointer_cast<Object_08B4ABCC>(&pushed), &pair);
    const float denominator = inverse + psp_mul(product, along);
    float factor = 0.0f;
    if (denominator != 0.0f) {  // a NaN denominator is divided by too
        const float cross = dot_vector2(game, record, &pair);
        factor = psp_mul(-(constant + 1.0f), cross) / denominator;
    }
    const float x = pair.x;
    const float y = pair.y;
    copy[0] = x;
    copy[1] = y;
    scale_vector2(game, &copy[0], factor);
    const float result_y = copy[1];
    const float result_x = copy[0];
    out->impulse_y = result_y;
    out->impulse_x = result_x;
}

// Classifies a state from the mode byte at *(self+0x24)+0xF using the flags a1-a3 and angles f12/f13; returns 0, 1 or
// 2, or for another mode possibly the mode byte.
// Mode 2 may query a virtual function and measure an angle (088DF13C, 088BC0C4, 0893C60C) against the thresholds.
GT_FUNCTION(0x088C0DCCu, classify_state_by_mode, Word, (Game &game, Ptr<Object_088BBA00_1> self, u32 flag_a, u32 flag_b, u32 flag_c, float angle, float angle2)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const Ptr<Object_088BB57C> info = self->state;
    const u32 mode = info->mode;
    const float small = float_of(0x3E8E38E4u);
    const float small_neg = float_of(0xBE8E38E4u);
    const float third = float_of(0x3F860A92u);

    if (mode == 1u) {
        u32 result = 1u;  // the mode value is also the default answer (v0 = s4)
        if (angle < angle2) {
            if (float_of(0x3F555556u) < self->f4.scale_object->limit) {
                result = 0u;
            } else {
                result = 2u;
            }
        } else if (flag_c != 0u) {
            result = 2u;
        }
        return result;
    }
    if (mode == 2u) {
        if (!(float_of(0x3F32B8C2u) <= angle) && !(self->f4.scale_object->limit <= float_of(0x41055556u))) {
            return 0u;
        }
        if (flag_b == 0u) {
            return 2u;
        }
        const Ptr<Object_088BBED4> owner = self->f1C;
        const u32 answer = call_virtual(game, owner, 0x18u, {owner, info->phase}).v0;
        if (answer != 0u) {
            const Ptr<Object_08865F04_2> first = self->f4.data_table;
            const u32 second = self->f4.index;
            const Ptr<Object_088BBED4> holder = self->f1C;
            const u32 byte0 = info->phase;
            const u32 byte1 = info->index;
            const Ptr<float> values = get_entry_data(game, first, second);
            const float measured_angle = get_curve_point_and_heading(game, holder, byte0, byte1, 0u, *values);
            const Ptr<Object_088BC000_result> model = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
            local_4 = measured_angle;
            local_0 = model->f704;
            const float measured = get_angle_difference(game, &local_4, &local_0);
            local_4 = measured;
            if (measured < 0.0f) local_4 = -measured;
            const float magnitude = local_4;
            if (third < magnitude) {
                return 1u;
            }
        }
        const float limit = self->f4.scale_object->limit;
        if (!(small <= limit) && !(limit <= small_neg)) {
            return 1u;
        }
        if (flag_a != 0u) {
            return 1u;
        }
        if (third < angle) {
            return 1u;
        }
        return 2u;
    }
    if (angle2 <= angle) {
        return 2u;
    }
    if (flag_a != 0u) {
        return 1u;
    }
    if (flag_b != 0u) {
        const float limit = self->f4.scale_object->limit;
        if (!(small <= limit) && !(limit <= small_neg)) {
            return 1u;
        }
    }
    if (flag_c != 0u && !(angle <= float_of(0x3F490FDBu))) {
        return 2u;
    }
    return mode;
}

} // namespace gt::game
