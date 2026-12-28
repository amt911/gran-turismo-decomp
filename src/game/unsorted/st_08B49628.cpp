// Structured rewrites of functions from 08B49628 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08B49628
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B49628;

// Calls 0x08B495F8 with 0 and 0xFFFF.
GT_FUNCTION(0x08B49628u, func_08B49628, Word, (Game &game)) {
    return func_08B495F8(game, 0u, 0xFFFFu);
}

// 0x08B4B7B4(object, other, object): multiplies `object` in place by `other` on its left.
GT_FUNCTION(0x08B4B864u, func_08B4B864, Void, (Game &game, Ptr<Vector4> object, Ptr<Vector4> a1)) {
    func_08B4B7B4(game, object, a1, object);
}

// 0x08B4BA68(object, source, source).
GT_FUNCTION(0x08B4BAA8u, func_08B4BAA8, Void, (Game &game, Ptr<Vector4> a0, Ptr<Object_08B4BA68_1> source)) {
    func_08B4BA68(game, a0, source, address_of(source->f0));
}

// 0x08B4BAB0(object, source, source).
GT_FUNCTION(0x08B4BAF8u, func_08B4BAF8, Void, (Game &game, Ptr<Vector4> a0, Ptr<Object_08B4BAB0_1> source)) {
    func_08B4BAB0(game, a0, source, address_of(source->f0));
}

// Copies to `out` the four words that 0x08B4D05C builds from `source` in a local.
GT_FUNCTION(0x08B4D080u, func_08B4D080, Void, (Game &game, Ptr<Object_08B4D080> out, Ptr<Vector4> a1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4D05C(game, local, a1);
    const u32 field_8 = word(game, local + 8u);
    const u32 field_4 = word(game, local + 4u);
    const u32 field_C = word(game, local + 0xCu);
    const u32 field_0 = word(game, local);
    out->f8 = field_8;
    out->f0 = field_0;
    out->fC = field_C;
    out->f4 = field_4;
}

// 0x08B4E700(object, object).
GT_FUNCTION(0x08B4E72Cu, func_08B4E72C, Void, (Game &game, u32 object)) {
    func_08B4E700(game, object, object);
}

// Returns the length of `vector` (0x08B4A744); unless it is 0, negates the vector and passes it to 0x08B4A6A0 with 1 / length.
GT_FUNCTION(0x08B4F71Cu, func_08B4F71C, Void, (Game &game, Ptr<Vector4> vector)) {
    Frame frame(game, 0x20u);
    const float length = func_08B4A744(game, vector);
    if (!(length == 0.0f)) {
        const float scale = 1.0f / length;
        const float x = -vector->x;
        const float y = -vector->y;
        const float z = -vector->z;
        vector->x = x;
        vector->y = y;
        vector->z = z;
        func_08B4A6A0(game, address_of(vector->x), scale);
    }
}

// Writes to `out` the quaternion that turns the vector `from` into `to`: identity when they are all but equal, else an axis
// and an angle given to 0x08B4BB00.
GT_FUNCTION(0x08B4FE74u, func_08B4FE74, Void, (Game &game, Ptr<Vector4> out, Ptr<Vector3> from, Ptr<Vector3> to)) {
    Frame frame(game, 0x60u);
    const float cosine_plus_one = func_08B4A9A0(game, from, to) + 1.0f;
    if (float_of(0x3FFFFCB9u) < cosine_plus_one) {
        out->w = 1.0f;
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return;
    }
    const u32 axis = frame.at(0xCu);
    float angle;
    if (0.0f < cosine_plus_one) {
        const u32 cross = frame.at(0x18u);
        func_08B4A9D0(game, cross, from, to);
        const u32 x = word(game, cross);
        const u32 y = word(game, cross + 4u);
        put(game, axis, x);
        const u32 z = word(game, cross + 8u);
        put(game, axis + 4u, y);
        put(game, axis + 8u, z);
        const float square = func_08B4A720(game, axis);
        func_08B4A5E8(game, axis, 1.0f / std::sqrt(square));
        float cosine = func_08B4A9A0(game, from, to);
        if (cosine < -1.0f) {
            cosine = -1.0f;
        } else if (!(cosine < 1.0f)) {
            cosine = 1.0f;
        }
        angle = func_08B49F3C(game, cosine);
    } else {
        // Opposite (or NaN): any axis across `to`, half a turn.
        const u32 reference = frame.at(0u);
        put_float(game, reference + 8u, 0.0f);
        put_float(game, reference + 4u, 0.0f);
        put_float(game, reference, 1.0f);
        func_08B4F678(game, axis, to, reference);
        angle = float_of(0x40490FDBu);
    }
    func_08B4BB00(game, out, axis, angle);
}

} // namespace gt::game
