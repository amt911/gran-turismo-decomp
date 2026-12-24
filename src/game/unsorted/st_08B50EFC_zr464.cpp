// Structured rewrites of functions from 08B50EFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B50EFC_zr464 {

using namespace gt::game::structured;

// Inverts the 4x4 matrix given row by row in f12-f19 and in the eight floats on the caller's stack. The 16 inverse entries go
// to the pointers a0-a3, t0-t3 and the eight pointers on the stack. f0 returns the determinant (0: outputs untouched).
void func_08B50EFC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const float m00 = float_argument(ctx, 0);
    const float m01 = float_argument(ctx, 1);
    const float m02 = float_argument(ctx, 2);
    const float m03 = float_argument(ctx, 3);
    const float m10 = float_argument(ctx, 4);
    const float m11 = float_argument(ctx, 5);
    const float m12 = float_argument(ctx, 6);
    const float m13 = float_argument(ctx, 7);
    const float m20 = float_at(rt, frame.at(0xA0u));
    const float m21 = float_at(rt, frame.at(0xA4u));
    const float m22 = float_at(rt, frame.at(0xA8u));
    const float m23 = float_at(rt, frame.at(0xACu));
    const float m30 = float_at(rt, frame.at(0xB0u));
    const float m31 = float_at(rt, frame.at(0xB4u));
    const float m32 = float_at(rt, frame.at(0xB8u));
    const float m33 = float_at(rt, frame.at(0xBCu));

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
        const u32 ninth = word(rt, frame.at(0x80u));  // read before the first store
        put_float(rt, argument(ctx, 0), inverse_00);
        const float inverse_21 = psp_mul(scale, psp_mul(m23, minor_03_01) - psp_mul(m03, minor_23_01) -
                                                    psp_mul(m33, minor_02_01));
        put_float(rt, argument(ctx, 1), inverse_01);
        const float inverse_22 = psp_mul(scale, psp_mul(m03, minor_13_01) - psp_mul(m13, minor_03_01) +
                                                    psp_mul(minor_01_01, m33));
        put_float(rt, argument(ctx, 2), inverse_02);
        const float inverse_23 = psp_mul(scale, psp_mul(minor_02_01, m13) - psp_mul(minor_12_01, m03) -
                                                    psp_mul(minor_01_01, m23));
        put_float(rt, argument(ctx, 3), inverse_03);
        const float bottom = float_at(rt, frame.at(0xB8u));  // m32, loaded again after the first stores
        put_float(rt, argument(ctx, 4), inverse_10);
        put_float(rt, argument(ctx, 5), inverse_11);
        put_float(rt, argument(ctx, 6), inverse_12);
        const float inverse_30 = psp_mul(scale, psp_mul(m22, minor_13_01) - psp_mul(m12, minor_23_01) -
                                                    psp_mul(bottom, minor_12_01));
        put_float(rt, argument(ctx, 7), inverse_13);
        const float inverse_32 = psp_mul(scale, psp_mul(m12, minor_03_01) - psp_mul(m02, minor_13_01) -
                                                    psp_mul(minor_01_01, bottom));
        const float inverse_31 = psp_mul(scale, psp_mul(m02, minor_23_01) - psp_mul(m22, minor_03_01) +
                                                    psp_mul(bottom, minor_02_01));
        put_float(rt, ninth, inverse_20);
        const float inverse_33 = psp_mul(scale, psp_mul(minor_12_01, m02) - psp_mul(minor_02_01, m12) +
                                                    psp_mul(minor_01_01, m22));
        put_float(rt, word(rt, frame.at(0x84u)), inverse_21);
        put_float(rt, word(rt, frame.at(0x88u)), inverse_22);
        put_float(rt, word(rt, frame.at(0x8Cu)), inverse_23);
        put_float(rt, word(rt, frame.at(0x90u)), inverse_30);
        put_float(rt, word(rt, frame.at(0x94u)), inverse_31);
        const u32 last_but_one = word(rt, frame.at(0x98u));
        put_float(rt, last_but_one, inverse_32);
        put_float(rt, word(rt, frame.at(0x9Cu)), inverse_33);
        give(ctx, last_but_one);
    }
    give_float(ctx, det);
}

