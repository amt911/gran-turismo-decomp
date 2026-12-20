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

void func_088331F4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 result_slot = ctx.gpr[4];
    const u32 self_ref = ctx.gpr[5];
    const u32 argc = ctx.gpr[6];
    const u32 argv = ctx.gpr[7];
    if (static_cast<s32>(argc) > 0) {
        const u32 object = word(rt, argv);
        if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
        const u32 table = word(rt, object);
        const float value = call_keep(rt, ctx, word(rt, table + 0x54u), {object}).f0;
        const u32 cast = frame.at(8);
        call_keep(rt, ctx, 0x088297A8u, {cast, self_ref});
        const u32 owner = word(rt, cast);
        if (owner == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
        const u32 holder = call_keep(rt, ctx, 0x088294D0u, {owner}).v0;
        call_keep(rt, ctx, 0x08A5B9ECu, {cast});
        const u32 record = call_keep(rt, ctx, 0x0885EDF8u, {holder}).v0;
        put(rt, record + 0x648u, static_cast<u32>(trunc_w_s(value * 1000.0f)));
        ctx.gpr[2] = record;
        return;
    }
    const u32 cast = frame.at(4);
    call_keep(rt, ctx, 0x088297A8u, {cast, self_ref});
    const u32 owner = word(rt, cast);
    if (owner == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 holder = call_keep(rt, ctx, 0x088294D0u, {owner}).v0;
    call_keep(rt, ctx, 0x08A5B9ECu, {cast});
    const u32 record = call_keep(rt, ctx, 0x0885EDECu, {holder}).v0;
    const float thousandths = static_cast<float>(static_cast<s32>(word(rt, record + 0x648u))) / 1000.0f;
    call_keep(rt, ctx, 0x08A87EECu, {frame.at(0)}, {thousandths});
    const u32 made = word(rt, frame.at(0));
    if (result_slot != frame.at(0)) call_keep(rt, ctx, 0x08A5BAD8u, {result_slot, made});
    call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}

} // namespace
} // namespace big_088331F4
} // namespace gt::game

GT_DECOMP(0x088331F4u, gt::game::big_088331F4::func_088331F4, gt::ReturnKind::Word);
