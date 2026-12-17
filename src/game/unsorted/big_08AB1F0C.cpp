// Big function 0x08AB1F0C (a0 = the object whose byte at +0x14 is the base value, a1 = the output string holder, a3 = the
// argument list): argv[0] is an Adhoc value that answers an integer through its virtual slot 0x44 (a null one is reported to
// 0x08A5BB7C, message 0x08CB3AF0, and read through anyway). 0x08B67720(base, answer) combines the two floats; the result is
// converted to an unsigned int the way the compiler converts a float to unsigned (values from 2^31 up are converted after
// taking 2^31 off and get the top bit back), formatted into a string on the frame (0x08A85B1C), moved to the output holder
// unless that is the frame slot (0x08A5BAD8) and released (0x08A5B9EC). Returns the release's v0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AB1F0C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kNullMessage = 0x08CB3AF0u;
constexpr u32 kCombine = 0x08B67720u;      // (f12, f13) -> f0
constexpr u32 kFormatUnsigned = 0x08A85B1Cu;
constexpr u32 kHolderReset = 0x08A5BAD8u;
constexpr u32 kHolderDestroy = 0x08A5B9ECu;
constexpr u32 kAnswerSlot = 0x44u;
constexpr float kTwoPow31 = 2147483648.0f;

// Allegrex `trunc.w.s`: NaN and anything at or above 2^31 give 0x7FFFFFFF, anything at or below -2^31 gives 0x80000000.
u32 trunc_w_s(float value) {
    if (!(value == value) || value >= kTwoPow31) return 0x7FFFFFFFu;
    if (value <= -kTwoPow31) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(value));
}

void func_08AB1F0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 argv = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(0u);
    const float base = static_cast<float>(static_cast<s32>(rt.memory().load8(self + 0x14u)));
    const u32 value = word(rt, argv);
    if (value == 0u) (void)call_guest(rt, ctx, kNullCheck, {kNullMessage});
    const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, value) + kAnswerSlot), {value});
    const float combined =
        call_guest(rt, ctx, kCombine, {}, {base, static_cast<float>(static_cast<s32>(answer))}).f0;
    u32 converted = trunc_w_s(combined);
    if (kTwoPow31 <= combined) converted = trunc_w_s(combined - kTwoPow31) | 0x80000000u;
    (void)call_guest(rt, ctx, kFormatUnsigned, {text, converted});
    if (out != text) (void)call_guest(rt, ctx, kHolderReset, {out, word(rt, text)});
    ctx.gpr[2] = call_guest(rt, ctx, kHolderDestroy, {text});
}

} // namespace
} // namespace big_08AB1F0C
} // namespace gt::game

GT_DECOMP(0x08AB1F0Cu, gt::game::big_08AB1F0C::func_08AB1F0C, gt::ReturnKind::Word);
