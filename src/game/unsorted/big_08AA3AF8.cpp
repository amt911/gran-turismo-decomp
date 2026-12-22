// Big function 0x08AA3AF8 (a0 = the output string holder, a2 = the argument list): three Adhoc values at argv[0], argv[1] and
// argv[2] each answer a float through their virtual slot 0x54 (toFloat); the result first + third * (second - first), a linear
// interpolation, is formatted into a string on the frame (0x08A87EEC(frame slot, f12)), moved to the output holder unless that is
// the frame slot (0x08A5BAD8) and released (0x08A5B9EC). A null value object is reported to 0x08A5BB7C (the original goes on and
// reads through it). Returns the release's v0. The callee-saved f20 / f21 of the original are locals here.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AA3AF8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kNullMessage = 0x08CB2BB8u;
constexpr u32 kFormatFloat = 0x08A87EECu;  // (string slot, f12)
constexpr u32 kHolderReset = 0x08A5BAD8u;
constexpr u32 kHolderDestroy = 0x08A5B9ECu;
constexpr u32 kToFloatSlot = 0x54u;

float to_float(Runtime &rt, AllegrexContext &ctx, u32 argv, u32 index) {
    const u32 object = word(rt, argv + 4u * index);
    if (object == 0u) (void)call_guest(rt, ctx, kNullCheck, {kNullMessage});
    (void)call_indirect(rt, ctx, word(rt, word(rt, object) + kToFloatSlot), {object});
    return ctx.fpr[0];
}

void func_08AA3AF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 argv = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(0u);
    const float first = to_float(rt, ctx, argv, 0u);
    const float second = to_float(rt, ctx, argv, 1u);
    const float third = to_float(rt, ctx, argv, 2u);
    (void)call_guest(rt, ctx, kFormatFloat, {text}, {first + psp_mul(third, second - first)});
    if (out != text) (void)call_guest(rt, ctx, kHolderReset, {out, word(rt, text)});
    ctx.gpr[2] = call_guest(rt, ctx, kHolderDestroy, {text});
}

} // namespace
} // namespace big_08AA3AF8
} // namespace gt::game

GT_DECOMP(0x08AA3AF8u, gt::game::big_08AA3AF8::func_08AA3AF8, gt::ReturnKind::Word);
