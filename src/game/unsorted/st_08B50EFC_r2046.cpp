// Structured rewrites of functions from 08B50EFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Inverts the 4x4 matrix `m`, given row by row; the second half of it is on the caller's stack. The 16 inverse entries go to
// the eight `out` pointers and to the eight pointers on the stack. Returns nothing; a determinant of 0 leaves the outputs untouched.
GT_FUNCTION(0x08B50EFCu, invert_4x4_matrix, Void, (Game &game, Ptr<float> out_00, Ptr<float> out_01, Ptr<float> out_02, Ptr<float> out_03, Ptr<float> out_10, Ptr<float> out_11, Ptr<float> out_12, Ptr<float> out_13, float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13)) {
    Frame frame(game, 0x80u);
    const float m20 = float_at(game, frame.at(0xA0u));
    const float m21 = float_at(game, frame.at(0xA4u));
    const float m22 = float_at(game, frame.at(0xA8u));
    const float m23 = float_at(game, frame.at(0xACu));
    const float m30 = float_at(game, frame.at(0xB0u));
    const float m31 = float_at(game, frame.at(0xB4u));
    const float m32 = float_at(game, frame.at(0xB8u));
    const float m33 = float_at(game, frame.at(0xBCu));

    // 2x2 minors, named minor_<rows>_<columns>.
    const float minor_23_23 = psp_mul(m22, m33) - psp_mul(m32, m23);
    const float minor_02_01 = psp_mul(m00, m21) - psp_mul(m01, m20);
    const float minor_13_23 = psp_mul(m33, m12) - psp_mul(m32, m13);
    const float minor_01_01 = psp_mul(m00, m11) - psp_mul(m10, m01);
    const float minor_12_23 = psp_mul(m23, m12) - psp_mul(m22, m13);
    const float minor_03_01 = psp_mul(m00, m31) - psp_mul(m01, m30);
    const float minor_12_01 = psp_mul(m10, m21) - psp_mul(m11, m20);
    const float minor_03_23 = psp_mul(m33, m02) - psp_mul(m32, m03);
    const float minor_02_23 = psp_mul(m23, m02) - psp_mul(m22, m03);
    const float minor_13_01 = psp_mul(m10, m31) - psp_mul(m11, m30);
    const float minor_23_01 = psp_mul(m20, m31) - psp_mul(m21, m30);
    const float minor_01_23 = psp_mul(m13, m02) - psp_mul(m12, m03);

    const float det = psp_mul(minor_01_01, minor_23_23) - psp_mul(minor_02_01, minor_13_23) +
                      psp_mul(minor_03_01, minor_12_23) + psp_mul(minor_12_01, minor_03_23) -
                      psp_mul(minor_13_01, minor_02_23) + psp_mul(minor_23_01, minor_01_23);
    if (det != 0.0f) {
        const float scale = 1.0f / det;
        const float inverse_00 = psp_mul(scale, psp_mul(m11, minor_23_23) + psp_mul(m31, minor_12_23) -
                                                    psp_mul(m21, minor_13_23));
        const float inverse_01 = psp_mul(scale, psp_mul(m21, minor_03_23) - psp_mul(m31, minor_02_23) -
                                                    psp_mul(m01, minor_23_23));
        const float inverse_02 = psp_mul(scale, psp_mul(m01, minor_13_23) + psp_mul(m31, minor_01_23) -
                                                    psp_mul(m11, minor_03_23));
        const float inverse_03 = psp_mul(scale, psp_mul(m11, minor_02_23) - psp_mul(m21, minor_01_23) -
                                                    psp_mul(m01, minor_12_23));
        const float inverse_10 = psp_mul(scale, psp_mul(m20, minor_13_23) - psp_mul(m10, minor_23_23) -
                                                    psp_mul(m30, minor_12_23));
        const float inverse_11 = psp_mul(scale, psp_mul(m00, minor_23_23) + psp_mul(m30, minor_02_23) -
                                                    psp_mul(m20, minor_03_23));
        const float inverse_12 = psp_mul(scale, psp_mul(m10, minor_03_23) - psp_mul(m30, minor_01_23) -
                                                    psp_mul(m00, minor_13_23));
        const float inverse_13 = psp_mul(scale, psp_mul(m00, minor_12_23) + psp_mul(m20, minor_01_23) -
                                                    psp_mul(m10, minor_02_23));
        const float inverse_20 = psp_mul(scale, psp_mul(m13, minor_23_01) - psp_mul(m23, minor_13_01) +
                                                    psp_mul(m33, minor_12_01));
        const Ptr<float> out_20 = word(game, frame.at(0x80u));  // read before the first store
        *out_00 = inverse_00;
        const float inverse_21 = psp_mul(scale, psp_mul(m23, minor_03_01) - psp_mul(m03, minor_23_01) -
                                                    psp_mul(m33, minor_02_01));
        *out_01 = inverse_01;
        const float inverse_22 = psp_mul(scale, psp_mul(m03, minor_13_01) - psp_mul(m13, minor_03_01) +
                                                    psp_mul(minor_01_01, m33));
        *out_02 = inverse_02;
        const float inverse_23 = psp_mul(scale, psp_mul(minor_02_01, m13) - psp_mul(minor_12_01, m03) -
                                                    psp_mul(minor_01_01, m23));
        *out_03 = inverse_03;
        const float bottom = float_at(game, frame.at(0xB8u));  // m32, loaded again after the first stores
        *out_10 = inverse_10;
        *out_11 = inverse_11;
        *out_12 = inverse_12;
        const float inverse_30 = psp_mul(scale, psp_mul(m22, minor_13_01) - psp_mul(m12, minor_23_01) -
                                                    psp_mul(bottom, minor_12_01));
        *out_13 = inverse_13;
        const float inverse_32 = psp_mul(scale, psp_mul(m12, minor_03_01) - psp_mul(m02, minor_13_01) -
                                                    psp_mul(minor_01_01, bottom));
        const float inverse_31 = psp_mul(scale, psp_mul(m02, minor_23_01) - psp_mul(m22, minor_03_01) +
                                                    psp_mul(bottom, minor_02_01));
        *out_20 = inverse_20;
        const float inverse_33 = psp_mul(scale, psp_mul(minor_12_01, m02) - psp_mul(minor_02_01, m12) +
                                                    psp_mul(minor_01_01, m22));
        put_float(game, word(game, frame.at(0x84u)), inverse_21);
        put_float(game, word(game, frame.at(0x88u)), inverse_22);
        put_float(game, word(game, frame.at(0x8Cu)), inverse_23);
        put_float(game, word(game, frame.at(0x90u)), inverse_30);
        put_float(game, word(game, frame.at(0x94u)), inverse_31);
        const Ptr<float> out_32 = word(game, frame.at(0x98u));
        *out_32 = inverse_32;
        put_float(game, word(game, frame.at(0x9Cu)), inverse_33);
    }
}

} // namespace gt::game
