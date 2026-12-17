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

void func_0880E024(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    const u32 index = ctx.gpr[6];
    const u32 number = ctx.gpr[7];
    const float first = ctx.fpr[12];
    const float second = ctx.fpr[13];
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, holder);
    const s32 count = trunc_w_s(float_at(rt, table + 8u));
    const u32 record = table + ((number - static_cast<u32>(count - 1)) << 4);
    (void)call_guest(rt, ctx, kFirstWriter, {target, index},
                     {float_at(rt, record), float_at(rt, record + 4u), float_at(rt, record + 8u), float_at(rt, record + 0xCu)});
    const u32 current = word(rt, holder);
    const float third = psp_mul(float_at(rt, record + 8u), float_at(rt, current));
    const float fourth = psp_mul(float_at(rt, record + 0xCu), float_at(rt, current + 4u));
    (void)call_guest(rt, ctx, kSecondWriter, {target, index}, {first, second, third, fourth});
    ctx.fpr[0] = psp_mul(float_at(rt, record + 8u), float_at(rt, word(rt, holder)));
}

} // namespace
} // namespace big_0880E024
} // namespace gt::game

GT_DECOMP(0x0880E024u, gt::game::big_0880E024::func_0880E024, gt::ReturnKind::Float);
