// Structured rewrites of functions from 08B4B86C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B4B86C {

using namespace gt::game::structured;

namespace {

// FPU multiply and add with the asm's operand order: of two NaN operands the first one comes back.
static float mul_r535(float a, float b) { return std::isnan(a) ? a + a : psp_mul(a, b); }
static float add_r535(float a, float b) { return std::isnan(a) ? a + a : a + b; }

// $s0 / $s1 as the original holds them across calls and reloads them from its frame on exit.
static void set_s0_r535(AllegrexContext &ctx, u32 value) { ctx.gpr[16] = value; }
static void set_s1_r535(AllegrexContext &ctx, u32 value) { ctx.gpr[17] = value; }

} // namespace

} // namespace st_08B4B86C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B4B86C;

// Writes to the three floats at `out` twice the product of the matrix built from the quaternion and the vector `input`.
// The vector is read again for each row, after the store of the row before: the output may be the input.
GT_FUNCTION(0x08B4B86Cu, rotate_vector3_by_quaternion, Void, (Game &game, Ptr<Vector4> quaternion, Ptr<Vector3> out, Ptr<Vector3> input)) {
    const float q1 = quaternion->y;
    const float q0 = quaternion->x;
    const float q2 = quaternion->z;
    const float q3 = quaternion->w;
    const float half = 0.5f;
    const float q1q1 = mul_r535(q1, q1), q0q1 = mul_r535(q0, q1), q2q3 = mul_r535(q2, q3), q2q2 = mul_r535(q2, q2);
    const float q1q3 = mul_r535(q1, q3), q0q2 = mul_r535(q0, q2), q0q0 = mul_r535(q0, q0);
    const float q1q2 = mul_r535(q1, q2), q0q3 = mul_r535(q0, q3);
    {  // row 0
        const float m0 = (half - q1q1) - q2q2, m1 = q0q1 - q2q3, m2 = add_r535(q0q2, q1q3);
        float sum = mul_r535(m0, input->x);
        sum = add_r535(sum, mul_r535(m1, input->y));
        sum = add_r535(sum, mul_r535(m2, input->z));
        out->x = sum + sum;
    }
    {  // row 1
        const float m0 = add_r535(q0q1, q2q3), m1 = (half - q2q2) - q0q0, m2 = q1q2 - q0q3;
        float sum = mul_r535(m0, input->x);
        sum = add_r535(sum, mul_r535(m1, input->y));
        sum = add_r535(sum, mul_r535(m2, input->z));
        out->y = sum + sum;
    }
    {  // row 2
        const float m0 = q0q2 - q1q3, m1 = add_r535(q0q3, q1q2), m2 = (half - q0q0) - q1q1;
        float sum = mul_r535(m0, input->x);
        sum = add_r535(sum, mul_r535(m1, input->y));
        sum = add_r535(sum, mul_r535(m2, input->z));
        out->z = sum + sum;
    }
}

// Inverts the 3x3 matrix with rows (a b c), (d e f), (g h w), w being the float on the stack, by its cofactors, into the nine floats
// pointed to, row by row (the last pointer is on the stack too); writes nothing when the determinant is 0.
GT_FUNCTION(0x08B50DD4u, invert_3x3_matrix, Void, (Game &game, Ptr<float> out00, Ptr<float> out01, Ptr<float> out02, Ptr<float> out10, Ptr<float> out11, Ptr<float> out12, Ptr<float> out20, Ptr<float> out21, float a, float b, float c, float d, float e, float f, float g, float h)) {
    Frame frame(game, 0x10u);
    const float w = float_at(game, frame.at(0x14u));
    const float minus_c = -c;
    const float bf = mul_r535(b, f), cd = mul_r535(c, d), fa = mul_r535(f, a), minus_ce = mul_r535(minus_c, e);
    const float gbf = mul_r535(g, bf), cdh = mul_r535(cd, h), minus_ceg = mul_r535(minus_ce, g);
    const float bd = mul_r535(b, d), hfa = mul_r535(h, fa), ea = mul_r535(e, a);
    float sum = add_r535(minus_ceg, gbf);
    const float eg = mul_r535(e, g), minus_cg = mul_r535(minus_c, g);
    sum = add_r535(sum, cdh);
    const float bdw = mul_r535(bd, w), dw = mul_r535(d, w), ew = mul_r535(e, w);
    sum = sum - hfa;
    const float gf = mul_r535(g, f), bd_again = mul_r535(b, d), gb = mul_r535(g, b), bw = mul_r535(b, w), ha = mul_r535(h, a);
    sum = sum - bdw;
    const float aw = mul_r535(a, w), wea = mul_r535(w, ea), ch = mul_r535(c, h), fh = mul_r535(f, h), dh = mul_r535(d, h);
    const float determinant = add_r535(sum, wea);
    const float cofactor01 = ch - bw;
    const float cofactor00 = ew - fh;
    const float cofactor02 = add_r535(minus_ce, bf);
    const float cofactor10 = gf - dw;
    const float cofactor11 = add_r535(minus_cg, aw);
    const float cofactor12 = cd - fa;
    const float cofactor20 = dh - eg;
    const float cofactor21 = gb - ha;
    const float cofactor22 = ea - bd_again;
    if (determinant == 0.0f) return;
    const float inverse = 1.0f / determinant;
    const Ptr<float> out22 = word(game, frame.at(0x10u));
    *out00 = mul_r535(inverse, cofactor00);
    *out01 = mul_r535(inverse, cofactor01);
    *out02 = mul_r535(inverse, cofactor02);
    *out10 = mul_r535(inverse, cofactor10);
    *out11 = mul_r535(inverse, cofactor11);
    *out12 = mul_r535(inverse, cofactor12);
    *out20 = mul_r535(inverse, cofactor20);
    *out21 = mul_r535(inverse, cofactor21);
    *out22 = mul_r535(inverse, cofactor22);
}

