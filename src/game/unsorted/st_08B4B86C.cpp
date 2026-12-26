// Structured rewrites of functions from 08B4B86C on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08B4B86Cu, func_08B4B86C, Void, (Game &game, u32 quaternion, u32 out, u32 input)) {
    const float q1 = float_at(game, quaternion + 4u);
    const float q0 = float_at(game, quaternion);
    const float q2 = float_at(game, quaternion + 8u);
    const float q3 = float_at(game, quaternion + 0xCu);
    const float half = 0.5f;
    const float q1q1 = mul_r535(q1, q1), q0q1 = mul_r535(q0, q1), q2q3 = mul_r535(q2, q3), q2q2 = mul_r535(q2, q2);
    const float q1q3 = mul_r535(q1, q3), q0q2 = mul_r535(q0, q2), q0q0 = mul_r535(q0, q0);
    const float q1q2 = mul_r535(q1, q2), q0q3 = mul_r535(q0, q3);
    {  // row 0
        const float m0 = (half - q1q1) - q2q2, m1 = q0q1 - q2q3, m2 = add_r535(q0q2, q1q3);
        float sum = mul_r535(m0, float_at(game, input));
        sum = add_r535(sum, mul_r535(m1, float_at(game, input + 4u)));
        sum = add_r535(sum, mul_r535(m2, float_at(game, input + 8u)));
        put_float(game, out, sum + sum);
    }
    {  // row 1
        const float m0 = add_r535(q0q1, q2q3), m1 = (half - q2q2) - q0q0, m2 = q1q2 - q0q3;
        float sum = mul_r535(m0, float_at(game, input));
        sum = add_r535(sum, mul_r535(m1, float_at(game, input + 4u)));
        sum = add_r535(sum, mul_r535(m2, float_at(game, input + 8u)));
        put_float(game, out + 4u, sum + sum);
    }
    {  // row 2
        const float m0 = q0q2 - q1q3, m1 = add_r535(q0q3, q1q2), m2 = (half - q0q0) - q1q1;
        float sum = mul_r535(m0, float_at(game, input));
        sum = add_r535(sum, mul_r535(m1, float_at(game, input + 4u)));
        sum = add_r535(sum, mul_r535(m2, float_at(game, input + 8u)));
        put_float(game, out + 8u, sum + sum);
    }
}

// Inverts the 3x3 matrix given by f12-f19 (a..h) and the stack float at sp+4 (w) into the nine floats pointed to by
// a0-a3, t0-t3 and the stack word at sp+0; f0 returns the determinant (0: nothing written).
GT_FUNCTION(0x08B50DD4u, func_08B50DD4, Void,
            (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a, float b, float c, float d, float e, float f, float g, float h)) {
    Frame frame(game, 0x10u);
    const float w = float_at(game, frame.at(0x14u));
    const float minus_c = -c;
    const float bf = mul_r535(b, f);
    const float cd = mul_r535(c, d);
    const float fa = mul_r535(f, a);
    const float minus_ce = mul_r535(minus_c, e);
    const float gbf = mul_r535(g, bf);
    const float cdh = mul_r535(cd, h);
    const float first = mul_r535(minus_ce, g);
    const float bd = mul_r535(b, d);
    const float hfa = mul_r535(h, fa);
    const float ea = mul_r535(e, a);
    float determinant = add_r535(first, gbf);
    const float eg = mul_r535(e, g);
    const float minus_cg = mul_r535(minus_c, g);
    determinant = add_r535(determinant, cdh);
    const float bdw = mul_r535(bd, w);
    const float dw = mul_r535(d, w);
    const float ew = mul_r535(e, w);
    determinant = determinant - hfa;
    const float gf = mul_r535(g, f);
    const float bd2 = mul_r535(b, d);
    const float gb = mul_r535(g, b);
    const float bw = mul_r535(b, w);
    const float ha = mul_r535(h, a);
    determinant = determinant - bdw;
    const float aw = mul_r535(a, w);
    const float wea = mul_r535(w, ea);
    const float ch = mul_r535(c, h);
    const float fh = mul_r535(f, h);
    const float dh = mul_r535(d, h);
    determinant = add_r535(determinant, wea);
    const float m3 = ch - bw;
    const float m2 = ew - fh;
    const float m4 = add_r535(minus_ce, bf);
    const float m5 = gf - dw;
    const float m6 = add_r535(minus_cg, aw);
    const float m7 = cd - fa;
    const float m8 = dh - eg;
    const float m1 = gb - ha;
    const float m9 = ea - bd2;
    if (determinant == 0.0f) return;
    const float inverse = 1.0f / determinant;
    const u32 last = word(game, frame.at(0x10u));
    put_float(game, a0, mul_r535(inverse, m2));
    put_float(game, a1, mul_r535(inverse, m3));
    put_float(game, a2, mul_r535(inverse, m4));
    put_float(game, a3, mul_r535(inverse, m5));
    put_float(game, a4, mul_r535(inverse, m6));
    put_float(game, a5, mul_r535(inverse, m7));
    put_float(game, a6, mul_r535(inverse, m8));
    put_float(game, a7, mul_r535(inverse, m1));
    put_float(game, last, mul_r535(inverse, m9));
}

