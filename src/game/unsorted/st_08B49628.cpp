// Structured rewrites of functions from 08B49628 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B49628 {

using namespace gt::game::structured;

namespace {

// Writes to out[0..2] twice the product of the matrix built from the quaternion [q0, q1, q2, q3] and the vector at `vector`.
// The vector is read again for each row, after the store of the row before: the output may be the input.
static void rotate_by_quaternion_864(Runtime &rt, u32 quaternion, u32 out, u32 vector) {
    const float q1 = float_at(rt, quaternion + 4u);
    const float q0 = float_at(rt, quaternion);
    const float q2 = float_at(rt, quaternion + 8u);
    const float q3 = float_at(rt, quaternion + 0xCu);
    const float half = 0.5f;
    const float q0q1 = psp_mul(q0, q1), q0q2 = psp_mul(q0, q2), q0q3 = psp_mul(q0, q3);
    const float q1q2 = psp_mul(q1, q2), q1q3 = psp_mul(q1, q3), q2q3 = psp_mul(q2, q3);
    const float q0q0 = psp_mul(q0, q0), q1q1 = psp_mul(q1, q1), q2q2 = psp_mul(q2, q2);
    const auto row = [&](u32 index, float m0, float m1, float m2) {
        const float x = float_at(rt, vector);
        const float y = float_at(rt, vector + 4u);
        const float z = float_at(rt, vector + 8u);
        const float sum = psp_mul(m0, x) + psp_mul(m1, y) + psp_mul(m2, z);
        put_float(rt, out + index * 4u, sum + sum);
    };
    row(0u, (half - q1q1) - q2q2, q0q1 - q2q3, q0q2 + q1q3);
    row(1u, q0q1 + q2q3, (half - q2q2) - q0q0, q1q2 - q0q3);
    row(2u, q0q2 - q1q3, q0q3 + q1q2, (half - q0q0) - q1q1);
}

} // namespace

// Calls 0x08B495F8 with 0 and 0xFFFF.
void func_08B49628(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B495F8u, {0u, 0xFFFFu});
}

// Rotates the four-float vector `input` by the quaternion's matrix into `out`; the fourth float is copied.
void func_08B4B4A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 quaternion = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 input = argument(ctx, 2);
    rotate_by_quaternion_864(rt, quaternion, out, input);
    put_float(rt, out + 0xCu, float_at(rt, input + 0xCu));
}

// Product of the two quaternions (four floats each, the scalar last) at `left` and `right`, written to `out`.
void func_08B4B7B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 left = argument(ctx, 1);
    const u32 right = argument(ctx, 2);
    const float left_x = float_at(rt, left), left_y = float_at(rt, left + 4u);
    const float left_z = float_at(rt, left + 8u), left_w = float_at(rt, left + 0xCu);
    const float right_x = float_at(rt, right), right_y = float_at(rt, right + 4u);
    const float right_z = float_at(rt, right + 8u), right_w = float_at(rt, right + 0xCu);
    const float x = psp_mul(right_w, left_x) + psp_mul(left_w, right_x) - psp_mul(right_y, left_z) + psp_mul(left_y, right_z);
    const float y = psp_mul(right_w, left_y) + psp_mul(left_w, right_y) + psp_mul(right_x, left_z) - psp_mul(left_x, right_z);
    const float z = psp_mul(left_x, right_y) - psp_mul(right_x, left_y) + psp_mul(right_w, left_z) + psp_mul(left_w, right_z);
    const float w = psp_mul(right_w, left_w) - psp_mul(left_x, right_x) - psp_mul(right_y, left_y) - psp_mul(left_z, right_z);
    put_float(rt, out + 0xCu, w);
    put_float(rt, out, x);
    put_float(rt, out + 4u, y);
    put_float(rt, out + 8u, z);
}

// 0x08B4B7B4(object, other, object): multiplies `object` in place by `other` on its left.
void func_08B4B864(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    tail_call(ctx, 0x08B4B7B4u, {object, argument(ctx, 1), object});
}

// Rotates the three-float vector `input` by the quaternion's matrix into `out`.
void func_08B4B86C(Runtime &rt, AllegrexContext &ctx) {
    rotate_by_quaternion_864(rt, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2));
}

// 0x08B4BA68(object, source, source).
void func_08B4BAA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    tail_call(ctx, 0x08B4BA68u, {argument(ctx, 0), source, source});
}

// 0x08B4BAB0(object, source, source).
void func_08B4BAF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    tail_call(ctx, 0x08B4BAB0u, {argument(ctx, 0), source, source});
}

// Copies to `out` the four words that 0x08B4D05C builds from `source` in a local.
void func_08B4D080(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 local = frame.at(0u);
    call(rt, ctx, 0x08B4D05Cu, {local, argument(ctx, 1)});
    const u32 field_8 = word(rt, local + 8u), field_4 = word(rt, local + 4u);
    const u32 field_C = word(rt, local + 0xCu), field_0 = word(rt, local);
    put(rt, out + 8u, field_8);
    put(rt, out, field_0);
    put(rt, out + 0xCu, field_C);
    put(rt, out + 4u, field_4);
}