// Float math wrapper around exp (f12 = x): reports overflow/underflow through matherr and errno and returns the result.
GT_FUNCTION(0x08B67100u, compute_exponential_checked, Float, (Game &game, float x)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    const float result = func_08B6AB30(game, x);
    const u32 version = g_math_mode;
    if (version == 0xFFFFFFFFu) {
        return result;
    }
    if (is_float_finite(game, x) == 0u) {
        return result;
    }
    const bool overflow = g_exponential_overflow_threshold < x;
    if (!overflow && !(x < g_exponential_underflow_threshold)) {
        return result;
    }
    local_0 = overflow ? 3u : 4u;
    local_4 = text_08CB5E54;
    local_20 = 0u;
    const u64 both = float_to_double(game, x);
    const u32 low = static_cast<u32>(both);
    const u32 high = static_cast<u32>(both >> 32);
    local_8 = low;
    local_C = high;
    local_10 = low;
    local_14 = high;
    if (!overflow) {
        local_18 = 0u;
        local_1C = 0u;
    } else if (version != 0u) {
        local_18 = g_math_constant_low;
        local_1C = g_math_constant_high;
    } else {
        local_18 = g_08CB6600;
        local_1C = g_08CB6604;
    }
    // Version 2 skips matherr; errno is set to ERANGE also when matherr answers 0.
    if (version == 2u || func_08B6E524(game) == 0u) {
        const Ptr<u32> errno_address = get_thread_record(game);
        *errno_address = 0x22u;
    }
    u32 value_low;
    u32 value_high;
    if (local_20 != 0u) {
        const Ptr<Object_08B67100_errno_address_v2> errno_address = get_thread_record(game);
        const u32 error = local_20;
        value_low = local_18;
        value_high = local_1C;
        errno_address->f0 = error;
    } else {
        value_low = local_18;
        value_high = local_1C;
    }
    return double_to_float(game, value_low, value_high);
}

// log2 of the float x = f12: the exponent is split out of the bit pattern (a denormal is scaled by 0x08CB63FC and the
// exponent offset by -25) and 0x08B6AF7C gives the mantissa part; zero, negative and inf/NaN take the special paths.
GT_FUNCTION(0x08B6B238u, compute_base10_log, Float, (Game &game, float x)) {
    GT_FRAME(0x20u);
    u32 bits = bits_of(x);
    if ((bits & 0x7FFFFFFFu) == 0u) {
        return g_08CB63F8 / 0.0f;
    }
    if (signed_of(bits) < 0) {
        return (x - x) / 0.0f;
    }
    if (signed_of(bits) > 0x7F7FFFFF) {
        return x + x;
    }
    u32 adjust = 0u;
    if (signed_of(bits) <= 0x007FFFFF) {
        const float scaled = mul_r535(x, g_base10_log_input_scale);
        bits = bits_of(scaled);
        adjust = 0xFFFFFFE7u;
    }
    u32 exponent = adjust + static_cast<u32>(signed_of(bits) >> 23);
    exponent -= 0x7Fu;
    const u32 underflow = exponent >> 31;
    const u32 mantissa_bits = (bits & 0x7FFFFFu) | ((0x7Fu - underflow) << 23);
    exponent += underflow;
    const float exponent_float = static_cast<float>(signed_of(exponent));
    const float mantissa = compute_natural_log(game, float_of(mantissa_bits));
    const float high_part = mul_r535(exponent_float, g_base10_log_high_scale);
    const float low_part = mul_r535(mantissa, g_base10_log_low_scale);
    const float sum = add_r535(high_part, low_part);
    return add_r535(sum, mul_r535(exponent_float, g_base10_log_final_scale));
}

} // namespace gt::game
