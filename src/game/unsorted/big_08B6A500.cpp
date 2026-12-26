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

} // namespace
} // namespace big_08B6A500
} // namespace gt::game

#define BIG08B6A500(address, name, kind) GT_DECOMP(address, gt::game::big_08B6A500::name, gt::ReturnKind::kind)
