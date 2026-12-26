// Big function 0x088BFE70: written from the asm (draft of batch 1044, fixed against the original).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088BFE70 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: the argument registers are set as the original sets them before the `jal`, the answers are left in
// v0 / v1 / f0, and the callee's $a1 comes back in the result (the harness's call_guest discards the rest).
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
u32 byte_u(Runtime &rt, u32 a) { return rt.memory().load8(a); }
u32 half_u(Runtime &rt, u32 a) { return rt.memory().load16(a); }
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }

} // namespace
} // namespace big_088BFE70
} // namespace gt::game

#define BIG088BFE70(address, name, kind) GT_DECOMP(address, gt::game::big_088BFE70::name, gt::ReturnKind::kind)
