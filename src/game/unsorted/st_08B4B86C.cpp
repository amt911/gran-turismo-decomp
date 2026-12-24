// Structured rewrites of functions from 08B4B86C on, in address order (each was a register-style body before; same address, same behaviour).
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

// Writes to the three floats at `out` twice the product of the matrix built from the quaternion and the vector `input`.
// The vector is read again for each row, after the store of the row before: the output may be the input.
void func_08B4B86C(Runtime &rt, AllegrexContext &ctx) {
    const u32 quaternion = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 input = argument(ctx, 2);
    const float q1 = float_at(rt, quaternion + 4u);
    const float q0 = float_at(rt, quaternion);
    const float q2 = float_at(rt, quaternion + 8u);
    const float q3 = float_at(rt, quaternion + 0xCu);
    const float half = 0.5f;
    const float q1q1 = mul_r535(q1, q1), q0q1 = mul_r535(q0, q1), q2q3 = mul_r535(q2, q3), q2q2 = mul_r535(q2, q2);
    const float q1q3 = mul_r535(q1, q3), q0q2 = mul_r535(q0, q2), q0q0 = mul_r535(q0, q0);
    const float q1q2 = mul_r535(q1, q2), q0q3 = mul_r535(q0, q3);
    {  // row 0
        const float m0 = (half - q1q1) - q2q2, m1 = q0q1 - q2q3, m2 = add_r535(q0q2, q1q3);
        float sum = mul_r535(m0, float_at(rt, input));
        sum = add_r535(sum, mul_r535(m1, float_at(rt, input + 4u)));
        sum = add_r535(sum, mul_r535(m2, float_at(rt, input + 8u)));
        put_float(rt, out, sum + sum);
    }
    {  // row 1
        const float m0 = add_r535(q0q1, q2q3), m1 = (half - q2q2) - q0q0, m2 = q1q2 - q0q3;
        float sum = mul_r535(m0, float_at(rt, input));
        sum = add_r535(sum, mul_r535(m1, float_at(rt, input + 4u)));
        sum = add_r535(sum, mul_r535(m2, float_at(rt, input + 8u)));
        put_float(rt, out + 4u, sum + sum);
    }
    {  // row 2
        const float m0 = q0q2 - q1q3, m1 = add_r535(q0q3, q1q2), m2 = (half - q0q0) - q1q1;
        float sum = mul_r535(m0, float_at(rt, input));
        sum = add_r535(sum, mul_r535(m1, float_at(rt, input + 4u)));
        sum = add_r535(sum, mul_r535(m2, float_at(rt, input + 8u)));
        put_float(rt, out + 8u, sum + sum);
    }
}

// Inverts the 3x3 matrix given by f12-f19 (a..h) and the stack float at sp+4 (w) into the nine floats pointed to by
// a0-a3, t0-t3 and the stack word at sp+0; f0 returns the determinant (0: nothing written).
void func_08B50DD4(Runtime &rt, AllegrexContext &ctx) {
    const float a = float_argument(ctx, 0);
    const float b = float_argument(ctx, 1);
    const float c = float_argument(ctx, 2);
    const float d = float_argument(ctx, 3);
    const float e = float_argument(ctx, 4);
    const float f = float_argument(ctx, 5);
    const float g = float_argument(ctx, 6);
    const float h = float_argument(ctx, 7);
    GuestFrame frame(ctx, 0x10u);
    const float w = float_at(rt, frame.at(0x14u));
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
    give_float(ctx, determinant);
    if (determinant == 0.0f) return;
    const float inverse = 1.0f / determinant;
    const u32 last = word(rt, frame.at(0x10u));
    put_float(rt, argument(ctx, 0), mul_r535(inverse, m2));
    put_float(rt, argument(ctx, 1), mul_r535(inverse, m3));
    put_float(rt, argument(ctx, 2), mul_r535(inverse, m4));
    put_float(rt, argument(ctx, 3), mul_r535(inverse, m5));
    put_float(rt, argument(ctx, 4), mul_r535(inverse, m6));
    put_float(rt, argument(ctx, 5), mul_r535(inverse, m7));
    put_float(rt, argument(ctx, 6), mul_r535(inverse, m8));
    put_float(rt, argument(ctx, 7), mul_r535(inverse, m1));
    put_float(rt, last, mul_r535(inverse, m9));
    give(ctx, last);
}

// Allocates size (a0) bytes through guest::malloc, at least 1; while the allocation fails it calls the new-handler word at
// 0x08D721B4 when set (otherwise returns 0) and retries.
void func_08B644BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 count = size != 0u ? size : 1u;
    set_s0_r535(ctx, count);
    u32 block = call(rt, ctx, guest::malloc, {count});
    set_s1_r535(ctx, 0x08D70000u);
    while (block == 0u) {
        const u32 handler = word(rt, 0x08D721B4u);
        if (handler == 0u) {
            give(ctx, 0u);
            break;
        }
        call_pointer(rt, ctx, handler);
        block = call(rt, ctx, guest::malloc, {count});
    }
    // The epilogue reloads both from the frame, whatever the callees left in those slots.
    set_s0_r535(ctx, word(rt, frame.at(0x0u)));
    set_s1_r535(ctx, word(rt, frame.at(0x4u)));
}

