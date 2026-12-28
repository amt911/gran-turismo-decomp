// Functions from 08B4C000 on, in address order.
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
GT_FUNCTION(0x08B4C068u, func_08B4C068, Void, (Game &game, Ptr<Vector4> quaternion, float f0)) {
    const float half = hot::psp_mul(f0, 0.5f);
    const Frame frame(game, 0x20u);
    func_08B498AC(game, frame.at(0x0u), frame.at(0x4u), half);
    const float s = float_at(game, frame.at(0x0u));
    const float c = float_at(game, frame.at(0x4u));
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

// func_08B4C0F8(out, f12 = a, f13 = b): func_08B498AC gives (s1, c1) for a * 0.5 and (s2, c2) for b * 0.5 in a frame;
// out = (s1 * c2, c1 * s2, -(s1 * s2), c2 * c1), stored at +0, +0xC, +4, +8 in the original's order.
GT_FUNCTION(0x08B4C0F8u, func_08B4C0F8, Void, (Game &game, Ptr<Vector4> out, float f0, float b)) {
    float kept_f0 = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    const float next_f0 = hot::psp_mul(f0, 0.5f);
    Frame frame(game, 0x30u);
    func_08B498AC(game, frame.at(0u), frame.at(4u), next_f0);
    const float next_f0_2 = hot::psp_mul(b, 0.5f);
    func_08B498AC(game, frame.at(8u), frame.at(0xCu), next_f0_2);
    const float s1 = float_at(game, frame.at(0u)), c1 = float_at(game, frame.at(4u));
    const float s2 = float_at(game, frame.at(8u)), c2 = float_at(game, frame.at(0xCu));
    kept_f3 = -hot::psp_mul(s1, s2);
    kept_f2 = hot::psp_mul(s1, c2);
    kept_f0 = hot::psp_mul(c2, c1);
    kept_f1 = hot::psp_mul(c1, s2);
    out->x = kept_f2;
    out->w = kept_f0;
    out->y = kept_f1;
    out->z = kept_f3;
}

GT_FUNCTION(0x08B4C188u, func_08B4C188, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C0F8(game, local, f0, f1);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4C1BCu, func_08B4C1BC, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C0F8(game, local, f0, f1);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4C27Cu, func_08B4C27C, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C1F0(game, local, f0, f1);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4C2B0u, func_08B4C2B0, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C1F0(game, local, f0, f1);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4C374u, func_08B4C374, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C2E4(game, local, f0, f1);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4C3A8u, func_08B4C3A8, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C2E4(game, local, f0, f1);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4C468u, func_08B4C468, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C3DC(game, local, f0, f1);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4C49Cu, func_08B4C49C, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C3DC(game, local, f0, f1);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4C560u, func_08B4C560, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C4D0(game, local, f0, f1);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4C594u, func_08B4C594, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C4D0(game, local, f0, f1);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4C654u, func_08B4C654, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C5C8(game, local, f0, f1);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4C688u, func_08B4C688, Void, (Game &game, Ptr<Vector4> self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C5C8(game, local, f0, f1);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4C79Cu, func_08B4C79C, Void, (Game &game, Ptr<Vector4> self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C6BC(game, local, f0, f1, f2);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4C7D0u, func_08B4C7D0, Void, (Game &game, Ptr<Vector4> self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C6BC(game, local, f0, f1, f2);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4C8E4u, func_08B4C8E4, Void, (Game &game, Ptr<Vector4> self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    func_08B4C804(game, frame.at(0u), f0, f1, f2);
    func_08B4B858(game, self, frame.at(0u));
}

GT_FUNCTION(0x08B4C918u, func_08B4C918, Void, (Game &game, Ptr<Vector4> self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C804(game, local, f0, f1, f2);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4CA2Cu, func_08B4CA2C, Void, (Game &game, Ptr<Vector4> self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    func_08B4C94C(game, frame.at(0u), f0, f1, f2);
    func_08B4B858(game, self, frame.at(0u));
}

GT_FUNCTION(0x08B4CA60u, func_08B4CA60, Void, (Game &game, Ptr<Vector4> self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C94C(game, local, f0, f1, f2);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4CB74u, func_08B4CB74, Void, (Game &game, Ptr<Vector4> self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    func_08B4CA94(game, frame.at(0u), f0, f1, f2);
    func_08B4B858(game, self, frame.at(0u));
}

GT_FUNCTION(0x08B4CBA8u, func_08B4CBA8, Void, (Game &game, Ptr<Vector4> self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4CA94(game, local, f0, f1, f2);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4CCBCu, func_08B4CCBC, Void, (Game &game, Ptr<Vector4> self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    func_08B4CBDC(game, frame.at(0u), f0, f1, f2);
    func_08B4B858(game, self, frame.at(0u));
}

GT_FUNCTION(0x08B4CCF0u, func_08B4CCF0, Void, (Game &game, Ptr<Vector4> self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4CBDC(game, local, f0, f1, f2);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4CE04u, func_08B4CE04, Void, (Game &game, Ptr<Vector4> self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    func_08B4CD24(game, frame.at(0u), f0, f1, f2);
    func_08B4B858(game, self, frame.at(0u));
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B4CE38 (a0 = quaternion, f12 / f13 / f14 = three angles): 0x08B4CD24 builds a quaternion in the frame from the
// angles and 0x08B4B864 multiplies a0 by it in place; v0 is that call's answer.
GT_FUNCTION(0x08B4CE38u, func_08B4CE38, Void, (Game &game, Ptr<Vector4> self, float first, float second, float third)) {
    Frame frame(game, 0x20u);
    func_08B4CD24(game, frame.at(0u), first, second, third);
    func_08B4B864(game, self, frame.at(0u));
}

// Whether two nine-float records are equal.
GT_FUNCTION(0x08B4CE6Cu, func_08B4CE6C, Word, (Game &game, Ptr<Object_08B4CE6C> left, Ptr<Object_08B4CE6C_1> right)) {
    const bool equal = left->f0 == right->f0 &&
                       left->fC == right->fC &&
                       left->f18 == right->f18 &&
                       left->f4 == right->f4 &&
                       left->f10 == right->f10 &&
                       left->f1C == right->f1C &&
                       left->f8 == right->f8 &&
                       left->f14 == right->f14 &&
                       left->f20 == right->f20;
    return equal ? 1u : 0u;
}

// Copies four words, if there is a source.
GT_FUNCTION(0x08B4CF50u, func_08B4CF50, Void, (Game &game, Ptr<Object_08B4CF50> target, Ptr<Object_08B4CF50_1> source)) {
    if (source == 0u) return;
    const u32 x = source->f0;
    const u32 z = source->f8;
    const u32 y = source->f4;
    const u32 w = source->fC;
    target->f0 = x;
    target->fC = w;
    target->f8 = z;
    target->f4 = y;
}

// Copies a 3x3 matrix (a1 may be null).
GT_FUNCTION(0x08B4CF80u, func_08B4CF80, Void, (Game &game, Ptr<Object_08B4CF80> out, Ptr<Object_08B4CF80_1> in)) {
    if (in == 0u) return;
    const u32 m0 = in->f0;
    const u32 m3 = in->fC;
    const u32 m6 = in->f18;
    const u32 m1 = in->f4;
    const u32 m4 = in->f10;
    const u32 m7 = in->f1C;
    const u32 m2 = in->f8;
    const u32 m5 = in->f14;
    const u32 m8 = in->f20;
    out->f0 = m0;
    out->f20 = m8;
    out->fC = m3;
    out->f18 = m6;
    out->f4 = m1;
    out->f10 = m4;
    out->f1C = m7;
    out->f8 = m2;
    out->f14 = m5;
}

// 0x08B4CFD8 (a0 = the destination 2x2, a1 = the left matrix, a2 = the right matrix; each as +0, +4, +8, +0xC):
// dst = left * right, row by row, the inputs re-read for every element (they may alias the destination); f0 = dst +0xC.
GT_FUNCTION(0x08B4CFD8u, func_08B4CFD8, Void, (Game &game, Ptr<Vector4> destination, Ptr<Vector4> left, Ptr<Vector4> right)) {
    float kept_f0 = 0.0f;
    destination->x = left->x * right->x + left->z * right->y;
    destination->z = left->x * right->z + left->z * right->w;
    destination->y = left->y * right->x + left->w * right->y;
    kept_f0 = left->y * right->z + left->w * right->w;
    destination->w = kept_f0;
}

// Copy four floats from source into dest, swapping the middle two (dest+4 = source+8, dest+8 = source+4).
GT_FUNCTION(0x08B4D05Cu, func_08B4D05C, Void, (Game &game, Ptr<Object_08B4D05C> dest, Ptr<Vector4> source)) {
    dest->f0 = bits_of(source->x);
    dest->f8 = bits_of(source->y);
    dest->f4 = bits_of(source->z);
    const float w = source->w;
    dest->fC = bits_of(w);
}

// func_08B4D0C8(v): swaps the floats at v + 4 and v + 8 (f0 / f1 keep the two loaded values).
GT_FUNCTION(0x08B4D0C8u, func_08B4D0C8, Void, (Game &game, Ptr<Object_08B4D0C8> v)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f0 = v->f8;
    kept_f1 = v->f4;
    v->f4 = kept_f0;
    v->f8 = kept_f1;
}

// Adds two elements of a float array into another pair (stride 4).
GT_FUNCTION(0x08B4D0DCu, func_08B4D0DC, Void, (Game &game, Ptr<float> base, u32 a1, u32 a2)) {
    const Ptr<float> to = address_of(base[a1]);
    const float addend = base[a2];
    const float value = *to;
    const Ptr<float> second = address_of(base[a1 + 0x2u]);
    *to = value + addend;
    const float other = base[a2 + 2u];
    *second += other;
}

// Adds one 2D point of an array to another.
GT_FUNCTION(0x08B4D11Cu, func_08B4D11C, Void, (Game &game, Ptr<Object_08B4D11C> base, u32 a1, u32 a2)) {
    const Ptr<Object_08B4D11C> to = base + a1 * 8u;
    const Ptr<Object_08B4D11C> from = base + a2 * 8u;
    const float addend = from->f0;
    const float value = to->f0;
    const Ptr<float> second = address_of(base[a1].f4);
    to->f0 = value + addend;
    const float other = from->f4;
    *second += other;
}

// Scales elements index and index + 2.
GT_FUNCTION(0x08B4D15Cu, func_08B4D15C, Void, (Game &game, Ptr<float> a0, u32 a1, float scale)) {
    const float value = a0[a1];
    const Ptr<float> second = address_of(a0[a1 + 2u]);
    a0[a1] = hot::psp_mul(value, scale);
    *second = hot::psp_mul(scale, *second);
}

// Scales both floats of one pair.
GT_FUNCTION(0x08B4D18Cu, func_08B4D18C, Void, (Game &game, Ptr<Object_08B4D18C> a0, u32 a1, float scale)) {
    const Ptr<Object_08B4D18C> first = a0 + (a1 << 3);
    const float value = first->f0;
    const Ptr<float> second = address_of(first->f4);
    first->f0 = hot::psp_mul(value, scale);
    *second = hot::psp_mul(scale, *second);
}

// Adds one 2D point of an array, scaled, to another.
GT_FUNCTION(0x08B4D204u, func_08B4D204, Void, (Game &game, Ptr<Object_08B4D204> base, u32 a1, u32 a2, float scale)) {
    const Ptr<Object_08B4D204> from = base + a2 * 8u;
    const float first = from->f0;
    const Ptr<Object_08B4D204> to = base + a1 * 8u;
    const float addend = hot::psp_mul(first, scale);
    const float value = to->f0;
    const Ptr<float> second = address_of(base[a1].f4);
    to->f0 = value + addend;
    const float next = from->f4;
    const float held = *second;
    *second = held + hot::psp_mul(scale, next);
}

// dst = B * A for two 3x3 float matrices (row-major): dst[3r+c] = B[3r]*A[c] + B[3r+1]*A[3+c] + B[3r+2]*A[6+c], summed left to right.
// Entries are stored column by column, each read just before its store, so dst may overlap a or b. Only NaN bits may differ.
GT_FUNCTION(0x08B4D24Cu, func_08B4D24C, Void, (Game &game, Ptr<float> dst, Ptr<float> a, Ptr<float> b)) {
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
GT_FUNCTION(0x08B4D400u, func_08B4D400, Void, (Game &game, Ptr<Object_08B4D400> self)) {
    const u32 at_0c = self->fC;
    const u32 at_18 = self->f18;
    const u32 at_1c = self->f1C;
    const u32 at_04 = self->f4;
    const u32 at_08 = self->f8;
    const u32 at_14 = self->f14;
    self->fC = at_04;
    self->f14 = at_1c;
    self->f18 = at_08;
    self->f4 = at_0c;
    self->f1C = at_14;
    self->f8 = at_18;
}

GT_FUNCTION(0x08B4D434u, func_08B4D434, Void, (Game &game, u32 destination, u32 source)) {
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
GT_FUNCTION(0x08B4D480u, func_08B4D480, Void, (Game &game, Ptr<float> dest, u32 source)) {
    Frame frame(game, 0x40u);
    func_08B4D434(game, frame.at(0u), source);
    for (unsigned i = 0; i < 9u; ++i) dest[i] = float_at(game, frame.at(4u * i));
}

// Adds the elements vb[0], vb[3], vb[6] to va[0], va[3], va[6].
GT_FUNCTION(0x08B4D4F0u, func_08B4D4F0, Void, (Game &game, Ptr<float> base, u32 index, u32 a2)) {
    const Ptr<float> first = address_of(base[index]);
    const Ptr<float> second = address_of(base[index + 3u]);
    const Ptr<float> third = address_of(base[index + 6u]);
    const float addend = base[a2];
    *first += addend;
    const float addend2 = base[a2 + 3u];
    *second += addend2;
    const float addend3 = base[a2 + 6u];
    *third += addend3;
}

// Adds one row of a three-wide matrix to another.
GT_FUNCTION(0x08B4D54Cu, func_08B4D54C, Void, (Game &game, Ptr<float> matrices, u32 a1, u32 a2)) {
    const u32 destination = a1 * 3u;
    const Ptr<float> first = address_of(matrices[destination]);
    const float x = matrices[a2 * 3u];
    *first += x;
    const Ptr<float> second = address_of(matrices[destination + 0x1u]);
    const float y = matrices[(a2 * 3u) + 1u];
    *second += y;
    const Ptr<float> third = address_of(matrices[destination + 0x2u]);
    const float z = matrices[(a2 * 3u) + 2u];
    *third += z;
}

// Scales three floats of a column (stride 3 words) by f12.
GT_FUNCTION(0x08B4D5B8u, func_08B4D5B8, Void, (Game &game, Ptr<float> base, u32 index, float scale)) {
    const Ptr<float> first = address_of(base[index]);
    const Ptr<float> second = address_of(base[index + 3u]);
    const Ptr<float> third = address_of(base[index + 6u]);
    *first = hot::psp_mul(*first, scale);
    *second = hot::psp_mul(scale, *second);
    *third = hot::psp_mul(scale, *third);
}

// Scales the three floats of vector `index` by f12.
GT_FUNCTION(0x08B4D600u, func_08B4D600, Void, (Game &game, Ptr<float> base, u32 a1, float scale)) {
    const u32 element = a1 * 3u;
    const Ptr<float> x = address_of(base[element]);
    const Ptr<float> y = address_of(base[element + 1u]);
    const Ptr<float> z = address_of(base[element + 2u]);
    *x = hot::psp_mul(*x, scale);
    *y = hot::psp_mul(scale, *y);
    *z = hot::psp_mul(scale, *z);
}

// 0x08B4D650 (a0 = a float array, a1 / a2 = element indices, f12 = a scale): adds the scaled element a2, its word at +3 and its word at +6 to
// the elements a1, a1 + 3 and a1 + 6; f0 ends as the last sum and v0 as the address of the a1 + 3 element.
GT_FUNCTION(0x08B4D650u, func_08B4D650, Void, (Game &game, Ptr<float> base, u32 a1, u32 a2, float f0)) {
    float kept_f0 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    const Ptr<float> target = address_of(base[a1]);
    const Ptr<float> third = address_of(base[a1 + 3u]);
    const Ptr<float> sixth = address_of(base[a1 + 6u]);
    kept_f1 = base[a2] * f0;
    kept_f0 = *target;
    kept_f0 = kept_f0 + kept_f1;
    *target = kept_f0;
    kept_f0 = base[a2 + 3u];
    kept_f1 = *third;
    kept_f0 = f0 * kept_f0;
    kept_f1 = kept_f1 + kept_f0;
    *third = kept_f1;
    kept_f2 = base[a2 + 6u];
    kept_f0 = *sixth;
    const float next_f0 = f0 * kept_f2;
    kept_f0 = kept_f0 + next_f0;
    *sixth = kept_f0;
}

// Adds a scaled row of a three-wide matrix to another.
GT_FUNCTION(0x08B4D6B8u, func_08B4D6B8, Void, (Game &game, Ptr<float> matrices, u32 a1, u32 a2, float scale)) {
    const u32 destination = a1 * 3u;
    const Ptr<float> first = address_of(matrices[destination]);
    const float x = hot::psp_mul(matrices[a2 * 3u], scale);
    *first += x;
    const Ptr<float> second = address_of(matrices[destination + 0x1u]);
    const float y = matrices[(a2 * 3u) + 1u];
    const float old_y = *second;
    *second = old_y + hot::psp_mul(scale, y);
    const Ptr<float> third = address_of(matrices[destination + 0x2u]);
    const float z = matrices[(a2 * 3u) + 2u];
    const float old_z = *third;
    *third = old_z + hot::psp_mul(scale, z);
}

// out = a1 * a2: three columns of the product of two 4x4 float matrices (rows 0x10 apart in a1), and a1's last column copied.
GT_FUNCTION(0x08B4D730u, func_08B4D730, Void, (Game &game, u32 out, Ptr<float> left, Ptr<Vector3> right)) {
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

// 0x08B4D994 (a0 = out 4x4, a1 = A, a2 = B): out = A(transposed) * B over the top 3x3, row 3 copied from A. Every product
// is a `mul.s` (psp_mul keeps the PSP's inf*0 NaN and no FMA contraction reorders it) and every sum is the original's
// left-to-right `add.s`. v0 ends as the raw word of A[12]: the copy loop's last `lw v0, 0x30($sp)` loads it from the
// stack buffer, which holds exactly that loaded float.
GT_FUNCTION(0x08B4D994u, func_08B4D994, Word, (Game &game, Ptr<Object_08B4D994> out, Ptr<Object_08B4D994_1> a, Ptr<Object_08B4D994_2> b)) {
    Frame frame(game, 0x70u);
    const float a0 = a->f0;
    const float a1 = a->f4;
    const float a2 = a->f8;
    const float a3 = a->fC;
    const float a4 = a->f10;
    const float a5 = a->f14;
    const float a6 = a->f18;
    const float a7 = a->f1C;
    const float a8 = a->f20;
    const float a9 = a->f24;
    const float a10 = a->f28;
    const float a11 = a->f2C;
    const float a12 = a->f30;
    const float a13 = a->f34;
    const float a14 = a->f38;
    const float a15 = a->f3C;
    const float b0 = b->f0;
    const float b1 = b->f4;
    const float b2 = b->f8;
    const float b4 = b->f10;
    const float b5 = b->f14;
    const float b6 = b->f18;
    const float b8 = b->f20;
    const float b9 = b->f24;
    const float b10 = b->f28;
    // Column 0: (A0*B0 + A4*B1) + A8*B2, and its three row siblings.
    const float o0 = hot::psp_mul(a0, b0) + hot::psp_mul(a4, b1) + hot::psp_mul(a8, b2);
    const float o1 = hot::psp_mul(a1, b0) + hot::psp_mul(a5, b1) + hot::psp_mul(a9, b2);
    const float o2 = hot::psp_mul(a2, b0) + hot::psp_mul(a6, b1) + hot::psp_mul(a10, b2);
    const float o3 = hot::psp_mul(a3, b0) + hot::psp_mul(a7, b1) + hot::psp_mul(a11, b2);
    // Column 1.
    const float o4 = hot::psp_mul(a0, b4) + hot::psp_mul(a4, b5) + hot::psp_mul(a8, b6);
    const float o5 = hot::psp_mul(a1, b4) + hot::psp_mul(a5, b5) + hot::psp_mul(a9, b6);
    const float o6 = hot::psp_mul(a2, b4) + hot::psp_mul(a6, b5) + hot::psp_mul(a10, b6);
    const float o7 = hot::psp_mul(a3, b4) + hot::psp_mul(a7, b5) + hot::psp_mul(a11, b6);
    // Column 2.
    const float o8 = hot::psp_mul(a0, b8) + hot::psp_mul(a4, b9) + hot::psp_mul(a8, b10);
    const float o9 = hot::psp_mul(a1, b8) + hot::psp_mul(a5, b9) + hot::psp_mul(a9, b10);
    const float o10 = hot::psp_mul(a2, b8) + hot::psp_mul(a6, b9) + hot::psp_mul(a10, b10);
    const float o11 = hot::psp_mul(a3, b8) + hot::psp_mul(a7, b9) + hot::psp_mul(a11, b10);
    out->f0 = o0;
    out->f4 = o1;
    out->f8 = o2;
    out->fC = o3;
    out->f10 = o4;
    out->f14 = o5;
    out->f18 = o6;
    out->f1C = o7;
    out->f20 = o8;
    out->f24 = o9;
    out->f28 = o10;
    out->f2C = o11;
    out->f30 = a12;
    out->f34 = a13;
    out->f38 = a14;
    out->f3C = a15;
    return std::bit_cast<u32>(a12);
}

// 0x08B4DBC4 (a0 = the first matrix, also the destination, a1 = the second): composes the two 3 x 4 row-major
// matrices in place, out(i, j) = (a1(i,0) * a0(0,j) + a1(i,1) * a0(1,j)) + a1(i,2) * a0(2,j) for the rows i = 0..2
// and columns j = 0..3, each term in that order in single precision (a1's fourth column and a0's fourth row are
// never read). The twelve results are built on the frame and copied back four words at a time; f20-f30 and s0-s7
// are preserved.
GT_FUNCTION(0x08B4DBC4u, func_08B4DBC4, Void, (Game &game, Ptr<Object_08B4DBC4> self, u32 other)) {
    Frame frame(game, 0x60u);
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
GT_FUNCTION(0x08B4DDD4u, func_08B4DDD4, Void, (Game &game, Ptr<Object_08B4DDD4> matrix, Ptr<Object_08B4DDD4_1> other)) {
    const float x = other->f30, y = other->f34, z = other->f38;
    float row[4];
    for (u32 column = 0; column < 4; ++column) {
        const u32 offset = column * 4u;
        const float along_x = hot::psp_mul(float_at(game, matrix + offset), x);
        const float along_y = hot::psp_mul(float_at(game, matrix + 0x10u + offset), y);
        const float along_z = hot::psp_mul(float_at(game, matrix + 0x20u + offset), z);
        row[column] = ((along_x + along_y) + along_z) + float_at(game, matrix + 0x30u + offset);
    }
    matrix->f30 = row[0];
    matrix->f3C = row[3];
    matrix->f34 = row[1];
    matrix->f38 = row[2];
}

// Sum of the four floats at +0, +0x14, +0x28, +0x3C, added in that order.
GT_FUNCTION(0x08B4DE94u, func_08B4DE94, Float, (Game &game, Ptr<Object_08B4DE94> self)) {
    const float a = self->f0;
    const float b = self->f14;
    const float c = self->f28;
    const float d = self->f3C;
    return ((a + b) + c) + d;
}

// The sum of the sixteen elements of a 4x4 matrix, column by column.
GT_FUNCTION(0x08B4DEB4u, func_08B4DEB4, Float, (Game &game, Ptr<float> matrix)) {
    float sum = *matrix;
    for (const u32 offset : {0x10u, 0x20u, 0x30u, 0x4u, 0x14u, 0x24u, 0x34u, 0x8u, 0x18u, 0x28u, 0x38u, 0xCu, 0x1Cu, 0x2Cu, 0x3Cu})
        sum = sum + float_at(game, matrix + offset);
    return sum;
}

// Sum of the squares of a 4x4 matrix, column by column.
GT_FUNCTION(0x08B4DF34u, func_08B4DF34, Float, (Game &game, Ptr<float> matrix)) {
    const float first = *matrix;
    float sum = hot::psp_mul(first, first);
    for (const u32 offset : {0x10u, 0x20u, 0x30u, 0x4u, 0x14u, 0x24u, 0x34u, 0x8u, 0x18u, 0x28u, 0x38u, 0xCu, 0x1Cu, 0x2Cu, 0x3Cu}) {
        const float value = float_at(game, matrix + offset);
        sum += hot::psp_mul(value, value);
    }
    return sum;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B4DFF4 (a0 = a 4x4 matrix of floats at +0x00..+0x3C): recompute it in place. The corner products are
// multiplied and subtracted as the asm does (neg.s on three inputs, mul.s five times), then +0x10 / +0x20 / +0x04 /
// +0x08 / +0x18 / +0x24 receive the words that were at +0x04 / +0x08 / +0x10 / +0x20 / +0x24 / +0x18, and +0x30 /
// +0x34 / +0x38 receive the computed values. No calls, no branches, v0 untouched.
GT_FUNCTION(0x08B4DFF4u, func_08B4DFF4, Void, (Game &game, Ptr<Object_08B4DFF4> matrix)) {
    const float m00 = matrix->f0;
    const float m04 = matrix->f4;
    const float m08 = matrix->f8;
    const float m10 = matrix->f10;
    const float m14 = matrix->f14;
    const float m18 = matrix->f18;
    const float m20 = matrix->f20;
    const float m24 = matrix->f24;
    const float m28 = matrix->f28;
    const float m30 = matrix->f30;
    const float m34 = matrix->f34;
    const float m38 = matrix->f38;
    // The asm's f-register use, in order: f12 = m10, f13 = m20, f2 = -m00, f1 = -m10, f4 = -m20, f0 = m30,
    // f5 = m34, f10 = m04, f11 = m24, f6 = m14, f3 = m38, f8 = m08, f9 = m18, f1 = m28.
    const float f4 = hot::psp_mul(m30, -m20);
    const float f2 = hot::psp_mul(-m00, m30);
    const float f6 = hot::psp_mul(m34, m14);
    const float f0 = hot::psp_mul(m30, -m10);
    const float f7 = hot::psp_mul(m34, m24);
    const float f5 = hot::psp_mul(m04, m34);
    const float f2b = f2 - f5;
    const float f0b = f0 - f6;
    const float f1b = hot::psp_mul(m38, m28);
    const float f5b = hot::psp_mul(m08, m38);
    const float f4b = f4 - f7;
    const float f3b = hot::psp_mul(m38, m18);
    matrix->f10 = m04;
    matrix->f20 = m08;
    const float final_30 = f2b - f5b;
    const float final_38 = f4b - f1b;
    const float final_34 = f0b - f3b;
    matrix->f38 = final_38;
    matrix->f30 = final_30;
    matrix->f4 = m10;
    matrix->f24 = m18;
    matrix->f34 = final_34;
    matrix->f8 = m20;
    matrix->f18 = m24;
}

// Adds one column of a 4x4 matrix to another.
GT_FUNCTION(0x08B4E094u, func_08B4E094, Void, (Game &game, Ptr<float> matrix, u32 column, u32 a2)) {
    const Ptr<float> first = address_of(matrix[column]);
    const float x = matrix[a2];
    *first += x;
    const Ptr<float> second = address_of(matrix[column + 0x4u]);
    const float y = matrix[a2 + 4u];
    *second += y;
    const Ptr<float> third = address_of(matrix[column + 0x8u]);
    const float z = matrix[a2 + 8u];
    *third += z;
    const Ptr<float> fourth = address_of(matrix[column + 0xCu]);
    const float w = matrix[a2 + 12u];
    *fourth += w;
}

// Adds one row of a 4x4 matrix to another.
GT_FUNCTION(0x08B4E10Cu, func_08B4E10C, Void, (Game &game, Ptr<Object_08B4E10C> matrix, u32 row, u32 a2)) {
    const Ptr<Vector4> source = address_of(matrix->f0[a2]);
    const Ptr<Vector4> first = address_of(matrix->f0[row]);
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
GT_FUNCTION(0x08B4E188u, func_08B4E188, Void, (Game &game, Ptr<float> matrix, u32 column, float scale)) {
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
GT_FUNCTION(0x08B4E1E8u, func_08B4E1E8, Void, (Game &game, Ptr<Object_08B4E1E8> matrix, u32 row, float scale)) {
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
GT_FUNCTION(0x08B4E2D4u, func_08B4E2D4, Void, (Game &game, Ptr<Vector4> base, u32 a1, u32 a2, float factor)) {
    const Ptr<Vector4> destination = (a1 << 4) + base;
    const Ptr<Vector4> source = (a2 << 4) + base;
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

// func_08B4E360(out = a0, fov = f12, aspect = f13, near = f14, far = f15): the perspective projection matrix: t = func_08B49F68(fov / 2) * near, the corner values of the frustum (t, -t, t * aspect...) as the asm
// computes them, written to out in the order of the original (the fourth column is 0, 0, -1, 0; the unused words 0). The temporaries keep the asm's register names.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B4E360u, func_08B4E360, Void, (Game &game, Ptr<Object_0886CBE8_1> out, float f0_given, float f22, float f21, float f20)) {
    float f12 = hot::psp_mul(f0_given, float_of(0x3F000000u));
    Frame frame(game, 0x20u);
    float f0 = func_08B49F68(game, f12);
    f0 = hot::psp_mul(f0, f21);
    float f3 = 1.0f;
    float f5 = f20 - f21;
    float f2 = float_of(0xC0000000u);
    float f1 = -f0;
    const float f7 = hot::psp_mul(f0, f22);
    f5 = f3 / f5;
    f2 = hot::psp_mul(f20, f2);
    f22 = hot::psp_mul(f1, f22);
    float f4 = f0 - f1;
    f20 = f21 + f20;
    f0 = f0 + f1;
    const float f6 = f7 - f22;
    f4 = f3 / f4;
    f2 = hot::psp_mul(f21, f2);
    f20 = -f20;
    f3 = f3 / f6;
    f21 = f21 + f21;
    f22 = f22 + f7;
    f1 = float_of(0xBF800000u);
    out->f2C = f1;
    out->f3C = 0.0f;
    out->f10.f0 = 0.0f;
    out->f30.f0[0u] = 0.0f;
    out->f4 = 0.0f;
    f2 = hot::psp_mul(f5, f2);
    f5 = hot::psp_mul(f5, f20);
    out->f30.f0[1u] = 0.0f;
    out->f28 = f5;
    f0 = hot::psp_mul(f4, f0);
    f4 = hot::psp_mul(f4, f21);
    out->f30.f0[2u] = f2;
    f22 = hot::psp_mul(f3, f22);
    f3 = hot::psp_mul(f3, f21);
    out->f10.f4 = f4;
    out->f0 = f3;
    out->f20 = f22;
    out->f24 = f0;
    out->f8 = 0.0f;
    out->f10.f8 = 0.0f;
    out->fC = 0.0f;
    out->f1C = 0.0f;
}

// out = the 3x3 matrix of products of two vectors' components, stored by columns.
GT_FUNCTION(0x08B4E468u, func_08B4E468, Void, (Game &game, u32 out, u32 a, u32 b)) {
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
GT_FUNCTION(0x08B4E4FCu, func_08B4E4FC, Word, (Game &game, u32 matrix, float f0, float f1, float f2, float f3)) {
    const u32 angle = std::bit_cast<u32>(f3);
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
    vfpu::load_quad(game.rt, game.ctx, 1u, 0x08CB69C0u);
    vfpu::unary(game.ctx, 1u, 8u, 8u, 2u);
    const u32 axis_x = std::bit_cast<u32>(f0);
    vfpu::scale(game.ctx, 72u, 8u, 64u, 2u);
    const u32 axis_y = std::bit_cast<u32>(f1);
    vfpu::float_to_int(game.ctx, 17u, 72u, 72u, 0u, 2u);
    const u32 axis_z = std::bit_cast<u32>(f2);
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
GT_FUNCTION(0x08B4E628u, func_08B4E628, Word, (Game &game, u32 a0, float f0, float f1, float f2, float f3)) {
    return func_08B4E4FC(game, a0, f0, f1, f2, f3);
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
GT_FUNCTION(0x08B4E660u, func_08B4E660, Word, (Game &game, Ptr<float> left, Ptr<float> right)) {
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
GT_FUNCTION(0x08B4E6BCu, func_08B4E6BC, Void, (Game &game, Ptr<Vector4> out, Ptr<Object_08B4E6BC_1> a, Ptr<Object_08B4E6BC_2> b)) {
    const float b0 = b->f0;
    out->x = hot::psp_mul(a->f0, b0);
    const float b1 = b->f4;
    out->z = hot::psp_mul(a->f0, b1);
    const float again = b->f0;
    out->y = hot::psp_mul(a->f4, again);
    const float a1 = a->f4;
    out->w = hot::psp_mul(a1, b->f4);
}

// 0x08B4E700: copies the matrix at a1 to a0 transposed.
GT_FUNCTION(0x08B4E700u, func_08B4E700, Void, (Game &game, u32 target, u32 source)) {
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 0u, column, source + 16u * column);
    for (unsigned row = 0u; row < 4u; ++row) vfpu::store_quad(game.rt, game.ctx, 0x20u + 0u * 4u + row, target + 16u * row);
}

// func_08B4E724: tail jump to func_08B4E700 with the caller's registers.
GT_FUNCTION(0x08B4E724u, func_08B4E724, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B4E700(game, a0, a1);
}

// func_08B4E734(to, from): copies a 4x4 matrix through VFPU M000 (left loaded), stored C030, C000, C010, C020.
GT_FUNCTION(0x08B4E734u, func_08B4E734, Void, (Game &game, u32 to, u32 from)) {
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, column, from + 0x10u * column);
    vfpu::store_quad(game.rt, game.ctx, 3u, to + 0x30u);
    vfpu::store_quad(game.rt, game.ctx, 0u, to);
    vfpu::store_quad(game.rt, game.ctx, 1u, to + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 2u, to + 0x20u);
}

// 0x08B4E878 (a0 = out, a1 = matrix, a2 = vector): 0x08B4E734(out, matrix, vector), then each of out's +0x30..+0x3C is
// increased by the matching matrix row (+0 / +0x10 / +0x20, +4 / +0x14 / +0x24, ...) dotted with the vector's +0x30..+0x38.
GT_FUNCTION(0x08B4E878u, func_08B4E878, Void, (Game &game, Ptr<Object_08B4E878> out, Ptr<Object_08B4E780_1> matrix, Ptr<Object_08B4E878_2> vector)) {
    Frame frame(game, 0x10u);
    func_08B4E734(game, out, matrix);
    const float o0 = out->f30, o1 = out->f34;
    const float o2 = out->f38, o3 = out->f3C;
    const float first0 = vector->f30, first1 = vector->f34;
    const float first2 = vector->f38;
    out->f30 = o0 + ((hot::psp_mul(matrix->f0, first0) + hot::psp_mul(matrix->f10, first1)) +
                                    hot::psp_mul(matrix->f20, first2));
    const float second0 = vector->f30, second1 = vector->f34;
    const float second2 = vector->f38;
    out->f34 = o1 + ((hot::psp_mul(matrix->f4, second0) + hot::psp_mul(matrix->f14, second1)) +
                                     hot::psp_mul(matrix->f24, second2));
    const float third0 = vector->f30, third1 = vector->f34;
    const float third2 = vector->f38;
    out->f38 = o2 + ((hot::psp_mul(matrix->f8, third0) + hot::psp_mul(matrix->f18, third1)) +
                                     hot::psp_mul(matrix->f28, third2));
    const float fourth0 = vector->f30, fourth1 = vector->f34;
    const float fourth2 = vector->f38;
    out->f3C = o3 + ((hot::psp_mul(matrix->fC, fourth0) + hot::psp_mul(matrix->f1C, fourth1)) +
                                     hot::psp_mul(matrix->f2C, fourth2));
}

// func_08B4E994(out, a, b): out = a x b for 4x4 matrices: a in M200, b in M000, vmmul.q M100, E200, M000, the result
// stored C130, C100, C110, C120 (all left in the VFPU).
GT_FUNCTION(0x08B4E994u, func_08B4E994, Void, (Game &game, u32 out, u32 a, u32 b)) {
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 8u + column, a + 0x10u * column);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, column, b + 0x10u * column);
    vfpu::matrix_multiply(game.ctx, 4u, 0x28u, 0u, 4u);
    vfpu::store_quad(game.rt, game.ctx, 7u, out + 0x30u);
    vfpu::store_quad(game.rt, game.ctx, 4u, out);
    vfpu::store_quad(game.rt, game.ctx, 5u, out + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 6u, out + 0x20u);
}

GT_FUNCTION(0x08B4E9CCu, func_08B4E9CC, Void, (Game &game, Ptr<Object_0886CBE8_1> a0, u32 a1, u32 a2)) {
    func_08B4E994(game, a0, a1, a2);
}

GT_FUNCTION(0x08B4E9D4u, func_08B4E9D4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B4E994(game, a0, a0, a1);
}

// func_08B4E9E0(dst, src): a null src does nothing; otherwise the sixteen words of src are copied to dst (all loaded first, stored in the order of the
// original: word 0, 15, 4, 8, 12, 1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11).
// Branches: none that matter, both outcomes of the null test are taken or are a plain return.
GT_FUNCTION(0x08B4E9E0u, func_08B4E9E0, Void, (Game &game, Ptr<u32> destination, Ptr<u32> source)) {
    if (source == 0u) return;
    u32 w[16];
    for (u32 i : {0u, 4u, 8u, 12u, 1u, 5u, 9u, 13u, 2u, 6u, 10u, 14u, 3u, 7u, 11u, 15u}) w[i] = source[i];
    for (u32 i : {0u, 15u, 4u, 8u, 12u, 1u, 5u, 9u, 13u, 2u, 6u, 10u, 14u, 3u, 7u, 11u}) destination[i] = w[i];
}

// 2x2 matrix product in place.
GT_FUNCTION(0x08B4EA70u, func_08B4EA70, Void, (Game &game, Ptr<Vector4> self, Ptr<Vector4> other)) {
    const float b3 = other->w;
    const float b0 = other->x;
    const float b1 = other->y;
    const float b2 = other->z;
    const float a0 = self->x;
    const float a2 = self->z;
    const float a1 = self->y;
    const float a3 = self->w;
    const float out2 = hot::psp_mul(a0, b2) + hot::psp_mul(a2, b3);
    const float out1 = hot::psp_mul(b0, a1) + hot::psp_mul(b1, a3);
    const float out3 = hot::psp_mul(b2, a1) + hot::psp_mul(b3, a3);
    const float out0 = hot::psp_mul(a0, b0) + hot::psp_mul(a2, b1);
    self->z = out2;
    self->w = out3;
    self->x = out0;
    self->y = out1;
}

// Copies the 16 bytes the callee writes into a local out to this (+0, +4, +8, +0xC); v0 is the callee's.
GT_FUNCTION(0x08B4EAD4u, func_08B4EAD4, Void, (Game &game, Ptr<Object_08B4EAD4> self, Ptr<Vector4> a1, Ptr<Vector4> a2)) {
    Frame frame(game, 0x20u);
    const u32 out = frame.at(0u);
    func_08B4CFD8(game, out, a1, a2);
    const u32 f0 = word(game, out);
    const u32 f1 = word(game, out + 0xCu);
    const u32 f2 = word(game, out + 8u);
    const u32 f3 = word(game, out + 4u);
    self->f8 = f2;
    self->f0 = f0;
    self->fC = f1;
    self->f4 = f3;
}

// Outer product of two 4-vectors into a 4x4 matrix.
GT_FUNCTION(0x08B4EB1Cu, func_08B4EB1C, Void, (Game &game, Ptr<float> out, Ptr<float> left, Ptr<float> right)) {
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

GT_FUNCTION(0x08B4EB70u, func_08B4EB70, Void, (Game &game, Ptr<Object_08B4EB70> self, Ptr<float> a1, Ptr<float> a2)) {
    // Copies the nine floats 0x08B4D24C leaves in the caller's frame into `self` (a rectangle/matrix block); the
    // callee also reads the caller's a1/a2, which this function never sets.
    Frame frame(game, 0x40u);
    func_08B4D24C(game, frame.at(0u), a1, a2);
    const float at00 = float_at(game, frame.at(0u));
    const float at04 = float_at(game, frame.at(4u));
    const float at08 = float_at(game, frame.at(8u));
    const float at0C = float_at(game, frame.at(0xCu));
    const float at10 = float_at(game, frame.at(0x10u));
    const float at14 = float_at(game, frame.at(0x14u));
    const float at18 = float_at(game, frame.at(0x18u));
    const float at1C = float_at(game, frame.at(0x1Cu));
    const float at20 = float_at(game, frame.at(0x20u));
    self->fC = at0C;
    self->f0 = at00;
    self->f20 = at20;
    self->f18 = at18;
    self->f4 = at04;
    self->f10 = at10;
    self->f1C = at1C;
    self->f8 = at08;
    self->f14 = at14;
      // $f0 as the original leaves it
}

// func_08B4EBE0(a, b) / func_08B4E9D4(a, b): the same function with (a, a, b) in a0..a2.
GT_FUNCTION(0x08B4EBE0u, func_08B4EBE0, Void, (Game &game, Ptr<Object_08B4EB70> a0, Ptr<float> a1)) {
    func_08B4EB70(game, a0, address_of(a0->f0), a1);
}

// Reads a 2x2 block of a 4x4 matrix.
GT_FUNCTION(0x08B4EBECu, func_08B4EBEC, Void, (Game &game, Ptr<Object_08B4EBEC> out, Ptr<u32> matrix, u32 a2, u32 a3)) {
    const u32 row = static_cast<u32>(static_cast<s32>(a2) % 4);
    const u32 block = static_cast<u32>(static_cast<s32>(a3) / 4);
    const Ptr<u32> low = address_of(matrix[row]);
    out->f0 = word(game, low + (block << 4));
    out->f8 = word(game, low + ((block + 0x1u) << 4));
    const Ptr<u32> high = address_of(matrix[row + 0x1u]);
    out->f4 = word(game, (block << 4) + high);
    out->fC = word(game, ((block + 0x1u) << 4) + high);
}

// Reads the 3x3 block of a 4x4 matrix that starts at column a2 % 4, row a3 / 4.
GT_FUNCTION(0x08B4EC64u, func_08B4EC64, Void, (Game &game, u32 out, u32 matrix, u32 a2, u32 a3)) {
    const s32 column = static_cast<s32>(a2) % 4;
    const s32 row = static_cast<s32>(a3) / 4;
    for (u32 x = 0; x < 3u; ++x) {
        for (u32 y = 0; y < 3u; ++y) {
            const Ptr<u32> cell = matrix + static_cast<u32>(column) * 4u + x * 4u + ((static_cast<u32>(row) + y) << 4);
            put(game, out + y * 0xCu + x * 4u, *cell);
        }
    }
}

// Writes a 2x2 block of a 4x4 matrix.
GT_FUNCTION(0x08B4ED2Cu, func_08B4ED2C, Void, (Game &game, Ptr<u32> matrix, Ptr<Object_08B4ED2C_1> source, u32 a2, u32 a3)) {
    const u32 row = static_cast<u32>(static_cast<s32>(a2) % 4);
    const u32 block = static_cast<u32>(static_cast<s32>(a3) / 4);
    const Ptr<u32> low = address_of(matrix[row]);
    put(game, low + (block << 4), source->f0);
    put(game, low + ((block + 0x1u) << 4), source->f8);
    const Ptr<u32> high = address_of(matrix[row + 0x1u]);
    put(game, (block << 4) + high, source->f4);
    put(game, ((block + 0x1u) << 4) + high, source->fC);
}

// Copies the four corners of one cell of a grid of 3 columns.
GT_FUNCTION(0x08B4EDA4u, func_08B4EDA4, Void, (Game &game, Ptr<Object_08B4EDA4> out, u32 grid, u32 a2, u32 a3)) {
    const s32 column = static_cast<s32>(a2) % 3;
    const u32 row = static_cast<u32>(static_cast<s32>(a3) / 3);
    const u32 row_offset = row * 12u;
    const u32 next_row_offset = (row + 1u) * 12u;
    const u32 left = grid + (static_cast<u32>(column) << 2);
    out->f0 = word(game, left + row_offset);
    const u32 right = grid + (static_cast<u32>(column + 1) << 2);
    out->f8 = word(game, left + next_row_offset);
    out->f4 = word(game, row_offset + right);
    out->fC = word(game, next_row_offset + right);
}

// Writes a 3x3 block into a 4x4 matrix, starting at column a2 % 4, row a3 / 4.
GT_FUNCTION(0x08B4EE3Cu, func_08B4EE3C, Void, (Game &game, u32 matrix, u32 in, u32 a2, u32 a3)) {
    const s32 column = static_cast<s32>(a2) % 4;
    const s32 row = static_cast<s32>(a3) / 4;
    for (u32 x = 0; x < 3u; ++x) {
        for (u32 y = 0; y < 3u; ++y) {
            const Ptr<u32> cell = matrix + static_cast<u32>(column) * 4u + x * 4u + ((static_cast<u32>(row) + y) << 4);
            *cell = word(game, in + y * 0xCu + x * 4u);
        }
    }
}

// Writes a 2x2 block (a1) into a matrix of 12-byte rows (a0) at column a2 % 3, row a3 / 3.
GT_FUNCTION(0x08B4EF04u, func_08B4EF04, Void, (Game &game, u32 matrix, Ptr<Object_08B4EF04_1> block, s32 index, u32 a3)) {
    const u32 column = static_cast<u32>(index % 3);
    const u32 row = static_cast<u32>(static_cast<s32>(a3) / 3);
    const Ptr<Object_08B4EF04_cell> cell = matrix + column * 4u + row * 12u;
    cell->f0 = block->f0;
    const Ptr<Object_08B4EF04_below> below = matrix + column * 4u + (row + 1u) * 12u;
    below->f0 = block->f8;
    const u32 upper_right = block->f4;
    put(game, matrix + (column + 1u) * 4u + row * 12u, upper_right);
    put(game, matrix + (column + 1u) * 4u + (row + 1u) * 12u, block->fC);
}

// Builds at a0 the rotation by the angle f15 around the axis (f12, f13, f14), sine and cosine from the polynomial at 0x08CB69D0.
GT_FUNCTION(0x08B4EF9Cu, func_08B4EF9C, Word, (Game &game, u32 matrix, float f0, float f1, float f2, float f3)) {
    const u32 angle = std::bit_cast<u32>(f3);
    vfpu::constant(game.ctx, 0u, 1u, 8u);
    vfpu::load_half(game.ctx, 72u, 0x3800u);
    vfpu::constant(game.ctx, 32u, 1u, 9u);
    vfpu::move_to(game.ctx, angle, 40u);
    vfpu::constant(game.ctx, 64u, 1u, 6u);
    vfpu::constant(game.ctx, 96u, 1u, 15u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 8u, 40u, 0u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 64u, 64u, 72u, 1u);
    vfpu::load_quad(game.rt, game.ctx, 1u, 0x08CB69D0u);
    vfpu::unary(game.ctx, 1u, 8u, 8u, 2u);
    const u32 axis_x = std::bit_cast<u32>(f0);
    vfpu::scale(game.ctx, 72u, 8u, 64u, 2u);
    const u32 axis_y = std::bit_cast<u32>(f1);
    vfpu::float_to_int(game.ctx, 17u, 72u, 72u, 0u, 2u);
    const u32 axis_z = std::bit_cast<u32>(f2);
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
GT_FUNCTION(0x08B4F0B4u, func_08B4F0B4, Word, (Game &game, u32 a0, float f0, float f1, float f2, float f3)) {
    return func_08B4EF9C(game, a0, f0, f1, f2, f3);
}

// Builds at a0 a matrix from the sine and cosine of the angle f12, approximated with the polynomial at 0x08CB69E0.
GT_FUNCTION(0x08B4F0BCu, func_08B4F0BC, Word, (Game &game, u32 matrix, float f0)) {
    const u32 angle = std::bit_cast<u32>(f0);
    vfpu::constant(game.ctx, 0u, 1u, 8u);
    vfpu::load_half(game.ctx, 68u, 0x3800u);
    vfpu::constant(game.ctx, 32u, 1u, 9u);
    vfpu::move_to(game.ctx, angle, 36u);
    vfpu::constant(game.ctx, 64u, 1u, 6u);
    vfpu::constant(game.ctx, 96u, 1u, 15u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 4u, 36u, 0u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 64u, 64u, 68u, 1u);
    vfpu::load_quad(game.rt, game.ctx, 1u, 0x08CB69E0u);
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
GT_FUNCTION(0x08B4F22Cu, func_08B4F22C, Word, (Game &game, u32 matrix, float f0)) {
    const u32 angle = std::bit_cast<u32>(f0);
    vfpu::constant(game.ctx, 0u, 1u, 8u);
    vfpu::load_half(game.ctx, 68u, 0x3800u);
    vfpu::constant(game.ctx, 32u, 1u, 9u);
    vfpu::move_to(game.ctx, angle, 36u);
    vfpu::constant(game.ctx, 64u, 1u, 6u);
    vfpu::constant(game.ctx, 96u, 1u, 15u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 4u, 36u, 0u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 64u, 64u, 68u, 1u);
    vfpu::load_quad(game.rt, game.ctx, 1u, 0x08CB6A00u);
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

// func_08B4F5E0(this, other): q = func_08C524EC(other) (a float): below 0.9 (0x3F666666) func_08B509C4(other, &x, &y, &z) then func_08B4C6BC(this, x, y, z); otherwise func_08B509CC(other, &x, &y, &z) then
// func_08B4C804(this, x, y, z). v0 = the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none: both arms (below 0.9 and not) are taken.
GT_FUNCTION(0x08B4F5E0u, func_08B4F5E0, Void, (Game &game, Ptr<Object_0889FBA0> self, u32 other)) {
    Frame frame(game, 0x20u);
    const float q = func_08C524EC(game, other);
    const bool lower = q < float_of(0x3F666666u);
    call_address(game, lower ? 0x08B509C4u : 0x08B509CCu, {other, frame.at(0u), frame.at(4u), frame.at(8u)});
    const float x = float_at(game, frame.at(0u)), y = float_at(game, frame.at(4u)), z = float_at(game, frame.at(8u));
    call_address(game, lower ? 0x08B4C6BCu : 0x08B4C804u, {self}, {x, y, z});
}

GT_FUNCTION(0x08B4F678u, func_08B4F678, Void, (Game &game, Ptr<Vector3> out, Ptr<Vector3> vector, Ptr<Vector3> fallback)) {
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

GT_FUNCTION(0x08B4F714u, func_08B4F714, Void, (Game &game, Ptr<Vector4> a0, Ptr<float> a1, Ptr<float> a2, Ptr<float> a3)) {
    func_08C52548(game, a0, a1, a2, a3);
}

// func_08B4F798: a float vector at a1 is negated into a0 (its length reciprocal scales the x/y/z part); f0 = the length.
GT_FUNCTION(0x08B4F798u, func_08B4F798, Float, (Game &game, Ptr<Object_08B4F798> out, Ptr<Object_08B4F798_1> vector)) {
    Frame frame(game, 0x20u);
    const float answer = call_pointer(game, 0x08B4A744u, {vector}).f0;
    const float length = answer;
    if (length != 0.0f) {
        const float inverse = 1.0f / length;
        out->f0 = -vector->f0;
        out->f4 = -vector->f4;
        out->f8 = -vector->f8;
        out->fC = vector->fC;
        call_pointer(game, 0x08B4A6A0u, {out}, {inverse});
    }
    return length;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B4F8C4 (a0 = destination quaternion, a1 = a rotation object): the magnitude of a1's float at +8 (0x08C524EC)
// picks the builder: below 0.9 0x08C52868 + 0x08B4C6BC, otherwise 0x08C527C0 + 0x08B4C804, both reading the frame
// triple they fill. v0 is the last call's answer.
GT_FUNCTION(0x08B4F8C4u, func_08B4F8C4, Word, (Game &game, Ptr<Vector4> self, Ptr<Object_08B4F8C4_1> source)) {
    Frame frame(game, 0x20u);
    const float magnitude = func_08C524EC(game, pointer_cast<Object_08C524EC>(source));
    const bool below = magnitude < std::bit_cast<float>(0x3F666666u);  // 0.9
    if (below) {
        func_08C52868(game, source, frame.at(0u), frame.at(4u), frame.at(8u));
        return func_08B4C6BC(game, self, float_at(game, frame.at(0u)), float_at(game, frame.at(4u)), float_at(game, frame.at(8u)));
    } else {
        func_08C527C0(game, source, frame.at(0u), frame.at(4u), frame.at(8u));
        return func_08B4C804(game, self, float_at(game, frame.at(0u)), float_at(game, frame.at(4u)), float_at(game, frame.at(8u)));
    }
}

GT_FUNCTION(0x08B4F95Cu, func_08B4F95C, Void, (Game &game, Ptr<Vector4> a0, Ptr<float> a1, Ptr<float> a2, Ptr<float> a3)) {
    func_08C52910(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B4F964u, func_08B4F964, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C52A3C(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B4F96Cu, func_08B4F96C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C52B64(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B4F974u, func_08B4F974, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C52C8C(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08B4F97Cu, func_08B4F97C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C52DB8(game, a0, a1, a2, a3);
}

// The sine of half the angle a clamped cosine gives; normalizes the axis into `axis` and stores the doubled angle.
GT_FUNCTION(0x08B4F984u, func_08B4F984, Float, (Game &game, Ptr<Object_08B4F984> source, Ptr<Object_08B4F984_1> axis, Ptr<float> angle_out)) {
    Frame frame(game, 0x20u);
    float cosine = source->fC;
    if (cosine < -1.0f) cosine = -1.0f;
    else if (!(cosine < 1.0f)) cosine = 1.0f;
    const float half = func_08B49F3C(game, cosine);
    const float sine = func_08B49CC8(game, half);
    if (sine == 0.0f) {
        axis->f8 = 0.0f;
        axis->f0 = 0.0f;
        axis->f4 = 0.0f;
    } else {
        const float inverse = 1.0f / sine;
        bits(axis->f0) = source->f0;
        bits(axis->f4) = source->f4;
        bits(axis->f8) = source->f8;
        func_08B4A5E8(game, address_of(axis->f0), inverse);
    }
    *angle_out = half + half;
    return sine;
}

// func_08B4FC34(out, q0, q1, f12 = t): the spherical interpolation of two 4-float quaternions. t == 0.0f copies q0 and t == 1.0f copies q1 into out. d = func_08B4A7EC(q0, q1) (the dot product, f0); d < 0.0f negates q1 into sp + 0x30 and calls itself with it (func_08B4FC34(out, q0, sp + 0x30; f12 = t)); 1.0f < d calls func_08B4FBBC(out, q0, q1; f12 = t) (the linear blend).
// Otherwise a = func_08B49F3C(f12 = d) (f24) and s = func_08B49CC8(f12 = a); s == 0.0f copies q0. Else k = 1.0f / s, w0 = func_08B49CC8(a * (1.0f - t)), w1 = func_08B49CC8(t * a); the copies of q0 (sp + 0x10) and q1 (sp) are scaled by func_08B4A6A0(copy; f12 = k * w0) and (f12 = k * w1), func_08B4A890(sp + 0x20, sp + 0x20, sp) adds them (the sum starts as a copy of the scaled q0) and out = the sum.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (t == 0.0f) {`; `if (t == 1.0f) {`; `if (d < 0.0f) {`; `if (1.0f < d) {`; `if (s == 0.0f) {`
GT_FUNCTION(0x08B4FC34u, func_08B4FC34, Void, (Game &game, Ptr<Object_08B4FC34> out, Ptr<Object_088A09DC_1> q0, Ptr<Object_088A09DC_1> q1, float t)) {
    Frame frame(game, 0x70u);
    const auto copy4 = [&](Ptr<Object_08B4FC34> destination, Ptr<Object_088A09DC_1> source) {
        bits(destination->f0.x) = bits(source->f0.x);
        bits(destination->f0.y) = bits(source->f0.y);
        bits(destination->f0.z) = bits(source->f0.z);
        bits(destination->f0.w) = bits(source->f0.w);
    };
    if (t == 0.0f) {
        copy4(out, q0);
        return;
    }
    if (t == 1.0f) {
        copy4(out, q1);
        return;
    }
    const float d = func_08B4A7EC(game, address_of(q0->f0), address_of(q1->f0));
    if (d < 0.0f) {
        const u32 negated = frame.at(0x30u);
        put_float(game, negated, -q1->f0.x);
        put_float(game, negated + 4u, -q1->f0.y);
        put_float(game, negated + 8u, -q1->f0.z);
        put_float(game, negated + 0xCu, -q1->f0.w);
        func_08B4FC34(game, out, q0, negated, t);
        return;
    }
    if (1.0f < d) {
        func_08B4FBBC(game, address_of(out->f0), q0, q1, t);
        return;
    }
    const float a = func_08B49F3C(game, d);
    const float s = func_08B49CC8(game, a);
    if (s == 0.0f) {
        copy4(out, q0);
        return;
    }
    const float k = 1.0f / s;
    const float w0 = func_08B49CC8(game, hot::psp_mul(a, 1.0f - t));
    const float w1 = func_08B49CC8(game, hot::psp_mul(t, a));
    const u32 first = frame.at(0x10u);
    const u32 second = frame.at(0u);
    const u32 sum = frame.at(0x20u);
    put(game, first, bits(q0->f0.x));
    put(game, first + 4u, bits(q0->f0.y));
    put(game, first + 8u, bits(q0->f0.z));
    put(game, first + 0xCu, bits(q0->f0.w));
    func_08B4A6A0(game, first, hot::psp_mul(k, w0));
    put(game, second + 8u, bits(q1->f0.z));
    put(game, second + 0xCu, bits(q1->f0.w));
    put(game, second, bits(q1->f0.x));
    put(game, second + 4u, bits(q1->f0.y));
    func_08B4A6A0(game, second, hot::psp_mul(k, w1));
    copy4(sum, first);
    func_08B4A890(game, sum, sum, second);
    bits(out->f0.y) = word(game, sum + 4u);
    bits(out->f0.x) = word(game, sum);
    bits(out->f0.w) = word(game, sum + 0xCu);
    bits(out->f0.z) = word(game, sum + 8u);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B4FFDC (a0 = destination quaternion, a1 / a2 = two vectors, f12 = a scale): quaternion between them. The cross
// product a1 x a2 gives |cross| = sin(angle) and a1 . a2 = cos(angle) decides the half turn; the angle (0x08B49D98) is
// scaled by f12 and handed to 0x08B4BB00 with the normalized cross. Parallel vectors take the perpendicular axis from
// 0x08B4F678 (half turn) or answer the identity quaternion. v0 stays as the entry v0: no callee writes it.
GT_FUNCTION(0x08B4FFDCu, func_08B4FFDC, Void, (Game &game, Ptr<Vector4> dest, Ptr<Vector3> first, Ptr<Vector3> second, float scale)) {
    constexpr float kPi = 3.14159274101257324f;
    Frame frame(game, 0x60u);
    const u32 cross = frame.at(0x18u);
    const u32 axis = frame.at(0xCu);
    func_08B4A9D0(game, cross, first, second);
    put_float(game, axis, float_at(game, cross));
    put_float(game, axis + 4u, float_at(game, cross + 4u));
    put_float(game, axis + 8u, float_at(game, cross + 8u));
    const float cross_length = std::sqrt(func_08B4A720(game, axis));
    const float dot = func_08B4A9A0(game, first, second);
    if (cross_length == 0.0f) {
        if (dot < 0.0f) {
            put_float(game, frame.at(0u), 1.0f);
            put_float(game, frame.at(4u), 0.0f);
            put_float(game, frame.at(8u), 0.0f);
            func_08B4F678(game, axis, second, frame.at(0u));
            const float axis_length = std::sqrt(func_08B4A720(game, axis));
            func_08B4A5E8(game, axis, 1.0f / axis_length);
            func_08B4BB00(game, dest, axis, hot::psp_mul(kPi, scale));
        } else {
            dest->x = 0.0f;
            dest->y = 0.0f;
            dest->z = 0.0f;
            dest->w = 1.0f;
        }
        return;
    }
    float angle = func_08B49D98(game, cross_length);
    if (dot < 0.0f) angle = kPi - angle;
    const float axis_length = std::sqrt(func_08B4A720(game, axis));
    func_08B4A5E8(game, axis, 1.0f / axis_length);
    func_08B4BB00(game, dest, axis, hot::psp_mul(angle, scale));
}

} // namespace gt::game
