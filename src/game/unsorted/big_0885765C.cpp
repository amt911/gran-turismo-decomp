// 0x0885765C (a0 = destination holder, a1 = passed through to the first callee): 0x088547C4 builds a handle at
// sp+4 (a null handle goes to 0x08A5BB7C, the null-check helper), 0x08854678 turns it into a number, the handle is
// released (0x08A5B9EC), the number is run through 0x088A7618, converted with cvt.s.w and scaled by 1e-4
// (0x38D1B717 as a float) and handed to 0x08A87EEC as $f12 with the holder at sp+0 as a0. The holder at sp+0 is then
// copied into the destination (0x08A5BAD8) unless it is the destination, and released; v0 = 0x08A5B9EC's answer.
// Written by hand from tools.disasm, repaired against the asm (draft fz-0885765C-1).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0885765C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

} // namespace
} // namespace big_0885765C
} // namespace gt::game