// Float math wrapper around exp (f12 = x): reports overflow/underflow through matherr and errno and returns the result.
void func_08B67100(Runtime &rt, AllegrexContext &ctx) {
    const float x = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const float result = call_float(rt, ctx, 0x08B6AB30u, {}, {x});
    const u32 version = word(rt, 0x08C96698u);
    if (version == 0xFFFFFFFFu) {
        give(ctx, 0x08C90000u);
        give_float(ctx, result);
        return;
    }
    if (call(rt, ctx, 0x08B6EC94u, {}, {x}) == 0u) {
        give(ctx, 0x08CB0000u);
        give_float(ctx, result);
        return;
    }
    const bool overflow = float_at(rt, 0x08CB62BCu) < x;
    if (!overflow && !(x < float_at(rt, 0x08CB62C0u))) {
        give(ctx, 0x08CB0000u);
        give_float(ctx, result);
        return;
    }
    put(rt, frame.at(0u), overflow ? 3u : 4u);
    put(rt, frame.at(4u), 0x08CB5E54u);
    put(rt, frame.at(0x20u), 0u);
    const u32 low = call(rt, ctx, 0x08B70F28u, {}, {x});
    const u32 high = given_high(ctx);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0xCu), high);
    put(rt, frame.at(0x10u), low);
    put(rt, frame.at(0x14u), high);
    if (!overflow) {
        put(rt, frame.at(0x18u), 0u);
        put(rt, frame.at(0x1Cu), 0u);
    } else if (version != 0u) {
        put(rt, frame.at(0x18u), word(rt, 0x08C96690u));
        put(rt, frame.at(0x1Cu), word(rt, 0x08C96694u));
    } else {
        put(rt, frame.at(0x18u), word(rt, 0x08CB6600u));
        put(rt, frame.at(0x1Cu), word(rt, 0x08CB6604u));
    }
    // Version 2 skips matherr; errno is set to ERANGE also when matherr answers 0.
    if (version == 2u || call(rt, ctx, 0x08B6E524u, {frame.at(0u)}) == 0u) {
        const u32 errno_address = call(rt, ctx, 0x08B77D40u);
        put(rt, errno_address, 0x22u);
    }
    u32 value_low, value_high;
    if (word(rt, frame.at(0x20u)) != 0u) {
        const u32 errno_address = call(rt, ctx, 0x08B77D40u);
        const u32 error = word(rt, frame.at(0x20u));
        value_low = word(rt, frame.at(0x18u));
        value_high = word(rt, frame.at(0x1Cu));
        put(rt, errno_address, error);
    } else {
        value_low = word(rt, frame.at(0x18u));
        value_high = word(rt, frame.at(0x1Cu));
    }
    give_float(ctx, call_float(rt, ctx, 0x08B71EC8u, {value_low, value_high}));
}

// log2 of the float x = f12: the exponent is split out of the bit pattern (a denormal is scaled by 0x08CB63FC and the
// exponent offset by -25) and 0x08B6AF7C gives the mantissa part; zero, negative and inf/NaN take the special paths.
void func_08B6B238(Runtime &rt, AllegrexContext &ctx) {
    const float x = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 bits = bits_of(x);
    if ((bits & 0x7FFFFFFFu) == 0u) {
        give(ctx, 0x08CB0000u);
        give_float(ctx, float_at(rt, 0x08CB63F8u) / 0.0f);
        return;
    }
    if (signed_of(bits) < 0) {
        give(ctx, 0x7F7FFFFFu);
        give_float(ctx, (x - x) / 0.0f);
        return;
    }
    if (signed_of(bits) > 0x7F7FFFFF) {
        give(ctx, 1u);
        give_float(ctx, x + x);
        return;
    }
    u32 adjust = 0u;
    if (signed_of(bits) <= 0x007FFFFF) {
        const float scaled = mul_r535(x, float_at(rt, 0x08CB63FCu));
        bits = bits_of(scaled);
        adjust = 0xFFFFFFE7u;
    }
    u32 exponent = adjust + static_cast<u32>(signed_of(bits) >> 23);
    exponent -= 0x7Fu;
    const u32 underflow = exponent >> 31;
    const u32 mantissa_bits = (bits & 0x7FFFFFu) | ((0x7Fu - underflow) << 23);
    exponent += underflow;
    const float exponent_float = static_cast<float>(signed_of(exponent));
    give_float(ctx, float_of(exponent));
    const float mantissa = call_float(rt, ctx, 0x08B6AF7Cu, {underflow, mantissa_bits}, {float_of(mantissa_bits)});
    const float high_part = mul_r535(exponent_float, float_at(rt, 0x08CB6400u));
    const float low_part = mul_r535(mantissa, float_at(rt, 0x08CB6404u));
    const float sum = add_r535(high_part, low_part);
    give(ctx, 0x08CB0000u);
    give_float(ctx, add_r535(sum, mul_r535(exponent_float, float_at(rt, 0x08CB6408u))));
}

} // namespace st_08B4B86C
} // namespace gt::game

GT_DECOMP(0x08B4B86Cu, gt::game::st_08B4B86C::func_08B4B86C, gt::ReturnKind::Word);
GT_DECOMP(0x08B50DD4u, gt::game::st_08B4B86C::func_08B50DD4, gt::ReturnKind::Float);
GT_DECOMP(0x08B644BCu, gt::game::st_08B4B86C::func_08B644BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B67100u, gt::game::st_08B4B86C::func_08B67100, gt::ReturnKind::Float);
GT_DECOMP(0x08B6B238u, gt::game::st_08B4B86C::func_08B6B238, gt::ReturnKind::Float);
