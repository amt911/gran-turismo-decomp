// Functions from 08B4C000 on, in address order.
#include "gt/functions/08B4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// Rotates a quaternion about one axis by the given angle.
GT_FUNCTION(0x08B4C068u, func_08B4C068, Void, (Game &game, u32 quaternion, float f0)) {
    const float half = hot::psp_mul(f0, 0.5f);
    const Frame frame(game, 0x20u);
    func_08B498AC(game, frame.at(0x0u), frame.at(0x4u), half);
    const float s = float_at(game, frame.at(0x0u));
    const float c = float_at(game, frame.at(0x4u));
    const float x = float_at(game, quaternion + 0x0u);
    const float y = float_at(game, quaternion + 0x4u);
    const float z = float_at(game, quaternion + 0x8u);
    const float w = float_at(game, quaternion + 0xCu);
    const float new_y = hot::psp_mul(c, y) + hot::psp_mul(x, s);
    const float new_w = hot::psp_mul(c, w) - hot::psp_mul(s, z);
    const float new_x = hot::psp_mul(x, c) - hot::psp_mul(y, s);
    const float new_z = hot::psp_mul(s, w) + hot::psp_mul(c, z);
    put_float(game, quaternion + 0x4u, new_y);
    put_float(game, quaternion + 0xCu, new_w);
    put_float(game, quaternion + 0x0u, new_x);
    put_float(game, quaternion + 0x8u, new_z);
}

// func_08B4C0F8(out, f12 = a, f13 = b): func_08B498AC gives (s1, c1) for a * 0.5 and (s2, c2) for b * 0.5 in a frame;
// out = (s1 * c2, c1 * s2, -(s1 * s2), c2 * c1), stored at +0, +0xC, +4, +8 in the original's order.
GT_FUNCTION(0x08B4C0F8u, func_08B4C0F8, Void, (Game &game, u32 out, float f0, float b)) {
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
    put_float(game, out, kept_f2);
    put_float(game, out + 0xCu, kept_f0);
    put_float(game, out + 4u, kept_f1);
    put_float(game, out + 8u, kept_f3);
}

