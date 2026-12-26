// Big function 0x08B025D4 (a0 = self, a1 = record index). Draft from the equivalence fuzzer, fixed against the asm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B025D4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold the callee's results, as after the original's `jal`.
// The argument registers are written into the caller context too, as the original sets them before the jal.
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                  std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = value;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return callf(rt, ctx, target, arguments).v0;
}
// A `jalr` through a vtable slot: the callee starts with v0 = its own address.
GuestResult call_slot(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return callf(rt, ctx, target, arguments);
}
// A call with the argument registers set as the original sets them before the jal (a0-a3, t0-t3, in order).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return callf(rt, ctx, target, arguments).v0;
}
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    return callf(rt, ctx, target, arguments, floats);
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }
u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }

// $f20 / $f21 are callee-saved; the originals save and restore them.
struct SavedFloats {
    AllegrexContext &ctx;
    float f20;
    float f21;
    explicit SavedFloats(AllegrexContext &c) : ctx(c), f20(c.fpr[20]), f21(c.fpr[21]) {}
    ~SavedFloats() {
        ctx.fpr[20] = f20;
        ctx.fpr[21] = f21;
    }
};

// 0x0889AD18(self, op): a switch over the command id `op` (0 .. 0x45) on t = self[4][0xB04] (returns 0 when t is null).
// t is an object with a vtable; the groups come from the jump table at 0x08C89B10. The epilogue answers a0, so every
// arm sets the value it returns. The other ids answer 0.

} // namespace
} // namespace big_08B025D4
} // namespace gt::game

