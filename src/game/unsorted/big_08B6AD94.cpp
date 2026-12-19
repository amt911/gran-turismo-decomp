// Big function 0x08B6AD94: the C library's fmodf(x = $f12, y = $f13), the integer algorithm of newlib's
// __ieee754_fmodf (a shift-and-subtract remainder on the mantissas), result in $f0.
//   * y == 0, x infinite or NaN, or y NaN: (x * y) / (x * y), a NaN (the multiply's inf * 0 is the PSP's NaN);
//   * |x| < |y|: x itself; |x| == |y|: a signed zero from the table at 0x08C96218 ({+0.0f, -0.0f}, indexed by x's sign);
//   * otherwise the exponents ix / iy (denormals normalised by counting shifts) give n = ix - iy shift-and-subtract
//     steps on the 24-bit mantissas; a remainder of zero gives the signed zero, anything else is re-normalised and
//     packed with x's sign (a result below the normal range is shifted down into a denormal).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_08B6AD94 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kSignedZeros = 0x08C96218u;

u32 bits_of(float value) { return std::bit_cast<u32>(value); }
s32 shift_left(s32 value, u32 count) { return static_cast<s32>(static_cast<u32>(value) << count); }

} // namespace

void func_08B6AD94(Runtime &rt, AllegrexContext &ctx) {
    const float x = ctx.fpr[12];
    const float y = ctx.fpr[13];
    const u32 x_bits = bits_of(x);
    const u32 sign = x_bits & 0x80000000u;
    s32 hx = static_cast<s32>(x_bits ^ sign);
    const s32 hy = static_cast<s32>(bits_of(y) & 0x7FFFFFFFu);
    const auto signed_zero = [&]() { return float_at(rt, kSignedZeros + 4u * (sign >> 31)); };

    if (hy == 0 || hx > 0x7F7FFFFF || hy > 0x7F800000) {
        const float product = psp_mul(x, y);
        ctx.fpr[0] = product / product;
        return;
    }
    if (hx < hy) {
        ctx.fpr[0] = x;
        return;
    }
    if (hx == hy) {
        ctx.fpr[0] = signed_zero();
        return;
    }

    // The unbiased exponents; a denormal counts the shifts that bring its top bit to bit 31.
    s32 ix = (hx >> 23) - 0x7F;
    if (hx <= 0x7FFFFF) {
        ix = -0x7E;
        for (s32 i = shift_left(hx, 8); i > 0; i = shift_left(i, 1)) --ix;
    }
    s32 iy = (hy >> 23) - 0x7F;
    if (hy <= 0x7FFFFF) {
        iy = -0x7E;
        for (s32 i = shift_left(hy, 8); i >= 0; i = shift_left(i, 1)) --iy;
    }

    // Both mantissas as 24-bit integers.
    s32 mx = ix >= -0x7E ? ((hx & 0x7FFFFF) | 0x800000) : shift_left(hx, static_cast<u32>(-0x7E - ix));
    const s32 my = iy >= -0x7E ? ((hy & 0x7FFFFF) | 0x800000) : shift_left(hy, static_cast<u32>(-0x7E - iy));

    for (s32 steps = ix - iy; steps > 0; --steps) {
        const s32 difference = mx - my;
        if (difference < 0) {
            mx = shift_left(mx, 1);
        } else {
            if (difference == 0) {
                ctx.fpr[0] = signed_zero();
                return;
            }
            mx = shift_left(difference, 1);
        }
    }
    if (mx - my >= 0) mx -= my;
    if (mx == 0) {
        ctx.fpr[0] = signed_zero();
        return;
    }
    while (mx <= 0x7FFFFF) {
        mx = shift_left(mx, 1);
        --iy;
    }

    u32 result;
    if (!(iy < -0x7E)) {
        result = sign | (static_cast<u32>(mx - 0x800000) | (static_cast<u32>(iy + 0x7F) << 23));
    } else {
        result = sign | static_cast<u32>(mx >> static_cast<u32>(-0x7E - iy));
    }
    ctx.fpr[0] = std::bit_cast<float>(result);
}

} // namespace big_08B6AD94
} // namespace gt::game

GT_DECOMP(0x08B6AD94u, gt::game::big_08B6AD94::func_08B6AD94, gt::ReturnKind::Float);