// Compares two string records (each starting with a data pointer): 1 when equal, 0 when not. Equal data pointers answer 1
// at once; otherwise the blocks behind them (+0x10) are compared (a null one answering 0), then the temporaries at sp+8 / sp+4
// take both strings (0x08B5C4B0), are compared over the shorter length (0x08B36170) and released.
void func_08B5C7D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = argument(ctx, 0), right = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    u32 equal;
    {
        Saved saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                     {21u, 0x34u}, {22u, 0x38u}, {31u, 0x3Cu}});
        const u32 left_data = word(rt, left);
        const u32 right_data = word(rt, right);
        if (left_data == right_data) {
            give(ctx, 1u);
            return;
        }
        const u32 left_rep = word(rt, left_data + 0x10u);
        const u32 left_string = word(rt, left_rep);
        if (left_string == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 right_rep = word(rt, right_data + 0x10u);
        const u32 right_string = word(rt, right_rep);
        if (right_string == 0u) {
            give(ctx, 0u);
            return;
        }
        if (call(rt, ctx, 0x08B35FD8u, {left_string, right_string}) != 0u) {
            give(ctx, 0u);
            return;
        }
        if (word(rt, left_rep + 4u) == 0u && word(rt, right_rep + 4u) == 0u) {
            give(ctx, 1u);
            return;
        }
        call(rt, ctx, 0x08B5C4B0u, {frame.at(0x8u), left});
        call(rt, ctx, 0x08B5C4B0u, {frame.at(0x4u), right});
        const u32 second = word(rt, frame.at(0x4u));
        u32 first = word(rt, frame.at(0x8u));
        const u32 second_length = word(rt, second - 0xCu);
        const u32 first_length = word(rt, first - 0xCu);
        put(rt, frame.at(0x10u), second_length);
        put(rt, frame.at(0xCu), first_length);
        const u32 shorter = second_length < first_length ? frame.at(0x10u) : frame.at(0xCu);
        const u32 compared = call(rt, ctx, 0x08B36170u, {first, second, word(rt, shorter), shorter});
        u32 difference = first_length - second_length;
        if (compared != 0u) difference = compared;
        equal = difference < 1u ? 1u : 0u;
        // Release the two temporaries, except the shared representation at 0x08D77498.
        if (second - 0xCu != 0x08D77498u) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {second - 4u, 0xFFFFFFFFu})) <= 0)
                call(rt, ctx, 0x08C74884u, {second - 0xCu, frame.at(0x1u)});
            first = word(rt, frame.at(0x8u));
        }
        if (first - 0xCu != 0x08D77498u) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {first - 4u, 0xFFFFFFFFu})) <= 0)
                call(rt, ctx, 0x08C74884u, {first - 0xCu, frame.at(0x0u)});
        }
    }
    give(ctx, equal);
}

// Looks up `value` (index 0x08B5C2B0(value)) in the table at *(state + 4), bounded by the count at state + 8 minus one;
// a zero or out-of-range entry goes to the non-returning report 0x08B5AFDC(0x08CB57AC). Otherwise tail-calls
// 0x08B5D3DC(out, value, entry).
void func_08B5D6B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), state = argument(ctx, 1), value = argument(ctx, 2);
    u32 entry = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const u32 index = call(rt, ctx, 0x08B5C2B0u, {value});
        const u32 last = word(rt, state + 8u) - 1u;
        u32 left_over = index * 4u;
        if (!(last < index)) {
            left_over += word(rt, state + 4u);
            entry = word(rt, left_over);
        }
        if (entry == 0u) {
            give(ctx, left_over);
            call(rt, ctx, 0x08B5AFDCu, {0x08CB57ACu});
            return;  // the report does not return
        }
    }
    tail_call(ctx, 0x08B5D3DCu, {out, value, entry});
}

// Builds the two-word object at 0x08D726DC through 0x08B5D788(object, 2), stores it in the globals 0x08D6E120 and
// 0x08D6E124 and tail-calls 0x08B5C14C(0x08D726D8, object).
void func_08B5DDFC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kObject = 0x08D726DCu;
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        call(rt, ctx, 0x08B5D788u, {kObject, 2u});
        put(rt, 0x08D6E124u, kObject);
        put(rt, 0x08D6E120u, kObject);
    }
    give(ctx, 0x08D70000u);  // the upper half of the global's address, still in v0
    tail_call(ctx, 0x08B5C14Cu, {0x08D726D8u, kObject});
}

} // namespace st_08B50EFC_zr464
} // namespace gt::game

GT_DECOMP(0x08B50EFCu, gt::game::st_08B50EFC_zr464::func_08B50EFC, gt::ReturnKind::Float);
GT_DECOMP(0x08B5C7D0u, gt::game::st_08B50EFC_zr464::func_08B5C7D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B5D6B0u, gt::game::st_08B50EFC_zr464::func_08B5D6B0, gt::ReturnKind::Word);
GT_DECOMP(0x08B5DDFCu, gt::game::st_08B50EFC_zr464::func_08B5DDFC, gt::ReturnKind::Word);
