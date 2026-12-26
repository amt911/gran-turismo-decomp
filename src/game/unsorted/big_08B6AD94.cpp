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

} // namespace big_08B6AD94
} // namespace gt::game