GT_FUNCTION(0x08B4C188u, func_08B4C188, Void, (Game &game, u32 self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C0F8(game, local, f0, f1);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4C1BCu, func_08B4C1BC, Void, (Game &game, u32 self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C0F8(game, local, f0, f1);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4C27Cu, func_08B4C27C, Void, (Game &game, u32 self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C1F0(game, local, f0, f1);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4C2B0u, func_08B4C2B0, Void, (Game &game, u32 self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C1F0(game, local, f0, f1);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4C374u, func_08B4C374, Void, (Game &game, u32 self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C2E4(game, local, f0, f1);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4C3A8u, func_08B4C3A8, Void, (Game &game, u32 self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C2E4(game, local, f0, f1);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4C468u, func_08B4C468, Void, (Game &game, u32 self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C3DC(game, local, f0, f1);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4C49Cu, func_08B4C49C, Void, (Game &game, u32 self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C3DC(game, local, f0, f1);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4C560u, func_08B4C560, Void, (Game &game, u32 self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C4D0(game, local, f0, f1);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4C594u, func_08B4C594, Void, (Game &game, u32 self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C4D0(game, local, f0, f1);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4C654u, func_08B4C654, Void, (Game &game, u32 self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C5C8(game, local, f0, f1);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4C688u, func_08B4C688, Void, (Game &game, u32 self, float f0, float f1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C5C8(game, local, f0, f1);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4C79Cu, func_08B4C79C, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C6BC(game, local, f0, f1, f2);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4C7D0u, func_08B4C7D0, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C6BC(game, local, f0, f1, f2);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4C8E4u, func_08B4C8E4, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    func_08B4C804(game, frame.at(0u), f0, f1, f2);
    func_08B4B858(game, self, frame.at(0u));
}

GT_FUNCTION(0x08B4C918u, func_08B4C918, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C804(game, local, f0, f1, f2);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4CA2Cu, func_08B4CA2C, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    func_08B4C94C(game, frame.at(0u), f0, f1, f2);
    func_08B4B858(game, self, frame.at(0u));
}

GT_FUNCTION(0x08B4CA60u, func_08B4CA60, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4C94C(game, local, f0, f1, f2);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4CB74u, func_08B4CB74, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    func_08B4CA94(game, frame.at(0u), f0, f1, f2);
    func_08B4B858(game, self, frame.at(0u));
}

GT_FUNCTION(0x08B4CBA8u, func_08B4CBA8, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4CA94(game, local, f0, f1, f2);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4CCBCu, func_08B4CCBC, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    func_08B4CBDC(game, frame.at(0u), f0, f1, f2);
    func_08B4B858(game, self, frame.at(0u));
}

GT_FUNCTION(0x08B4CCF0u, func_08B4CCF0, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4CBDC(game, local, f0, f1, f2);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4CE04u, func_08B4CE04, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    Frame frame(game, 0x20u);
    func_08B4CD24(game, frame.at(0u), f0, f1, f2);
    func_08B4B858(game, self, frame.at(0u));
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B4CE38 (a0 = quaternion, f12 / f13 / f14 = three angles): 0x08B4CD24 builds a quaternion in the frame from the
// angles and 0x08B4B864 multiplies a0 by it in place; v0 is that call's answer.
GT_FUNCTION(0x08B4CE38u, func_08B4CE38, Void, (Game &game, u32 self, float first, float second, float third)) {
    Frame frame(game, 0x20u);
    func_08B4CD24(game, frame.at(0u), first, second, third);
    func_08B4B864(game, self, frame.at(0u));
}

// Whether two nine-float records are equal.
GT_FUNCTION(0x08B4CE6Cu, func_08B4CE6C, Word, (Game &game, u32 left, u32 right)) {
    const bool equal = float_at(game, left + 0x0u) == float_at(game, right + 0x0u) &&
                       float_at(game, left + 0xCu) == float_at(game, right + 0xCu) &&
                       float_at(game, left + 0x18u) == float_at(game, right + 0x18u) &&
                       float_at(game, left + 0x4u) == float_at(game, right + 0x4u) &&
                       float_at(game, left + 0x10u) == float_at(game, right + 0x10u) &&
                       float_at(game, left + 0x1Cu) == float_at(game, right + 0x1Cu) &&
                       float_at(game, left + 0x8u) == float_at(game, right + 0x8u) &&
                       float_at(game, left + 0x14u) == float_at(game, right + 0x14u) &&
                       float_at(game, left + 0x20u) == float_at(game, right + 0x20u);
    return equal ? 1u : 0u;
}

// Copies four words, if there is a source.
GT_FUNCTION(0x08B4CF50u, func_08B4CF50, Void, (Game &game, u32 target, u32 source)) {
    if (source == 0u) return;
    const u32 x = word(game, source);
    const u32 z = word(game, source + 0x8u);
    const u32 y = word(game, source + 0x4u);
    const u32 w = word(game, source + 0xCu);
    put(game, target, x);
    put(game, target + 0xCu, w);
    put(game, target + 0x8u, z);
    put(game, target + 0x4u, y);
}

// Copies a 3x3 matrix (a1 may be null).
GT_FUNCTION(0x08B4CF80u, func_08B4CF80, Void, (Game &game, u32 out, u32 in)) {
    if (in == 0u) return;
    const u32 m0 = word(game, in);
    const u32 m3 = word(game, in + 0xCu);
    const u32 m6 = word(game, in + 0x18u);
    const u32 m1 = word(game, in + 4u);
    const u32 m4 = word(game, in + 0x10u);
    const u32 m7 = word(game, in + 0x1Cu);
    const u32 m2 = word(game, in + 8u);
    const u32 m5 = word(game, in + 0x14u);
    const u32 m8 = word(game, in + 0x20u);
    put(game, out, m0);
    put(game, out + 0x20u, m8);
    put(game, out + 0xCu, m3);
    put(game, out + 0x18u, m6);
    put(game, out + 4u, m1);
    put(game, out + 0x10u, m4);
    put(game, out + 0x1Cu, m7);
    put(game, out + 8u, m2);
    put(game, out + 0x14u, m5);
}

// 0x08B4CFD8 (a0 = the destination 2x2, a1 = the left matrix, a2 = the right matrix; each as +0, +4, +8, +0xC):
// dst = left * right, row by row, the inputs re-read for every element (they may alias the destination); f0 = dst +0xC.
GT_FUNCTION(0x08B4CFD8u, func_08B4CFD8, Void, (Game &game, u32 destination, u32 left, u32 right)) {
    float kept_f0 = 0.0f;
    put_float(game, destination, float_at(game, left) * float_at(game, right) + float_at(game, left + 8u) * float_at(game, right + 4u));
    put_float(game, destination + 8u, float_at(game, left) * float_at(game, right + 8u) + float_at(game, left + 8u) * float_at(game, right + 0xCu));
    put_float(game, destination + 4u, float_at(game, left + 4u) * float_at(game, right) + float_at(game, left + 0xCu) * float_at(game, right + 4u));
    kept_f0 = float_at(game, left + 4u) * float_at(game, right + 8u) + float_at(game, left + 0xCu) * float_at(game, right + 0xCu);
    put_float(game, destination + 0xCu, kept_f0);
}

// Copy four floats from source into dest, swapping the middle two (dest+4 = source+8, dest+8 = source+4).
GT_FUNCTION(0x08B4D05Cu, func_08B4D05C, Void, (Game &game, u32 dest, u32 source)) {
    put(game, dest, bits_of(float_at(game, source)));
    put(game, dest + 8u, bits_of(float_at(game, source + 4u)));
    put(game, dest + 4u, bits_of(float_at(game, source + 8u)));
    const float w = float_at(game, source + 0xCu);
    put(game, dest + 0xCu, bits_of(w));
}

// func_08B4D0C8(v): swaps the floats at v + 4 and v + 8 (f0 / f1 keep the two loaded values).
GT_FUNCTION(0x08B4D0C8u, func_08B4D0C8, Void, (Game &game, u32 v)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f0 = float_at(game, v + 8u);
    kept_f1 = float_at(game, v + 4u);
    put_float(game, v + 4u, kept_f0);
    put_float(game, v + 8u, kept_f1);
}

// Adds two elements of a float array into another pair (stride 4).
GT_FUNCTION(0x08B4D0DCu, func_08B4D0DC, Void, (Game &game, u32 base, u32 a1, u32 a2)) {
    const u32 to = base + a1 * 4u;
    const u32 from = base + a2 * 4u;
    const float addend = float_at(game, from);
    const float value = float_at(game, to);
    const u32 second = base + (a1 + 0x2u) * 4u;
    put_float(game, to, value + addend);
    const float other = float_at(game, from + 0x8u);
    put_float(game, second, float_at(game, second) + other);
}

// Adds one 2D point of an array to another.
GT_FUNCTION(0x08B4D11Cu, func_08B4D11C, Void, (Game &game, u32 base, u32 a1, u32 a2)) {
    const u32 to = base + a1 * 8u;
    const u32 from = base + a2 * 8u;
    const float addend = float_at(game, from);
    const float value = float_at(game, to);
    const u32 second = base + a1 * 8u + 0x4u;
    put_float(game, to, value + addend);
    const float other = float_at(game, from + 0x4u);
    put_float(game, second, float_at(game, second) + other);
}

// Scales elements index and index + 2.
GT_FUNCTION(0x08B4D15Cu, func_08B4D15C, Void, (Game &game, u32 a0, u32 a1, float scale)) {
    const u32 first = a0 + (a1 << 2);
    const float value = float_at(game, first);
    const u32 second = first + 0x8u;
    put_float(game, first, hot::psp_mul(value, scale));
    put_float(game, second, hot::psp_mul(scale, float_at(game, second)));
}

// Scales both floats of one pair.
GT_FUNCTION(0x08B4D18Cu, func_08B4D18C, Void, (Game &game, u32 a0, u32 a1, float scale)) {
    const u32 first = a0 + (a1 << 3);
    const float value = float_at(game, first);
    const u32 second = first + 0x4u;
    put_float(game, first, hot::psp_mul(value, scale));
    put_float(game, second, hot::psp_mul(scale, float_at(game, second)));
}

// Adds one 2D point of an array, scaled, to another.
GT_FUNCTION(0x08B4D204u, func_08B4D204, Void, (Game &game, u32 base, u32 a1, u32 a2, float scale)) {
    const u32 from = base + a2 * 8u;
    const float first = float_at(game, from);
    const u32 to = base + a1 * 8u;
    const float addend = hot::psp_mul(first, scale);
    const float value = float_at(game, to);
    const u32 second = base + a1 * 8u + 0x4u;
    put_float(game, to, value + addend);
    const float next = float_at(game, from + 0x4u);
    const float held = float_at(game, second);
    put_float(game, second, held + hot::psp_mul(scale, next));
}

// dst = B * A for two 3x3 float matrices (row-major): dst[3r+c] = B[3r]*A[c] + B[3r+1]*A[3+c] + B[3r+2]*A[6+c], summed left to right.
// Entries are stored column by column, each read just before its store, so dst may overlap a or b. Only NaN bits may differ.
GT_FUNCTION(0x08B4D24Cu, func_08B4D24C, Void, (Game &game, u32 dst, u32 a, u32 b)) {
    for (u32 column = 0u; column < 3u; ++column) {
        for (u32 row = 0u; row < 3u; ++row) {
            const float first = psp_mul(float_at(game, a + 4u * column), float_at(game, b + 4u * (3u * row)));
            const float second = psp_mul(float_at(game, a + 4u * (3u + column)), float_at(game, b + 4u * (3u * row + 1u)));
            const float third = psp_mul(float_at(game, a + 4u * (6u + column)), float_at(game, b + 4u * (3u * row + 2u)));
            put_float(game, dst + 4u * (3u * row + column), (first + second) + third);
        }
    }
}

// Transposes the 3x3 part of a matrix with 4-word rows.
GT_FUNCTION(0x08B4D400u, func_08B4D400, Void, (Game &game, u32 self)) {
    const u32 at_0c = word(game, self + 0xCu);
    const u32 at_18 = word(game, self + 0x18u);
    const u32 at_1c = word(game, self + 0x1Cu);
    const u32 at_04 = word(game, self + 0x4u);
    const u32 at_08 = word(game, self + 0x8u);
    const u32 at_14 = word(game, self + 0x14u);
    put(game, self + 0xCu, at_04);
    put(game, self + 0x14u, at_1c);
    put(game, self + 0x18u, at_08);
    put(game, self + 0x4u, at_0c);
    put(game, self + 0x1Cu, at_14);
    put(game, self + 0x8u, at_18);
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
GT_FUNCTION(0x08B4D480u, func_08B4D480, Void, (Game &game, u32 dest, u32 source)) {
    Frame frame(game, 0x40u);
    func_08B4D434(game, frame.at(0u), source);
    for (unsigned i = 0; i < 9u; ++i) put_float(game, dest + 4u * i, float_at(game, frame.at(4u * i)));
}

// Adds the elements vb[0], vb[3], vb[6] to va[0], va[3], va[6].
GT_FUNCTION(0x08B4D4F0u, func_08B4D4F0, Void, (Game &game, u32 base, u32 index, u32 a2)) {
    const u32 other = base + a2 * 4u;
    const u32 first = base + index * 4u;
    const u32 second = base + (index + 3u) * 4u;
    const u32 third = base + (index + 6u) * 4u;
    const float addend = float_at(game, other);
    put_float(game, first, float_at(game, first) + addend);
    const float addend2 = float_at(game, other + 0xCu);
    put_float(game, second, float_at(game, second) + addend2);
    const float addend3 = float_at(game, other + 0x18u);
    put_float(game, third, float_at(game, third) + addend3);
}

// Adds one row of a three-wide matrix to another.
GT_FUNCTION(0x08B4D54Cu, func_08B4D54C, Void, (Game &game, u32 matrices, u32 a1, u32 a2)) {
    const u32 destination = a1 * 3u;
    const u32 source = ((a2 * 3u) << 2) + matrices;
    const u32 first = (destination << 2) + matrices;
    const float x = float_at(game, source);
    put_float(game, first, float_at(game, first) + x);
    const u32 second = ((destination + 0x1u) << 2) + matrices;
    const float y = float_at(game, source + 0x4u);
    put_float(game, second, float_at(game, second) + y);
    const u32 third = ((destination + 0x2u) << 2) + matrices;
    const float z = float_at(game, source + 0x8u);
    put_float(game, third, float_at(game, third) + z);
}

// Scales three floats of a column (stride 3 words) by f12.
GT_FUNCTION(0x08B4D5B8u, func_08B4D5B8, Void, (Game &game, u32 base, u32 index, float scale)) {
    const u32 first = base + index * 4u;
    const u32 second = base + (index + 3u) * 4u;
    const u32 third = base + (index + 6u) * 4u;
    put_float(game, first, hot::psp_mul(float_at(game, first), scale));
    put_float(game, second, hot::psp_mul(scale, float_at(game, second)));
    put_float(game, third, hot::psp_mul(scale, float_at(game, third)));
}

// Scales the three floats of vector `index` by f12.
GT_FUNCTION(0x08B4D600u, func_08B4D600, Void, (Game &game, u32 base, u32 a1, float scale)) {
    const u32 element = a1 * 3u;
    const u32 x = base + element * 4u;
    const u32 y = base + (element + 1u) * 4u;
    const u32 z = base + (element + 2u) * 4u;
    put_float(game, x, hot::psp_mul(float_at(game, x), scale));
    put_float(game, y, hot::psp_mul(scale, float_at(game, y)));
    put_float(game, z, hot::psp_mul(scale, float_at(game, z)));
}

// 0x08B4D650 (a0 = a float array, a1 / a2 = element indices, f12 = a scale): adds the scaled element a2, its word at +3 and its word at +6 to
// the elements a1, a1 + 3 and a1 + 6; f0 ends as the last sum and v0 as the address of the a1 + 3 element.
GT_FUNCTION(0x08B4D650u, func_08B4D650, Void, (Game &game, u32 base, u32 a1, u32 a2, float f0)) {
    float kept_f0 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    const u32 source = (a2 << 2) + base;
    const u32 target = (a1 << 2) + base;
    const u32 third = ((a1 + 3u) << 2) + base;
    const u32 sixth = ((a1 + 6u) << 2) + base;
    kept_f1 = float_at(game, source) * f0;
    kept_f0 = float_at(game, target);
    kept_f0 = kept_f0 + kept_f1;
    put_float(game, target, kept_f0);
    kept_f0 = float_at(game, source + 0xCu);
    kept_f1 = float_at(game, third);
    kept_f0 = f0 * kept_f0;
    kept_f1 = kept_f1 + kept_f0;
    put_float(game, third, kept_f1);
    kept_f2 = float_at(game, source + 0x18u);
    kept_f0 = float_at(game, sixth);
    const float next_f0 = f0 * kept_f2;
    kept_f0 = kept_f0 + next_f0;
    put_float(game, sixth, kept_f0);
}

// Adds a scaled row of a three-wide matrix to another.
GT_FUNCTION(0x08B4D6B8u, func_08B4D6B8, Void, (Game &game, u32 matrices, u32 a1, u32 a2, float scale)) {
    const u32 source = ((a2 * 3u) << 2) + matrices;
    const u32 destination = a1 * 3u;
    const u32 first = (destination << 2) + matrices;
    const float x = hot::psp_mul(float_at(game, source), scale);
    put_float(game, first, float_at(game, first) + x);
    const u32 second = ((destination + 0x1u) << 2) + matrices;
    const float y = float_at(game, source + 0x4u);
    const float old_y = float_at(game, second);
    put_float(game, second, old_y + hot::psp_mul(scale, y));
    const u32 third = ((destination + 0x2u) << 2) + matrices;
    const float z = float_at(game, source + 0x8u);
    const float old_z = float_at(game, third);
    put_float(game, third, old_z + hot::psp_mul(scale, z));
}

// out = a1 * a2: three columns of the product of two 4x4 float matrices (rows 0x10 apart in a1), and a1's last column copied.
GT_FUNCTION(0x08B4D730u, func_08B4D730, Void, (Game &game, u32 out, u32 left, u32 right)) {
    for (u32 column = 0u; column < 3u; ++column) {
        for (u32 row = 0u; row < 4u; ++row) {
            const u32 weights = right + column * 0x10u;
            const float first = hot::psp_mul(float_at(game, left + row * 4u), float_at(game, weights));
            const float second = hot::psp_mul(float_at(game, left + 0x10u + row * 4u), float_at(game, weights + 4u));
            const float third = hot::psp_mul(float_at(game, left + 0x20u + row * 4u), float_at(game, weights + 8u));
            put_float(game, out + column * 0x10u + row * 4u, (first + second) + third);
        }
    }
    for (u32 offset = 0x30u; offset <= 0x3Cu; offset += 4u) put(game, out + offset, word(game, left + offset));
}

// 0x08B4D994 (a0 = out 4x4, a1 = A, a2 = B): out = A(transposed) * B over the top 3x3, row 3 copied from A. Every product
// is a `mul.s` (psp_mul keeps the PSP's inf*0 NaN and no FMA contraction reorders it) and every sum is the original's
// left-to-right `add.s`. v0 ends as the raw word of A[12]: the copy loop's last `lw v0, 0x30($sp)` loads it from the
// stack buffer, which holds exactly that loaded float.
GT_FUNCTION(0x08B4D994u, func_08B4D994, Word, (Game &game, u32 out, u32 a, u32 b)) {
    Frame frame(game, 0x70u);
    const float a0 = float_at(game, a + 0x00u);
    const float a1 = float_at(game, a + 0x04u);
    const float a2 = float_at(game, a + 0x08u);
    const float a3 = float_at(game, a + 0x0Cu);
    const float a4 = float_at(game, a + 0x10u);
    const float a5 = float_at(game, a + 0x14u);
    const float a6 = float_at(game, a + 0x18u);
    const float a7 = float_at(game, a + 0x1Cu);
    const float a8 = float_at(game, a + 0x20u);
    const float a9 = float_at(game, a + 0x24u);
    const float a10 = float_at(game, a + 0x28u);
    const float a11 = float_at(game, a + 0x2Cu);
    const float a12 = float_at(game, a + 0x30u);
    const float a13 = float_at(game, a + 0x34u);
    const float a14 = float_at(game, a + 0x38u);
    const float a15 = float_at(game, a + 0x3Cu);
    const float b0 = float_at(game, b + 0x00u);
    const float b1 = float_at(game, b + 0x04u);
    const float b2 = float_at(game, b + 0x08u);
    const float b4 = float_at(game, b + 0x10u);
    const float b5 = float_at(game, b + 0x14u);
    const float b6 = float_at(game, b + 0x18u);
    const float b8 = float_at(game, b + 0x20u);
    const float b9 = float_at(game, b + 0x24u);
    const float b10 = float_at(game, b + 0x28u);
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
    put_float(game, out + 0x00u, o0);
    put_float(game, out + 0x04u, o1);
    put_float(game, out + 0x08u, o2);
    put_float(game, out + 0x0Cu, o3);
    put_float(game, out + 0x10u, o4);
    put_float(game, out + 0x14u, o5);
    put_float(game, out + 0x18u, o6);
    put_float(game, out + 0x1Cu, o7);
    put_float(game, out + 0x20u, o8);
    put_float(game, out + 0x24u, o9);
    put_float(game, out + 0x28u, o10);
    put_float(game, out + 0x2Cu, o11);
    put_float(game, out + 0x30u, a12);
    put_float(game, out + 0x34u, a13);
    put_float(game, out + 0x38u, a14);
    put_float(game, out + 0x3Cu, a15);
    return std::bit_cast<u32>(a12);
}

// 0x08B4DBC4 (a0 = the first matrix, also the destination, a1 = the second): composes the two 3 x 4 row-major
// matrices in place, out(i, j) = (a1(i,0) * a0(0,j) + a1(i,1) * a0(1,j)) + a1(i,2) * a0(2,j) for the rows i = 0..2
// and columns j = 0..3, each term in that order in single precision (a1's fourth column and a0's fourth row are
// never read). The twelve results are built on the frame and copied back four words at a time; f20-f30 and s0-s7
// are preserved.
GT_FUNCTION(0x08B4DBC4u, func_08B4DBC4, Void, (Game &game, u32 self, u32 other)) {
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
GT_FUNCTION(0x08B4DDD4u, func_08B4DDD4, Void, (Game &game, u32 matrix, u32 other)) {
    const float x = float_at(game, other + 0x30u), y = float_at(game, other + 0x34u), z = float_at(game, other + 0x38u);
    float row[4];
    for (u32 column = 0; column < 4; ++column) {
        const u32 offset = column * 4u;
        const float along_x = hot::psp_mul(float_at(game, matrix + offset), x);
        const float along_y = hot::psp_mul(float_at(game, matrix + 0x10u + offset), y);
        const float along_z = hot::psp_mul(float_at(game, matrix + 0x20u + offset), z);
        row[column] = ((along_x + along_y) + along_z) + float_at(game, matrix + 0x30u + offset);
    }
    put_float(game, matrix + 0x30u, row[0]);
    put_float(game, matrix + 0x3Cu, row[3]);
    put_float(game, matrix + 0x34u, row[1]);
    put_float(game, matrix + 0x38u, row[2]);
}

// Sum of the four floats at +0, +0x14, +0x28, +0x3C, added in that order.
GT_FUNCTION(0x08B4DE94u, func_08B4DE94, Float, (Game &game, u32 self)) {
    const float a = float_at(game, self);
    const float b = float_at(game, self + 0x14u);
    const float c = float_at(game, self + 0x28u);
    const float d = float_at(game, self + 0x3Cu);
    return ((a + b) + c) + d;
}

// The sum of the sixteen elements of a 4x4 matrix, column by column.
GT_FUNCTION(0x08B4DEB4u, func_08B4DEB4, Float, (Game &game, u32 matrix)) {
    float sum = float_at(game, matrix);
    for (const u32 offset : {0x10u, 0x20u, 0x30u, 0x4u, 0x14u, 0x24u, 0x34u, 0x8u, 0x18u, 0x28u, 0x38u, 0xCu, 0x1Cu, 0x2Cu, 0x3Cu})
        sum = sum + float_at(game, matrix + offset);
    return sum;
}

// Sum of the squares of a 4x4 matrix, column by column.
GT_FUNCTION(0x08B4DF34u, func_08B4DF34, Float, (Game &game, u32 matrix)) {
    const float first = float_at(game, matrix + 0x0u);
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
GT_FUNCTION(0x08B4DFF4u, func_08B4DFF4, Void, (Game &game, u32 matrix)) {
    const float m00 = float_at(game, matrix + 0x00u);
    const float m04 = float_at(game, matrix + 0x04u);
    const float m08 = float_at(game, matrix + 0x08u);
    const float m10 = float_at(game, matrix + 0x10u);
    const float m14 = float_at(game, matrix + 0x14u);
    const float m18 = float_at(game, matrix + 0x18u);
    const float m20 = float_at(game, matrix + 0x20u);
    const float m24 = float_at(game, matrix + 0x24u);
    const float m28 = float_at(game, matrix + 0x28u);
    const float m30 = float_at(game, matrix + 0x30u);
    const float m34 = float_at(game, matrix + 0x34u);
    const float m38 = float_at(game, matrix + 0x38u);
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
    put_float(game, matrix + 0x10u, m04);
    put_float(game, matrix + 0x20u, m08);
    const float final_30 = f2b - f5b;
    const float final_38 = f4b - f1b;
    const float final_34 = f0b - f3b;
    put_float(game, matrix + 0x38u, final_38);
    put_float(game, matrix + 0x30u, final_30);
    put_float(game, matrix + 0x04u, m10);
    put_float(game, matrix + 0x24u, m18);
    put_float(game, matrix + 0x34u, final_34);
    put_float(game, matrix + 0x08u, m20);
    put_float(game, matrix + 0x18u, m24);
}

// Adds one column of a 4x4 matrix to another.
GT_FUNCTION(0x08B4E094u, func_08B4E094, Void, (Game &game, u32 matrix, u32 column, u32 a2)) {
    const u32 source = (a2 << 2) + matrix;
    const u32 first = (column << 2) + matrix;
    const float x = float_at(game, source);
    put_float(game, first, float_at(game, first) + x);
    const u32 second = ((column + 0x4u) << 2) + matrix;
    const float y = float_at(game, source + 0x10u);
    put_float(game, second, float_at(game, second) + y);
    const u32 third = ((column + 0x8u) << 2) + matrix;
    const float z = float_at(game, source + 0x20u);
    put_float(game, third, float_at(game, third) + z);
    const u32 fourth = ((column + 0xCu) << 2) + matrix;
    const float w = float_at(game, source + 0x30u);
    put_float(game, fourth, float_at(game, fourth) + w);
}

// Adds one row of a 4x4 matrix to another.
GT_FUNCTION(0x08B4E10Cu, func_08B4E10C, Void, (Game &game, u32 matrix, u32 row, u32 a2)) {
    const u32 source = (a2 << 4) + matrix;
    const u32 first = (row << 4) + matrix;
    const float x = float_at(game, source);
    put_float(game, first, float_at(game, first) + x);
    const u32 base = row << 2;
    const u32 second = ((base + 0x1u) << 2) + matrix;
    const float y = float_at(game, source + 0x4u);
    put_float(game, second, float_at(game, second) + y);
    const u32 third = ((base + 0x2u) << 2) + matrix;
    const float z = float_at(game, source + 0x8u);
    put_float(game, third, float_at(game, third) + z);
    const u32 fourth = ((base + 0x3u) << 2) + matrix;
    const float w = float_at(game, source + 0xCu);
    put_float(game, fourth, float_at(game, fourth) + w);
}

// Scales one column of a 4x4 matrix.
GT_FUNCTION(0x08B4E188u, func_08B4E188, Void, (Game &game, u32 matrix, u32 column, float scale)) {
    const u32 first = (column << 2) + matrix;
    put_float(game, first, hot::psp_mul(float_at(game, first), scale));
    const u32 second = ((column + 0x4u) << 2) + matrix;
    put_float(game, second, hot::psp_mul(scale, float_at(game, second)));
    const u32 third = ((column + 0x8u) << 2) + matrix;
    put_float(game, third, hot::psp_mul(scale, float_at(game, third)));
    const u32 fourth = ((column + 0xCu) << 2) + matrix;
    put_float(game, fourth, hot::psp_mul(scale, float_at(game, fourth)));
}

// Scales one row of a 4x4 matrix.
GT_FUNCTION(0x08B4E1E8u, func_08B4E1E8, Void, (Game &game, u32 matrix, u32 row, float scale)) {
    const u32 first = (row << 4) + matrix;
    put_float(game, first, hot::psp_mul(float_at(game, first), scale));
    const u32 base = row << 2;
    const u32 second = ((base + 0x1u) << 2) + matrix;
    put_float(game, second, hot::psp_mul(scale, float_at(game, second)));
    const u32 third = ((base + 0x2u) << 2) + matrix;
    put_float(game, third, hot::psp_mul(scale, float_at(game, third)));
    const u32 fourth = ((base + 0x3u) << 2) + matrix;
    put_float(game, fourth, hot::psp_mul(scale, float_at(game, fourth)));
}

// Adds the source vector times the factor to the destination vector, element by element.
GT_FUNCTION(0x08B4E2D4u, func_08B4E2D4, Void, (Game &game, u32 base, u32 a1, u32 a2, float factor)) {
    const u32 destination = (a1 << 4) + base;
    const u32 source = (a2 << 4) + base;
    const float x = hot::psp_mul(float_at(game, source), factor);
    put_float(game, destination, float_at(game, destination) + x);
    const float y = hot::psp_mul(factor, float_at(game, source + 0x4u));
    put_float(game, destination + 0x4u, float_at(game, destination + 0x4u) + y);
    const float z = hot::psp_mul(factor, float_at(game, source + 0x8u));
    put_float(game, destination + 0x8u, float_at(game, destination + 0x8u) + z);
    const float w = float_at(game, source + 0xCu);
    const float last = float_at(game, destination + 0xCu);
    put_float(game, destination + 0xCu, last + hot::psp_mul(factor, w));
}

// func_08B4E360(out = a0, fov = f12, aspect = f13, near = f14, far = f15): the perspective projection matrix: t = func_08B49F68(fov / 2) * near, the corner values of the frustum (t, -t, t * aspect...) as the asm
// computes them, written to out in the order of the original (the fourth column is 0, 0, -1, 0; the unused words 0). The temporaries keep the asm's register names.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B4E360u, func_08B4E360, Void, (Game &game, u32 out, float f0_given, float f22, float f21, float f20)) {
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
    put_float(game, out + 0x2Cu, f1);
    put(game, out + 0x3Cu, 0u);
    put(game, out + 0x10u, 0u);
    put(game, out + 0x30u, 0u);
    put(game, out + 4u, 0u);
    f2 = hot::psp_mul(f5, f2);
    f5 = hot::psp_mul(f5, f20);
    put(game, out + 0x34u, 0u);
    put_float(game, out + 0x28u, f5);
    f0 = hot::psp_mul(f4, f0);
    f4 = hot::psp_mul(f4, f21);
    put_float(game, out + 0x38u, f2);
    f22 = hot::psp_mul(f3, f22);
    f3 = hot::psp_mul(f3, f21);
    put_float(game, out + 0x14u, f4);
    put_float(game, out, f3);
    put_float(game, out + 0x20u, f22);
    put_float(game, out + 0x24u, f0);
    put(game, out + 8u, 0u);
    put(game, out + 0x18u, 0u);
    put(game, out + 0xCu, 0u);
    put(game, out + 0x1Cu, 0u);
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
GT_FUNCTION(0x08B4E660u, func_08B4E660, Word, (Game &game, u32 left, u32 right)) {
    u32 result = 1u;
    for (u32 index = 0u; index != 0x10u; ++index) {
        if (!(float_at(game, right + index * 4u) == float_at(game, left + index * 4u))) {
            result = 0u;
            break;
        }
    }
    return result;
}

// Outer product of two 2D vectors into a 2x2 matrix.
GT_FUNCTION(0x08B4E6BCu, func_08B4E6BC, Void, (Game &game, u32 out, u32 a, u32 b)) {
    const float b0 = float_at(game, b);
    put_float(game, out, hot::psp_mul(float_at(game, a), b0));
    const float b1 = float_at(game, b + 0x4u);
    put_float(game, out + 0x8u, hot::psp_mul(float_at(game, a), b1));
    const float again = float_at(game, b);
    put_float(game, out + 0x4u, hot::psp_mul(float_at(game, a + 0x4u), again));
    const float a1 = float_at(game, a + 0x4u);
    put_float(game, out + 0xCu, hot::psp_mul(a1, float_at(game, b + 0x4u)));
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
GT_FUNCTION(0x08B4E878u, func_08B4E878, Void, (Game &game, u32 out, u32 matrix, u32 vector)) {
    Frame frame(game, 0x10u);
    func_08B4E734(game, out, matrix);
    const float o0 = float_at(game, out + 0x30u), o1 = float_at(game, out + 0x34u);
    const float o2 = float_at(game, out + 0x38u), o3 = float_at(game, out + 0x3Cu);
    const float first0 = float_at(game, vector + 0x30u), first1 = float_at(game, vector + 0x34u);
    const float first2 = float_at(game, vector + 0x38u);
    put_float(game, out + 0x30u, o0 + ((hot::psp_mul(float_at(game, matrix), first0) + hot::psp_mul(float_at(game, matrix + 0x10u), first1)) +
                                    hot::psp_mul(float_at(game, matrix + 0x20u), first2)));
    const float second0 = float_at(game, vector + 0x30u), second1 = float_at(game, vector + 0x34u);
    const float second2 = float_at(game, vector + 0x38u);
    put_float(game, out + 0x34u, o1 + ((hot::psp_mul(float_at(game, matrix + 4u), second0) + hot::psp_mul(float_at(game, matrix + 0x14u), second1)) +
                                     hot::psp_mul(float_at(game, matrix + 0x24u), second2)));
    const float third0 = float_at(game, vector + 0x30u), third1 = float_at(game, vector + 0x34u);
    const float third2 = float_at(game, vector + 0x38u);
    put_float(game, out + 0x38u, o2 + ((hot::psp_mul(float_at(game, matrix + 8u), third0) + hot::psp_mul(float_at(game, matrix + 0x18u), third1)) +
                                     hot::psp_mul(float_at(game, matrix + 0x28u), third2)));
    const float fourth0 = float_at(game, vector + 0x30u), fourth1 = float_at(game, vector + 0x34u);
    const float fourth2 = float_at(game, vector + 0x38u);
    put_float(game, out + 0x3Cu, o3 + ((hot::psp_mul(float_at(game, matrix + 0xCu), fourth0) + hot::psp_mul(float_at(game, matrix + 0x1Cu), fourth1)) +
                                     hot::psp_mul(float_at(game, matrix + 0x2Cu), fourth2)));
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

GT_FUNCTION(0x08B4E9CCu, func_08B4E9CC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08B4E994(game, a0, a1, a2);
}

GT_FUNCTION(0x08B4E9D4u, func_08B4E9D4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B4E994(game, a0, a0, a1);
}

// func_08B4E9E0(dst, src): a null src does nothing; otherwise the sixteen words of src are copied to dst (all loaded first, stored in the order of the
// original: word 0, 15, 4, 8, 12, 1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11).
// Branches: none that matter, both outcomes of the null test are taken or are a plain return.
GT_FUNCTION(0x08B4E9E0u, func_08B4E9E0, Void, (Game &game, u32 destination, u32 source)) {
    if (source == 0u) return;
    u32 w[16];
    for (u32 i : {0u, 4u, 8u, 12u, 1u, 5u, 9u, 13u, 2u, 6u, 10u, 14u, 3u, 7u, 11u, 15u}) w[i] = word(game, source + i * 4u);
    for (u32 i : {0u, 15u, 4u, 8u, 12u, 1u, 5u, 9u, 13u, 2u, 6u, 10u, 14u, 3u, 7u, 11u}) put(game, destination + i * 4u, w[i]);
}

// 2x2 matrix product in place.
GT_FUNCTION(0x08B4EA70u, func_08B4EA70, Void, (Game &game, u32 self, u32 other)) {
    const float b3 = float_at(game, other + 0xCu);
    const float b0 = float_at(game, other);
    const float b1 = float_at(game, other + 0x4u);
    const float b2 = float_at(game, other + 0x8u);
    const float a0 = float_at(game, self);
    const float a2 = float_at(game, self + 0x8u);
    const float a1 = float_at(game, self + 0x4u);
    const float a3 = float_at(game, self + 0xCu);
    const float out2 = hot::psp_mul(a0, b2) + hot::psp_mul(a2, b3);
    const float out1 = hot::psp_mul(b0, a1) + hot::psp_mul(b1, a3);
    const float out3 = hot::psp_mul(b2, a1) + hot::psp_mul(b3, a3);
    const float out0 = hot::psp_mul(a0, b0) + hot::psp_mul(a2, b1);
    put_float(game, self + 0x8u, out2);
    put_float(game, self + 0xCu, out3);
    put_float(game, self, out0);
    put_float(game, self + 0x4u, out1);
}

// Copies the 16 bytes the callee writes into a local out to this (+0, +4, +8, +0xC); v0 is the callee's.
GT_FUNCTION(0x08B4EAD4u, func_08B4EAD4, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 out = frame.at(0u);
    func_08B4CFD8(game, out, a1, a2);
    const u32 f0 = word(game, out);
    const u32 f1 = word(game, out + 0xCu);
    const u32 f2 = word(game, out + 8u);
    const u32 f3 = word(game, out + 4u);
    put(game, self + 8u, f2);
    put(game, self, f0);
    put(game, self + 0xCu, f1);
    put(game, self + 4u, f3);
}

// Outer product of two 4-vectors into a 4x4 matrix.
GT_FUNCTION(0x08B4EB1Cu, func_08B4EB1C, Void, (Game &game, u32 out, u32 left, u32 right)) {
    for (u32 row = 0u; row != 4u; ++row) {
        u32 other = right;
        for (u32 index = row; index != row + 0x10u; index += 4u) {
            const float factor = float_at(game, other);
            put_float(game, out + index * 4u, hot::psp_mul(float_at(game, left), factor));
            other += 4u;
        }
        left += 4u;
    }
}

GT_FUNCTION(0x08B4EB70u, func_08B4EB70, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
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
    put_float(game, self + 0xCu, at0C);
    put_float(game, self, at00);
    put_float(game, self + 0x20u, at20);
    put_float(game, self + 0x18u, at18);
    put_float(game, self + 4u, at04);
    put_float(game, self + 0x10u, at10);
    put_float(game, self + 0x1Cu, at1C);
    put_float(game, self + 8u, at08);
    put_float(game, self + 0x14u, at14);
      // $f0 as the original leaves it
}

// func_08B4EBE0(a, b) / func_08B4E9D4(a, b): the same function with (a, a, b) in a0..a2.
GT_FUNCTION(0x08B4EBE0u, func_08B4EBE0, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B4EB70(game, a0, a0, a1);
}

// Reads a 2x2 block of a 4x4 matrix.
GT_FUNCTION(0x08B4EBECu, func_08B4EBEC, Void, (Game &game, u32 out, u32 matrix, u32 a2, u32 a3)) {
    const u32 row = static_cast<u32>(static_cast<s32>(a2) % 4);
    const u32 block = static_cast<u32>(static_cast<s32>(a3) / 4);
    const u32 low = matrix + (row << 2);
    put(game, out, word(game, low + (block << 4)));
    put(game, out + 0x8u, word(game, low + ((block + 0x1u) << 4)));
    const u32 high = matrix + ((row + 0x1u) << 2);
    put(game, out + 0x4u, word(game, (block << 4) + high));
    put(game, out + 0xCu, word(game, ((block + 0x1u) << 4) + high));
}

// Reads the 3x3 block of a 4x4 matrix that starts at column a2 % 4, row a3 / 4.
GT_FUNCTION(0x08B4EC64u, func_08B4EC64, Void, (Game &game, u32 out, u32 matrix, u32 a2, u32 a3)) {
    const s32 column = static_cast<s32>(a2) % 4;
    const s32 row = static_cast<s32>(a3) / 4;
    for (u32 x = 0; x < 3u; ++x) {
        for (u32 y = 0; y < 3u; ++y) {
            const u32 cell = matrix + static_cast<u32>(column) * 4u + x * 4u + ((static_cast<u32>(row) + y) << 4);
            put(game, out + y * 0xCu + x * 4u, word(game, cell));
        }
    }
}

// Writes a 2x2 block of a 4x4 matrix.
GT_FUNCTION(0x08B4ED2Cu, func_08B4ED2C, Void, (Game &game, u32 matrix, u32 source, u32 a2, u32 a3)) {
    const u32 row = static_cast<u32>(static_cast<s32>(a2) % 4);
    const u32 block = static_cast<u32>(static_cast<s32>(a3) / 4);
    const u32 low = matrix + (row << 2);
    put(game, low + (block << 4), word(game, source));
    put(game, low + ((block + 0x1u) << 4), word(game, source + 0x8u));
    const u32 high = matrix + ((row + 0x1u) << 2);
    put(game, (block << 4) + high, word(game, source + 0x4u));
    put(game, ((block + 0x1u) << 4) + high, word(game, source + 0xCu));
}

// Copies the four corners of one cell of a grid of 3 columns.
GT_FUNCTION(0x08B4EDA4u, func_08B4EDA4, Void, (Game &game, u32 out, u32 grid, u32 a2, u32 a3)) {
    const s32 column = static_cast<s32>(a2) % 3;
    const u32 row = static_cast<u32>(static_cast<s32>(a3) / 3);
    const u32 row_offset = row * 12u;
    const u32 next_row_offset = (row + 1u) * 12u;
    const u32 left = grid + (static_cast<u32>(column) << 2);
    put(game, out + 0x0u, word(game, left + row_offset));
    const u32 right = grid + (static_cast<u32>(column + 1) << 2);
    put(game, out + 0x8u, word(game, left + next_row_offset));
    put(game, out + 0x4u, word(game, row_offset + right));
    put(game, out + 0xCu, word(game, next_row_offset + right));
}

// Writes a 3x3 block into a 4x4 matrix, starting at column a2 % 4, row a3 / 4.
GT_FUNCTION(0x08B4EE3Cu, func_08B4EE3C, Void, (Game &game, u32 matrix, u32 in, u32 a2, u32 a3)) {
    const s32 column = static_cast<s32>(a2) % 4;
    const s32 row = static_cast<s32>(a3) / 4;
    for (u32 x = 0; x < 3u; ++x) {
        for (u32 y = 0; y < 3u; ++y) {
            const u32 cell = matrix + static_cast<u32>(column) * 4u + x * 4u + ((static_cast<u32>(row) + y) << 4);
            put(game, cell, word(game, in + y * 0xCu + x * 4u));
        }
    }
}

// Writes a 2x2 block (a1) into a matrix of 12-byte rows (a0) at column a2 % 3, row a3 / 3.
GT_FUNCTION(0x08B4EF04u, func_08B4EF04, Void, (Game &game, u32 matrix, u32 block, s32 index, u32 a3)) {
    const u32 column = static_cast<u32>(index % 3);
    const u32 row = static_cast<u32>(static_cast<s32>(a3) / 3);
    const u32 cell = matrix + column * 4u + row * 12u;
    put(game, cell, word(game, block));
    const u32 below = matrix + column * 4u + (row + 1u) * 12u;
    put(game, below, word(game, block + 8u));
    const u32 upper_right = word(game, block + 4u);
    put(game, matrix + (column + 1u) * 4u + row * 12u, upper_right);
    put(game, matrix + (column + 1u) * 4u + (row + 1u) * 12u, word(game, block + 0xCu));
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
GT_FUNCTION(0x08B4F5E0u, func_08B4F5E0, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x20u);
    const float q = func_08C524EC(game, other);
    const bool lower = q < float_of(0x3F666666u);
    call_address(game, lower ? 0x08B509C4u : 0x08B509CCu, {other, frame.at(0u), frame.at(4u), frame.at(8u)});
    const float x = float_at(game, frame.at(0u)), y = float_at(game, frame.at(4u)), z = float_at(game, frame.at(8u));
    call_address(game, lower ? 0x08B4C6BCu : 0x08B4C804u, {self}, {x, y, z});
}

GT_FUNCTION(0x08B4F678u, func_08B4F678, Void, (Game &game, u32 out, u32 vector, u32 fallback)) {
    if (float_at(game, vector) != 0.0f) {
        put_float(game, out, -float_at(game, vector + 4u));
        const float x = float_at(game, vector);
        put_float(game, out + 8u, 0.0f);
        put_float(game, out + 4u, x);
        return;
    }
    if (float_at(game, vector + 4u) != 0.0f) {
        put_float(game, out, 0.0f);
        put_float(game, out + 4u, -float_at(game, vector + 8u));
        const float y = float_at(game, vector + 4u);
        put_float(game, out + 8u, y);
        return;
    }
    const float z = float_at(game, vector + 8u);
    if (z != 0.0f) {
        put_float(game, out, z);
        put_float(game, out + 4u, 0.0f);
        put_float(game, out + 8u, -float_at(game, vector));
        return;
    }
    put_float(game, out, float_at(game, fallback));
    put_float(game, out + 4u, float_at(game, fallback + 4u));
    put_float(game, out + 8u, float_at(game, fallback + 8u));
}

GT_FUNCTION(0x08B4F714u, func_08B4F714, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C52548(game, a0, a1, a2, a3);
}

// func_08B4F798: a float vector at a1 is negated into a0 (its length reciprocal scales the x/y/z part); f0 = the length.
GT_FUNCTION(0x08B4F798u, func_08B4F798, Float, (Game &game, u32 out, u32 vector)) {
    Frame frame(game, 0x20u);
    const float answer = call_pointer(game, 0x08B4A744u, {vector}).f0;
    const float length = answer;
    if (length != 0.0f) {
        const float inverse = 1.0f / length;
        put_float(game, out, -float_at(game, vector));
        put_float(game, out + 4u, -float_at(game, vector + 4u));
        put_float(game, out + 8u, -float_at(game, vector + 8u));
        put(game, out + 0xCu, word(game, vector + 0xCu));
        call_pointer(game, 0x08B4A6A0u, {out}, {inverse});
    }
    return length;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B4F8C4 (a0 = destination quaternion, a1 = a rotation object): the magnitude of a1's float at +8 (0x08C524EC)
// picks the builder: below 0.9 0x08C52868 + 0x08B4C6BC, otherwise 0x08C527C0 + 0x08B4C804, both reading the frame
// triple they fill. v0 is the last call's answer.
GT_FUNCTION(0x08B4F8C4u, func_08B4F8C4, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    const float magnitude = func_08C524EC(game, source);
    const bool below = magnitude < std::bit_cast<float>(0x3F666666u);  // 0.9
    if (below) {
        func_08C52868(game, source, frame.at(0u), frame.at(4u), frame.at(8u));
        return func_08B4C6BC(game, self, float_at(game, frame.at(0u)), float_at(game, frame.at(4u)), float_at(game, frame.at(8u)));
    } else {
        func_08C527C0(game, source, frame.at(0u), frame.at(4u), frame.at(8u));
        return func_08B4C804(game, self, float_at(game, frame.at(0u)), float_at(game, frame.at(4u)), float_at(game, frame.at(8u)));
    }
}

GT_FUNCTION(0x08B4F95Cu, func_08B4F95C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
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
GT_FUNCTION(0x08B4F984u, func_08B4F984, Float, (Game &game, u32 source, u32 axis, u32 angle_out)) {
    Frame frame(game, 0x20u);
    float cosine = float_at(game, source + 0xCu);
    if (cosine < -1.0f) cosine = -1.0f;
    else if (!(cosine < 1.0f)) cosine = 1.0f;
    const float half = func_08B49F3C(game, cosine);
    const float sine = func_08B49CC8(game, half);
    if (sine == 0.0f) {
        put_float(game, axis + 0x8u, 0.0f);
        put_float(game, axis + 0x0u, 0.0f);
        put_float(game, axis + 0x4u, 0.0f);
    } else {
        const float inverse = 1.0f / sine;
        put(game, axis + 0x0u, word(game, source + 0x0u));
        put(game, axis + 0x4u, word(game, source + 0x4u));
        put(game, axis + 0x8u, word(game, source + 0x8u));
        func_08B4A5E8(game, axis, inverse);
    }
    put_float(game, angle_out, half + half);
    return sine;
}

// func_08B4FC34(out, q0, q1, f12 = t): the spherical interpolation of two 4-float quaternions. t == 0.0f copies q0 and t == 1.0f copies q1 into out. d = func_08B4A7EC(q0, q1) (the dot product, f0); d < 0.0f negates q1 into sp + 0x30 and calls itself with it (func_08B4FC34(out, q0, sp + 0x30; f12 = t)); 1.0f < d calls func_08B4FBBC(out, q0, q1; f12 = t) (the linear blend).
// Otherwise a = func_08B49F3C(f12 = d) (f24) and s = func_08B49CC8(f12 = a); s == 0.0f copies q0. Else k = 1.0f / s, w0 = func_08B49CC8(a * (1.0f - t)), w1 = func_08B49CC8(t * a); the copies of q0 (sp + 0x10) and q1 (sp) are scaled by func_08B4A6A0(copy; f12 = k * w0) and (f12 = k * w1), func_08B4A890(sp + 0x20, sp + 0x20, sp) adds them (the sum starts as a copy of the scaled q0) and out = the sum.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (t == 0.0f) {`; `if (t == 1.0f) {`; `if (d < 0.0f) {`; `if (1.0f < d) {`; `if (s == 0.0f) {`
GT_FUNCTION(0x08B4FC34u, func_08B4FC34, Void, (Game &game, u32 out, u32 q0, u32 q1, float t)) {
    Frame frame(game, 0x70u);
    const auto copy4 = [&](u32 destination, u32 source) {
        put(game, destination, word(game, source));
        put(game, destination + 4u, word(game, source + 4u));
        put(game, destination + 8u, word(game, source + 8u));
        put(game, destination + 0xCu, word(game, source + 0xCu));
    };
    if (t == 0.0f) {
        copy4(out, q0);
        return;
    }
    if (t == 1.0f) {
        copy4(out, q1);
        return;
    }
    const float d = func_08B4A7EC(game, q0, q1);
    if (d < 0.0f) {
        const u32 negated = frame.at(0x30u);
        put_float(game, negated, -float_at(game, q1));
        put_float(game, negated + 4u, -float_at(game, q1 + 4u));
        put_float(game, negated + 8u, -float_at(game, q1 + 8u));
        put_float(game, negated + 0xCu, -float_at(game, q1 + 0xCu));
        func_08B4FC34(game, out, q0, negated, t);
        return;
    }
    if (1.0f < d) {
        func_08B4FBBC(game, out, q0, q1, t);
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
    const u32 first = frame.at(0x10u), second = frame.at(0u), sum = frame.at(0x20u);
    put(game, first, word(game, q0));
    put(game, first + 4u, word(game, q0 + 4u));
    put(game, first + 8u, word(game, q0 + 8u));
    put(game, first + 0xCu, word(game, q0 + 0xCu));
    func_08B4A6A0(game, first, hot::psp_mul(k, w0));
    put(game, second + 8u, word(game, q1 + 8u));
    put(game, second + 0xCu, word(game, q1 + 0xCu));
    put(game, second, word(game, q1));
    put(game, second + 4u, word(game, q1 + 4u));
    func_08B4A6A0(game, second, hot::psp_mul(k, w1));
    copy4(sum, first);
    func_08B4A890(game, sum, sum, second);
    put(game, out + 4u, word(game, sum + 4u));
    put(game, out, word(game, sum));
    put(game, out + 0xCu, word(game, sum + 0xCu));
    put(game, out + 8u, word(game, sum + 8u));
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B4FFDC (a0 = destination quaternion, a1 / a2 = two vectors, f12 = a scale): quaternion between them. The cross
// product a1 x a2 gives |cross| = sin(angle) and a1 . a2 = cos(angle) decides the half turn; the angle (0x08B49D98) is
// scaled by f12 and handed to 0x08B4BB00 with the normalized cross. Parallel vectors take the perpendicular axis from
// 0x08B4F678 (half turn) or answer the identity quaternion. v0 stays as the entry v0: no callee writes it.
GT_FUNCTION(0x08B4FFDCu, func_08B4FFDC, Void, (Game &game, u32 dest, u32 first, u32 second, float scale)) {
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
            put_float(game, dest, 0.0f);
            put_float(game, dest + 4u, 0.0f);
            put_float(game, dest + 8u, 0.0f);
            put_float(game, dest + 0xCu, 1.0f);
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