// Float math wrapper around exp (f12 = x): reports overflow/underflow through matherr and errno and returns the result.
GT_FUNCTION(0x08B67100u, func_08B67100, Float, (Game &game, float x)) {
    Frame frame(game, 0x50u);
    const float result = func_08B6AB30(game, x);
    const u32 version = word(game, 0x08C96698u);
    if (version == 0xFFFFFFFFu) {
        return result;
    }
    if (func_08B6EC94(game, x) == 0u) {
        return result;
    }
    const bool overflow = float_at(game, 0x08CB62BCu) < x;
    if (!overflow && !(x < float_at(game, 0x08CB62C0u))) {
        return result;
    }
    put(game, frame.at(0u), overflow ? 3u : 4u);
    put(game, frame.at(4u), 0x08CB5E54u);
    put(game, frame.at(0x20u), 0u);
    const u64 both = func_08B70F28(game, x);
    const u32 low = static_cast<u32>(both);
    const u32 high = static_cast<u32>(both >> 32);
    put(game, frame.at(8u), low);
    put(game, frame.at(0xCu), high);
    put(game, frame.at(0x10u), low);
    put(game, frame.at(0x14u), high);
    if (!overflow) {
        put(game, frame.at(0x18u), 0u);
        put(game, frame.at(0x1Cu), 0u);
    } else if (version != 0u) {
        put(game, frame.at(0x18u), word(game, 0x08C96690u));
        put(game, frame.at(0x1Cu), word(game, 0x08C96694u));
    } else {
        put(game, frame.at(0x18u), word(game, 0x08CB6600u));
        put(game, frame.at(0x1Cu), word(game, 0x08CB6604u));
    }
    // Version 2 skips matherr; errno is set to ERANGE also when matherr answers 0.
    if (version == 2u || func_08B6E524(game) == 0u) {
        const u32 errno_address = func_08B77D40(game);
        put(game, errno_address, 0x22u);
    }
    u32 value_low, value_high;
    if (word(game, frame.at(0x20u)) != 0u) {
        const u32 errno_address = func_08B77D40(game);
        const u32 error = word(game, frame.at(0x20u));
        value_low = word(game, frame.at(0x18u));
        value_high = word(game, frame.at(0x1Cu));
        put(game, errno_address, error);
    } else {
        value_low = word(game, frame.at(0x18u));
        value_high = word(game, frame.at(0x1Cu));
    }
    return func_08B71EC8(game, value_low, value_high);
}

// log2 of the float x = f12: the exponent is split out of the bit pattern (a denormal is scaled by 0x08CB63FC and the
// exponent offset by -25) and 0x08B6AF7C gives the mantissa part; zero, negative and inf/NaN take the special paths.
GT_FUNCTION(0x08B6B238u, func_08B6B238, Float, (Game &game, float x)) {
    Frame frame(game, 0x20u);
    u32 bits = bits_of(x);
    if ((bits & 0x7FFFFFFFu) == 0u) {
        return float_at(game, 0x08CB63F8u) / 0.0f;
    }
    if (signed_of(bits) < 0) {
        return (x - x) / 0.0f;
    }
    if (signed_of(bits) > 0x7F7FFFFF) {
        return x + x;
    }
    u32 adjust = 0u;
    if (signed_of(bits) <= 0x007FFFFF) {
        const float scaled = mul_r535(x, float_at(game, 0x08CB63FCu));
        bits = bits_of(scaled);
        adjust = 0xFFFFFFE7u;
    }
    u32 exponent = adjust + static_cast<u32>(signed_of(bits) >> 23);
    exponent -= 0x7Fu;
    const u32 underflow = exponent >> 31;
    const u32 mantissa_bits = (bits & 0x7FFFFFu) | ((0x7Fu - underflow) << 23);
    exponent += underflow;
    const float exponent_float = static_cast<float>(signed_of(exponent));
    const float mantissa = func_08B6AF7C(game, float_of(mantissa_bits));
    const float high_part = mul_r535(exponent_float, float_at(game, 0x08CB6400u));
    const float low_part = mul_r535(mantissa, float_at(game, 0x08CB6404u));
    const float sum = add_r535(high_part, low_part);
    return add_r535(sum, mul_r535(exponent_float, float_at(game, 0x08CB6408u)));
}

} // namespace gt::game
