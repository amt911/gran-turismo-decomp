// 0x088BEB4C: from the equivalence fuzzer's draft, re-read against the asm and verified with synthetic cases (see the commit).
//
// a0 = self, f12 = scale. 0x088BE9C4 (self, a frame slot, scale) answers in v0 and leaves an angle in the slot.
// Zero: interpolate the two angles of the object at self+0x14 (0xE4 and 0xF0) by the scale, add them in 0x088BB5C4 on
// the object at self+0x24, and return scale + that. Non-zero: the slot's angle goes through 0x088BB5EC, is clamped to
// [-1, 1], scaled by the float at +0x28C of the inner object, offset by the scale and floored at 0.1.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088BEB4C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call with float arguments; keeps v0, v1 and f0 as the callee left them.
GuestResult call_floats_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// s0, s1 and f20, f21 are callee-saved: the body uses them and the caller's values come back.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 s0;
    u32 s1;
    float f20;
    float f21;
    explicit SavedRegisters(AllegrexContext &c) : ctx(c), s0(c.gpr[16]), s1(c.gpr[17]), f20(c.fpr[20]), f21(c.fpr[21]) {}
    ~SavedRegisters() {
        ctx.gpr[16] = s0;
        ctx.gpr[17] = s1;
        ctx.fpr[20] = f20;
        ctx.fpr[21] = f21;
    }
};

} // namespace
} // namespace big_088BEB4C
} // namespace gt::game