// In the float array `values`: values[to] += scale * values[from], and the same two places further on. Gives &values[to].
void func_08B4D1BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 values = argument(ctx, 0);
    const u32 to = argument(ctx, 1);
    const u32 source = values + argument(ctx, 2) * 4u;
    const float scale = float_argument(ctx, 0);
    const u32 target = values + to * 4u;
    const float first = psp_mul(float_at(rt, source), scale);
    put_float(rt, target, float_at(rt, target) + first);
    const u32 second_target = values + (to + 2u) * 4u;
    const float second_source = float_at(rt, source + 8u);
    const float second_value = float_at(rt, second_target);
    put_float(rt, second_target, second_value + psp_mul(scale, second_source));
    give(ctx, target);
}

// 0x08B4E700(object, object).
void func_08B4E72C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    tail_call(ctx, 0x08B4E700u, {object, object});
}

// Returns the length of `vector` (0x08B4A744); unless it is 0, negates the vector and passes it to 0x08B4A6A0 with 1 / length.
void func_08B4F71C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const float length = call_float(rt, ctx, 0x08B4A744u, {vector});
    if (!(length == 0.0f)) {
        const float scale = 1.0f / length;
        const float x = -float_at(rt, vector);
        const float y = -float_at(rt, vector + 4u);
        const float z = -float_at(rt, vector + 8u);
        put_float(rt, vector, x);
        put_float(rt, vector + 4u, y);
        put_float(rt, vector + 8u, z);
        call(rt, ctx, 0x08B4A6A0u, {vector}, {scale});
    }
    give_float(ctx, length);
}

// Writes to `out` the quaternion that turns the vector `from` into `to`: identity when they are all but equal, else an axis
// and an angle given to 0x08B4BB00.
void func_08B4FE74(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 from = argument(ctx, 1);
    const u32 to = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    const float cosine_plus_one = call_float(rt, ctx, 0x08B4A9A0u, {from, to}) + 1.0f;
    if (float_of(0x3FFFFCB9u) < cosine_plus_one) {
        put_float(rt, out + 0xCu, 1.0f);
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        put(rt, out + 8u, 0u);
        return;
    }
    const u32 axis = frame.at(0xCu);
    float angle;
    if (0.0f < cosine_plus_one) {
        const u32 cross = frame.at(0x18u);
        call(rt, ctx, 0x08B4A9D0u, {cross, from, to});
        const u32 x = word(rt, cross), y = word(rt, cross + 4u);
        put(rt, axis, x);
        const u32 z = word(rt, cross + 8u);
        put(rt, axis + 4u, y);
        put(rt, axis + 8u, z);
        const float square = call_float(rt, ctx, 0x08B4A720u, {axis});
        call(rt, ctx, 0x08B4A5E8u, {axis}, {1.0f / std::sqrt(square)});
        float cosine = call_float(rt, ctx, 0x08B4A9A0u, {from, to});
        if (cosine < -1.0f) {
            cosine = -1.0f;
        } else if (!(cosine < 1.0f)) {
            cosine = 1.0f;
        }
        angle = call_float(rt, ctx, 0x08B49F3Cu, {}, {cosine});
    } else {
        // Opposite (or NaN): any axis across `to`, half a turn.
        const u32 reference = frame.at(0u);
        put_float(rt, reference + 8u, 0.0f);
        put_float(rt, reference + 4u, 0.0f);
        put_float(rt, reference, 1.0f);
        call(rt, ctx, 0x08B4F678u, {axis, to, reference});
        angle = float_of(0x40490FDBu);
    }
    call(rt, ctx, 0x08B4BB00u, {out, axis}, {angle});
}

} // namespace st_08B49628
} // namespace gt::game

GT_DECOMP(0x08B49628u, gt::game::st_08B49628::func_08B49628, gt::ReturnKind::Word);
GT_DECOMP(0x08B4B4A0u, gt::game::st_08B49628::func_08B4B4A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B4B7B4u, gt::game::st_08B49628::func_08B4B7B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B4B864u, gt::game::st_08B49628::func_08B4B864, gt::ReturnKind::Word);
GT_DECOMP(0x08B4B86Cu, gt::game::st_08B49628::func_08B4B86C, gt::ReturnKind::Word);
GT_DECOMP(0x08B4BAA8u, gt::game::st_08B49628::func_08B4BAA8, gt::ReturnKind::Word);
GT_DECOMP(0x08B4BAF8u, gt::game::st_08B49628::func_08B4BAF8, gt::ReturnKind::Void);
GT_DECOMP(0x08B4D080u, gt::game::st_08B49628::func_08B4D080, gt::ReturnKind::Void);
GT_DECOMP(0x08B4D1BCu, gt::game::st_08B49628::func_08B4D1BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B4E72Cu, gt::game::st_08B49628::func_08B4E72C, gt::ReturnKind::Word);
GT_DECOMP(0x08B4F71Cu, gt::game::st_08B49628::func_08B4F71C, gt::ReturnKind::Float);
GT_DECOMP(0x08B4FE74u, gt::game::st_08B49628::func_08B4FE74, gt::ReturnKind::Word);
