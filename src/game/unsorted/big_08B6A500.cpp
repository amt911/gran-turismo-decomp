// 0x08B6A500 (x = f12, result in f0 and f12): the library arc sine (fdlibm's asinf). The coefficients at
// 0x08CB6320..0x08CB6344 are its pS5..pS0 and qS4..qS1 (magnitudes; the subtractions below restore the signs).
//   * |x| > 1 answers (x - x) / (x - x), the default NaN; |x| == 1 answers x * pi/2 + x * (the low half of pi/2);
//   * a tiny |x| (bits <= 0x31FFFFFF) answers x when huge + x > 1 (always);
//   * |x| < 0.5 answers x + x * p(t) / q(t) with t = x * x;
//   * otherwise z = (1 - |x|) / 2 (|x| from 0x08B663A4), s = sqrtf(z) (0x08B6C020), and |x| > 0.975 answers
//     pi/2 - (2 * (s + s * w) + tiny) with w = p(z) / q(z), else pi/4 - (2 * s * w - (c * -2 - tiny) - (pi/4 + s12 * -2))
//     with s12 = s with its low 12 bits cleared and c = (z - s12 * s12) / (s + s12); the sign bit of x keeps or
//     negates it.
// The constants are re-read after each call, as the original loads them there.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B6A500 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

void func_08B6A500(Runtime &rt, AllegrexContext &ctx) {
    const float x = ctx.fpr[12];
    const u32 bits = std::bit_cast<u32>(x);
    const u32 magnitude = bits & ~(1u << 31u);  // s0: `ins s0, zero, 31, 1` clears the sign bit
    GuestFrame frame(ctx, 0x20u);
    const float half_pi = float_at(rt, 0x08CB6310u);
    const float half_pi_low = float_at(rt, 0x08CB6314u);
    const float huge = float_at(rt, 0x08CB6318u);
    const float one = float_at(rt, 0x08CB631Cu);
    const float half = float_at(rt, 0x08CB6348u);
    const float tiny = float_at(rt, 0x08CB634Cu);
    const float minus_two = float_at(rt, 0x08CB6350u);
    const float quarter = float_at(rt, 0x08CB6354u);
    const auto finish = [&](float value) {
        ctx.fpr[12] = value;
        ctx.fpr[0] = value;
    };
    if (magnitude == 0x3F800000u) return finish(x * half_pi + x * half_pi_low);
    if (signed_of(magnitude) > signed_of(0x3F800000u)) {
        const float difference = x - x;  // sub.s f0, f12, f12; div.s f12, f0, f0 (a NaN argument keeps its payload)
        return finish(difference / difference);
    }
    // p and q over t, in the asm's operation order (the coefficients of 0x08CB6320..0x08CB6344 carry the magnitude of
    // the signed fdlibm constants, whose signs the subtractions below restore).
    const auto p_over_t = [&](float t) {
        float p = float_at(rt, 0x08CB6320u);
        p = t * p + float_at(rt, 0x08CB6324u);
        p = t * p - float_at(rt, 0x08CB6328u);
        p = t * p + float_at(rt, 0x08CB632Cu);
        p = t * p - float_at(rt, 0x08CB6330u);
        p = t * p + float_at(rt, 0x08CB6334u);
        return t * p;
    };
    const auto q_over_t = [&](float t, float one_value) {
        float q = float_at(rt, 0x08CB6338u);
        q = t * q - float_at(rt, 0x08CB633Cu);
        q = t * q + float_at(rt, 0x08CB6340u);
        q = t * q - float_at(rt, 0x08CB6344u);
        return t * q + one_value;
    };
    // |x| >= 0.5: 0x08B663A4 (fabs), z = (1 - |x|) * 0.5, the polynomials, 0x08B6C020 (sqrtf) and the two answers; the
    // sign of x's bit pattern is applied last (08B6A7CC).
    const auto large = [&]() -> float {
        const float magnitude_f = call_keep(rt, ctx, 0x08B663A4u, {}, {x}).f0;
        // Everything the asm loads after the call (08B6A6D8 onwards) is read after it: the callee may write RAM.
        const float one_after = float_at(rt, 0x08CB631Cu);
        const float z = (one_after - magnitude_f) * float_at(rt, 0x08CB6348u);
        const float p = p_over_t(z);
        const float q = q_over_t(z, one_after);
        ctx.fpr[12] = z;
        const float root = call_keep(rt, ctx, 0x08B6C020u, {}, {z}).f0;
        const float w = p / q;
        const float half_pi = float_at(rt, 0x08CB6310u);
        const float tiny = float_at(rt, 0x08CB634Cu);
        float candidate;
        if (signed_of(magnitude) > signed_of(0x3F799999u)) {
            const float sum = root + root * w;
            candidate = half_pi - (sum + sum + tiny);
        } else {
            const float minus_two = float_at(rt, 0x08CB6350u);
            const float quarter = float_at(rt, 0x08CB6354u);
            const float kept = std::bit_cast<float>((std::bit_cast<u32>(root) >> 12u) << 12u);  // `ins v0, zero, 0, 12`
            const float correction = (z - kept * kept) / (root + kept);
            float value = w * (root + root);
            value = value - (correction * minus_two - tiny);
            value = value - (quarter + kept * minus_two);
            candidate = quarter - value;
        }
        return signed_of(bits) > 0 ? candidate : -candidate;
    };
    if (signed_of(magnitude) > signed_of(0x3EFFFFFFu)) return finish(large());
    if (signed_of(magnitude) > signed_of(0x31FFFFFFu)) {
        const float t = x * x;
        return finish(x + x * (p_over_t(t) / q_over_t(t, one)));
    }
    if (one < x + huge) return finish(x);  // `huge + x > one`: every finite x of this size
    finish(large());
}

} // namespace
} // namespace big_08B6A500
} // namespace gt::game

#define BIG08B6A500(address, name, kind) GT_DECOMP(address, gt::game::big_08B6A500::name, gt::ReturnKind::kind)
BIG08B6A500(0x08B6A500u, func_08B6A500, Float);
