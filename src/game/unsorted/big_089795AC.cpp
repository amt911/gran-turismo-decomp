// 0x089795AC (a0 = the Adhoc result holder, a1 = the Ref holding `self`): an Adhoc native that answers a 4-element
// array of Float values. `self` is cast to its class (0x08978000 -> 0x08977F54, getter 0x08977258 -> 0x0897721C);
// a failed cast leaves the Ref empty and the error stub 0x08A5BB7C runs. The four floats stored at self+0x1C8,
// +0x1CC, +0x1D0 and +0x1D4 (0x089772F4) are boxed one by one with 0x08A87EEC into the elements of a new array
// (0x08A98C1C, 4 elements) and the array is wrapped (0x08A983E8) and assigned to the result holder.
// The 0x08A5BB7C error stub is a `jr ra`, so a null `self` goes on and reads through null, as the original does.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089795AC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call that keeps v0 / v1 / f0 as the callee left them (the 0x08A5BB7C stub leaves them alone).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
         std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

void func_089795AC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 out = ctx.gpr[4];
    const u32 source = frame.at(0x14u);
    const u32 result = frame.at(0x00u);
    const u32 list = frame.at(0x28u);
    call(rt, ctx, 0x08978000u, {source});  // a1 is the caller's Ref holder
    const u32 holder = word(rt, source);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA2F94u});
    call(rt, ctx, 0x089772F4u, {holder, frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u), frame.at(0x24u)});
    call(rt, ctx, 0x08A98C1Cu, {list, 4u});

    for (u32 index = 0u; index < 4u; ++index) {
        const u32 object = word(rt, list);
        const float number = float_at(rt, frame.at(0x18u + index * 4u));
        const u32 value = frame.at(0x10u - index * 4u);
        const u32 slot = word(rt, object + 0x14u) + index * 4u;
        call(rt, ctx, 0x08A87EECu, {value}, {number});
        const u32 data = word(rt, value);
        ctx.gpr[5] = data;
        if (slot != value) call(rt, ctx, 0x08A5BAD8u, {slot, data});
        call(rt, ctx, 0x08A5B9ECu, {value});
    }

    call(rt, ctx, 0x08A983E8u, {result, list});
    const u32 data = word(rt, result);
    ctx.gpr[5] = data;
    if (out != result) call(rt, ctx, 0x08A5BAD8u, {out, data});
    call(rt, ctx, 0x08A5B9ECu, {result});
    call(rt, ctx, 0x08A5B9ECu, {list});
    call(rt, ctx, 0x08A5B9ECu, {source});
}

} // namespace
} // namespace big_089795AC
} // namespace gt::game

GT_DECOMP(0x089795ACu, gt::game::big_089795AC::func_089795AC, gt::ReturnKind::Word);
