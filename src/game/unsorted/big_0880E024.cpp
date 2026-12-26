// Big function 0x0880E024 (a0 = the table holder, a1 = the target object, a2 = the slot index, a3 = the record number, f12 / f13 =
// two floats passed on): the table holder's word +0 is a table of 16-byte float records whose float at +8 of the header is the record
// count; the record picked is `a3 - (count - 1)` records past the table. Its four floats go to 0x089DB078(target, index, record[0..3])
// (a vertex writer into the target's first buffer), then 0x089DAEA0(target, index, f12, f13, record[2] * table[0], record[3] * table[1])
// writes the second buffer (the table word is read again for each use, as the original does). The function answers the float
// record[2] * table[0]. The original keeps f12 / f13 in the callee-saved f20 / f21; the C keeps them in locals.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0880E024 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kFirstWriter = 0x089DB078u;
constexpr u32 kSecondWriter = 0x089DAEA0u;

// Allegrex `trunc.w.s`: NaN and anything at or above 2^31 give 0x7FFFFFFF, anything at or below -2^31 gives 0x80000000.
s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace
} // namespace big_0880E024
} // namespace gt::game

