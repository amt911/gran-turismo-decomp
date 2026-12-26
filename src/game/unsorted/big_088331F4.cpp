// 0x088331F4: an Adhoc script native (a0 = result slot, a1 = pointer to the Ref holding `self`, a2 = argc, a3 = argv),
// the accessor of a float stored as thousandths: the integer word at +0x648 of the record behind `self`.
//   * argc > 0: argv[0]'s Float value (vtable method +0x54, in f0), times 1000.0, truncated (trunc.w.s) into the word;
//   * argc <= 0: the word, as a float divided by 1000.0, becomes a new Float object (0x08A87EEC) handed back through the
//     result slot.
// `self` is cast by 0x088297A8 -> 0x088296FC (class getter 0x088292D0); the record is reached by
// word(self + 0x18) -> word(that) -> word(that + 0x5AC) (0x088294D0, then 0x0885EDF8 / 0x0885EDEC). The 0x08A5BB7C error
// stub is a `jr ra` that leaves v0/v1/f0 alone, so every call goes through call_keep.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088331F4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// Allegrex `trunc.w.s`: NaN and anything at or above 2^31 give 0x7FFFFFFF, anything at or below -2^31 gives 0x80000000.
s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace
} // namespace big_088331F4
} // namespace gt::game

